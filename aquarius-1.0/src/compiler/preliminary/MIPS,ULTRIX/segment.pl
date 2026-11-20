segment_disj(Head, Disj, SegDisj, Modes) -->
	{Modes=(Head:-Formula)},
	{varset(Head, HVar)},
	create_bodies(Disj, SDisj, LinkHeads, TVars, BVars, HVar, Formula),
	{create_heads(LinkHeads, Head, HVar, TVars, BVars)},
	{standard_disj(SDisj, SegDisj)}.
create_heads([], _, _, [], []).
create_heads([LH|LinkHeads], Head, HV, [TV|TVars], [BV|BVars]) :-
	intersectv(TV, BV, AllExtraArgs),
	diffv(AllExtraArgs, HV, ExtraArgs),
	unionv(TV, HV, AllV),
	intersectv(AllV, BV, CommonV),
	new_head(CommonV, "$b_", Head, ExtraArgs, LH),
	create_heads(LinkHeads, Head, HV, TVars, BVars).
new_head(CommonV, Prefix, Head, ExtraArgs, NewHead) :-
	cons(CommonV), !,
	new_head(Prefix, Head, ExtraArgs, NewHead).
new_head(CommonV, Prefix, Head, _ExtraArgs, NewHead) :-
	nil(CommonV), !,
	functor(Head, Name, Arity),
	gensym(Prefix, Name/Arity, NewHead).
create_bodies(fail, fail, [], [], [], _, _, Link, Link) :- !.
create_bodies((D;Disj), (SD;SegDisj), LHs, TVs, BVs, HVar, InF, Bs, Link) :-
	segment_test(D, SBody, Tests, HVar, InF),
	(  length_test_user(SBody, Nt, Nu),
	   Su = 1, St = 2,
	   Nu=<Su, Nt=<St
	-> flat_conj((Tests,SBody), SD),
	   Bs=Bs2,
	   LHs=LHs2,
	   TVs=TVs2,
	   BVs=BVs2
	 ; flat_conj(SBody, FBody),
	   varset(Tests, TV),
	   varset(FBody, BV),
	   SD=(Tests,'$body'((LH:-FBody),BV,Entries)),
	   Bs=[body((LH:-FBody),Entries)|Bs2],
	   LHs=[LH|LHs2],
	   TVs=[TV|TVs2],
	   BVs=[BV|BVs2]
	),
	create_bodies(Disj, SegDisj, LHs2, TVs2, BVs2, HVar, InF, Bs2, Link).
acc_info(uninit, T, Out, In, (Out=(T,In)), _, _).
acc_info(test, T, Out, In, (Out=(T,In))).
acc_info(var, T, Out, In, (Out=(T,In))).
acc_info(testvars, X, In, Out, includev(X,In,Out)).
acc_info(form, F, InF, OutF, update_formula(F,InF,OutF)).
acc_info(sf, Vs, In, Out, unionv(Vs,In,Out)).
pred_info(segment_1, 2, [test,var,uninit,testvars,sf,form]).
pred_info(add_name_arity, 1, [test,form]).
st(InBody, Head, InF) :-
	varset(Head, HVar),
	segment_test(InBody, OutB, Ts, HVar, InF),
	wn(Ts),
	wn(OutB).
segment_test(InBody, OutBody, Ts, HVar, InF) :-
	Te=true, 
	OutBody=Vs, Ve=Us, Ue=Rest,
	segment_1(InBody, Rest, Ts,Te, Vs,Ve, Us,Ue, [], _, HVar, _, InF, _).
segment_1(true, true) -->> !.
segment_1(B, Rest) -->> {next_goal(B, Goal, Body), split_unify(Goal, X, Term)},
	{var(X),atomic(Term)},
	F/form, {implies(F, nonvar(X))}, !,
	['$name_arity'(X,Term,0)]:test,
	['$name_arity'(X,Term,0)]:form,
	segment_1(Body, Rest).
segment_1(B, Rest) -->> {next_goal(B, Goal, Body), test(Goal)},
	{\+standard_order(Goal)},
	{varset(Goal, Vs)},
	TV/testvars,
	{intersectv(Vs, TV, [])},
	SF/sf,
	{subsetv(Vs, SF)},
	F/form,
	{bindset(Goal, F, [])}, !,
	add_name_arity(Goal),
	[Goal]:test,
	[Goal]:form,
	segment_1(Body, Rest).
segment_1(B, Rest) -->> {next_goal(B, Goal, Body), split_unify(Goal, X, Term)},
	{var(X),compound(Term)},
	F/form, {implies(F, nonvar(X))},
	SF/sf, {varset(Term, Vs)}, {intersectv(Vs, SF, [])}, !,
	{functor(Term,Na,Ar)},
	['$name_arity'(X,Na,Ar)]:test,
	[Goal]:test,
	insert(InF, MidF):form, {update_formula(Goal, SF, InF, MidF)},
	[[X],Vs]:sf,
	segment_1(Body, Rest).
segment_1(B,    B) -->> {next_goal(B, Goal, _Body),
	split_unify(Goal, X, Term)},
	{var(X),compound(Term)},
	F/form, {implies(F, nonvar(X))}, !,
	{functor(Term,Na,Ar)},
	['$name_arity'(X,Na,Ar)]:test,
	['$name_arity'(X,Na,Ar)]:form.
segment_1(B, Rest) -->> {next_goal(B, Goal, Body),
	split_unify(Goal, X, _Term)},
	{var(X)},
	F/form, {implies(F, var(X))}, !,
	[Goal]:var,
	[X]:testvars,
	segment_1(Body, Rest).
segment_1(B, Rest) -->> {next_goal(B, Goal, Body),
	split_unify(Goal, X, _Term)},
	{var(X)},
	F/form, {implies(F, uninit(any,X))}, !,
	[Goal]:uninit,
	[X]:testvars,
	segment_1(Body, Rest).
segment_1(Rest, Rest) -->> !.
next_goal((Goal,Body), Goal, Body) :- !.
next_goal(Goal, Goal, true).
add_name_arity(Goal) -->>
	{split_unify(Goal, X, Term)},
	{var(X), nonvar(Term)},
	Form/form, {implies(Form, nonvar(X))}, !,
	{functor(Term, Na, Ar)},
	['$name_arity'(X,Na,Ar)]:test,
	['$name_arity'(X,Na,Ar)]:form.
add_name_arity(_Goal) -->> [].
segment_all_disj(Disj, Head, Form, TestDisj, BodyList, GoodVars) :-
	varset(Head, HVs),
	unbound_set(Form, UVs),
	segment_all_disj(Disj, Head, HVs, UVs, TestDisj, VBag, [], BodyList),
	sort(VBag, VSet),
	intersectv(VSet, HVs, GoodVars).
segment_all_disj(fail, _, _, _, fail, Link, Link, []).
segment_all_disj((D;Disj), H, HVs, UVs, (T;TDisj), Vs, Link, BodyList) :-
        segment_all_conj(D, Tests, Body, UVs, Vs, Mid),
	varset(Tests, TVs),
	(  length_test_user(Body, Nt, Nu),
	   Nu =< 1, Nt =< 2
	-> T = (Tests,Body),
	   BodyList = NewList
	;  varset(Body, BVs),
	   intersectv(TVs, BVs, X),
	   diffv(X, HVs, ExtraArgs),
           new_head("$s_", H, ExtraArgs, LH),
           T = (Tests,'$body'((LH:-Body),BVs,Entries)),
           BodyList = [body((LH:-Body),Entries)|NewList]
	),
        segment_all_disj(Disj, H, HVs, UVs, TDisj, Mid, Link, NewList).
 
segment_all_conj(true, true, true, _UVs) --> !.
segment_all_conj((T,B), (T,Ts), Body, UVs) --> {T=(X=Y)},
	{filter_vars([X,Y], UBag)},
	{sort(UBag, USet)},
	{disjointv(USet, UVs)}, !,
	insert(USet),
        segment_all_conj(B, Ts, Body, UVs).
segment_all_conj((T,B), (T,Ts), Body, UVs) --> {test(T)}, !,
        segment_all_conj(B, Ts, Body, UVs).
segment_all_conj((T,B), true, (T,B), _UVs) --> {\+test(T)}, !.
