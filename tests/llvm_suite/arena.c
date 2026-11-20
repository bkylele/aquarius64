/* Allocation layer tests; not yet the original GC/manager integration test. */
#include "arena.h"
#include <assert.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

enum { POOL_WORDS = 4096, REGION_COUNT = 5 };
typedef struct { location pool; size_t calls, releases; bool fail; } pool_state;
static void *pool_allocate(void *context, size_t bytes) {
    pool_state *p = context;
    if (p->fail) return NULL;
    assert(bytes <= POOL_WORDS * sizeof(word));
    return p->pool + ((p->calls++ % 2) ? POOL_WORDS : 0);
}
static void pool_release(void *context, void *storage) {
    pool_state *p = context;
    assert(storage == p->pool || storage == p->pool + POOL_WORDS);
    ++p->releases;
}

static void exercise(const aq_allocator *allocator, pool_state *pool) {
    /* Heap partitions A/B, trail, stack, raw collector metadata. */
    aq_region r[REGION_COUNT];
    for (size_t i = 0; i < REGION_COUNT; ++i)
        r[i] = (aq_region){NULL, 16, 16, i != REGION_COUNT - 1};
    aq_arena arena = {0};
    assert(aq_arena_init(&arena, r, REGION_COUNT, allocator));
    word external[3], bounds[3];
    aq_roots roots[] = {{external, 3}, {bounds, 3}};
    size_t sizes[REGION_COUNT];
    word raw = (word)r[0].first; /* unscanned mark data must remain bit exact */
    r[4].first[0] = raw;
    for (size_t round = 0; round < 20; ++round) {
        /* Self reference, tagged list and structure, BDA address/old-value,
         * environment and choicepoint links, saved boundary in arena. */
        r[0].first[0] = (word)r[0].first;
        r[0].first[1] = (word)(r[1].first + 2) | AQ_TLST;
        r[1].first[2] = (word)(r[0].first + 1) | AQ_TSTR;
        r[2].first[0] = (word)r[0].first;
        r[2].first[1] = aq_integer(-19);
        r[3].first[0] = (word)(r[3].first + 5);
        r[3].first[1] = (word)(r[0].first + r[0].capacity);
        external[0] = (word)(r[2].first + 1);
        external[1] = aq_integer(-123);
        external[2] = (word)&arena; /* external address stays unchanged */
        bounds[0] = (word)(r[0].first + r[0].capacity);
        bounds[1] = (word)r[1].first; /* same old address, different owner */
        bounds[2] = (word)(r[2].first + r[2].used);
        aq_owned_root owned[] = {{bounds, 0}, {bounds + 1, 1},
                                 {bounds + 2, 2}, {r[3].first + 1, 0}};
        for (size_t i = 0; i < REGION_COUNT; ++i)
            sizes[i] = r[i].capacity + i + 1;
        size_t old_capacity = r[0].capacity;
        word old_address = (word)arena.storage;
        if (pool && round == 2) {
            aq_region snapshot[REGION_COUNT];
            memcpy(snapshot, r, sizeof(r));
            word before = r[0].first[1], root_before = external[0];
            pool->fail = true;
            assert(!aq_arena_grow(&arena, sizes, roots, 2, owned, 4));
            pool->fail = false;
            assert(!memcmp(snapshot, r, sizeof(r)));
            assert((word)arena.storage == old_address);
            assert(r[0].first[1] == before && external[0] == root_before);
            assert(bounds[0] == bounds[1]);
        }
        assert(aq_arena_grow(&arena, sizes, roots, 2, owned, 4));
        if (pool) {
            if (round % 2 == 0) assert((word)arena.storage > old_address);
            else assert((word)arena.storage < old_address);
        }
        assert(r[0].first[0] == (word)r[0].first);
        assert(r[0].first[1] == ((word)(r[1].first + 2) | AQ_TLST));
        assert(r[1].first[2] == ((word)(r[0].first + 1) | AQ_TSTR));
        assert(r[2].first[0] == (word)r[0].first);
        assert(r[2].first[1] == aq_integer(-19));
        assert(r[3].first[0] == (word)(r[3].first + 5));
        assert(r[3].first[1] == (word)(r[0].first + old_capacity));
        assert(bounds[0] == r[3].first[1]);
        assert(bounds[1] == (word)r[1].first && bounds[0] != bounds[1]);
        assert(bounds[2] == (word)(r[2].first + r[2].used));
        assert(external[0] == (word)(r[2].first + 1));
        assert(external[1] == aq_integer(-123));
        assert(external[2] == (word)&arena);
        assert(r[4].first[0] == raw);
        assert(r[0].first[old_capacity] == 0);
    }
    location before = arena.storage;
    sizes[0] = SIZE_MAX;
    assert(!aq_arena_grow(&arena, sizes, NULL, 0, NULL, 0));
    assert(arena.storage == before);
    sizes[0] = 1; /* shrinking rejected */
    assert(!aq_arena_grow(&arena, sizes, NULL, 0, NULL, 0));
    sizes[0] = r[0].capacity;
    word invalid = aq_integer(-1);
    aq_owned_root bad = {&invalid, 0};
    assert(!aq_arena_grow(&arena, sizes, NULL, 0, &bad, 1));
    assert(arena.storage == before);
    aq_arena_destroy(&arena);
    aq_arena_destroy(&arena);
}

int main(void) {
    pool_state pool = {calloc(2 * POOL_WORDS, sizeof(word)), 0, 0, false};
    assert(pool.pool);
    aq_allocator allocator = {&pool, pool_allocate, pool_release};
    aq_region region = {NULL, 16, 0, true};
    aq_arena arena = {0};
    pool.fail = true;
    assert(!aq_arena_init(&arena, &region, 1, &allocator));
    assert(!arena.storage && !region.first);
    pool.fail = false;
    exercise(&allocator, &pool);
    assert(pool.calls == pool.releases);
    free(pool.pool);
    exercise(NULL, NULL); /* real malloc/free, including ASan lifetime checks */
    puts("arena: bidirectional moves, roots, boundaries, failure and growth passed");
}
