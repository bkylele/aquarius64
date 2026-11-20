flatten_stree(stree(NaAr,(Head:- Disj),Modes,OH, DList,SD,AR),
	      stree(NaAr,(Head:-FDisj),(Head:-Formula),OH,FDList,SD,AR)) :- !,
	copy_term(Modes, (Head:-Formula)), % 24.9
	varset(Head, HVars),
	require(Head, RF),
	before(Head, BF),
	( mode_option(Head,_,_,_,_) -> AM=true; AM=fail ),
	flatten_disj(NaAr, Disj, FDisj, RF, BF, HVars, [], SD, AM, FDList, L),
	flatten_strees(DList, L).
flatten_stree(D, D) :- directive(D), !.
flatten_strees([], []).
flatten_strees([S|Strees], [FS|FStrees]) :-
	flatten_stree(S, FS),
	flatten_strees(Strees, FStrees).
flatten_disj(NaAr, (C;Cs), (NC;NCs), RF, BF, Bef, OutsideAft, SD, AM) -->
	{disj_inside(C)}, !,
	flatten(NaAr, C, NC, RF, BF, Bef, _, OutsideAft, SD, AM),
	flatten_disj(NaAr, Cs, NCs, RF, BF, Bef, OutsideAft, SD, AM).
flatten_disj(NaAr, (C;Cs), (C;NCs), RF, BF, Bef, OutsideAft, SD, AM) -->
	{\+disj_inside(C)}, !,
	flatten_disj(NaAr, Cs, NCs, RF, BF, Bef, OutsideAft, SD, AM).
flatten_disj(_NaAr, fail, fail, _, _, _, _, _, _) --> [].
disj_inside((A,_)) :- disj_inside(A), !.
disj_inside((_,B)) :- disj_inside(B), !.
disj_inside((_;_)).
flatten(NaAr, (D,Body), (Head,NewBody), RF, BF, Bef, NewAft, OutsideAft, SD,
	    AM) -->
	{strong_disj_p(D)}, !,
	{varset(D, VD)},
	{unionv(VD, Bef, NewBef)},
	{split_formula2(Bef, D, RF, BF, RF2)},
	{remove_vars(BF, BF2)},
	flatten(NaAr, Body, NewBody, RF2, BF2, NewBef, Aft, OutsideAft, SD,
	        AM),
	{unionv(VD, Aft, NewAft)},
	dummy_proc(NaAr, D, VD, RF, BF, Bef, Aft, Head, SD, AM).
flatten(NaAr, (D,Body), (D,NewBody), RF, BF, Bef, NewAft, OutsideAft, SD,
	    AM) -->
	{\+strong_disj_p(D)}, !,
	{varset(D, VD)},
	{unionv(VD, Bef, NewBef)},
	{after(D, DAfter)},
	{split_formula2(Bef, D, RF, BF, RF2)},
	{step_formula(D, Bef, BF, BF1)},
	{update_formula(DAfter, Bef, BF1, BF2)},
	flatten(NaAr, Body, NewBody, RF2, BF2, NewBef, Aft, OutsideAft, SD,
	        AM),
	{unionv(VD, Aft, NewAft)}.
flatten(_NaAr, true, true, _, _, _, OutsideAft, OutsideAft, _, _) --> [].
dummy_proc(NaAr, D, VD, RF, BF, Bef, Aft, Head, SD, AM, [Stree|Link], Link) :-
	flatten_disj(NaAr, D, ND, RF, BF, Bef, Aft, SD, AM, SL, []),
	unionv(Bef, Aft, Outside),
	intersectv(VD, Outside, DArgs),
	gensym("$fla_", NaAr, Name),
	Head=..[Name|DArgs],
	functor(Head,Name,Arity),
	flat_conj((RF,BF), Formula),
	trim_mode((Head:-Formula), HeadForm),
	copy_term(stree(Name/Arity,(Head:-ND),HeadForm,[],SL,_,_), Stree), % 24.9
	( AM=true ->
	    add_mode_option(dummy_mode(Head,RF,BF))
	;   true ).
split_formula2(SoFar, D, RF, BF, RF2) :-
	unionv_conj(RF, BF, AllF),
	split_formula(yes, SoFar, D, AllF, _, AllF2),
	intersectv_conj(AllF2, RF, RF2).
disj_exists((G,L)) :- (disj_p(G) -> true; disj_exists(L)).
