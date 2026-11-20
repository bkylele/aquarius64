ptrees_to_strees([], []).
ptrees_to_strees([P|Ps], [S|Ss]) :-
	ptree_to_stree(P, S),
	ptrees_to_strees(Ps, Ss).
ptree_to_stree(ptree(Name,Cls,Mode,PDummy),
	       stree(Name,(Head:-Disj),(Head:-Form),OldHeads,SDummy,_,_)) :- !,
	standard_cls(Cls, Mode, Head, OldHeads, Disj),
	copy_term(Mode, (Head:-Form)), % 24.9
	ptrees_to_strees(PDummy, SDummy).
ptree_to_stree(D, D) :- directive(D), !.
standard_cls([], _, _, [], fail).
standard_cls([C|Cls], Mode, Head, [OldHead|OHs], (Body;Disj)) :-
	expand_term(C, E),
	copy_term(E, Cl), % 24.9
	standard_form(Cl, Mode, OldHead, Head, Body),
	standard_cls(Cls, Mode, Head, OHs, Disj).
standard_form(Clause, Head, SBody) :-
	split(Clause, Head, Body),
	simplify(Body, SimpBody),
	standard_conj(SimpBody, SBody).
standard_form(Clause, Mode, Head, SHead, SBody) :-
	split(Clause, Head, Body),
	simplify(Body, SimpBody),
	unr_head(Head, Mode, SHead, SBody, B),
	standard_conj(SimpBody, B).
standard_conj(Body, SBody) :- conj(Body, SBody, true).
standard_disj(Body, SBody) :- disj(Body, SBody, fail).
conj((A,B)) --> !, conj(A), conj(B).
conj(true)  --> !.
conj(G) --> {\+conj_p(G)}, inside_conj(G).
disj((A;B)) --> !, disj(A), disj(B).
disj(fail)  --> !.
disj(G) --> {\+disj_p(G)}, inside_disj(G).
 
inside_disj(\+(A)) --> {!, simplify(\+(A),B)}, negation_as_failure_disj(B).
inside_disj((A->B)) --> {!, conj(A,C,true), conj(B,D,true)}, di((C->D)).
inside_disj(G) --> {conj_p(G), !, conj(G,GConj,true)}, di(GConj).
inside_disj(G) --> {\+conj_p(G), !, co(G,GConj,true)}, di(GConj).
inside_conj(\+(A)) --> {!, simplify(\+(A),B)}, negation_as_failure_conj(B).
inside_conj((A->B)) --> {!, conj(A,C,true), conj(B,D,true)}, co(((C->D);fail)).
inside_conj(G) --> {disj_p(G), !, disj(G,GD,fail)}, co(GD).
inside_conj(G) --> {\+disj_p(G), \+anyregs(G)}, !, co(G).
inside_conj(G) --> {\+disj_p(G),   anyregs(G)}, !, unr_goal(G).
negation_as_failure_conj(\+(G)) --> !, {conj(G,GConj,true)},
	co((GConj->fail,true;true;fail)).
negation_as_failure_conj(G) --> conj(G).
negation_as_failure_disj(\+(G)) --> !, {conj(G,GConj,true)},
	di(((GConj->fail,true;true;fail),true)).
negation_as_failure_disj(G) --> disj(G).
acc_info(unbound, X, Out, In, (Out=[X|In])).
acc_info(  other, X, Out, In, (Out=[X|In])).
acc_info( nonvar, X, Out, In, (Out=[X|In])).
acc_info( nonvar_goal, G, Out, In, (Out=(G,In))).
acc_info(  other_goal, G, Out, In, (Out=(G,In))).
acc_info(unbound_goal, G, Out, In, (Out=(G,In))).
pred_info(split_nonvars, 5, [unbound,other,nonvar]).
pred_info(    match_unr, 5, [nonvar_goal,other_goal,unbound_goal]).
pred_info(     conj_unr, 4, [nonvar_goal,other_goal,unbound_goal]).
unr_head(Head, (_:-true), NewHead, Conj, Link) :- !,
	functor(Head, _, A),
	downrange_list(A, 1, ArgNums),
	match_unr(ArgNums, [], [], Head, NewHead, Conj, Link).
unr_head(Head, (FHead:-Formula), NewHead, Conj, Link) :-
	functor(Head, _, A),
	split_nonvars(1, Formula, FHead, Head, A, Unb,[], Other,[], Nonvar,[]),
	reverse(Other, ROther),
	reverse(Nonvar, RNonvar),
	append(Unb, ROther, RNonvar, ArgNums),
	match_unr(ArgNums, Nonvar, Unb, Head, NewHead, Conj, Link).
match_unr(ArgNums, Nonvar, Unb, Head, NewHead, Conj, Link) :-
	functor(Head, N, A),
	functor(NewHead, N, A),
	match_unr(ArgNums, Nonvar, Unb, Head, NewHead, NC,true,OC,true,UC,Link),
	reverse_conj(NC, RNC),
	reverse_conj(OC, ROC),
	append_conj(RNC, ROC, UC, Conj).
split_nonvars(I, _Formula, _FHead, _Head, A) -->> {I>A}, !.
split_nonvars(I, Formula, FHead, Head, A) -->> {I=<A},
	{arg(I, FHead, Y), implies(Formula, nonvar(Y))}, !,
	[I]:nonvar,
	{I1 is I+1},
	split_nonvars(I1, Formula, FHead, Head, A).
split_nonvars(I, Formula, FHead, Head, A) -->> {I=<A},
	{arg(I, FHead, Y), implies(Formula, unbound(Y))}, !,
	[I]:unbound,
	{I1 is I+1},
	split_nonvars(I1, Formula, FHead, Head, A).
split_nonvars(I, Formula, FHead, Head, A) -->> {I=<A}, !,
	[I]:other,
	{I1 is I+1},
	split_nonvars(I1, Formula, FHead, Head, A).
match_unr([], _, _, _, _) -->> !.
match_unr([I|ArgNums], Nonvar, Unb, Head, NewHead) -->>
	{arg(I, Head, X), var(X)},
	{member(J, ArgNums), arg(J, Head, X2), X==X2}, !,
	{arg(I, NewHead, Var)},
	conj_unr(Var=X, I, Nonvar, Unb),
	match_unr(ArgNums, Nonvar, Unb, Head, NewHead).
match_unr([I|ArgNums], Nonvar, Unb, Head, NewHead) -->>
	{arg(I, Head, X), var(X)}, !,
	{arg(I, NewHead, X)},
	match_unr(ArgNums, Nonvar, Unb, Head, NewHead).
match_unr([I|ArgNums], Nonvar, Unb, Head, NewHead) -->>
	{arg(I, Head, X), nonvar(X)}, !,
	{arg(I, NewHead, Var)},
	conj_unr(Var=X, I, Nonvar, Unb),
	match_unr(ArgNums, Nonvar, Unb, Head, NewHead).
conj_unr(Goal, I, Nonvar, _) -->> {member(I,Nonvar)}, !, [Goal]:nonvar_goal.
conj_unr(Goal, I, _,    Unb) -->> {member(I,Unb)}, !, [Goal]:unbound_goal.
conj_unr(Goal, _, _,      _) -->> [Goal]:other_goal.
unr_goal(Goal) --> unr_goal(Goal, NGoal), co(NGoal).
unr_goal(A=B, fail) --> {\+(A=B)}, !.
unr_goal(A=B, A=B)  --> {var(A)}, {\+(\+(A=B))}, !.
unr_goal(A=B, B=A)  --> {var(B)}, {\+(\+(A=B))}, !.
unr_goal(A=B, A=B)  --> {nonvar(A), nonvar(B)}, !.
unr_goal(Goal, NGoal) --> {\+unify_p(Goal)}, !,
	unr_str(Goal, NGoal).
unr_sng(Sng, Sng) --> {single_word(Sng)}, !.
unr_sng(Mul, Var) --> {\+single_word(Mul)}, !, co(Var=Mul).
single_word(X) :- var(X), !.
single_word(X) :- atomic(X), !.
unr_str(Str, NStr) -->
	{Str=..[Name|Args]},
	unr_args(Args, NArgs),
	{NStr=..[Name|NArgs]}.
unr_args([], []) --> [].
unr_args([A|Args], [NA|NArgs]) --> unr_sng(A, NA), unr_args(Args, NArgs).
re_unr_strees(Ss, NSs) :-
	compile_option(compile), !,
	re_unr_strees_2(Ss, NSs).
re_unr_strees(Ss, Ss) :-
	\+compile_option(compile), !.
re_unr_strees_2([], []).
re_unr_strees_2([S|Ss], [NS|NSs]) :-
	re_unr_stree(S, NS),
	re_unr_strees_2(Ss, NSs).
re_unr_stree(stree(NaAr,   (Head:-Disj),Mode,OldHeads,DL,SD,AR),
	     stree(NaAr,(Head:-NewDisj),Mode,OldHeads,NDL,SD,AR)) :-
	cons(OldHeads),
	non_trivial(Mode), !,
	re_unr_disj(OldHeads, Head, Disj, NewDisj, Mode),
	re_unr_strees(DL, NDL).
re_unr_stree(stree(NaAr,HeadDisj,Mode,OldHeads,DL,SD,AR),
	     stree(NaAr,HeadDisj,Mode,OldHeads,NDL,SD,AR)) :- !,
	re_unr_strees(DL, NDL).
re_unr_stree(D, D) :- directive(D), !.
re_unr_disj([], _, fail, fail, _).
re_unr_disj([OH|OHs], Head, (Conj;Disj), (NewConj;NewDisj), Mode) :-
	copy_term((OH:-Conj), (COH:-CConj)), % 24.9
	unr_head(COH, Mode, Head, RepConj, true),
	replace_start_conj(RepConj, CConj, NewConj),
	re_unr_disj(OHs, Head, Disj, NewDisj, Mode).
non_trivial((_:-Formula)) :- \+Formula=true.
