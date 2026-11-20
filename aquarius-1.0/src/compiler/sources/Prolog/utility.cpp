/*
 * compiler/sources/Prolog/utility.cpp is part of Aquarius Prolog.
 *
 * Copyright (C) 1992-3 Peter Van Roy, Tom Getzinger.  All rights reserved.
 */

#include "config.h"
#include "compile_options.h"

% Miscellaneous utility predicates

:- dynamic(compile_cputime/3).
:- dynamic(gensym_integer/1).

% Numeric parameters:
max_int(32767).
min_int(-32768).

%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%
%
% The following predicates are used to manage the major data structures used
% by the compiler to maintain the state of the compilation.  There are three
% data structures, used at different times: 1) a clause list, 2) a P-tree
% (Predicate tree?) list, and 3) an S-tree list.
%
% A clause list is merely a list of clauses and directives.  A clause has one
% of the following forms:
%    Head :- Body   or   Head
% A directive has the following form
%    :- Directive
%
% A P-tree list is a list of either directives or P-trees.  A P-tree describes
% a single predicate and has the following form:
%    ptree( Name/Arity, Head, ClauseList, Entry, Exit, DummyPredicates )
% where:
%    Name/Arity is the name and arity of the predicate.
%    Head is a head for the predicate, containing distinct variables for
%        arguments.
%    ClauseList is a list of the clauses in the definition of the predicate.
%        There are no directives in this list.
%    Entry is the entry description for the predicate, as given by the user.
%        An unbound value indicates no user information was given.
%    Exit is the exit description for the predicate, as given by the user.
%        An unbound value indicates no user information was given.
%    DummyPredicates is a P-tree list, defining predicates used only in the
%        body of the predicate.  These are dummy predicates created during
%        the compilation process.  These predicates are called from exactly
%        one place; therefore, they should be compiled inline.  There are no
%        directives in this P-tree list.
%
% An S-tree list is a list of either directives or S-trees.  An S-tree
% describes a single predicate and has the following form:
%    stree( Name/Arity, Head, Disj, Entry, Exit, OldHeads, DummyPredicates,
%           SelectionDepth )
% where:
%    Name/Arity is the name and arity of the predicate.
%    Head is a head for the predicate, containing distinct variables for
%        arguments.
%    Disj is the definition of the predicate in standard disjunctive form
%        (i.e., the predicate is defined as a disjunction of conjunctions,
%        terminated by fail, where each conjunction (clause) consists of
%        predicate calls and simple unifications, and is terminated by true).
%    Entry is the entry description for the predicate.  If dataflow analysis
%        is performed, this is updated to reflect the results.
%    Exit is the exit description for the predicate.  If dataflow analysis
%        is performed, this is updated to reflect the results.
%    OldHeads is a list of terms containing the old heads of the clauses.  This
%        is used after analysis to re-unravel the heads.
%    DummyPredicates is an S-tree list, defining predicates used only in the
%        body of the predicate.  These are dummy predicates created during
%        the compilation process.  These predicates are called from exactly
%        one place; therefore, they should be compiled inline.  There are no
%        directives in this S-tree list.
%    SelectionDepth is the number of arguments that should be used for
%        clause selection.  This starts at a selectable value for top-level
%        (user) predicates and is decremented as we build dummy predicates
%        for selection, until we reach zero.
%

% Split a clause into its head and body:
split(Clause, Head, Body) :-
        (Clause=(Head:-Body)
         -> true
          ; Clause=Head, Body=true
        ).

% Test to see if this is a directive
directive( (:-_) ).

% Extract arguments of a P-tree
pt_functor( ptree(NaAr,_,_,_,_,_),    NaAr    ).
pt_head(    ptree(_,Head,_,_,_,_),    Head    ).
pt_clauses( ptree(_,_,Clauses,_,_,_), Clauses ).

% Test to see if this is an S-tree
stree( stree( _, _, _, _, _, _, _, _ ) ).

% Extract arguments of an S-tree
st_functor( stree(NaAr,_,_,_,_,_,_,_),  NaAr  ).
st_head(    stree(_,Head,_,_,_,_,_,_),  Head  ).
st_disj(    stree(_,_,Disj,_,_,_,_,_),  Disj  ).
st_entry(   stree(_,_,_,Entry,_,_,_,_), Entry ).
st_exit(    stree(_,_,_,_,Exit,_,_,_),  Exit  ).
st_heads(   stree(_,_,_,_,_,Heads,_,_), Heads ).
st_dummy(   stree(_,_,_,_,_,_,DList,_), DList ).
st_sdepth(  stree(_,_,_,_,_,_,_,SD),    SD    ).

%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%

% Find the first argument number containing the given term:
% Fail otherwise.
% Arguments have same order as arg/3, but different instantiation pattern.
find_arg(N, Head, Arg) :-
        functor(Head, _, Arity),
        find_arg(1, Arity, N, Head, Arg).

find_arg(I, Arity, N, Head, A) :- I=<Arity, arg(I, Head, Arg), Arg==A,  !, N=I.
find_arg(I, Arity, N, Head, A) :- I=<Arity, arg(I, Head, Arg), Arg\==A, !,
        I1 is I+1,
        find_arg(I1, Arity, N, Head, A).

outfilename(InFile, Suffix, OutFile) :-
	name(InFile, InList),
	(append(InPre, ".",_InSuf, InList) ->
		append(InPre, ".", Suffix, OutList);
		append(InList, ".", Suffix, OutList)),
	name(OutFile, OutList).

newfilename(InFile, Suffix, OutFile) :-
	name(InFile, InList),
	append(InList, Suffix, OutList),
	name(OutFile, OutList).

%
% Accumulator commands
%

set_command( sub(X), In, Out ) :- excludev( X, In, Out ).
set_command( add(X), In, Out ) :- includev( X, In, Out ).
set_command( sub_set(X), In, Out ) :- diffv( In, X, Out ).
set_command( add_set(X), In, Out ) :- unionv( X, In, Out ).

table_command( get(I,Val),  In, In  ) :- get( In, I, Val ).
table_command( fget(I,Val), In, In  ) :- fget( In, I, Val ).
table_command( set(I,Val),  In, Out ) :- fset( In, I, Val, Out ).
table_command( del(I),      In, Out ) :- funset( In, I, Out ).
table_command( add(I,X),    In, Out ) :-
	get( In, I, S1 ),
	includev( X, S1, S ),
	fset( In, I, S, Out ), !.
table_command( add_set(I,X), In, Out ) :-
	get( In, I, S1 ),
	unionv( X, S1, S ),
	fset( In, I, S, Out ), !.

%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%

% Transitive graph closure utilities:
% Utilities based on Warshall's algorithm, from O'Keefe, page 89.

% *** Find the set of all ground variables implied by a formula.
% This starts with explicit ground modes and follows unifications.
grounds_in_form(InF, AllGnd) :-
	ground_set(InF, BaseGnd),
	vars_in_unify(BaseGnd, InF, AllGnd).

% *** Find the set of all variables related to a Term.
% This follows unifications, i.e. if X is in Term, and X=Term2 occurs,
% then the vars in Term2 are also related.
vars_in_unify(Term, InF, Vars) :-
        make_graph((X=Term,InF), Graph, []),
        warshall(Graph, Closure),
        member_w(X-Vars, Closure).

% Warshall's algorithm from O'Keefe, page 89:
warshall(Graph, Closure) :-
        warshall(Graph, Graph, Closure).

warshall([], Closure, Closure) :- !.
warshall([V-_|G], E, Closure) :-
        member_w(V-Y, E),
        warshall(E, V, Y, NewE),
        warshall(G, NewE, Closure).

warshall([], _, _, []) :- !.
warshall([X-Neibs|G], V, Y, [X-NewNeibs|NewG]) :-
        inv(V, Neibs), !,
        unionv(Neibs, Y, NewNeibs),
        warshall(G, V, Y, NewG).
warshall([X-Neibs|G], V, Y, [X-Neibs|NewG]) :-
        warshall(G, V, Y, NewG).

member_w(V-Y, [W-Y|_]) :- V==W, !.
member_w(V-Y, [_|E]) :- member_w(V-Y, E).

% Convert a conjunction of X=Term goals and others into a graph:
make_graph((A,B)) --> !, make_graph(A), make_graph(B).
make_graph(Goal) --> graph_node(Goal).

graph_node(X=Term) --> !, {varset(Term, Vars)}, [X-Vars].
graph_node(X==Term) --> !, {varset(Term, Vars)}, [X-Vars].
graph_node(_Goal) --> [].

%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%

% Set operations:
% Implementation inspired by R. O'Keefe, Practical Prolog.
% Sets must be represented as sorted lists without duplicates.
% Predicates with 'v' suffix work with sets containing uninstantiated vars.

% *** Intersection
intersectv([], _, []).
intersectv([A|S1], S2, S) :- intersectv_2(S2, A, S1, S).

intersectv_2([], _, _, []).
intersectv_2([B|S2], A, S1, S) :-
        compare(Order, A, B),
        intersectv_3(Order, A, S1, B, S2, S).

intersectv_3(<, _, S1, B, S2,     S) :- intersectv_2(S1, B, S2, S).
intersectv_3(=, A, S1, _, S2, [A|S]) :- intersectv(S1, S2, S).
intersectv_3(>, A, S1, _, S2,     S) :- intersectv_2(S2, A, S1, S).

intersectv_list([], []).
intersectv_list([InS|Sets], OutS) :- intersectv_list(Sets, InS, OutS).

intersectv_list([]) --> [].
intersectv_list([S|Sets]) --> intersectv(S), intersectv_list(Sets).

% ** Disjoint sets
disjointv([], _).
disjointv([A|S1], S2) :- disjointv_2(S2, A, S1).

disjointv_2([], _, _).
disjointv_2([B|S2], A, S1) :-
	compare(Order, A, B),
	disjointv_3(Order, A, S1, B, S2).

disjointv_3(<, _, S1, B, S2) :- disjointv_2(S1, B, S2).
disjointv_3(>, A, S1, _, S2) :- disjointv_2(S2, A, S1).

% *** Difference
diffv([], _, []).
diffv([A|S1], S2, S) :- diffv_2(S2, A, S1, S).

diffv_2([], A, S1, [A|S1]).
diffv_2([B|S2], A, S1, S) :-
        compare(Order, A, B),
        diffv_3(Order, A, S1, B, S2, S).
 
diffv_3(<,  A, S1, B, S2, [A|S]) :- diffv(S1, [B|S2], S).
diffv_3(=, _A, S1, _, S2,     S) :- diffv(S1, S2, S).
diffv_3(>,  A, S1, _, S2,     S) :- diffv_2(S2, A, S1, S).
 
% *** Union
unionv([], S2, S2).
unionv([A|S1], S2, S) :- unionv_2(S2, A, S1, S).
 
unionv_2([], A, S1, [A|S1]).
unionv_2([B|S2], A, S1, S) :-
        compare(Order, A, B),
        unionv_3(Order, A, S1, B, S2, S).
 
unionv_3(<, A, S1, B, S2, [A|S]) :- unionv_2(S1, B, S2, S).
unionv_3(=, A, S1, _, S2, [A|S]) :- unionv(S1, S2, S).
unionv_3(>, A, S1, B, S2, [B|S]) :- unionv_2(S2, A, S1, S).
 
% *** Element inclusion
includev(A, S1, S) :- includev_2(S1, A, S).
 
includev_2([], A, [A]).
includev_2([B|S1], A, S) :-
        compare(Order, A, B),
        includev_3(Order, A, B, S1, S).
 
includev_3(<, A, B, S1, [A,B|S1]).
includev_3(=, _, B, S1,   [B|S1]).
includev_3(>, A, B, S1,    [B|S]) :- includev_2(S1, A, S).
 
% *** Element exclusion
% Modified not to use extra heap space
excludev(A, S1, S) :- excludev_2(S1, A, S, S1).

excludev_2([], _, [], _).
excludev_2([B|S1], A, S, BS1) :-
	compare(Order, A, B),
	excludev_3(Order, A, B, S1, S, BS1).

excludev_3(<, _, _,  _,    BS1, BS1).
excludev_3(=, _, _, S1,     S1,   _).
excludev_3(>, A, B, S1,  [B|S],   _) :- excludev_2(S1, A, S, S1).

% *** Subset
subsetv([], _).
subsetv([A|S1], [B|S2]) :-
        compare(Order, A, B),
        subsetv_2(Order, A, S1, S2).
 
subsetv_2(=, _, S1, S2) :- subsetv(S1, S2).
subsetv_2(>, A, S1, S2) :- subsetv([A|S1], S2).
 
% For unordered lists S1:
small_subsetv([], _).
small_subsetv([A|S1], S2) :- inv(A, S2), small_subsetv(S1, S2).
 
% *** Membership
inv(A, [B|S]) :-
        compare(Order, A, B),
        inv_2(Order, A, S).
 
inv_2(=, _, _).
inv_2(>, A, S) :- inv(A, S).

% *** Remove adjacent identical elements:
uniqvar([], []).
uniqvar([A|List], Uniq) :- uniqvar(A, List, Uniq, []).

uniqvar(A, []) --> !, [A].
uniqvar(A, [B|List]) -->
	one_uniqvar(A, B),
	uniqvar(B, List).

one_uniqvar(A, B) --> {A==B}, !.
one_uniqvar(A, B) --> {A\==B}, [A], !.

% *** Filter all nonvariables from a list, keeping only the variables:
filter_vars_set(L, VSet) :- filter_vars(L, Vs), sort(Vs, VSet). % 24.9

filter_vars(L, Vs) :- filter_vars(L, Vs, []).

filter_vars([]) --> [].
filter_vars([V|L]) --> {var(V)}, !, [V], filter_vars(L).
filter_vars([V|L]) --> {nonvar(V)}, !,   filter_vars(L).

% Filter all vars & carry along corresponding elements of second list:
filter_vars([], [], [], []).
filter_vars([X|L1], [Y|L2], [X|V1], [Y|V2]) :-
	var(X), !,
	filter_vars(L1, L2, V1, V2).
filter_vars([X|L1], [_|L2], V1, V2) :-
	nonvar(X), !,
	filter_vars(L1, L2, V1, V2).

% *** Gather all variables used in a term: (in a set or a bag)
varset(Term, VarSet) :- varbag(Term, VB), sort(VB, VarSet).
varbag(Term, VarBag) :- varbag(Term, VarBag, []).

varbag(Var) --> {var(Var)}, !, [Var].
varbag(Str) --> {nonvar(Str), !, functor(Str,_,Arity)}, varbag(Str, 1, Arity).

varbag(_Str, N, Arity) --> {N>Arity}, !.
varbag(Str, N, Arity) --> {N=<Arity}, !,
	{arg(N, Str, Arg)}, varbag(Arg),
	{N1 is N+1},
	varbag(Str, N1, Arity).

% Calculate the set of head arguments that are variables:
var_args(Goal, Set) :-
	Goal=..[_|RawBag],
	filter_vars_set(RawBag, Set).
	% 24.9 sort(Bag, Set).

%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%

% Logical set operations:

union([A|S1], [B|S2], [A|S])     :- A@<B, !, union(S1,     [B|S2], S).
union([A|S1], [B|S2], [A|S])     :- A=B,  !, union(S1,     S2,     S).
union([A|S1], [B|S2], [B|S])     :- B@<A, !, union([A|S1], S2,     S).
union([], S, S) :- !.
union(S, [], S).

intersection([A|S1], [B|S2], S)     :- A@<B, !,
	intersection(S1,     [B|S2], S).
intersection([A|S1], [B|S2], [A|S]) :- A=B,  !,
	intersection(S1,     S2,     S).
intersection([A|S1], [B|S2], S)     :- B@<A, !, 
	intersection([A|S1], S2,     S).
intersection([], _, []) :- !.
intersection(_, [], []).

subtract([A|S1], [B|S2], [A|S])      :- A@<B, !, subtract(S1,     [B|S2], S).
subtract([A|S1], [B|S2], S)          :- A=B,  !, subtract(S1,     S2,     S).
subtract([A|S1], [B|S2], S)          :- B@<A, !, subtract([A|S1], S2,     S).
subtract([], _, []) :- !.
subtract(S, [], S).

in(A, [A|_]) :- !.
in(A, [B|S]) :- A@>B, in(A, S).

include(A, [B|S], [A,B|S]) :- A@<B, !.
include(A, [B|S], [B|S])   :- A==B, !.
include(A, [B|S], [B|S1])  :- A@>B, !, include(A, S, S1).
include(A, [], [A]).

exclude( _A, [],     _      ) :- !, fail.
exclude(  A, [A|S],  S      ) :- !.
exclude(  A, [B|_S], _      ) :- A@<B, !, fail.
exclude(  A, [B|S1], [B|S2] ) :- A@>B, !, exclude(A, S1, S2 ).

subset([A|S1], [B|S2]) :- A=B,  !, subset(S1,     S2).
subset([A|S1], [B|S2]) :- A@>B, !, subset([A|S1], S2).
subset([], _).

not_disjoint([A|_S1], [A|_S2]) :- !.
not_disjoint([A|S1],  [B|S2])  :- A@>B, !, not_disjoint([A|S1], S2).
not_disjoint([A|S1],  [B|S2])  :- A@<B, !, not_disjoint(S1, [B|S2]).

disjoint(A, B) :- \+ not_disjoint(A, B).

%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%

% Unique and duplicate element utilities:

% filter_dups and filter_uniq are programmed as state machines and
% have almost identical code (they could be merged into a single routine).

% Return the set of entries that have duplicates:
filter_dups(Bag, DupsBag) :-
	list_to_key(Bag, KeyBag),
	keysort(KeyBag, KeySet),
	filter_dups(KeySet, f, f, _, DupsBag, []).

filter_dups([], IsDup, IsPrev, Vp) -->
	dups_state_last(IsDup, IsPrev, Vp).
filter_dups([Vc-_|KeySet], IsDup, IsPrev, Vp) -->
	dups_state(IsDup, IsPrev, IsDupN, IsPrevN, Vp, Vc),
	filter_dups(KeySet, IsDupN, IsPrevN, Vc).

% dups_state(IsDup, IsPrev, IsDupN, IsPrevN, Vp, Vc).
dups_state(     f, f, f, t,  _,  _) --> !.
dups_state(_IsDup, t, t, t, Vp, Vc) --> {Vp==Vc}, !.
dups_state( IsDup, t, f, t, Vp,  _) --> out_if_true(IsDup, Vp).

dups_state_last(    _, f,  _) --> !.
dups_state_last(IsDup, t, Vp) --> out_if_true(IsDup, Vp).

out_if_true(t, Vp) --> [Vp].
out_if_true(f,  _) --> [].


% Return the set of entries that are unique:
% This code is used in peephole (unique labels) and in clause_code (voids).
filter_uniq(Bag, UniqSet) :-
        list_to_key(Bag, KeyBag),
        keysort(KeyBag, KeySet),
	filter_uniq(KeySet, f, f, _, UniqBag, []), % 4.10 24.9
	sort(UniqBag, UniqSet). % 4.10 24.9

filter_uniq([], IsDup, IsPrev, Vp) -->
	uniq_state_last(IsDup, IsPrev, Vp).
filter_uniq([Vc-_|KeySet], IsDup, IsPrev, Vp) -->
	uniq_state(IsDup, IsPrev, IsDupN, IsPrevN, Vp, Vc),
	filter_uniq(KeySet, IsDupN, IsPrevN, Vc).
 
% uniq_state(IsDup, IsPrev, IsDupN, IsPrevN, Vp, Vc).
uniq_state(     f, f, f, t,  _,  _) --> !.
uniq_state(_IsDup, t, t, t, Vp, Vc) --> {Vp==Vc}, !.
uniq_state( IsDup, t, f, t, Vp,  _) --> out_if_false(IsDup, Vp).

uniq_state_last(    _, f,  _) --> !.
uniq_state_last(IsDup, t, Vp) --> out_if_false(IsDup, Vp).

out_if_false(f, Vp) --> [Vp].
out_if_false(t,  _) --> [].


% Convert a list into a keylist, ready for keysort:
list_to_key([], []).
list_to_key([V|Bag], [V-V|KeyBag]) :- list_to_key(Bag, KeyBag).

%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%

% Table utilities:

% This code implements a mutable array, represented as a binary tree.

% Access a value in logarithmic time and constant space:
% This predicate can be used to create the array incrementally.
get( N, I, V ) :- var(N), !,
	N = node(_,I,V,_).
get( node(L,N,W,R), I, V ) :-
	compare( Order, I, N ),
	get( Order, I, V, W, L, R ).

get( <, I, V, _, L, _ ) :- get( L, I, V ).
get( =, _, V, V, _, _ ).
get( >, I, V, _, _, R ) :- get( R, I, V ).

% Access a value:
% This predicate cannot be used to create the array incrementally,
% but it is faster than get/3.
fget(N, _I, _V ) :- var(N), !, fail.
fget(node(L,N,W,R), I, V) :-
	compare(Order, I, N),
	fget_2(Order, I, V, W, L, R).

fget_2(<, I, V, _, L, _) :- fget(L, I, V).
fget_2(=, _, V, W, _, _) :- V=W.
fget_2(>, I, V, _, _, R) :- fget(R, I, V).

% Update an array in logarithmic time and space:
set( ON, I, V, NN ) :- var(ON), !,
	NN = node(_,I,V,_).
set(leaf,             I, V, node(leaf,I,V,leaf)) :- !.
set(node(LT,N,_,RT),  I, V, node(LT,N,V,RT)) :- I==N, !.
set(node(LT,N,VL,RT), I, V, node(LNew,N,VL,RT)) :- I@<N, !, set(LT, I, V, LNew).
set(node(LT,N,VL,RT), I, V, node(LT,N,VL,RNew)) :- I@>N, !, set(RT, I, V, RNew).

% Update an array in logarithmic time and space:
% This is faster than set/4.
fset(leaf,          I, V, node(leaf,I,V,leaf)).
fset(node(L,N,W,R), I, V, node(NL,N,NW,NR)) :-
	compare(Order, I, N),
	fset_2(Order, I, V, W, L, R, NW, NL, NR).

fset_2(<, I, V, W, L, R, W, NL, R) :- fset(L, I, V, NL).
fset_2(=, _, V, _, L, R, V, L, R).
fset_2(>, I, V, W, L, R, W, L, NR) :- fset(R, I, V, NR).

% Remove a value from an array
funset(node(L,N,V,R), I, NN) :-
	compare(Order, I, N),
	funset_2(Order, I, N, V, L, R, NN).

funset_2(<, I, N, V, L, R, node(NL,N,V,R)) :- funset(L, I, NL).
funset_2(=, _, _, _, leaf, R, R).
funset_2(=, _, _, _, L, leaf, L).
funset_2(=, _, _, _, L, node(RL,N,V,R), node(NL,N,V,R)) :-
	funset_3(RL, L, NL).
funset_2(>, I, N, V, L, R, node(L,N,V,NR)) :- funset(R, I, NR).

funset_3(leaf, LL, LL).
funset_3(node(L,N,V,R), LL, node(NL,N,V,R)) :-
	funset_3(L, LL, NL).

% Prevent any further insertions in the array:
seal(leaf) :- !.
seal(node(L,_,_,R)) :- seal(L), seal(R).

% Copy the tree, with fresh leaf variables
copy_tree( Leaf1, _Leaf2 ) :- var(Leaf1), !.
copy_tree( leaf, leaf ) :- !.
copy_tree( node(L1,I,V,R1), node(L2,I,V,R2) ) :-
	copy_tree( L1, L2 ),
	copy_tree( R1, R2 ).

% Create a sealed array from a list with entries Node-Value
% or from a list of Nodes (in which case the values are the
% same as the nodes):
create_array(List, Tree) :-
	(key_list(List)
	-> KeyList=List
	;  list_to_key(List, KeyList)
	),
	random_permute(KeyList, Random),
        list_to_tree(Random, Tree).
 
list_to_tree([], T) :- seal(T).
list_to_tree([Node-Val|L], T) :- get(T, Node, Val), list_to_tree(L, T).

list_to_open_tree([], _) :- !.
list_to_open_tree([Node-Val|L], T) :- 
	get(T, Node, Val), 
	list_to_open_tree(L, T).

key_list([]).
key_list([_-_|_]).

% Convert a tree into a list
tree_to_list( Tree, List ) :-
	tree_to_list( Tree, List, [] ).

tree_to_list( Leaf ) --> { var(Leaf) }, !.
tree_to_list( leaf ) --> !.
tree_to_list( node(L,I,V,R) ) -->
	[I-V],
	tree_to_list( L ),
	tree_to_list( R ).

% Succeeds for a non-empty array:
non_empty_array(node(_,_,_,_)).

% Low-level access predicates
leaf(Leaf) :- var(Leaf), !.
leaf(leaf).

left_tree( node(L,_,_,_), L ).
right_tree( node(_,_,_,R), R ).
tree_value( node(_,I,V,_), I, V ).

% check_table( Table, Checker, Args_in, Args_Out )
%
% This predicate checks that all entries in Table satisfy the condition given
% by Checker.  Args_In provides extra arguments for the checking predicate.
% These arguments may be updated by the checker and the results returned in
% Args_Out.  This predicate can be used to compute some value (Args_Out),
% based on information in the table, by giving a check that always succeeds.

check_table( Leaf, _, Args, Args ) :- var(Leaf), !.
check_table( leaf, _, Args, Args ) :- !.
check_table( node(L,I,V,R), Checker, Args_In, Args_Out ) :- !,
	check_table( L, Checker, Args_In, Args_1 ),
	check_node( Checker, I, V, Args_1, Args_2 ),
	check_table( R, Checker, Args_2, Args_Out ).


%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%

% Generation of unique atoms:

% This predicate is dynamic:
gensym_integer(1).

init_gensym :-
	abolish(gensym_integer, 1),
	asserta(gensym_integer(1)).

% Create a unique atom:
gensym(Atom) :- gensym("$internal_sym_", Atom).

% Create a unique atom with given prefix:
gensym(Pre, Atom) :-
	gennum(N),
	name(N, NL),
	append(Pre, NL, AL),
	name(A, AL), !,
	Atom=A.

% Create a unique atom with given prefix and with 'Name/Arity' embedded:
gensym(Pre, Name/Arity, Atom) :-
	atomic(Name),
	atomic(Arity), !,
	name(Name, L1),
	name(Arity, L2),
	append(Pre, L1, "/", L2, "_", Pre2),
	gensym(Pre2, Atom).
gensym(Pre, AnAtom, Atom) :-
	atomic(AnAtom), !,
	name(AnAtom, L),
	append(Pre, L, Pre2),
	gensym(Pre2, Atom).
gensym(Pre, Other, Atom) :-
	warning(['Erroneous second argument to gensym/3: ',Other]),
	gensym(Pre, Atom).

% Create an atom with prefix and 'Name/Arity' but without an integer embedded:
genatom(Pre, Name/Arity, Atom) :-
	atomic(Name),
	atomic(Arity), !,
	name(Name, L1),
	name(Arity, L2),
	append(Pre, L1, "/", L2, AL),
	name(Atom, AL).

% Create a term NewHead which is Head with new name and extra arguments: 
new_head(Prefix, Head, ExtraArgs, NewHead) :-
        functor(Head,Name,Arity),
        Head=..[Name|Args],
        append(Args, ExtraArgs, NewArgs),
        gensym(Prefix, Name/Arity, NewName),
        NewHead=..[NewName|NewArgs].

% Return the next integer:
gennum(N) :-
        gensym_integer(N),
        abolish(gensym_integer, 1),
        N1 is N+1,
        asserta(gensym_integer(N1)).

%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%

% Instantiation of variables in a term to letters:
% This creates the atoms A, B, ..., Z, A1, B1, ..., Z1, A2, B2, etc
% for the different variables, making the term much easier to read
% for people.

% Instantiate all variables in a term and create a new term:
% The old term is unchanged.
inst_vars(Term, Inst) :- copy_term(Term, Inst), inst_vars(Inst). % 24.9

% Instantiate all variables in a term:
inst_vars(Term) :-
	varset(Term, Vars),
	inst_vars_list(0, Vars).

% Writeq of an element or a list of elements as separate Prolog terms:
inst_writeqs(X) :-   cons(X), !, inst_writeq_list(X).
inst_writeqs(X) :- \+cons(X), !, inst_writeq(X), wn('.').

inst_writeq_list([]).
inst_writeq_list([X|L]) :- inst_writeq(X), wn('.'), inst_writeq_list(L).

% Writeq of a term:
% This version does not handle operator priorities, but the output is
% otherwise nicer:
inst_writeq(Term) :-
	% Copy ensures alphabetic order of variable names:
	copy_term(Term, Copy), % 24.9
	varset(Copy, Vars),
	inst_vars_names_list(0, Vars, Names),
	inst_writeq(Copy, Vars, Names).

inst_writeq(Term, Vars, Names) :- var(Term), !,
	memberv2(Term, Vars, Name, Names),
	write(Name).
inst_writeq(Term, Vars, Names) :- atomic(Term), !, writeq(Term).
inst_writeq(Term, Vars, Names) :- cons(Term), !,
	write('['),
	inst_writeq_listterm(Term, Vars, Names).
inst_writeq(Term, Vars, Names) :- binary_op(Term, A, Op, B), paren_op(Op), !,
	list_op(Term, Op, List, []),
	length(List, N),
	(N>1 -> write('('); true),
	inst_writeq_oplist(List, Op, Vars, Names),
	(N>1 -> write(')'); true).
inst_writeq(Term, Vars, Names) :- binary_op(Term, A, Op, B), !,
	inst_writeq(A, Vars, Names),
	write(' '),
	write(Op),
	write(' '),
	inst_writeq(B, Vars, Names).
inst_writeq(Term, Vars, Names) :- structure(Term), !,
	functor(Term, Na, Ar),
	writeq(Na), write('('),
	inst_writeq(1, Ar, Term, Vars, Names),
	write(')').

inst_writeq_listterm(X, Vars, Names) :- \+list(X), !,
	write('|'),
	inst_writeq(X, Vars, Names),
	write(']').
inst_writeq_listterm([], Vars, Names) :- !,
	write(']').
inst_writeq_listterm([Head|Tail], Vars, Names) :- cons(Tail), !,
	inst_writeq(Head, Vars, Names),
	write(','),
	inst_writeq_listterm(Tail, Vars, Names).
inst_writeq_listterm([Head|Tail], Vars, Names) :- \+cons(Tail), !,
	inst_writeq(Head, Vars, Names),
	inst_writeq_listterm(Tail, Vars, Names).

inst_writeq_oplist([], _, _, _).
inst_writeq_oplist([Head|Tail], Op, Vars, Names) :- cons(Tail), !,
	inst_writeq(Head, Vars, Names),
	write(Op),
	inst_writeq_oplist(Tail, Op, Vars, Names).
inst_writeq_oplist([Head|Tail], Op, Vars, Names) :- nil(Tail), !,
	inst_writeq(Head, Vars, Names).

list_op(Term, Op) --> {nonvar(Term)},
	{binary_op(Term, A, Op, B)}, !,
	list_op(A, Op),
	list_op(B, Op).
list_op(Term, _) --> [Term].

paren_op(',').
paren_op(';').
paren_op((:-)).

binary_op((A-->B), A, '-->', B).
binary_op((A,B),   A,   ',', B).
binary_op((A;B),   A,   ';', B).
binary_op((A^B),   A,   '^', B).
binary_op((A=B),   A,   '=', B).
binary_op((A\=B),  A,  '\=', B).
binary_op((A:-B),  A,  (:-), B).
binary_op((A->B),  A,  (->), B).
binary_op((A=..B), A, '=..', B).
binary_op((A@<B),  A,  '@<', B).
binary_op((A@=<B), A, '@=<', B).
binary_op((A@>B),  A,  '@>', B).
binary_op((A@>=B), A, '@>=', B).
binary_op((A<B),   A,   '<', B).
binary_op((A=<B),  A,  '=<', B).
binary_op((A>B),   A,   '>', B).
binary_op((A>=B),  A,  '>=', B).
binary_op((A=:=B), A, '=:=', B).
binary_op((A=\=B), A, '=\=', B).
binary_op((A\==B), A, '\==', B).
binary_op((A==B),  A,  '==', B).
binary_op((A+B),   A,   '+', B).
binary_op((A-B),   A,   '-', B).
binary_op((A/B),   A,   '/', B).
binary_op((A*B),   A,   '*', B).
binary_op((A//B),  A,  '//', B).
binary_op((A/\B),  A,  '/\', B).
binary_op((A\/B),  A,  '\/', B).
binary_op((A mod B), A, ' mod ', B).
binary_op((A is B),  A,  ' is ', B).

inst_writeq(I, Ar, _, _, _) :- I>Ar, !.
inst_writeq(I, Ar, Term, Vars, Names) :- I=:=Ar, !,
	arg(I, Term, X),
	inst_writeq(X, Vars, Names).
inst_writeq(I, Ar, Term, Vars, Names) :- I<Ar, !,
	arg(I, Term, X),
	inst_writeq(X, Vars, Names),
	write(','),
	I1 is I+1,
	inst_writeq(I1, Ar, Term, Vars, Names).

inst_vars_list(_, []) :- !.
inst_vars_list(I, [V|Vars]) :- !,
	var_name(I, V),
	I1 is I+1,
	inst_vars_list(I1, Vars).

inst_vars_names_list(_, [], []) :- !.
inst_vars_names_list(I, [V|Vars], [W|Names]) :- !,
	var_name(I, W),
	I1 is I+1,
	inst_vars_names_list(I1, Vars, Names).

% Get a unique variable name from an integer:
var_name(Int, Atom) :- 0=<Int, Int<26, !,
	Ascii is Int+"A",
	name(Atom,[Ascii]).
var_name(Int, Atom) :- Int>=26, !,
	Letter is (Int mod 26) + "A",
	Number is (Int // 26),
	name(Number, List),
	name(Atom, [Letter|List]).

%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%

% Copy a term keeping the structure but using fresh variables:
% Timing notes:
% 1. Copy1 is by far the fastest; for a moderately sized structure
%    takes ~67ms, whereas copy2 takes 2000 ms. (Quintus V1.6 comp. on Sun-3/50).
% 2. Copy2 and copy3 are almost identical in speed.  Copy2 wins if there
%    are many shared variables, otherwise copy3 wins.
% 3. Timing comparisons:
%    (Time in ms on rigel, a slow Sun 3/50, with Quintus 2.0 and C-Prolog 1.5)
%	Routine      Simple		    Complex
%		Quintus C-Prolog	Quintus C-Prolog
%	copyB	  4.2	   20.		  58	   200
%	copy1     8.5	    3.3		  65	   180
%	copy2     5.1	   74.		 985	 15000
%	copy3     4.2	   59.		 750	 11200
%
%    Simple structure: a(A,A,a,a(A))
%    Complex structure: I, where:
%         A=a(X,Y),B=b(A,A),C=c(B,B),D=d(C,C),E=e(D,D),
%         F=f(E,E),G=g(F,F),H=h(G,G),I=i(H,H)
% This causes large virtual mem. usage, because it is used
% inside of code which asserts/retracts compile_option/1: (?)
copy(T1, T2) :- copy_term(T1, T2). % 24.9
% 24.9 copy(T1, T2) :- copyB(T1, T2).
% 24.9 Also replaced all explicit calls of copy/2 by copy_term/2.

% Implementation B: using bagof.
copyB(Term1, Term2) :-
	bagof(Term1, true, [Term2]).

% Implementation 1: using assert/abolish.
copy1(Term1, Term2) :-
	assert(global_copy(Term1)),
	global_copy(X),
	abolish(global_copy, 1), !,
	X=Term2.

% Implementation 2: using a symbol table.
copy2(Term1, Term2) :-
	varset(Term1, Set), make_sym(Set, Sym),
	copy2(Term1, Term2, Sym), !.

% Implementation 3: using varbag symbol table.
copy3(Term1, Term2) :-
	varbag(Term1, Bag), make_sym(Bag, Sym),
        copy2(Term1, Term2, Sym), !.

copy2(V1, V2, Sym) :- var(V1), !, retrieve_sym(V1, Sym, V2).
copy2(X1, X2, Sym) :- nonvar(X1), !,
	functor(X1,Name,Arity),
	functor(X2,Name,Arity),
	copy2(X1, X2, Sym, 1, Arity).

copy2(_X1,_X2,_Sym, N, Arity) :- N>Arity, !.
copy2(X1, X2, Sym, N, Arity) :- N=<Arity, !,
	arg(N, X1, Arg1),
	arg(N, X2, Arg2),
	copy2(Arg1, Arg2, Sym),
	N1 is N+1,
	copy2(X1, X2, Sym, N1, Arity).

retrieve_sym(V, [p(W,X)|_Sym], X) :- V==W, !.
retrieve_sym(V, [_|Sym], X) :- retrieve_sym(V, Sym, X).

make_sym([], []).
make_sym([V|L], [p(V,_)|S]) :- make_sym(L, S).

%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%

% Term mapping operations:
% If the size of the Args lists becomes large then they should be stored
% in trees or in hash tables. 

map_vars(L1, L2, T1, T2) :-
	filter_vars(L1, L2, V1, V2),
	map_terms(V1, V2, T1, T2).

% Perform the mapping AArgs->XArgs on the term AT to get XT.
% I.e. replace all occurrences in AT of terms in AArgs by
% the corresponding terms of XArgs to get XT.
map_terms(AArgs, XArgs, AT, XT) :- memberv2(AT, AArgs, XT, XArgs), !.
map_terms(_AArgs, _XArgs, AT, XT) :- var(AT), !, XT=AT.
map_terms(AArgs, XArgs, AT, XT) :- nonvar(AT), !,
	functor(AT, Name, Arity),
	functor(XT, Name, Arity),
	map_terms_seq(1, Arity, AArgs, XArgs, AT, XT).

% For sequencing down a structure:
map_terms_seq(I, Arity, _, _, _, _) :- I>Arity, !.
map_terms_seq(I, Arity, AArgs, XArgs, AT, XT) :- I=<Arity, !,
	arg(I, AT, ArgA),
	arg(I, XT, ArgX),
	map_terms(AArgs, XArgs, ArgA, ArgX),
	I1 is I+1,
	map_terms_seq(I1, Arity, AArgs, XArgs, AT, XT).

% Same as above and collect the list of AArgs members that were found in AT:
map_terms(AArgs, XArgs, AT, XT) --> {memberv2(AT, AArgs, XT, XArgs)}, !, [AT].
map_terms(_AArgs, _XArgs, AT, XT) --> {var(AT)}, !, {XT=AT}.
map_terms(AArgs, XArgs, AT, XT) --> {nonvar(AT)}, !,
	{functor(AT, Name, Arity)},
	{functor(XT, Name, Arity)},
	map_terms_seq(1, Arity, AArgs, XArgs, AT, XT).

map_terms_seq(I, Arity, _, _, _, _) --> {I>Arity}, !.
map_terms_seq(I, Arity, AArgs, XArgs, AT, XT) --> {I=<Arity}, !,
	{arg(I, AT, ArgA)},
	{arg(I, XT, ArgX)},
	map_terms(AArgs, XArgs, ArgA, ArgX),
	{I1 is I+1},
	map_terms_seq(I1, Arity, AArgs, XArgs, AT, XT).

% Map a list of instructions and get a difference list back:
% Also add tag pragmas before the instructions.
% This is used in clause_code to implement dereference chain length reduction.
map_instr_list([], _, _) --> [].
map_instr_list([I|AT], AArgs, XArgs) -->
	{map_terms(AArgs, XArgs, I, J, MapBag, [])},
	pragma_tag_list(MapBag),
	[J],
	map_instr_list(AT, AArgs, XArgs).

pragma_tag_list([]) --> [].
pragma_tag_list([X|Bag]) --> pragma_tag(X, var), pragma_tag_list(Bag).

%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%

% List operations:

% append(A, B, C) :- difflist(A, C, B).

append([], B, C, D) :- append(B, C, D).
append([X|A], B, C, [X|D]) :- append(A, B, C, D).

append([], B, C, D, E) :- append(B, C, D, E).
append([X|A], B, C, D, [X|E]) :- append(A, B, C, D, E).

append([], B, C, D, E, F) :- append(B, C, D, E, F).
append([X|A], B, C, D, E, [X|F]) :- append(A, B, C, D, E, F).

c_append(true, C, C).
c_append((X,C1), C2, (X,C3)) :- c_append(C1, C2, C3).

d_append(fail, D, D).
d_append((X;D1), D2, (X;D3)) :- d_append(D1, D2, D3).

% Converting lists to difference lists:
% (Also usable for DCG's.)
difflist([]) --> [].
difflist([X|L]) --> [X], difflist(L).

% Converting conjunctions to difference lists:
conjlist((A,C)) --> !, conjlist(A), conjlist(C).
conjlist(A) --> [A].

% Insert a list:
insert(L) --> difflist(L).
insertlist(L) --> difflist(L).

% Insert a difference list:
insert(Head, Tail, Head, Tail).

% Inline addition & subtraction:
add(A, B, C) :- C is B+A.
sub(A, B, C) :- C is B-A.

% Delete an element from a list:
delete([], _, []).
delete([X|L], X, D)  :- !, delete(L, X, D).
delete([Y|L], X, [Y|D]) :- delete(L, X, D).

reverse(A, B) :- reverse(A, [], B).

reverse([X|A], L, B) :- reverse(A, [X|L], B).
reverse([], B, B).

last([X], X).
last([_|L], X) :- last(L, X).

% All elements of the list are unified together:
same([]).
same([X|L]) :- same(L, X).

same([], _).
same([X|L], X) :- same(L, X).

member(X, [X|_]).
member(X, [_|L]) :- member(X, L).

memberv(X, [Y|L]) :-
	(X==Y
	 -> true
	  ; memberv(X, L)
	).

memberv2(A, [B|_], X, [X|_]) :- A==B, !.
memberv2(A, [_|L], X, [_|Y]) :- memberv2(A, L, X, Y).

list_posv( [X|_], E, P, P ) :- X==E, !.
list_posv( [_|T], E, P1, P3 ) :-
	P2 is P1 + 1,
	list_posv( T, E, P2, P3 ).

% Delete an element from a list:
deletev([], _, []).
deletev([X|L], E, D)  :- X==E, !, deletev(L, E, D).
deletev([Y|L], E, [Y|D]) :- deletev(L, E, D).

% List of integers from L to H (low to high):
range_list(I, J,    []) :- I>J, !.
range_list(I, J,   [J]) :- I=J, !.
range_list(I, J, [I|L]) :- I<J, !, I1 is I+1, range_list(I1, J, L).

% List of integers from H to L (high to low):
downrange_list(I, J,    []) :- I<J, !.
downrange_list(I, J,   [J]) :- I=J, !.
downrange_list(I, J, [I|L]) :- I>J, !, I1 is I-1, downrange_list(I1, J, L).

% Pseudo-random permutation of a list in O(n log n) time:
random_permute(List, Perm) :-
	ran_keys(List, 23141, RanKeys),
	keysort(RanKeys, KeyList),
	key_to_list(KeyList, Perm).

ran_keys([], _, []).
ran_keys([I|List], K, [K-I|Ran]) :-
	random_step(K, Kp),
	ran_keys(List, Kp, Ran).

random_step(K, Kp) :- Kp is (K*1237+2116) mod 44449.
% These numbers are too big for C-Prolog:
% random_step(K, Kp) :- Kp is (K*123456+66390) mod 314159.

key_to_list([], []).
key_to_list([_-X|KeyList], [X|List]) :- key_to_list(KeyList, List).

%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%

% Conjunction and disjunction operations:

member_conj(X, (C,_)) :- member_conj(X, C), !.
member_conj(X, (_,C)) :- member_conj(X, C), !.
member_conj(X, X).

memberv_conj(X, (C,_)) :- memberv_conj(X, C), !.
memberv_conj(X, (_,C)) :- memberv_conj(X, C), !.
memberv_conj(X, Y) :- \+Y=(_,_), X==Y, !.

reverse_conj(A, B) :- reverse_conj(A, true, B).

reverse_conj((X,A), L, B) :- reverse_conj(A, (X,L), B).
reverse_conj(true, B, B).

append_conj(true, L, L).
append_conj((X,L1), L2, (X,L3)) :- append_conj(L1, L2, L3).

append_conj(true, B, C, D) :- append_conj(B, C, D).
append_conj((X,A), B, C, (X,D)) :- append_conj(A, B, C, D).

append_conj(true, B, C, D, E) :- append_conj(B, C, D, E).
append_conj((X,A), B, C, D, (X,E)) :- append_conj(A, B, C, D, E).

last_conj(true, true) :- !.
last_conj((L,C), L) :- all_true(C), !.
last_conj((_,C), L) :- last_conj(C, L).

% Intersecting two conjunctions:
intersectv_conj(A, B, C) :- intersectv_conj(A, B, C, true).

intersectv_conj((C1,C2), Conj) --> !,
	intersectv_conj(C1, Conj),
	intersectv_conj(C2, Conj).
intersectv_conj(A, Conj) --> {\+A=(_,_), memberv_conj(A, Conj)}, !, co(A).
intersectv_conj(A,_Conj) --> {\+A=(_,_)}, !.

% Combining two conjunctions without redundancy:
% Don't ever use this to update a mode formula unless there are
% no predicates like var(X) which may become false.  Such an update must
% recognize these predicates.
unionv_conj(Conj1, _, fail) :- memberv_conj(fail, Conj1), !.
unionv_conj(_, Conj2, fail) :- memberv_conj(fail, Conj2), !.
unionv_conj(Conj1, Conj2, Comb) :- unionv_conj(Conj1, Conj2, Comb, Conj2).

unionv_conj((A,B), Conj) --> !, unionv_conj(A, Conj), unionv_conj(B, Conj).
unionv_conj(true,_Conj) --> !.
unionv_conj(Goal,_Conj) --> {succeeds(Goal)}, !.
unionv_conj(Goal, Conj) --> {\+succeeds(Goal), \+Goal=(_,_), \+Goal=true}, !,
        conj_if_nomember(Goal, Conj).

conj_if_nomember(Goal, Conj) --> {memberv_conj(Goal, Conj)}, !, [].
conj_if_nomember(Goal, Conj) --> {\+memberv_conj(Goal, Conj)}, !, co(Goal).

% Flatten a conjunction and terminate it with 'true':
flat_conj(Conj, FConj) :- flat_conj(Conj, FConj, true).

flat_conj(true) --> !.
flat_conj((A,B)) --> !, flat_conj(A), flat_conj(B).
flat_conj(A) --> co(A).

% Convert a list of conjunctions to a flattened conjunction:
list_to_conj([], true).
list_to_conj([Conj|L], FC) :- flat_conj(Conj, FC, FC2), list_to_conj(L, FC2).

% Squeeze a conjunction as small as possible:
squeeze_conj(In, Out) :-
	conj_list(In, InL, []),
	sort(InL, SortL),
	list_conj(SortL, Out, true).

%squeeze_conj((A,B),S) :- \+all_true(B),!,squeeze_conj(B, X), flat_conj(A, S, X).
%squeeze_conj((A,B),S) :- \+all_true(A),!,squeeze_conj(A, X), flat_conj(B, S, X).
%squeeze_conj(A, true) :- all_true(A), !.
%squeeze_conj(A, A).

all_true(true).
all_true((A,B)) :- all_true(A), all_true(B).

conj_list((A,B)) --> !, conj_list(A), conj_list(B).
conj_list(true) --> !.
conj_list(A) --> [A].
	
list_conj([]) --> [].
list_conj([A|L]) --> co(A), list_conj(L).

% Replace the beginning of Conj with RepConj:
replace_start_conj(true, Conj, Conj).
replace_start_conj((G,RepConj), (_,Conj), (G,NewConj)) :-
	replace_start_conj(RepConj, Conj, NewConj).

% Split a disjunction into first choice and other choices:
split_disj((First;Rest), First, Rest) :- !.
split_disj(       First, First, fail).

%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%

% Some new type-checking predicates:

% 24.9
% Succeed if argument is ground:
% Could use map(ground, L).
% ground(A) :- nonvar(A), functor(A, _, N), ground(N, A).
% 
% ground(0, _) :- !.
% ground(N, A) :- N>0, !,
% 	arg(N, A, X),
% 	ground(X),
% 	N1 is N-1,
% 	ground(N1, A).

positive(X) :- integer(X), X>0.
nonpositive(X) :- integer(X), X=<0.

full_list([]).
full_list([_|L]) :- full_list(L).

make_list(A, [A]) :- \+list(A), !.
make_list(A,   A) :-   list(A), !.

conj_p(X) :- nonvar(X), (X=(_,_); X=true), !.

disj_p(X) :- nonvar(X), (X=(_;_); X=fail), !.

strong_disj_p(X) :- nonvar(X), X=(_;_).

conj_p((A,B), A, B).
disj_p((A;B), A, B).

co(G, (G,R), R).
di(G, (G;R), R).

unify_p(_=_).

call_p(G) :- \+unify_p(G).

% Split a unification goal into its parts:
split_unify(X=Y, X, Y).
split_unify(Y=X, X, Y).

split_unify(X, Y, X, Y).
split_unify(X, Y, Y, X).

split_unify_v(X=Y, X, Y) :- var(X).
split_unify_v(X=Y, Y, X) :- var(Y).

split_unify_v(X, Y, X, Y) :- var(X).
split_unify_v(X, Y, Y, X) :- var(Y).

split_unify_v_nv(X=Y, X, Y) :- var(X), nonvar(Y).
split_unify_v_nv(X=Y, Y, X) :- var(Y), nonvar(X).

split_unify_v_nv(X, Y, X, Y) :- var(X), nonvar(Y).
split_unify_v_nv(X, Y, Y, X) :- var(Y), nonvar(X).

%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%

% Numeric utilities:

range(L,L,_H).
range(L,I,H) :- L<H, L1 is L+1, range(L1,I,H).

downrange(_L,H,H).
downrange(L,I,H) :- L<H, H1 is H-1, downrange(L,I,H1).

% This version needs O(N log N) time and O(log N) stack space for C-Prolog
% Old range needs O(N*N) time and O(N) local stack space on C-Prolog.
crange(L,L,L).
crange(L,I,H) :-
	L<H,
	M is (L+H)//2,
	crange(L,I,M).
crange(L,I,H) :-
	L<H,
	M is (L+H)//2+1,
	crange(M,I,H).

gen_integer(I) :- range(1, I, 10000).

% The following definitions of maximum and minimum can be used as a test of
% the compiler.  If the actual call uses integers then the predicates should
% be compiled with integer comparisons instead of general term comparisons.

% Maximum of two terms:
max(A, B, A) :- A@>=B, !.
max(A, B, B) :- B@>A.

maximum(A, B, C) :- max(A, B, C).

% Minimum of two terms:
min(A, B, A) :- A@=<B, !.
min(A, B, B) :- B@<A.

minimum(A, B, C) :- min(A, B, C).

min_integer(A, B, A) :- A<B, !.
min_integer(A, B, B) :- A>=B, !.

% Maximum of a list of numbers:
maxlist([M1|L], M) :- maxlist(L, M1, M), !.

maxlist([], M, M).
maxlist([M1|L], M2, M) :- max(M1, M2, M3), maxlist(L, M3, M).

% Minimum of a list of numbers:
minlist([M1|L], M) :- minlist(L, M1, M), !.

minlist([], M, M).
minlist([M1|L], M2, M) :- min(M1, M2, M3), minlist(L, M3, M).

% List length utilities:

shorter_than([], N) :- N>0.
shorter_than([_|L], N) :- N>0, N1 is N-1, shorter_than(L, N1).

longer_than([_|_], N) :- N=<0.
longer_than([_|L], N) :- N>0, N1 is N-1, longer_than(L, N1).

% Number of non-fail choices in a disjunction:
length_disj(Disj, N) :- length_disj(Disj, 0, N).

length_disj(fail) --> !.
length_disj((A;B)) --> !, length_disj(A), length_disj(B).
length_disj(G) --> {\+disj_p(G)}, !, add(1).

% Number of non-true and non-cut goals in a conjunction:
length_conj(Conj, N) :- length_conj(Conj, 0, N).

length_conj(true) --> !.
length_conj((A,B)) --> !, length_conj(A), length_conj(B).
length_conj(Cut) --> {cut_p(Cut)}, !.
length_conj(G) --> {\+conj_p(G)}, !, add(1).

% Number of user-defined goals & tests in a conjunction:
% Count all tests up to the first non-test, then count all the rest,
% excluding the cuts.  Cuts are much less important for code size.
length_test_user(Conj, T, U) :-
	length_test(Conj, Rest, 0, T),
	length_conj(Rest, U).

length_test( true, true) --> !.
length_test((T,B), Body) --> {test(T)}, !, add(1), length_test(B, Body).
length_test(    T, true) --> {test(T)}, !, add(1).
length_test( Body, Body) --> [].

% Logical utilities:

or( true,  true,  true).
or( true, false,  true).
or(false,  true,  true).
or(false, false, false).

or(A, B, C, D) :- or(A, B, X), or(X, C, D).

and( true,  true,  true).
and( true, false, false).
and(false,  true, false).
and(false, false, false).

and(A, B, C, D) :- and(A, B, X), and(X, C, D).

%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%

% Writing compiled code in human-readable or Prolog-readable form:

write_code([]) :- !.
write_code(_L) :- \+compile_option(write), !.
#if BELLS_AND_WHISTLES
# ifndef FLAT
write_code(L) :-
	compile_option(write),
	\+compile_option(flat), !,
	write_code(L, 4).
write_code(L) :-
	compile_option(write),
	compile_option(flat), !,
	write_output(L).
# else
#  if FLAT == 0
write_code(L) :-
	compile_option(write),
	write_output(L).
#  else
write_code(L) :-
	compile_option(write),
	write_code(L, 4).
#  endif
# endif
#else
write_code(L) :-
	compile_option(write),
	write_output(L).
#endif
 
#if BELLS_AND_WHISTLES
write_code([], _).
write_code([I|L], N) :- write_code(I, L, N).

% Write in human-readable form:
write_code(switch(unify,Type,V,Wbr,Rbr,Fail), L, N) :- !,
        N1 is N+4,
        tab(N), w('switch('),w(V),wn(') {'),
        tab(N), tag(var, Tvar), w(Tvar), wn(':'),
        write_code(Wbr, N1),
        tab(N), w(Type),wn(':'),
        write_code(Rbr, N1),
        tab(N), w('else: '),wn(Fail),
        tab(N), wn('}'),
        write_code(L, N).
write_code(label(Lbl), L, N) :-
	N1 is N-4,
	tab(N1), wq(Lbl), wn(':'),
        write_code(L, N).
write_code(procedure(Name), L, N) :-
	N1 is N-4,
	tab(N1), nl, wqn(procedure(Name)), nl,
        write_code(L, N).
write_code(Instr, L, N) :-
	\+(Instr=label(_Lbl)),
	\+(Instr=procedure(_)),
        \+(Instr=switch(unify,_Type,_V,_Wbr,_Rbr,_Fail)),
        tab(N), wqn(Instr),
        write_code(L, N).
#endif

% Write in Prolog-readable form:
write_output([]).
write_output([I|Code]) :-
	nl_if_procedure(I),
	tab_if_nonlbl(I), wq(I), wn('.'),
	write_output(Code).

tab_if_nonlbl(label(_)) :- !.
tab_if_nonlbl(procedure(_)) :- !.
tab_if_nonlbl(I) :-
	\+I=label(_),
	\+I=procedure(_), !,
	put(9).

nl_if_procedure(procedure(_)) :- !, nl.
nl_if_procedure(_).

% Write the source code if 'source' option is active:
% write_source(_S, _M) :- \+compile_option(source), !.
% write_source(S, M) :- compile_option(source),
% 	inst_vars(M, Modes),
% 	xwrite_modes(Modes),
% 	inst_vars(S, Source),
% 	xwrite_source(Source).

% xwrite_modes([]) :- !.
% xwrite_modes(Modes) :- cons(Modes), !,
% 	nl,
% 	write('% Modes:'), nl,
% 	xwrite_clauses(Modes), nl,
% 	write('% Source:').
% xwrite_modes(Mode) :- \+cons(Mode), !,
% 	xwrite_modes([Mode]).

% xwrite_source([]) :- !.
% xwrite_source(Source) :- cons(Source),
% 	nl,
% 	xwrite_clauses(Source).
	
% xwrite_clauses([]).
% xwrite_clauses([Cl|Cls]) :-
% 	write('%    '),write(Cl),write('.'), nl,
% 	xwrite_clauses(Cls).

%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%

% Writing utilities:

w(X)   :- write(X).
wq(X)  :- writeq(X).
wn(X)  :- write(X), nl.
wqn(X) :- writeq(X), nl.

% Printing messages (there are four levels of information):
% comment: for information only
% aesthetic: remark on internal compiler structure
% warning: possible problem, but compiled correctly.
% error: possible problem, not necessarily compiled correctly.
% fatal: definite problem, no point in continuing

comment(L)   :- compile_option(comment), !,
	make_msg(L, Msg), cm, msg_list(Msg, cm).
comment(_L)   :- \+compile_option(comment), !.
% aesthetic(L) :- make_msg(L, Msg), ae, msg_list(Msg, ae).
warning(L)   :- make_msg(L, Msg),  w, msg_list(Msg,  w).
error(L)     :- make_msg(L, Msg),  e, msg_list(Msg,  e).
fatal(L)     :- make_msg(L, Msg),  f, msg_list(Msg,  f), abort.

% Print messages, using variables numbered according to the head :
comment(Head, L)   :- compile_option(comment), !,
	make_msg(Head, L, Msg), cm, msg_list(Msg, cm).
comment(_Head, _L)   :- \+compile_option(comment), !.
%aesthetic(Head, L) :- make_msg(Head, L, Msg), ae, msg_list(Msg, ae).
warning(Head, L)   :- make_msg(Head, L, Msg),  w, msg_list(Msg,  w).
error(Head, L)     :- make_msg(Head, L, Msg),  e, msg_list(Msg,  e).

make_msg(Head, L, Msg) :- inst_vars(s(Head,L), s(_,C)), make_list(C, Msg).
make_msg(L, Msg) :- inst_vars(L, C), make_list(C, Msg).

msg_list([], _) :- !, nl.
msg_list([X|Msg], K) :- msg_one(X, K), msg_list(Msg, K).

msg_one(tab, _) :- !, put(9).
msg_one(nl, cm) :- !, nl, cms.
msg_one(nl, ae) :- !, nl, aes.
msg_one(nl,  w) :- !, nl,  ws.
msg_one(nl,  e) :- !, nl,  es.
msg_one(nl,  f) :- !, nl,  fs.
msg_one(X,   _) :- !, w(X).

cm  :- w('% *** '). 
cms :- w('% *** '). 
ae  :- w('% *** Aesthetic: ').
aes :- w('% ***            ').
w   :- w('% *** Warning: '). 
ws  :- w('% ***          '). 
e   :- w('% *** Error: '). 
es  :- w('% ***        '). 
f   :- w('% *** Fatal: ').
fs  :- w('% ***        ').

#if DEBUG_COMPILER
% Debug messages:
wd(Msg) --> {wd(Msg)}.

wd(Msg) :- compile_option(debug), !, w(Msg).
wd(_Msg) :- \+compile_option(debug).

write_debug(Msg) --> {write_debug(Msg)}.

write_debug(Msg) :- wd(Msg), nl_debug.

nl_debug :-
	(compile_option(debug)
	-> nl
	;  true
	).
#endif

write_list([]).
write_list([X|L]) :- w(X), nl, write_list(L).

% Check of correctness:
not_used(Here) :- w(Here), wn('- not used!').
not_used(Here) --> {not_used(Here)}.

%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%

% Statistics option:

#if DEBUG_COMPILER
init_stats :-
	abolish(compile_cputime,3),
	get_cputime(U), !,
	assert(compile_cputime(start,none,U)).
init_stats.

done_stats :-
	get_cputime(S), !,
	retract(compile_cputime(OldPlace,OldN,OldU)),
	nl,w('% Cputime between '),w(OldPlace),write_num(OldN),
	w(' and finish is '),
	Time is S-OldU,
	wn(Time),
	ttyflush.
done_stats.

stats(A, B) --> {stats(A, B)}.

stats(Place, N) :-
	get_cputime(S),
	compile_option(stats(L)),
	(member(Place, L); L=Place),
	!,
	retract(compile_cputime(OldPlace,OldN,OldU)),
	w('% Cputime between '),w(OldPlace),write_num(OldN),
	w(' and '),w(Place),write_num(N),
	w(' is '),
	Time is S-OldU,
	wn(Time),
	ttyflush,
	get_cputime(U),
	assert(compile_cputime(Place,N,U)), !.
stats(_, _).
#endif

write_num(none) :- !.
write_num(N) :- w('-'), w(N).

%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%
