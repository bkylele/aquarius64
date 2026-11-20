:- dynamic(bamspec_option/1).

% :- o(analyze).
% :- o(float).

% For Aquarius Prolog run.
% Go do the main loop:
start :- main.

table_command(ins(A,B), C, C) :-
        ins(C, A, B).
table_command(get(A,B), C, C) :-
        get(C, A, B).
table_command(set(A,B), C, D) :-
        set(C, A, B, D).

heap_table_command(ins(A^B,C), D, D) :-
        ins(D, B, C).
heap_table_command(get(A^B,C), D, D) :-
        get(D, B, C).
heap_table_command(set(A^B,C), D, E) :-
        set(D, B, C, E).

atom_tag(tatm).

unify_end(success, A, B, B, C, C, D, D).
unify_end(fail, A, B, C, D, D, E, E) :-
        table_command(set(r(pc),A), B, C),
        true.

unify_atm(A, A, success, B, B, C, C, D, D) :- !,
        true.
unify_atm(A, B, fail, C, C, D, D, E, E).

unify_rtn(A, B, C, D, E, F, G, H, I) :-
        unify_rtn_2(A, B, J, D, K, F, L, H, M),
        unify_end(J, C, K, E, L, G, M, I),
        true.

instr_loop(A, B, C, D, E, F, G, H, I, J, K, L) :-
        table_command(get(r(pc),M), A, N), !,
        instr_loop_end(M, N, B, C, D, E, F, G, H, I, J, K, L),
        true.
instr_loop(A, A, B, B, C, C, D, D, E, E, F, F) :-
        error(['Attempt to execute beyond existing code.']),
        true.

arith_operation(fadd, A, B, C) :-
        C is A+B.
arith_operation(fsub, A, B, C) :-
        C is A-B.
arith_operation(fmul, A, B, C) :-
        C is A*B.
arith_operation(fdiv, A, B, C) :-
        C is A/B.
arith_operation(f2i, A, B, C) :-
        C is integer(A).
arith_operation(i2f, A, B, C) :-
        C is float(A).
arith_operation(add, A, B, C) :-
        C is A+B.
arith_operation(sub, A, B, C) :-
        C is A-B.
arith_operation(mul, A, B, C) :-
        C is A*B.
arith_operation(div, A, B, C) :-
        C is A//B.
arith_operation(mod, A, B, C) :-
        C is A mod B.
arith_operation(and, A, B, C) :-
        C is A/\B.
arith_operation(or, A, B, C) :-
        C is A\/B.
arith_operation(xor, A, B, C) :-
        C is A/\ \(B)\/(B/\ \(A)).
arith_operation(not, A, B, C) :-
        C is\(A).
arith_operation(sll, A, B, C) :-
        C is A<<B.
arith_operation(sra, A, B, C) :-
        C is A>>B.

save_choice_regs([], A, B, B, C, C, D, D).
save_choice_regs([no|A], B, C, D, E, F, G, H) :- !,
        save_choice_regs(A, B, C, D, E, F, G, H),
        true.
save_choice_regs([A|B], C, D, E, F, G, H, I) :-
        table_command(get(r(A),J), D, K),
        ins(C, r(A), J),
        save_choice_regs(B, C, K, E, F, G, H, I),
        true.

restore_choice_regs([], A, B, B, C, C, D, D).
restore_choice_regs([no|A], B, C, D, E, F, G, H) :- !,
        restore_choice_regs(A, B, C, D, E, F, G, H),
        true.
restore_choice_regs([A|B], C, D, E, F, G, H, I) :-
        get(C, r(A), J),
        table_command(set(r(A),J), D, K),
        restore_choice_regs(B, C, K, E, F, G, H, I),
        true.

check_int(A) :-
        int(A), !.
check_int(A) :-
        error(['Operand of conditional or arithmetic is not an integer.']).

detrail_rtn(A, B, C, C, D, D, E, E) :-
        A=<B, !,
        true.
detrail_rtn(A, B, C, D, E, F, G, H) :-
        A>B,
        I is A-1,
        table_command(get(I,J), G, K),
        heap_table_command(set(J,J), E, L),
        detrail_rtn(I, B, C, D, L, F, K, H),
        true.

hash_2(0, A, B) :- !.
hash_2(A, B, C) :-
        A>0,
        arg(A, B, D),
        arg(A, C, E),
        hash(D, E),
        F is A-1,
        hash_2(F, B, C).

bit_invert(0, 0, A) :- !.
bit_invert(A, B, C) :-
        A>0,
        D is A>>1,
        E is A/\1,
        F is C-1,
        bit_invert(D, G, F),
        B is E*(1<<C)+G.

an_atomic(A) :-
        int(A), !.
an_atomic(A) :-
        float(A), !.
an_atomic(A^B) :-
        atom(B),
        atom_tag(A), !.
an_atomic(A^(B/C)) :-
        atom(B),
        pos(C),
        atom_tag(A).

print_array(A) :-
        flat_array(A, 2, B),
        print_list(B).

make_word(tint, A, A) :- !.
make_word(tpos, A, A) :- !.
make_word(tneg, A, B) :- !,
        B is-(A).
make_word(tflt, A, A) :- !.
make_word(A, B, A^B).

atomic_tag(tatm).
atomic_tag(tflt).
atomic_tag(tint).
atomic_tag(tneg).
atomic_tag(tpos).

write_args(A, B, C, D, D, E, E, F, F) :-
        A>B, !,
        true.
write_args(A, B, C, D, E, F, G, H, I) :-
        A=<B, !,
        J is A+1,
        write(','),
        write_arg(C, A, D, K, F, L, H, M),
        write_args(J, B, C, K, E, L, G, M, I),
        true.

jump_cond_rtn(A, B, C, D, E, F, G, G, H, H) :-
        jump_true(A, B, C), !,
        table_command(set(r(pc),D), E, F),
        true.
jump_cond_rtn(A, B, C, D, E, E, F, F, G, G).

jump_true(lts, A, B) :-
        A@<B.
jump_true(gts, A, B) :-
        A@>B.
jump_true(les, A, B) :-
        A@=<B.
jump_true(ges, A, B) :-
        A@>=B.
jump_true(eq, A, B) :-
        A==B.
jump_true(ne, A, B) :-
        A\==B.
jump_true(flts, A, B) :-
        A@<B.
jump_true(fgts, A, B) :-
        A@>B.
jump_true(fles, A, B) :-
        A@=<B.
jump_true(fges, A, B) :-
        A@>=B.
jump_true(feq, A, B) :-
        A==B.
jump_true(fne, A, B) :-
        A\==B.

add_word(A^B, C, A^D) :-
        D is B+C.

arg(A, A, B, B) :-
        an_atomic(A), !,
        true.
arg(A, B, C, D) :-
        a_var(get, A, B, C, D),
        true.

extract_tag(A, tpos) :-
        integer(A),
        A>=0, !.
extract_tag(A, tneg) :-
        integer(A),
        A<0, !.
extract_tag(A, tflt) :-
        float(A), !.
extract_tag(A^B, A).

lbl(fail).
lbl(A/B) :-
        atom(A),
        natural(B).
lbl(e(A/B)) :-
        atom(A),
        natural(B).
lbl(l(A/B,C)) :-
        atom(A),
        natural(B),
        natural(C).

get(A, B, C) :-
        hash(B, D),
        get_2(A, D, C).

copyright :-
        write('Berkeley Abstract Machine (BAM) Executable Specification'),
        nl,
        write('Copyright (C) 1990 Peter Van Roy and '),
        write('Regents of the University of California'),
        nl,
        nl.

ins(A, B, C) :-
        hash(B, D),
        ins_2(A, D, C).

pragma(align(A,B)) :-
        a_var(A),
        pos(B).
pragma(push(term(A))) :-
        pos(A).
pragma(push(cons)).
pragma(push(structure(A))) :-
        pos(A).
pragma(push(variable)).
pragma(tag(A,B)) :-
        a_var(A),
        a_tag(B).
pragma(hash_length(A)) :-
        pos(A).

reg(get, A, B, C, D) :-
        reg(A),
        table_command(get(A,B), C, D),
        true.
reg(set, A, B, C, D) :-
        reg(A),
        table_command(set(A,B), C, D),
        true.

reg(r(A)) :-
        int(A), !.

pos(A) :-
        integer(A),
        A>0.

set(A, B, C, D) :-
        hash(B, E),
        set_2(A, E, C, D).

equivalent_tag(A, A) :- !.
equivalent_tag(tint, tpos) :- !.
equivalent_tag(tint, tneg).

int(A) :-
        integer(A).

numarg(A, A, B, B, C, C) :-
        int(A), !,
        true.
numarg(A, B, C, D, E, F) :-
        var_i(get, A, B, C, D, E, F),
        true.

error_loop([]).
error_loop([A|B]) :-
        write(A),
        error_loop(B).

numeric_pc(A, A, B, B) :-
        integer(A), !,
        true.
numeric_pc(A, B, C, D) :-
        table_command(get(A,B), C, D),
        true.

numreg(A, A, B, B) :-
        int(A), !,
        true.
numreg(A, B, C, D) :-
        reg(get, A, B, C, D),
        true.

unify_rtn_2(A, B, C, D, E, F, G, H, I) :-
        extract_tag_value(A, J, K),
        extract_tag_value(B, L, M),
        unify_rtn_2(J, K, L, M, C, D, E, F, G, H, I),
        true.

unify_rtn_2(tvar, A, B, C, success, D, E, F, G, H, I) :-
        B\==tvar, !,
        trail_rtn(tvar^A, D, E, F, J, H, I),
        make_word(B, C, K),
        heap_table_command(set(tvar^A,K), J, G),
        true.
unify_rtn_2(A, B, tvar, C, success, D, E, F, G, H, I) :-
        A\==tvar, !,
        trail_rtn(tvar^C, D, E, F, J, H, I),
        make_word(A, B, K),
        heap_table_command(set(tvar^C,K), J, G),
        true.
unify_rtn_2(tvar, A, tvar, B, success, C, D, E, F, G, H) :- !,
        unify_varvar(A, B, C, D, E, F, G, H),
        true.
unify_rtn_2(A, B, C, D, E, F, G, H, I, J, K) :-
        atomic_tag(A),
        atomic_tag(C),
        equivalent_tag(A, C), !,
        unify_atm(B, D, E, F, G, H, I, J, K),
        true.
unify_rtn_2(A, B, C, D, fail, E, E, F, F, G, G) :-
        A\==tvar,
        C\==tvar,
        \+equivalent_tag(A,C), !,
        true.
unify_rtn_2(A, B, A, C, D, E, F, G, H, I, J) :-
        pointer_tag(A),
        get_size(A, B, K, G, L),
        unify_rtn_args_2(0, K, A, B, C, D, E, F, L, H, I, J),
        true.

flag_print(A) :-
        bamspec_option(print), !,
        write('Executing '),
        write(A),
        nl.
flag_print(A).

insert_lblmap(label(A), B, C) :- !,
        ins(B, A, C).
insert_lblmap(procedure(A), B, C) :- !,
        ins(B, A, C),
        ins(B, e(A), C).
insert_lblmap(A, B, C).

hash_lookup(A, B, C, D, E, F, G, H, I, J, K, L, M) :-
        N is A+1,
        table_command(get(N,pragma(hash_length(C))), L, O),
        P is N+1,
        Q is N+C,
        hash_lookup_2(P, Q, B, D, E, F, G, H, I, J, K, O, M),
        true.

equal_rtn(A, A, B, C, C, D, D, E, E) :- !,
        true.
equal_rtn(A, B, C, D, E, F, F, G, G) :-
        table_command(set(r(pc),C), D, E),
        true.

call_lbl(A/B) :-
        atom(A),
        natural(B).
call_lbl(e(A/B)) :-
        atom(A),
        natural(B).

unify_rtn_args_2(A, B, C, D, E, success, F, F, G, G, H, H) :-
        A>B, !,
        true.
unify_rtn_args_2(A, B, C, D, E, F, G, H, I, J, K, L) :-
        A=<B, !,
        M is D+A,
        N is E+A,
        heap_table_command(get(C^M,O), I, P),
        deref_rtn(O, Q, G, R, P, S, K, T),
        heap_table_command(get(C^N,U), S, V),
        deref_rtn(U, W, R, X, V, Y, T, Z),
        unify_rtn_2(Q, W, A1, X, B1, Y, C1, Z, D1),
        E1 is A+1,
        unify_rtn_args_3(A1, E1, B, C, D, E, F, B1, H, C1, J, D1, L),
        true.

unify_rtn_args_3(fail, A, B, C, D, E, fail, F, F, G, G, H, H).
unify_rtn_args_3(success, A, B, C, D, E, F, G, H, I, J, K, L) :-
        unify_rtn_args_2(A, B, C, D, E, F, G, H, I, J, K, L),
        true.

a_tag(tatm).
a_tag(tflt).
a_tag(tint).
a_tag(tneg).
a_tag(tpos).
a_tag(tstr).
a_tag(tlst).
a_tag(tvar).

a_var(A, B, C, D, E) :-
        reg(A, B, C, D, E), !,
        true.
a_var(A, B, C, D, E) :-
        perm(A, B, C, D, E),
        true.

a_var(A) :-
        reg(A), !.
a_var(A) :-
        perm(A).

deref_rtn(A, A, B, B, C, C, D, D) :-
        nonvartag(A), !,
        true.
deref_rtn(A, B, C, D, E, F, G, H) :-
        heap_table_command(get(A,I), E, J),
        deref_rtn_cont(A, I, B, C, D, J, F, G, H),
        true.

nonvartag(A) :-
        int(A), !.
nonvartag(A^B) :-
        \+A=tvar.

check_if(A) :-
        int(A), !.
check_if(A) :-
        float(A), !.
check_if(A) :-
        error(['Operand ',A,' of conditional or arithmetic should be a number.']).

get_2(node(A,B,C,D), E, F) :-
        compare(G, E, A),
        get_3(G, E, F, B, C, D).

arg_i(A, A, B, B, C, C) :-
        an_atomic(A), !,
        true.
arg_i(A, B, C, D, E, F) :-
        var_i(get, A, B, C, D, E, F),
        true.

hash_indirect(denumerable, A, A, B, B).
hash_indirect(float, A, A, B, B).
hash_indirect(structure, A, B, C, D) :-
        heap_table_command(get(A,B), C, D),
        true.

get_3(<, A, B, C, D, E) :-
        get_2(D, A, B).
get_3(=, A, B, C, D, E) :-
        B=C.
get_3(>, A, B, C, D, E) :-
        get_2(E, A, B).

eq_ne(eq).
eq_ne(ne).

arith(A, B, C, D, E, F, G, H) :-
        numarg(B, I, E, J, G, K),
        extract_value(I, L),
        check_if(I),
        numarg(C, M, J, N, K, H),
        extract_value(M, O),
        check_if(M),
        arith_operation(A, L, O, P),
        a_var(set, D, P, N, F),
        true.

imm_tag(A^(r(h)+B), C, D, E) :-
        pointer_tag(A), !,
        table_command(get(r(h),F), D, E),
        pos(B),
        add_word(F, B, G),
        insert_tag(A, G, C),
        true.
imm_tag(A^r(h), B, C, D) :-
        pointer_tag(A), !,
        table_command(get(r(h),E), C, D),
        insert_tag(A, E, B),
        true.

pointer_tag(tstr).
pointer_tag(tlst).
pointer_tag(tvar).

less_trail(A^B, C^D) :-
        B<D.

ins_2(node(A,B,C,D), E, F) :-
        ins_2(A, B, C, D, E, F).

ins_2(A, B, C, D, E, B) :-
        E=A, !.
ins_2(A, B, C, D, E, F) :-
        compare(G, E, A),
        ins_2(G, E, F, C, D).

ins_2(<, A, B, C, D) :-
        ins_2(C, A, B).
ins_2(>, A, B, C, D) :-
        ins_2(D, A, B).

extract_value(A, A) :-
        int(A),
        A>=0, !.
extract_value(A, B) :-
        int(A),
        A<0, !,
        B is-(A).
extract_value(A, A) :-
        float(A), !.
extract_value(A^B, B).

execute :-
        write('Reading BAM code'),
        nl,
        read_code(A, B),
        write('Starting execution'),
        nl,
        execute(leaf, C, leaf, D, leaf, E, A, F, B, G, 0, H),
        write('Executed '),
        write(H),
        write(' instructions.'),
        nl,
        print_array(C).

execute(A) :-
        seeing(B),
        see(A),
        read_code(C, D),
        seen,
        see(B),
        execute(leaf, E, leaf, F, leaf, G, C, H, D, I, 0, J),
        write('Executed '),
        write(J),
        write(' instructions.'),
        nl,
        print_array(E).

print_list([]).
print_list([(A->B)|C]) :-
        write(A),
        put(9),
        write('= '),
        write(B),
        nl,
        print_list(C).

execute(A, B, C, D, E, F, G, H, I, J, K, L) :-
        table_command(set(r(e),leaf), A, M),
        table_command(set(r(b),leaf), M, N),
        table_command(set(r(h),tvar^0), N, O),
        table_command(set(r(tr),0), O, P),
        table_command(set(r(pc),0), P, Q),
        table_command(set(r(cp),global_success/0), Q, R),
        instr(choice(1/2,[],global_failure/0), R, S, C, T, E, U, G, V, I, W),
        instr_loop(S, B, T, D, U, F, V, H, W, J, K, L),
        true.

write_arg(A, B, C, D, E, F, G, H) :-
        I is A+B,
        heap_table_command(get(tstr^I,J), E, K),
        deref_rtn(J, L, C, M, K, N, G, O),
        write_rtn(L, M, D, N, F, O, H),
        true.

error(A) :-
        write('*** Error: '),
        error_loop(A),
        write(' ***'),
        nl.

set_2(leaf, A, B, node(A,B,leaf,leaf)).
set_2(node(A,B,C,D), E, F, node(A,G,H,I)) :-
        compare(J, E, A),
        set_3(J, E, F, B, C, D, G, H, I).

set_3(<, A, B, C, D, E, C, F, E) :-
        set_2(D, A, B, F).
set_3(=, A, B, C, D, E, B, D, E).
set_3(>, A, B, C, D, E, C, D, F) :-
        set_2(E, A, B, F).

instr(deref(A,B), C, D, E, F, G, H, I, I, J, J) :-
        var_i(get, A, K, C, L, E, M),
        deref_rtn(K, N, L, O, M, P, G, H),
        var_i(set, B, N, O, D, P, F),
        true.
instr(equal(A,B,C), D, E, F, G, H, I, J, J, K, K) :-
        ea_e(A, L, D, M, F, N),
        arg_i(B, O, M, P, N, Q),
        lbl(C),
        equal_rtn(L, O, C, P, E, Q, G, H, I),
        true.
instr(unify(A,B,C,D,E), F, G, H, I, J, K, L, L, M, M) :-
        var_i(get, A, N, F, O, H, P),
        var_i(get, B, Q, O, R, P, S),
        nv_flag(C),
        nv_flag(D),
        lbl(E),
        unify_rtn(N, Q, E, R, G, S, I, J, K),
        true.
instr(unify_atomic(A,B,C), D, E, F, G, H, I, J, J, K, K) :-
        var_i(get, A, L, D, M, F, N),
        an_atomic(B),
        lbl(C),
        unify_rtn(L, B, C, M, E, N, G, H, I),
        true.
instr(trail(A), B, C, D, E, F, G, H, H, I, I) :-
        var_i(get, A, J, B, K, D, L),
        trail_rtn(J, K, C, L, E, F, G),
        true.
instr(move(A,B), C, D, E, F, G, G, H, H, I, I) :-
        ea_m(A, J, C, K, E, L),
        var_i(set, B, J, K, D, L, F), !,
        true.
instr(push(A,B,C), D, E, F, G, H, H, I, I, J, J) :-
        ea_p(A, K, D, L, F, M),
        hreg(B),
        table_command(get(B,N), L, O),
        heap_table_command(set(N,K), M, G),
        pos(C),
        add_word(N, C, P),
        table_command(set(B,P), O, E),
        true.
instr(adda(A,B,C), D, E, F, F, G, G, H, H, I, I) :-
        hreg(A),
        table_command(get(A,J), D, K),
        numreg(B, L, K, M),
        add_word(J, L, N),
        hreg(C),
        table_command(set(C,N), M, E),
        true.
instr(pad(A), B, C, D, D, E, E, F, F, G, G) :-
        table_command(get(r(h),H), B, I),
        pos(A),
        add_word(H, A, J),
        table_command(set(r(h),J), I, C),
        true.
instr(choice(1/A,B,C), D, E, F, G, H, I, J, J, K, K) :-
        pos(A),
        A>1,
        regs(B),
        lbl(C), !,
        save_choice_regs(B, L, D, M, F, G, H, I),
        ins(L, r(retry), C),
        table_command(get(r(tr),N), M, O),
        ins(L, r(tr), N),
        table_command(get(r(e),P), O, Q),
        ins(L, r(e), P),
        table_command(get(r(cp),R), Q, S),
        ins(L, r(cp), R),
        table_command(get(r(b),T), S, U),
        ins(L, r(b), T),
        table_command(get(r(h),V), U, W),
        ins(L, r(h), V),
        seal(L),
        table_command(set(r(hb),V), W, X),
        table_command(set(r(b),L), X, E),
        true.
instr(choice(A/B,C,D), E, F, G, H, I, J, K, K, L, L) :-
        pos(B),
        pos(A),
        1<A,
        A<B,
        regs(C),
        lbl(D), !,
        table_command(get(r(b),M), E, N),
        restore_choice_regs(C, M, N, O, G, H, I, J),
        set(M, r(retry), D, P),
        table_command(set(r(b),P), O, F),
        true.
instr(choice(A/A,B,C), D, E, F, G, H, I, J, J, K, K) :-
        pos(A),
        regs(B),
        lbl(C), !,
        table_command(get(r(b),L), D, M),
        restore_choice_regs(B, L, M, N, F, G, H, I),
        get(L, r(b), O),
        table_command(set(r(b),O), N, P),
        get(O, r(h), Q),
        table_command(set(r(hb),Q), P, E),
        true.
instr(fail, A, B, C, D, E, F, G, G, H, H) :-
        table_command(get(r(b),I), A, J),
        get(I, r(h), K),
        table_command(set(r(h),K), J, L),
        get(I, r(e), M),
        table_command(set(r(e),M), L, N),
        get(I, r(cp), O),
        table_command(set(r(cp),O), N, P),
        table_command(get(r(tr),Q), P, R),
        get(I, r(tr), S),
        detrail_rtn(Q, S, R, T, C, D, E, F),
        get(I, r(retry), U),
        table_command(set(r(pc),U), T, B),
        true.
instr(switch(A,B,C,D,E), F, G, H, I, J, K, L, L, M, M) :-
        a_tag(A),
        var_i(get, B, N, F, O, H, P),
        extract_tag(N, Q),
        lbl(C),
        lbl(D),
        lbl(E),
        switch_rtn(A, Q, C, D, E, O, G, P, I, J, K),
        true.
instr(test(A,B,C,D), E, F, G, H, I, J, K, K, L, L) :-
        a_tag(B),
        var_i(get, C, M, E, N, G, O),
        extract_tag(M, P),
        eq_ne(A),
        lbl(D),
        test_rtn(A, B, P, D, N, F, O, H, I, J),
        true.
instr(jump(A,B,C,D), E, F, G, H, I, J, K, K, L, L) :-
        cond(A),
        numarg(B, M, E, N, G, O),
        extract_value(M, P),
        check_if(M),
        numarg(C, Q, N, R, O, S),
        extract_value(Q, T),
        check_if(Q),
        lbl(D),
        jump_cond_rtn(A, P, T, D, R, F, S, H, I, J),
        true.
instr(move(r(b),A), B, C, D, D, E, E, F, F, G, G) :-
        table_command(get(r(b),H), B, I),
        a_var(set, A, H, I, C),
        true.
instr(cut(A), B, C, D, D, E, E, F, F, G, G) :-
        a_var(get, A, H, B, I),
        table_command(set(r(b),H), I, J),
        get(H, r(h), K),
        table_command(set(r(hb),K), J, C),
        true.
instr(hash(A,B,C,D), E, F, G, H, I, J, K, L, M, N) :-
        hash_type(A),
        pos(C),
        lbl(D),
        reg(get, B, O, E, P),
        hash_indirect(A, O, Q, G, R),
        table_command(get(D,S), M, T),
        hash_lookup(S, Q, C, P, F, R, H, I, J, T, N, K, L),
        true.
instr(pair(A,B), C, C, D, D, E, E, F, F, G, G) :-
        error(['Attempt to execute inside a hash table.']),
        true.
instr(fadd(A,B,C), D, E, F, G, H, H, I, I, J, J) :-
        arith(fadd, A, B, C, D, E, F, G),
        true.
instr(fsub(A,B,C), D, E, F, G, H, H, I, I, J, J) :-
        arith(fsub, A, B, C, D, E, F, G),
        true.
instr(fmul(A,B,C), D, E, F, G, H, H, I, I, J, J) :-
        arith(fmul, A, B, C, D, E, F, G),
        true.
instr(fdiv(A,B,C), D, E, F, G, H, H, I, I, J, J) :-
        arith(fdiv, A, B, C, D, E, F, G),
        true.
instr(f2i(A,B), C, D, E, F, G, G, H, H, I, I) :-
        arith(f2i, A, 0, B, C, D, E, F),
        true.
instr(i2f(A,B), C, D, E, F, G, G, H, H, I, I) :-
        arith(i2f, A, 0, B, C, D, E, F),
        true.
instr(add(A,B,C), D, E, F, G, H, H, I, I, J, J) :-
        arith(add, A, B, C, D, E, F, G),
        true.
instr(sub(A,B,C), D, E, F, G, H, H, I, I, J, J) :-
        arith(sub, A, B, C, D, E, F, G),
        true.
instr(mul(A,B,C), D, E, F, G, H, H, I, I, J, J) :-
        arith(mul, A, B, C, D, E, F, G),
        true.
instr(div(A,B,C), D, E, F, G, H, H, I, I, J, J) :-
        arith(div, A, B, C, D, E, F, G),
        true.
instr(mod(A,B,C), D, E, F, G, H, H, I, I, J, J) :-
        arith(mod, A, B, C, D, E, F, G),
        true.
instr(and(A,B,C), D, E, F, G, H, H, I, I, J, J) :-
        arith(and, A, B, C, D, E, F, G),
        true.
instr(or(A,B,C), D, E, F, G, H, H, I, I, J, J) :-
        arith(or, A, B, C, D, E, F, G),
        true.
instr(xor(A,B,C), D, E, F, G, H, H, I, I, J, J) :-
        arith(xor, A, B, C, D, E, F, G),
        true.
instr(not(A,B), C, D, E, F, G, G, H, H, I, I) :-
        arith(not, A, 0, B, C, D, E, F),
        true.
instr(sll(A,B,C), D, E, F, G, H, H, I, I, J, J) :-
        arith(sll, A, B, C, D, E, F, G),
        true.
instr(sra(A,B,C), D, E, F, G, H, H, I, I, J, J) :-
        arith(sra, A, B, C, D, E, F, G),
        true.
instr(procedure(A/B), C, C, D, D, E, E, F, F, G, G) :-
        atom(A),
        natural(B),
        true.
instr(call(A), B, C, D, D, E, E, F, F, G, G) :-
        call_lbl(A),
        table_command(get(r(pc),H), B, I),
        table_command(set(r(cp),H), I, J),
        table_command(set(r(pc),A), J, C),
        true.
instr(return, A, B, C, C, D, D, E, E, F, F) :-
        table_command(get(r(cp),G), A, H),
        table_command(set(r(pc),G), H, B),
        true.
instr(simple_call(A), B, C, D, D, E, E, F, F, G, G) :-
        call_lbl(A),
        table_command(get(r(pc),H), B, I),
        table_command(set(r(tmp_cp),H), I, J),
        table_command(set(r(pc),A), J, C),
        true.
instr(simple_return, A, B, C, C, D, D, E, E, F, F) :-
        table_command(get(r(tmp_cp),G), A, H),
        table_command(set(r(pc),G), H, B),
        true.
instr(label(A), B, B, C, C, D, D, E, E, F, F) :-
        lbl(A),
        true.
instr(jump(A), B, C, D, D, E, E, F, F, G, G) :-
        lbl(A),
        table_command(set(r(pc),A), B, C),
        true.
instr(allocate(A), B, C, D, D, E, E, F, F, G, G) :-
        natural(A),
        table_command(get(r(e),H), B, I),
        ins(J, r(e), H),
        table_command(get(r(cp),K), I, L),
        ins(J, r(cp), K),
        seal(J),
        table_command(set(r(e),J), L, C),
        true.
instr(deallocate(A), B, C, D, D, E, E, F, F, G, G) :-
        natural(A),
        table_command(get(r(e),H), B, I),
        get(H, r(e), J),
        get(H, r(cp), K),
        table_command(set(r(e),J), I, L),
        table_command(set(r(cp),K), L, C),
        true.
instr(nop, A, A, B, B, C, C, D, D, E, E).
instr(pragma(A), B, B, C, C, D, D, E, E, F, F) :-
        pragma(A), !,
        true.

write_rtn(A, B, C, D, E, F) :-
        table_command(get(r(0),G), A, H),
        write_rtn(G, H, B, C, D, E, F),
        true.

read_code(A, B) :-
        read(C),
        read_code(C, 0, A, B).

read_code(end_of_file, A, B, C) :- !,
        seal(B),
        seal(C).
read_code((:-A), B, C, D) :- !,
        asserta(bamspec_option(A)),
        read(E),
        read_code(E, B, C, D).
read_code(A, B, C, D) :-
        ins(C, B, A),
        insert_lblmap(A, D, B),
        E is B+1,
        read(F),
        read_code(F, E, C, D).

write_rtn(tvar^A, B, B, C, C, D, D) :- !,
        write('_'),
        write(A),
        true.
write_rtn(A, B, B, C, C, D, D) :-
        int(A), !,
        write(A),
        true.
write_rtn(A, B, B, C, C, D, D) :-
        float(A), !,
        write(A),
        true.
write_rtn(tatm^(A/B), C, C, D, D, E, E) :- !,
        write(''''),
        write(A/B),
        write(''''),
        true.
write_rtn(tatm^A, B, B, C, C, D, D) :- !,
        write(A),
        true.
write_rtn(tlst^A, B, C, D, E, F, G) :- !,
        H is A+1,
        heap_table_command(get(tlst^A,I), D, J),
        heap_table_command(get(tlst^H,K), J, L),
        deref_rtn(I, M, B, N, L, O, F, P),
        deref_rtn(K, Q, N, R, O, S, P, T),
        write('['),
        write_rtn(M, R, U, S, V, T, W),
        write('|'),
        write_rtn(Q, U, C, V, E, W, G),
        write(']'),
        true.
write_rtn(tstr^A, B, C, D, E, F, G) :- !,
        heap_table_command(get(tstr^A,tatm^(H/I)), D, J),
        write(H),
        write('('),
        write_arg(A, 1, B, K, J, L, F, M),
        write_args(2, I, A, K, C, L, E, M, G),
        write(')'),
        true.

var_i(A, [B], C, D, E, F, G) :-
        a_var(get, B, H, D, E),
        heap(A, H, C, F, G), !,
        true.
var_i(A, B, C, D, E, F, F) :-
        a_var(A, B, C, D, E),
        true.

extract_tag_value(A, B, C) :-
        extract_tag(A, B),
        extract_value(A, C).

natural(A) :-
        integer(A),
        A>=0.

ea_e(A, B, C, D, E, E) :-
        a_var(get, A, B, C, D), !,
        true.
ea_e(A, B, C, D, E, F) :-
        var_off(A, B, C, D, E, F),
        true.

ea_m(A, B, C, D, E, E) :-
        arg(A, B, C, D), !,
        true.
ea_m(A, B, C, D, E, F) :-
        var_off(A, B, C, D, E, F), !,
        true.
ea_m(A^r(h), B, C, D, E, E) :-
        imm_tag(A^r(h), B, C, D),
        true.

ea_p(A, B, C, D, E, F) :-
        arg_i(A, B, C, D, E, F), !,
        true.
ea_p(A^B, C, D, E, F, F) :-
        imm_tag(A^B, C, D, E),
        true.

check_float(A) :-
        float(A), !.
check_float(A) :-
        error(['Operand of conditional or arithmetic is not a float.']).

flat_array(A, B, C) :-
        B>0,
        D is B-1,
        flat_array(A, D, E, []), !,
        sort(E, C).
flat_array(leaf, A, []) :-
        A=:=0, !.
flat_array(node(A,B,C,D), E, ...) :-
        E=:=0, !.
flat_array(A, B, A).

flat_array(leaf, A, B, B).
flat_array(node(A,B,C,D), E, F, G) :-
        flat_array(C, E, F, H),
        hash(A, I),
        flat_array(B, E, J),
        'C'(H, (I->J), K),
        flat_array(D, E, K, G).

heap(get, A, B, C, D) :-
        ptr_word(A),
        heap_table_command(get(A,B), C, D),
        true.
heap(set, A, B, C, D) :-
        ptr_word(A),
        heap_table_command(set(A,B), C, D),
        true.

hash(A, B) :-
        integer(A), !,
        bit_invert(A, B, 16).
hash(A, B) :-
        functor(A, C, D),
        functor(B, C, D),
        hash_2(D, A, B).

cond(lts).
cond(les).
cond(gts).
cond(ges).
cond(eq).
cond(ne).
cond(flts).
cond(fles).
cond(fgts).
cond(fges).
cond(feq).
cond(fne).

main :-
        prompt(A, ''),
        (   copyright,
            execute
        ;   error(['Sorry, the executable BAM specification has failed.'])
        ).

insert_tag(A, B^C, A^C).

nv_flag(nonvar).
nv_flag(var).
nv_flag(?).

hreg(A) :-
        reg(A), !.
hreg(r(h)).

seal(leaf).
seal(node(A,B,C,D)) :-
        seal(C),
        seal(D).

regs([]).
regs([A|B]) :-
        (   int(A)
        ;   A=no
        ), !,
        regs(B).

perm(get, A, B, C, D) :-
        perm(A),
        table_command(get(r(e),E), C, D),
        get(E, A, B),
        true.
perm(set, A, B, C, D) :-
        perm(A),
        table_command(get(r(e),E), C, F),
        set(E, A, B, G),
        table_command(set(r(e),G), F, D),
        true.

perm(p(A)) :-
        natural(A).

test_true(eq, A, B) :-
        equivalent_tag(A, B).
test_true(ne, A, B) :-
        \+equivalent_tag(A,B).

var_off([A+B], C, D, E, F, G) :-
        a_var(get, A, H, D, E), !,
        pos(B),
        add_word(H, B, I),
        heap_table_command(get(I,C), F, G),
        true.
var_off([A], B, C, D, E, F) :-
        a_var(get, A, G, C, D),
        heap_table_command(get(G,B), E, F),
        true.

deref_rtn_cont(A, A, B, C, C, D, D, E, E) :- !,
        B=A,
        true.
deref_rtn_cont(A, B, C, D, E, F, G, H, I) :-
        deref_rtn(B, C, D, E, F, G, H, I),
        true.

cmp_trail(A, B, C, D, E, E, F, G) :-
        less_trail(A, B), !,
        table_command(get(r(tr),H), C, I),
        table_command(set(H,A), F, G),
        J is H+1,
        table_command(set(r(tr),J), I, D),
        true.
cmp_trail(A, B, C, C, D, D, E, E).

hash_type(denumerable).
hash_type(float).
hash_type(structure).

test_rtn(A, B, C, D, E, F, G, G, H, H) :-
        test_true(A, B, C), !,
        table_command(set(r(pc),D), E, F),
        true.
test_rtn(A, B, C, D, E, E, F, F, G, G).

trail_rtn(A, B, C, D, E, F, G) :-
        table_command(get(r(hb),H), B, I),
        cmp_trail(A, H, I, C, D, E, F, G),
        true.

instr_loop_end(write/1, A, B, C, D, E, F, G, H, I, J, K, L) :- !,
        write_rtn(A, M, C, N, E, O),
        instr(return, M, P, N, Q, O, R, G, S, I, T),
        instr_loop(P, B, Q, D, R, F, S, H, T, J, K, L),
        true.
instr_loop_end(e(write/1), A, B, C, D, E, F, G, H, I, J, K, L) :- !,
        write_rtn(A, M, C, N, E, O),
        instr(return, M, P, N, Q, O, R, G, S, I, T),
        instr_loop(P, B, Q, D, R, F, S, H, T, J, K, L),
        true.
instr_loop_end(nl/0, A, B, C, D, E, F, G, H, I, J, K, L) :- !,
        nl,
        instr(return, A, M, C, N, E, O, G, P, I, Q),
        instr_loop(M, B, N, D, O, F, P, H, Q, J, K, L),
        true.
instr_loop_end(e(nl/0), A, B, C, D, E, F, G, H, I, J, K, L) :- !,
        nl,
        instr(return, A, M, C, N, E, O, G, P, I, Q),
        instr_loop(M, B, N, D, O, F, P, H, Q, J, K, L),
        true.
instr_loop_end(global_success/0, A, A, B, B, C, C, D, D, E, E, F, F) :- !,
        write('*** Global success ***'),
        nl,
        true.
instr_loop_end(global_failure/0, A, A, B, B, C, C, D, D, E, E, F, F) :- !,
        write('*** Global failure ***'),
        nl,
        true.
instr_loop_end(fail, A, B, C, D, E, F, G, H, I, J, K, L) :-
        instr(fail, A, M, C, N, E, O, G, P, I, Q), !,
        instr_loop(M, B, N, D, O, F, P, H, Q, J, K, L),
        true.
instr_loop_end(A, B, C, D, E, F, G, H, I, J, K, L, M) :-
        numeric_pc(A, N, J, O),
        table_command(get(N,P), H, Q),
        R is N+1,
        table_command(set(r(pc),R), B, S),
        T is 1+L,
        flag_print(P),
        instr(P, S, U, D, V, F, W, Q, X, O, Y), !,
        instr_loop(U, C, V, E, W, G, X, I, Y, K, T, M),
        true.
instr_loop_end(A, B, B, C, C, D, D, E, E, F, F, G, G) :-
        error(['Program counter is ',A]),
        true.

switch_rtn(A, tvar, B, C, D, E, F, G, G, H, H) :- !,
        table_command(set(r(pc),B), E, F),
        true.
switch_rtn(A, B, C, D, E, F, G, H, H, I, I) :-
        equivalent_tag(A, B), !,
        table_command(set(r(pc),D), F, G),
        true.
switch_rtn(A, B, C, D, E, F, G, H, H, I, I) :-
        table_command(set(r(pc),E), F, G),
        true.

hash_lookup_2(A, B, C, D, D, E, E, F, F, G, G, H, H) :-
        A>B, !,
        true.
hash_lookup_2(A, B, C, D, E, F, F, G, G, H, H, I, J) :-
        A=<B,
        table_command(get(A,pair(K,L)), I, J),
        K=C, !,
        table_command(set(r(pc),L), D, E),
        true.
hash_lookup_2(A, B, C, D, E, F, G, H, I, J, K, L, M) :-
        A=<B,
        N is A+1,
        hash_lookup_2(N, B, C, D, E, F, G, H, I, J, K, L, M),
        true.

unify_varvar(A, B, C, D, E, F, G, H) :-
        A>B, !,
        trail_rtn(tvar^A, C, D, E, I, G, H),
        heap_table_command(set(tvar^A,tvar^B), I, F),
        true.
unify_varvar(A, B, C, D, E, F, G, H) :-
        A=<B, !,
        trail_rtn(tvar^B, C, D, E, I, G, H),
        heap_table_command(set(tvar^B,tvar^A), I, F),
        true.

get_size(tlst, A, 1, B, B).
get_size(tstr, A, B, C, D) :-
        heap_table_command(get(tstr^A,E), C, D),
        E=tatm^(F/B),
        true.

ptr_word(A^B) :-
        pointer_tag(A).
