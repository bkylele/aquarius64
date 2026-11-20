selection_disj(Head, Disj, Modes, CaseDisj) :-
	copy_term(Modes, (Head:-Formula)), % 24.9
	varset(Head, HVars),
	subsume(Formula, Disj, SDisj),
	selection_3(SDisj, Head, [], HVars, Formula, CaseDisj), !.
	
selection(Source, Head, PrevKeys, PrevVars, Formula, Code) :-
	simplify(Source, SimpSource),
	selection_3(SimpSource, Head, PrevKeys, PrevVars, Formula, Code), !.
selection_3(Disj, Head, PrevKeys, PrevVars, Formula, Code) :-
	length_disj(Disj, N), N>1,
	find_testset(Disj, Head, PrevKeys, PrevVars, Formula, Tests, TestSets),
	pick_testset(TestSets, Tests, TestSet),
	!,
	thin_testset(TestSet, ThinTestSet),
	code_testset(ThinTestSet, Head, PrevKeys, PrevVars, Formula, Disj,Code),
	!.
selection_3(Disj, _, _PrevKeys, _PrevVars, _Formula, Disj).
find_testset(Disj, Head, PrevKeys, PrevVars, Formula, UnorderTests, TestSets) :-
	unbound_set(Formula, US),
	pred_gather(Disj, Head, PrevKeys, PrevVars, US, Formula, 1,
		    UnorderTests, []),
	keysort(UnorderTests, Ordered),
	part_testset(Ordered, TestSets).
pred_gather((Conj;Disj), Head, PrevKeys, PrevVars, US, Formula, Nc) --> !,
	{flat_conj(Conj, Flat)},
	clause_gather(Flat, Head, Conj, PrevKeys, PrevVars, US, Formula,Nc,1,_),
	{Nc1 is Nc+1},
	pred_gather(Disj, Head, PrevKeys, PrevVars, US, Formula, Nc1).
pred_gather(Conj, Head, PrevKeys, PrevVars, US, Formula, Nc) -->
	{flat_conj(Conj, Flat)},
	clause_gather(Flat, Head, Conj, PrevKeys, PrevVars, US, Formula,Nc,1,_).
clause_gather(true, _, _, _, _, _, _, _, Nb, Nb) --> [].
clause_gather((Goal,_Body), _, _, _, _, _, _, _, Nb, Ob) -->
	{cut_p(Goal)}, !, {Nb=Ob}.
clause_gather((Goal,Body), Head, Cl, PrevKeys, PrevVars, US, Form, Nc,Nb,Ob) -->
	one_clause_gather(Goal, Head, Cl, PrevKeys, PrevVars, US,Form,Nc,Nb,Mb),
	!,
	clause_gather(Body, Head, Cl, PrevKeys, PrevVars, US, Form, Nc, Mb, Ob).
clause_gather((_,Body), Head, Cl, PrevKeys, PrevVars, US, Form, Nc, Nb, Ob) -->
	{Mb is Nb+1},
	clause_gather(Body, Head, Cl, PrevKeys, PrevVars, US, Form, Nc, Mb, Ob).
one_clause_gather(Goal, Head, Cl, PrevKeys, PrevVars, US, Form, Nc, Nb, Ob) -->
	{Ob is Nb+1},
	{bagof(key(Name,Ident)-val(Goal,Test,Nc,Nb,Direc,_),
	       valid_testset(Goal, Head, Form, Name, Ident, Direc, Test,
			     PrevKeys, PrevVars, US),
	       Bag)}, !,
	{make_correct(Goal, Cl, Bag)},
	difflist(Bag).
valid_testset(Goal, Head, Form, Name, Ident, Direc, Test,
	      PrevKeys, PrevVars, US) :-
	internal_testset(Goal,Form,Name,Ident,Direc,T),
	logical_simplify(T, Test),
	relational_check(Goal,Form,Name),
	\+memberv(key(Name,Ident),PrevKeys),
	\+implies(Form,Test),
	survive_form(Test, Form),
	varset(Goal,Vs), subsetv(Vs,PrevVars),
	varset(Ident,Is), disjointv(Is,US).
internal_testset(Goal, Formula, Name, Ident, Direc, Test) :-
	bindbag(Goal, Formula, []),
	testset(Goal, Test, Formula, Name, Ident, Direc).
internal_testset(A=B, Formula, equal, v(A,B), true, '$equal'(A,B)) :-
	implies(Formula, (atomic(A),atomic(B))), !.
internal_testset(Goal, Formula, Name, Ident, Direc, Test) :-
	\+unify_p(Goal),
	bindbag(Goal, Formula, []),
	testset(Goal, Test, Formula, Name, Ident, Direc).
relational_check(Goal, _Formula, _Name) :-
	\+relational_test(Goal, _X, _Y), !.
relational_check(Goal, _Formula, Name) :-
	relational_test(Goal, _X, _Y),
	relational_testset(Name), !.
relational_check(Goal, Formula, Name) :-
	relational_test(Goal, X, Y),
	\+relational_testset(Name),
	logical_simplify((integer(X),integer(Y)), Ints),
	implies(Formula, Ints), !.
make_correct(G, Cl, [_-val(G,_,_,_,_,Cl)|Bag]) :- !, make_correct(G, Cl, Bag).
make_correct(_, _, []).
part_testset(List, [Key-[Val|C]|TestSets]) :-
	List=[Key-Val|Rest], !,
	one_testset(Key, Val, Rest, C, NewList),
	part_testset(NewList, TestSets).
part_testset([], []).
one_testset(Key, Val, [K-V|List], TestSet, NewList) :-
	Key==K, Val==V, !,
	one_testset(Key, V, List, TestSet, NewList).
one_testset(Key, Val, [K-V|List], [V|TestSet], NewList) :-
	Key==K, Val\==V, !,
	one_testset(Key, V, List, TestSet, NewList).
one_testset(Key, _Val, [K-V|List], [], [K-V|List]) :-
	Key\==K, !.
one_testset(_, _, [], [], []).
pick_testset(TestSets, Tests, KCBest) :-
	first_test(Tests, FK-FV),
	rel_flag(FK, Flag),
	pick_eq(none-[], 0, TestSets, KCBest, GBest, Flag),
	GBest>0, !.
pick_eq(KC, G, [K2-C2|TestSets], KCBest, GBest, Flag) :- !,
	((rel_flag(K2, F), F=Flag,
	  goodness_testset(K2,C2,Goodness), Goodness>G)
	-> pick_eq(K2-C2,Goodness,TestSets, KCBest, GBest, Flag)
	 ; pick_eq(KC, G, TestSets, KCBest, GBest, Flag)
	).
pick_eq(KC, G, [], KC, G, _).
first_test(Tests, First) :-
	Tests=[T|Ts],
	T=_-val(_,_,Nc,Nb,_,_),
	first_test(Ts, Nc, Nb, T, First).
first_test([], _, _, InT, InT).
first_test([T|Ts], Ic, Ib, _InT, OutT) :-
	T=_-val(_,_,Nc,Nb,_,_),
	(Nc<Ic; Nc=:=Ic, Nb<Ib), !,
	first_test(Ts, Nc, Nb, T, OutT).
first_test([_T|Ts], Ic, Ib, InT, OutT) :-
	first_test(Ts, Ic, Ib, InT, OutT).
rel_flag(key(Name,_), yes) :-   relational_testset(Name), !.
rel_flag(key(Name,_),  no) :- \+relational_testset(Name), !.
thin_testset(Key-TestSet, Key-Thin) :-
	show_tests(TestSet, ShowTs),
	keysort(ShowTs, SortTs),
	make_thin(SortTs, Thin), !. % Remove duplicate tests.
show_clnum([], []).
show_clnum([val(A,T,B,C,D,E)|Ts], [B-val(A,T,B,C,D,E)|Ks]) :-
	show_clnum(Ts, Ks).
show_tests([], []).
show_tests([val(A,T,B,C,D,E)|Ts], [[D|T]-val(A,T,B,C,D,E)|Ks]):-
	show_tests(Ts, Ks).
make_thin([T|Ts], Thin) :- make_thin(T, Ts, Thin).
make_thin(_K-V, [], [V]).
make_thin(K1-_, [K2-V2|Ts],      Thin) :-  K1==K2,!,make_thin(K2-V2, Ts, Thin).
make_thin(K1-V1, [K2-V2|Ts], [V1|Thin]) :- K1\==K2,!,make_thin(K2-V2, Ts, Thin).
code_testset(Key-TestSet, Head, PrevKeys, HVars, Formula, Disj,
	     '$case'(Name,Ident,Code)) :-
	Key=key(Name,Ident),
	get_clause_nums(TestSet, Nums, []),
	sort(Nums, SNums),
	extract_else_disj(SNums, 1, Disj, EDisj, EList),
	full_testset(Name, Ident, TestSet, NewTestSet),
	( Name=var ->
	  ElseDisj = Disj
	; ElseDisj = EDisj
	),
	code_testset(NewTestSet, Head, [Key|PrevKeys], HVars, Formula, [],
		     EList, EDisj, ElseDisj, Code).
code_testset([val(_,Test,Nc,_,Direc,Cl)|TestSet],
	     Head, PK, HV, F, BVars, EList, EDisj, Else,
	     ('$test'(Direc,Preamble,Test,BTVars,Code);Case)) :-
	needset(Test, HV, TVars),
	bindset(Test, F, BTVars),
	restore_block(TVars, BVars, Preamble, T),
	save_block(BTVars, T, true),
	unionv(BVars, BTVars, BVars2),
	merge_disj_list(EList, Nc, EDisj, Cl, MDisj),
	subsume(Test, MDisj, SDisj),
	else(Test, Else, NewElse),
	( fail  ->
	  Code=SDisj
	; unionv(TVars, HV, PrevVars),
	  logical_subsume(Test, F, SF),
	  logical_simplify((Test,SF), NewF),
          selection(SDisj, Head, PK, PrevVars, NewF, Code)
	),
	code_testset(TestSet, Head, PK, HV, F, BVars2, EList, EDisj, NewElse,
		     Case),!.
code_testset([], Head, PK, HV, F, BVars, _EList, _EDisj, Else,
             '$else'(Preamble,BVars,Code)) :-
	restore_block(BVars, BVars, Preamble, true),
	selection(Else, Head, PK, HV, F, Code).
get_clause_nums([]) --> [].
get_clause_nums([val(_,_,Nc,_,_,_)|TS]) --> [Nc], get_clause_nums(TS).
extract_else_disj([N|Nums], I, (Conj;Disj), (Conj;EDisj), [I|EList]) :-
	I<N, !,
	I1 is I+1,
	extract_else_disj([N|Nums], I1, Disj, EDisj, EList).
extract_else_disj([I|Nums], I, (_;Disj), EDisj, EList) :- !,
	I1 is I+1,
	extract_else_disj(Nums, I1, Disj, EDisj, EList).
extract_else_disj([I],      I,        _,  fail, []).
extract_else_disj([], I, Disj, Disj, EList) :-
	number_disj(Disj, I, EList).
number_disj(fail, _, []) :- !.
number_disj((_;Disj), I, [I|List]) :- !, I1 is I+1, number_disj(Disj, I1, List).
number_disj(_, I, [I]).
merge_disj_list(_, none, EDisj, _, EDisj) :- !.
merge_disj_list([I|EList], Nc, (Conj;EDisj), Cl, (Conj;MDisj)) :-
	I<Nc, !,
	merge_disj_list(EList, Nc, EDisj, Cl, MDisj).
merge_disj_list(_, _, EDisj, Cl, (Cl;EDisj)).
needset(Test, HVars, TVars) :- varset(Test, TV), intersectv(HVars, TV, TVars).
save_block([BT|BTs]) --> co(save(BT)), save_block(BTs).
save_block([]) --> [].
restore_block([T|Ts], [B|Bs]) --> {T@<B}, restore_block(Ts, [B|Bs]).
restore_block([T|Ts], [B|Bs]) --> {T==B}, co(restore(T)), restore_block(Ts, Bs).
restore_block([T|Ts], [B|Bs]) --> {T@>B}, restore_block([T|Ts], Bs).
restore_block(_, []) --> [].
restore_block([], _) --> [].
