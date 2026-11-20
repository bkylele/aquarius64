acc_info( cls, V,   Out,     In, Out=[V|In]).
acc_info(dirs, V,   Out,     In, Out=[V|In]).
pred_info(extract_merge, 3, [dirs,cls]).
cont_cls(Cls, Cls) :-
	compile_option(contiguous), !.
cont_cls(Cls, CCls) :-
	keylist_cls(Cls, Keylist),
	keysort(Keylist, Sort),
	merge_cls(Sort, CCls),
	true.
keylist_cls(Cls, KCls) :-
	extract_directives(Cls, Cls2, D, L),
	first_namearity(Cls2, NA1),
	keylist_cls(Cls2, KCls, D, L, NA1).
first_namearity([Cl|_], N/A) :- !, split(Cl, Head, _), functor(Head, N, A).
first_namearity(_, _).
keylist_cls([], Ks, D, L, _) :-
	(D==L -> Ks=[] ; Ks=[key(3,_,end)-pair(D,L,L1,L1)]).
keylist_cls([Cl|Cls], [K-pair(D,L,[Cl|L1],L1)|KCls], D, L, NA1) :-
	split(Cl, Head, _),
	functor(Head, N, A),
	hash_name(N, A, H),
	(N/A=NA1 -> R=1 ; R=2),
	K = key(R,H,N/A),
	extract_directives(Cls, Cls2, D2, L2),
	keylist_cls(Cls2, KCls, D2, L2, NA1).
hash_name(_, _, 0).
diff_sum([]) --> [].
diff_sum([A]) --> add(A).
diff_sum([A,B|L]) --> add(A), sub(B), diff_sum(L).
merge_cls([], []).
merge_cls(KCls, OutCls) :-
	extract_merge(KCls, _, OutKCls, OutCls, MidCls, MidCls, EndCls),
	merge_cls(OutKCls, EndCls).
extract_merge([], _, []) -->> !.
extract_merge([key(_,_,NA)-pair(D,L,C,L2)|KCls], NA, OutKCls) -->> !,
	insert(D, L):dirs, insert(C, L2):cls,
	extract_merge(KCls, NA, OutKCls).
extract_merge([K-Pair|KCls], _NA, [K-Pair|KCls]) -->> !.
extract_directives([], []) --> [].
extract_directives([D|Cls], Es) --> {directive(D)}, !, [D],
	extract_directives(Cls, Es).
extract_directives([Cl|Cls], [Cl|Cls]) --> [].
cls_to_ptrees(Cls, Ptrees) :-
	expand_clauses(Cls, ECls),
	translate_clauses(ECls, TCls),
	cls_to_ptrees_loop(TCls, Ptrees),
	add_modes(Ptrees), !.
cls_to_ptrees_loop(Cls, Ptrees) :-
	(next_name(Cls, C2, NaAr, Ptrees, P2),
	 cls_to_proc(C2, C3, NaAr, P)
	 -> P2=[ptree(NaAr,P,_,[])|P3],
	    cls_to_ptrees_loop(C3, P3)
	  ; Ptrees=Cls
	).
next_name([D|Cls], RestCls, NaAr) --> {directive(D)}, !,
	[D], next_name(Cls, RestCls, NaAr).
next_name([Cl|Cls], [Cl|Cls], N/A) -->
	{split(Cl, Head, _), functor(Head, N, A)}.
expand_clauses([], []).
expand_clauses([C|Cls], [E|ECls]) :-
	expand_term(C, E),
	expand_clauses(Cls, ECls).
add_modes([]).
add_modes([D|Ptrees]) :- directive(D), !,
	add_modes(Ptrees).
add_modes([ptree(Na/Ar,_,(Head:-Formula),_)|Ptrees]) :-
	functor(Head, Na, Ar),
	( require(Head,Req), before(Head,Bef),
	  combine_formula(Req, Bef, Formula)
	; Formula=true
	), !,
	add_modes(Ptrees).
cls_to_proc([], [], _, []).
cls_to_proc([Cl|Cls], RestCls, NaAr, Proc) :-
	split(Cl, Head, _),
	functor(Head, N, A), NaAr=N/A, !,
	Proc=[Cl|P],
	cls_to_proc(Cls, RestCls, NaAr, P).
cls_to_proc([Cl|Cls], [Cl|Cls], _NaAr, []).
translate_clauses([], []).
translate_clauses([D|Cls], [D|TCls]) :- directive(D), !,
	translate_clauses(Cls, TCls).
translate_clauses([C|Cls], [(H:-SB)|TCls]) :-
	split(C, H, B),
	translate(B, TB),
	simplify(TB, SB),
	translate_clauses(Cls, TCls).
translate(          P, call(P)) :- var(P), !.
translate(       _X^P, TP) :- !, translate(P, TP).
translate( 'C'(A,B,C), A=[B|C]) :- !.
translate((A is Expr),    Conj) :- number(A), !,
	top_expr(Expr, X, Conj, X=:=A).
translate((A is Expr),    Conj) :- var(A), !,
	top_expr(Expr, X, Conj, X=A).
translate(\+(A is Expr),  Conj) :- number(A), !,
	top_expr(Expr, X, Conj, X=\=A).
translate(     put(E),    Conj) :- !,
	expr(E, NE, Conj, put(NE)).
translate(  ArithTest,    Conj) :-
	arith_test(ArithTest, A, B, Cond), !,
	expr(A, NA, Conj, C2),
	expr(B, NB, C2, NewTest),
	arith_test(NewTest, NA, NB, Cond).
translate(X=Y,            Conj) :- !, translate_unify(X, Y, Conj).
translate( (A,B),  (TA,TB)) :- !, translate(A, TA), translate(B, TB).
translate( (A;B),  (TA;TB)) :- !, translate(A, TA), translate(B, TB).
translate((A->B), (TA->TB)) :- !, translate(A, TA), translate(B, TB).
translate(not(A),  not(TA)) :- !, translate(A, TA).
translate( \+(A),   \+(TA)) :- !, translate(A, TA).
translate( false,     fail) :- !.
translate(otherwise,  true) :- !.
translate(G, '$ call_dynamic'(G)) :- dyn_pred(G), !.
translate(G, (Us,UG)) :- unravel(calls), !, unravel_atom(G, Us, UG).
translate(G, G).
unravel(X) :-
	compile_option(unravel(Y)),
	( X=Y ; member(X,Y) ).
unravel_atom(A, Us, UA) :-
	functor(A, Na, Ar),
	functor(UA, Na, Ar),
	unravel_args(0, Ar, Us, A, UA).
unravel_args(Ar, Ar, true, _, _) :- !.
unravel_args(I, Ar, Us, A, UA) :-
	I1 is I + 1,
	arg(I1, A, Arg),
	( nonvar(Arg), !,
	    translate_unify(V, Arg, U),
	    Us = (U,Us2),
	    arg(I1, UA, V)
	; duparg(I, A, Arg), !,
	    Us = (V=Arg,Us2),
	    arg(I1, UA, V)
	;   Us = Us2,
	    arg(I1, UA, Arg) ),
	unravel_args(I1, Ar, Us2, A, UA).
duparg(0, _, _) :- !, fail.
duparg(I, A, Arg) :-
	arg(I, A, Ai),
	Arg == Ai, !.
duparg(I, A, Arg) :-
	I1 is I - 1,
	duparg(I1, A, Arg).
translate_unify(X, Y, (X=Y)) :- \+ unravel(unify(_)).
translate_unify(X, Y, Conj) :- nonvar(X), nonvar(Y),
	functor(X, Na, Ar), functor(Y, Na, Ar), !,
	translate_unify(X, Y, 1, Ar, Conj).
translate_unify(X, Y, fail) :- nonvar(X), nonvar(Y), !.
translate_unify(X, Y, Conj) :- var(X), !,
	( unravel(unify(full)) ->
	    unravel_atom(Y, Us, UY),
	    Conj = (Us,X=UY)
	;   Conj = (X=Y) ).
translate_unify(X, Y, Conj) :- var(Y), !,
	( unravel(unify(full)) ->
	    unravel_atom(X, Us, UX),
	    Conj = (Us,Y=UX)
	;   Conj = (Y=X) ).
translate_unify(_, _, I, Ar, true) :- I>Ar, !.
translate_unify(X, Y, I, Ar, (C,Conj)) :- I=<Ar, !,
	arg(I, X, Xi),
	arg(I, Y, Yi),
	translate_unify(Xi, Yi, C),
	I1 is I+1,
	translate_unify(X, Y, I1, Ar, Conj).
