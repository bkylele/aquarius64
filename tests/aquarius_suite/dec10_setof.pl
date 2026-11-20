% setof/bagof free-variable semantics of DEC-10/Quintus and of Aquarius
% (library/sources/Prolog/sets.cpp, '$ process_quantifier'): V^G anywhere in the
% goal binds V; \+ G contributes no free variables; nested setof/bagof/findall
% templates are bound.
:- redefine_system_predicate(setof(_,_,_)).
:- redefine_system_predicate(bagof(_,_,_)).
setof(T, G, S) :- dec10_goal(T, G, G1), system:setof(T, G1, S).
bagof(T, G, S) :- dec10_goal(T, G, G1), system:bagof(T, G1, S).
dec10_goal(T, G, Ex^(user:G)) :-
    dec10_free(G, T, [], Free),
    term_variables(T-Free, Keep), term_variables(G, All),
    dec10_minus(All, Keep, Ex).
dec10_free(V, Bound, L, L) :- var(V), (dec10_occurs(V, Bound) ; dec10_member(V, L)), !.
dec10_free(V, _, L, [V|L]) :- var(V), !.
dec10_free(\+ _, _, L, L) :- !.
dec10_free(not(_), _, L, L) :- !.
dec10_free(V^G, B, L0, L) :- !, dec10_free(G, B+V, L0, L).
dec10_free(setof(V,G,S), B, L0, L) :- !, dec10_free(G-S, B+V, L0, L).
dec10_free(bagof(V,G,S), B, L0, L) :- !, dec10_free(G-S, B+V, L0, L).
dec10_free(findall(V,G,S), B, L0, L) :- !, dec10_free(G-S, B+V, L0, L).
dec10_free(T, B, L0, L) :- T =.. [_|As], dec10_free_list(As, B, L0, L).
dec10_free_list([], _, L, L).
dec10_free_list([A|As], B, L0, L) :- dec10_free(A, B, L0, L1), dec10_free_list(As, B, L1, L).
dec10_occurs(V, T) :- term_variables(T, Vs), dec10_member(V, Vs).
dec10_member(V, [W|Ws]) :- ( V == W -> true ; dec10_member(V, Ws) ).
dec10_minus([], _, []).
dec10_minus([V|Vs], K, R) :- ( dec10_member(V, K) -> R = R1 ; R = [V|R1] ), dec10_minus(Vs, K, R1).
