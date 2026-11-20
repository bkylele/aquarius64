pass_info(pred).
pass_info(dup).
acc_info(gnd,    T, In, Out, set_command(T,In,Out), [],  _).
acc_info(nonvar, T, In, Out, set_command(T,In,Out), [],  _).
acc_info(uninit, T, In, Out, set_command(T,In,Out), [],  _).
acc_info(rderef, T, In, Out, set_command(T,In,Out), [],  _).
acc_info(sf,     S, In, Out, unionv(S,In,Out),      [],  _).
acc_info(uni,    U, Out, In, Out=[U|In],             _, []).
acc_info(set,    T, In, Out, set_command(T,In,Out), [],  _).
acc_info(count,  I, In, Out, (Out is In+I)).
acc_info(change, I, In, Out, set_command(I, In, Out)).
acc_info(occurs, T, In, Out, table_command(T,In,Out)).
acc_info(entry,  T, In, Out, table_command(T,In,Out)).
acc_info(exit,   T, In, Out, table_command(T,In,Out)).
acc_info(defs,   T, In, Out, table_command(T,In,Out)).
acc_info(spec,   T, In, Out, table_command(T,In,Out)).
acc_info(uregs,  T, In, Out, table_command(T,In,Out)).
acc_info(fast,   T, In, Out, table_command(T,In,Out)).
acc_info(preds,  P, Out, In, Out=[P|In]).
pred_info(    init_strees, 1, [entry,exit,defs,occurs]).
pred_info(      init_disj, 1, [entry,exit,defs,occurs,pred]).
pred_info(      init_conj, 1, [entry,exit,defs,occurs,pred]).
pred_info(      init_goal, 1, [entry,exit,defs,occurs,pred]).
pred_info(     entry_init, 1, [entry]).
pred_info( entry_init_one, 1, [entry]).
pred_info(analyze_closure, 1, [entry,exit,defs,spec,occurs]).
pred_info(     trav_preds, 1, [entry,exit,defs,spec,change]).
pred_info(      trav_pred, 4,
	  [entry,exit,defs,spec,change,gnd,nonvar,uninit,rderef,sf]).
pred_info(      trav_disj, 8,
	  [entry,exit,defs,spec,change,gnd,nonvar,uninit,rderef,sf]).
pred_info(      trav_conj, 5,
	  [entry,exit,defs,spec,change,gnd,nonvar,uninit,rderef,sf,uni,dup]).
pred_info(      trav_goal, 6,
	  [entry,exit,defs,spec,change,gnd,nonvar,uninit,rderef,sf,uni,dup]).
pred_info(      trav_call, 6,
	  [entry,exit,defs,spec,change,gnd,nonvar,uninit,rderef,sf]).
pred_info(       trav_def, 7,
	  [entry,exit,defs,spec,change,gnd,nonvar,uninit,rderef,sf]).
pred_info(    update_entry, 3, [entry,   change,gnd,nonvar,uninit,rderef,sf]).
pred_info(    update_entry, 4, [entry,   change]).
pred_info(     update_exit, 1, [exit,    change,gnd,nonvar,rderef,sf]).
pred_info(     update_exit, 3, [exit,    change]).
pred_info(     trav_goal_n, 2, [nonvar]).
pred_info(        trav_non, 2, [nonvar]).
pred_info(     trav_goal_u, 3, [gnd,       uninit,rderef,sf,dup]).
pred_info(       trav_unif, 4, [gnd,       uninit,rderef,sf,dup]).
pred_info(     trav_goal_d, 4, [gnd,nonvar,uninit,rderef,sf]).
pred_info(       trav_drf1, 4, [gnd,nonvar,uninit,rderef,sf]).
pred_info(       trav_drf2, 5, [gnd,       uninit,rderef,sf]).
pred_info(        new_dref, 3, [gnd,nonvar,uninit,rderef,sf]).
pred_info(        add_dref, 1, [           uninit,rderef,sf]).
pred_info(     new_drf_gnd, 4, [gnd,nonvar,uninit,rderef,sf]).
pred_info(     new_drf_set, 2, [gnd,       uninit,rderef,sf]).
pred_info(     new_drf_set, 6, [                  rderef   ]).
pred_info(       calc_exit, 2, [gnd,nonvar,       rderef   ]).
pred_info(      calc_entry, 2, [gnd,nonvar,uninit,rderef,sf]).
pred_info(  back_propagate, 1, [gnd,nonvar,       rderef   ]).
pred_info(  back_prop_g_cl, 1, [gnd]).
pred_info(  back_prop_g_cl, 2, [gnd]).
pred_info(     back_prop_g, 2, [gnd,count]).
pred_info(  back_prop_d_cl, 1, [rderef]).
pred_info(  back_prop_d_cl, 2, [rderef]).
pred_info(     back_prop_d, 2, [rderef,count]).
pred_info(  back_prop_n_cl, 1, [nonvar]).
pred_info(  back_prop_n_cl, 2, [nonvar]).
pred_info(     back_prop_n, 2, [nonvar,count]).
pred_info(        make_uni, 3, [uninit,sf,uni,dup]).
pred_info(  dref_prop_flag, 2, [uninit,sf,uni,dup]).
pred_info(       new_preds, 1, [occurs,change]).
pred_info(        new_sets, 2, [gnd,nonvar,uninit,rderef,sf]).
pred_info(       save_sets, 1, [gnd,nonvar,uninit,rderef,sf]).
pred_info(    restore_sets, 1, [gnd,nonvar,uninit,rderef,sf]).
pred_info(       spec_goal, 5, [gnd,nonvar,uninit,rderef,sf,spec]).
pred_info(      spec_goal2, 6, [gnd,nonvar,uninit,rderef,sf,spec]).
pred_info(     spec_update, 7, [gnd,nonvar,uninit,rderef,sf,spec]).
pred_info(    convert_closure, 1, [defs,occurs,fast,uregs]).
pred_info(         conv_preds, 1, [defs,       fast,uregs,change]).
pred_info(   calc_convert_set, 3, [defs,       fast,uregs,change,set]).
pred_info(     last_goal_ureg, 3, [defs,       fast,uregs,change,set]).
pred_info(   update_fast_goal, 3, [defs,       fast,uregs,change]).
pred_info(        update_ureg, 3,                  [uregs,change]).
pred_info(init_convert_strees, 1, [entry,preds,fast,uregs]).
pred_info(         enter_fast, 2, [fast]).
create_mode_strees(Ss, ASs, Entry, Exit, UReg) :-
	create_mode_strees(Ss, ASs, Entry, Exit, UReg, top).
create_mode_strees([], [], _, _, _, _) :- !.
create_mode_strees([S|Ss], [AS|ASs], Entry, Exit, UReg, F) :-
	create_mode_stree(S, AS, Entry, Exit, UReg, F),
	create_mode_strees(Ss, ASs, Entry, Exit, UReg, F).
create_mode_stree(stree(NaAr,HD,(H:-OldF),OH,DList,SD,AR),
		  stree(NaAr,HD,(H:-NewF),OH,ADList,SD,AR),
		  Entry,Exit,UReg,F):- !,
	lattice_modes_table(NaAr, Entry, H, Flow),
	lattice_modes_table(NaAr, Exit, H, ExFlow),
	new_formula(H, Flow, ExFlow, HD, UReg, NewReq, NewBef, NewAft),
	add_mode_option(analyze_mode(H,NewReq,NewBef,NewAft)),
	flat_conj((NewReq,NewBef), NewF),
	write_mode(F, H),
	create_mode_strees(DList, ADList, Entry, Exit, UReg, nontop).
create_mode_stree(D, D, _, _, _, _) :- directive(D).
new_formula(H, Flow, ExFlow, HD, UReg, NewReq, NewBef, NewAft) :-
	require(H, OldReq),
	before(H, OldBef),
	split_unbound(OldReq, OldU, OldReq2),
	combine_formula(OldU, OldBef, OldBef2),
	update_mode(Flow, OldBef2, H, OldBef3),
	squeeze_conj(OldBef3, OldBef4),
	convert_uninit(HD, UReg, OldBef4, OldBef5),
	split_uninit(OldBef5, NewU, NewBef),
	logical_subsume(Flow, OldReq2, OldReq3),
	combine_formula(NewU, OldReq3, NewReq),
	after(H, OldAft),
	update_mode(ExFlow, OldAft, H, OldAft2),
	squeeze_conj(OldAft2, NewAft).
update_mode(   _, fail, _, fail) :- !.
update_mode(fail,    _, _, fail) :- !.
update_mode(NewF, true, _, NewF) :- !.
update_mode(true, OldF, _, OldF) :- !. 
update_mode((Goal,Conj), OldF, Head, NewF) :- !,  
	update_one(Goal, OldF, Head, MidF), 
	update_mode(Conj, MidF, Head, NewF). 
 
update_one(fail, _, _, fail) :- !.
update_one(ground(X), OldF, Head, NewF) :- implies(OldF, unbound(X)), !,
	incorrect_mode(X, Head, ground(X), OldF, NewF).
update_one(nonvar(X), OldF, Head, NewF) :- implies(OldF, unbound(X)), !,
	incorrect_mode(X, Head, nonvar(X), OldF, NewF).
update_one(uninit(X), OldF, Head, NewF) :- implies(OldF, nonvar(X)), !,
	incorrect_mode(X, Head, uninit(X), OldF, NewF).
update_one(uninit_reg(X), OldF, Head, NewF) :- implies(OldF, nonvar(X)), !,
	incorrect_mode(X, Head, uninit_reg(X), OldF, NewF).
update_one(ground(X), OldF, _, OldF) :- pred_exists(ground(X), OldF), !.
update_one(nonvar(X), OldF, _, OldF) :- pred_exists(nonvar(X), OldF), !.
update_one(uninit(X), OldF, _, OldF) :- pred_exists(uninit(X), OldF), !.
update_one(uninit_reg(X), OldF, _, OldF) :- pred_exists(uninit_reg(X), OldF), !.
update_one(rderef(X), OldF, _, OldF) :- pred_exists(rderef(X), OldF), !.
update_one(uninit(X), OldF, Head, NewF) :- pred_exists(var(X), OldF), !,
	NewF = (uninit(X),MidF),
	split_from_formula(X, OldF, MidF, BadF),
	squeeze_conj(BadF, SquF),
	warning(Head, ['Mode ',SquF,' of ',Head,' replaced by ',uninit(X)]).
update_one(uninit_reg(X), OldF, Head, NewF) :- pred_exists(var(X), OldF), !,
	NewF = (uninit_reg(X),MidF),
	split_from_formula(X, OldF, MidF, BadF),
	squeeze_conj(BadF, SquF),
	warning(Head, ['Mode ',SquF,' of ',Head,' replaced by ',uninit_reg(X)]).
update_one(ground(X), OldF, _, (ground(X),OldF)) :- !.
update_one(nonvar(X), OldF, _, (nonvar(X),OldF)) :- !.
update_one(uninit(X), OldF, _, (uninit(X),OldF)) :- !.
update_one(uninit_reg(X), OldF, _, (uninit_reg(X),OldF)) :- !.
update_one(rderef(X), OldF, _, (rderef(X),OldF)) :- !.
 
incorrect_mode(X, Head, GoodF, OldF, (GoodF,MidF)) :-
	split_from_formula(X, OldF, MidF, BadF),
	squeeze_conj(BadF, SquF),
	warning(Head, ['Mode ',SquF,' of ',Head,' is incorrect.',nl,
		       'Compilation continued with corrected mode ',GoodF]).
write_mode(top, Head) :- \+compile_option(compile), !,
	require(Head, R), before(Head, B), after(Head, A), survive(Head, S),
	w(':- '),q_inst_writeq(mode(Head,R,B,A,S)),wn('.'). % 24.9
write_mode(_, Head) :- \+compile_option(compile), !,
	require(Head, R), before(Head, B), after(Head, A), survive(Head, S),
	w('%  '),q_inst_writeq(mode(Head,R,B,A,S)),nl. % 24.9
write_mode(_, Head) :- compile_option(compile), !,
	require(Head, R), before(Head, B), after(Head, A), survive(Head, S),
	w('% '),q_inst_writeq(mode(Head,R,B,A,S)),nl. % 24.9
convert_uninit((Head:-Disj), URegTable, InF, OutF) :-
	compile_option(analyze_uninit_reg), !,
	functor(Head, Na, Ar),
	get(URegTable, Na/Ar, ConvSet),
	convert_form(InF, OutF, ConvSet).
convert_uninit(_, _, InF, InF).
convert_form((A,B), (CA,CB), ConvSet) :- !,
	convert_form(A, CA, ConvSet),
	convert_form(B, CB, ConvSet).
convert_form(uninit(X),     uninit_reg(X), ConvSet) :- inv(X, ConvSet), !.
convert_form(uninit_mem(X), uninit_reg(X), ConvSet) :- inv(X, ConvSet), !.
convert_form(T, T, _).
convert_uninit_strees(Strees, Entry, Defs, Occurs, OutUReg) :-
	compile_option(analyze_uninit_reg), !,
	init_convert(Strees, Entry, Preds, Fast, InUReg),
	convert_closure(Preds, Defs, _, Occurs, _, Fast, _, InUReg, OutUReg).
convert_uninit_strees(Strees, _, _, _, OutUReg) :-
	seal(OutUReg).
convert_closure([]) -->> [].
convert_closure(PropPreds) -->> {cons(PropPreds)}, !,
	conv_preds(PropPreds):change([],ChgSet),
	{length(ChgSet, N)},
	{comment(['Uninit(reg) conversion pass--changed ',N,' predicates.'])},
	new_preds(ChgSet):change([],NewPreds),
	convert_closure(NewPreds).
conv_preds([]) -->> [].
conv_preds([NaAr|Preds]) -->>
	[fget(NaAr,UReg)]:uregs,
	[fget(NaAr,(Head:-Disj))]:defs,
	calc_convert_set(Disj, Head, NaAr):set(UReg, NewUReg),
	update_ureg(NaAr, UReg, NewUReg),
	conv_preds(Preds).
calc_convert_set(fail, _, _) -->> !.
calc_convert_set((Conj;Disj), Head, NaAr) -->>
	S/set, {cons(S)},
	{split_conj_begin_end(Conj, Begin, End)},
	{last_conj(End, Goal)},
	!,
	{varset(Begin, BVars)},
	[sub_set(BVars)]:set,
	{term_dupset(End, EDups)},
	[sub_set(EDups)]:set,
	last_goal_ureg(Goal, Head, NaAr),
	update_fast_goal(Goal, Head, NaAr),
	calc_convert_set(Disj, Head, NaAr).
calc_convert_set((_;_), _, _) -->> [].
last_goal_ureg(Goal,    _,    _) -->> {survive(Goal)}, !.
last_goal_ureg(Goal, Head, _/Ar) -->>
	S/set, {cons(S)},
	{functor(Goal, N, A)},
	[fget(N/A,UR)]:uregs,
	[fget(N/A,(G:-_))]:defs,
	!,
	{map_args(G, UR, Goal, URSet)},
	intersectv(URSet):set,
	{min_integer(A, Ar, Min)},
	match_corresponding_args(1, Min, Head, Goal):set,
	true.
last_goal_ureg(_, _, _) -->> insert(_,[]):set.
update_fast_goal(Goal, Head, _/Ar) -->>
	{\+survive(Goal)},
	{functor(Goal, N, A)},
	[fget(N/A,_)]:fast,
	[fget(N/A,UR)]:uregs,
	[fget(N/A,(G:-_))]:defs,
	!,
	{map_args(G, UR, Goal, URSet)},
	{min_integer(A, Ar, Min)},
	{match_corresponding_args(1, Min, Head, Goal, URSet, NewURSet)},
	{map_args(Goal, NewURSet, G, NUR)},
	update_ureg(N/A, UR, NUR).
update_fast_goal(_, _, _) -->> [].
match_corresponding_args(N, M, Head, Goal, InSet, OutSet) :- % 24.9
	match_corresponding_args_loop(N, M, Head, Goal, InSet, OutBag),
	sort(OutBag, OutSet).
match_corresponding_args_loop(N, M, _, _, _, []) :- N>M, !.
match_corresponding_args_loop(N, M, Head, Goal, Set, Out) :- N=<M,
	arg(N, Head, X), inv(X, Set),
	arg(N, Goal, Y), X==Y,
	!,
	Out = [X|Next],
	N1 is N+1,
	match_corresponding_args_loop(N1, M, Head, Goal, Set, Next).
match_corresponding_args_loop(N, M, Head, Goal, Set, Out) :- N=<M,
	N1 is N+1,
	match_corresponding_args_loop(N1, M, Head, Goal, Set, Out).
split_conj_begin_end(true, true, true).
split_conj_begin_end((Goal,Conj), true, (Goal,Conj)) :- all_survive(Conj), !.
split_conj_begin_end((Goal,Conj), (Goal,Begin), End) :-
	split_conj_begin_end(Conj, Begin, End).
all_survive(true).
all_survive((Goal,Conj)) :- survive(Goal), all_survive(Conj).
update_ureg(NaAr, UReg, NewUReg) -->> {UReg\==NewUReg}, !,
	[set(NaAr,NewUReg)]:uregs,
	[add(exit(NaAr))]:change.
update_ureg(_, _, _) -->> [].
init_convert(Strees, Entry, Preds, Fast, URegTable) :-
	init_convert_strees(Strees, Entry, _, Preds, [], _, Fast, _, URegTable),
	seal(Fast),
	seal(URegTable).
init_convert_strees([]) -->> [].
init_convert_strees([S|Ss]) -->>
        {S=stree(NaAr,(Head:-Disj),_,_,DList,_,_)}, !,
	[NaAr]:preds,
	enter_fast(NaAr, Disj),
	[fget(NaAr,Entry)]:entry,
	{get_argvars(uninit, Head, Entry, UReg)},
	[get(NaAr,X)]:uregs,
	{enter_ureg(X, UReg)},
        init_convert_strees(DList),
        init_convert_strees(Ss).
init_convert_strees([D|Ss]) -->>
        {directive(D)}, !,
        init_convert_strees(Ss).
enter_fast(NaAr, Disj) -->> {fast_routine(Disj)}, !, [get(NaAr,dummy)]:fast.
enter_fast(_, _) -->> [].
enter_ureg(X, UReg) :- var(X), !, X=UReg.
enter_ureg(X, _) :- nonvar(X).
fast_routine((A;B)) :- !, fast_routine(A), fast_routine(B).
fast_routine((A,B)) :- !, fast_routine(A), fast_routine(B).
fast_routine(Goal) :- survive(Goal), !.
fast_routine(Goal) :- builtin(Goal), !.
init_tables(Strees, Entry, Exit, Defs, Occurs) :-
	init_strees(Strees, _, Entry, _, Exit, _, Defs, _, Occurs),
	seal(Entry),
	seal(Exit),
	seal(Defs),
	seal(Occurs),
	!.
init_strees([]) -->> [].
init_strees([S|Ss]) -->>
	{S=stree(NaAr,(Head:-Disj),_,_,DList,_,_)}, !,
	{bottom_call(NaAr, B)},
	[get(NaAr,B)]:entry,
	[get(NaAr,B)]:exit,
	[get(NaAr,Def)]:defs,
	{enter_def(Def, (Head:-Disj), NaAr)},
	init_disj(Disj):pred(NaAr),
	init_strees(DList),
	init_strees(Ss).
init_strees([D|Ss]) -->>
	{directive(D)}, !,
	init_strees(Ss).
init_disj(fail) -->> [].
init_disj((Conj;Disj)) -->> init_conj(Conj), init_disj(Disj).
init_conj(true) -->> [].
init_conj((Goal,Conj)) -->> init_goal(Goal), init_conj(Conj).
init_goal(Goal) -->> {call_p(Goal)}, !, 
	{functor(Goal, Na, Ar)},
	{bottom_call(Na/Ar, B)},
	[get(Na/Ar,B)]:entry,
	[get(Na/Ar,B)]:exit,
	Pred/pred,
	[add(Na/Ar,Pred)]:occurs.
init_goal(Goal) -->> {unify_p(Goal)}, !.
enter_def(Def, NewDef, _) :- var(Def), !, NewDef=Def.
enter_def(Def, _,   NaAr) :- nonvar(Def), !,
	warning(['The predicate ',NaAr,' has multiple definitions.',nl,
		 'Only the first definition will be used.']).
entry_data(Strees, Defs, EntData, SortPreds) :-
	(bagof(E, entry_data(E), Bag) -> true ; Bag=[]),
	filter_defs(Bag, EntData, EntDecl, Defs),
	entry_zero(Strees, EntPreds, EntDecl),
	sort(EntPreds, SortPreds). % Remove duplicates.
entry_zero([]) --> [].
entry_zero([stree(Na/0,_,_,_,DL,_,_)|Ss]) --> !, [Na/0],
	entry_zero(Ss), entry_zero(DL).
entry_zero([stree(_/N,_,_,_,DL,_,_)|Ss]) --> {N>0}, !,
	entry_zero(Ss), entry_zero(DL).
entry_zero([_|Ss]) --> entry_zero(Ss).
entry_data(entry(Head,Vars,Gnd,Non,Uni,Drf)) :-
	compile_option(entry(Head,Formula)),
	varset(Head, Vars),
	ground_set(Formula, Gnd),
	nonvar_set(Formula, Non),
	uninit_set(Formula, Uni),
	rderef_set(Formula, Drf).
filter_defs([], [], [], _).
filter_defs([E|In], [E|Out], [Na/Ar|Preds], Defs) :-
	E=entry(Head,_,_,_,_,_),
	functor(Head, Na, Ar),
	get(Defs, Na/Ar, _),
	!,
	filter_defs(In, Out, Preds, Defs).
filter_defs([_|In], Out, Preds, Defs) :-
	filter_defs(In, Out, Preds, Defs).
entry_init([]) -->> [].
entry_init([E|EntData]) -->> entry_init_one(E), entry_init(EntData).
entry_init_one(entry(Head,V,G,N,U,D)) -->>
	update_entry(Head, _, _)
    :[gnd(G,_),nonvar(N,_),uninit(U,_),rderef(D,_),sf(V,_),change([],_)].
analyze_strees(Strees, AStrees) :- compile_option(analyze), !,
	comment(['Starting dataflow analysis']),
	analyze(Strees, AStrees).
analyze_strees(Strees, Strees).
analyze(Strees, CStrees) :-
	cstats('before init_tables'),
	init_tables(Strees, Ent, Ex, Defs, Occurs),
	entry_data(Strees, Defs, EntData, EntPreds),
	cons(EntPreds), !,
	entry_init(EntData, Ent, MidEnt),
	cstats('before analyze_closure'),
	analyze_closure(EntPreds, MidEnt, OutEnt, Ex, OutEx, Defs, _,
			_, Spec, Occurs,_),
	cstats('before spec_strees'),
	seal(Spec),
	spec_strees(Strees, AStrees, Spec),
	cstats('before convert_uninit_strees'),
	convert_uninit_strees(AStrees, OutEnt, Defs, Occurs, OutUReg),
	cstats('before create_mode_strees'),
	wn('% Modes generated:'),
	create_mode_strees(AStrees, BStrees, OutEnt, OutEx, OutUReg),
	cstats('before re_unr_strees'),
	re_unr_strees(BStrees, CStrees),
	cstats('done in analyze_strees'),
	true.
analyze(Strees, Strees) :-
  warning(['There are no usable entry points, so no flow analysis was done.']).
analyze_closure([]) -->> !.
analyze_closure(EntPreds) -->> cons(EntPreds), !,
	trav_preds(EntPreds):change([],ChgSet),
	cstats('finished analysis pass'),
	{length(ChgSet, N)},
	{comment(['Analysis pass--changed ',N,' entry and exit modes.'])},
	new_preds(ChgSet):change([],NewPreds),
	analyze_closure(NewPreds).
new_preds([]) -->> !.
new_preds([entry(NaAr)|ChgSet]) -->> !,
	[add(NaAr)]:change,
	new_preds(ChgSet).
new_preds([exit(NaAr)|ChgSet]) -->> [fget(NaAr,Occurs)]:occurs, !,
	[add_set(Occurs)]:change,
	new_preds(ChgSet).
new_preds([_|ChgSet]) -->>
	new_preds(ChgSet).
trav_preds([]) -->> !.
trav_preds([NaAr|Preds]) -->>
	[fget(NaAr,Entry)]:entry,
	{no_bottom(NaAr,Entry)},
	[fget(NaAr,Def)]:defs,
	!,
	{copy_term(Def,(Head:-Disj))}, % 24.9
	trav_pred(Disj, Head, Entry, NaAr),
	trav_preds(Preds).
trav_preds([_|Preds]) -->>
	trav_preds(Preds).
no_bottom(_/Ar, Entry) :- bottom(B), no_bottom(Ar, Entry, B).
no_bottom(0, _, _) :- !.
no_bottom(I, Entry, B) :- I>0,
        arg(I, Entry, A), A\==B,
        I1 is I-1,
        no_bottom(I1, Entry, B).
trav_pred(Disj, Head, Entry, NaAr) -->>
	new_sets(Head, Entry),
	OldGnd/gnd,
	OldUni/uninit,
	OldDrf/rderef,
	OldSF/sf,
	trav_disj(Disj, Head, NaAr, 1, [], OutGnd, OutNon, OutDrf),
	new_drf_set(OldGnd, OldUni, OldDrf, OldSF, OutDrf, []),
	[add_set(OutGnd)]:gnd,
	[add_set(OutNon)]:nonvar,
	update_exit(Head).
trav_disj(fail, Head, _, _, _, All, All, All) -->> !,
	{varset(Head, All)}.
trav_disj((Conj;Disj), Head, NaAr, Num, CallList, OutGnd, OutNon, OutDrf) -->>
	{member(caller(NaAr,Num), CallList)}, !,
	{Num1 is Num+1},
	trav_disj(Disj, Head, NaAr, Num1, CallList, OutGnd, OutNon, OutDrf).
trav_disj((Conj;Disj), Head, NaAr, Num, CallList, OutGnd, OutNon, OutDrf) -->>
	save_sets(X),
	{term_dupset(Conj, Dups)},
	trav_conj(Conj, NaAr, Num, 1, [caller(NaAr,Num)|CallList])
		:[uni(Unis,[]),dup(Dups)],
	back_propagate(Unis),
	NewGnd/gnd,
	NewNon/nonvar,
	NewDrf/rderef,
	restore_sets(X),
	{Num1 is Num+1},
	trav_disj(Disj, Head, NaAr, Num1, CallList, NewGnd2, NewNon2, NewDrf2),
	{intersectv(NewGnd, NewGnd2, OutGnd)},
	{intersectv(NewNon, NewNon2, OutNon)},
	{intersectv(NewDrf, NewDrf2, OutDrf)}.
back_propagate(Unis) -->>
	back_prop_d_cl(Unis),
	back_prop_g_cl(Unis),
	Gnd/gnd, [add_set(Gnd)]:nonvar,
	back_prop_n_cl(Unis).
back_prop_d_cl(InUnis) -->>
	back_prop_d(InUnis, MidUnis):count(0,N),
	back_prop_d_cl(N, MidUnis).
back_prop_d_cl(0, _) -->> !.
back_prop_d_cl(N, Unis) -->> {N>0}, !, back_prop_d_cl(Unis).
back_prop_d([], []) -->> !.
back_prop_d([unify(yes, X, Y, YVars)|InUnis], OutUnis) -->>
	Drf/rderef, {subsetv(YVars, Drf)}, !,
	[add(X)]:rderef,
	[1]:count,
	back_prop_d(InUnis, OutUnis).
back_prop_d([unify(no, _, _, _)|InUnis], OutUnis) -->> !,
	back_prop_d(InUnis, OutUnis).
back_prop_d([U|InUnis], [U|OutUnis]) -->> back_prop_d(InUnis, OutUnis).
back_prop_g_cl(InUnis) -->>
	back_prop_g(InUnis, MidUnis):count(0,N),
	back_prop_g_cl(N, MidUnis).
back_prop_g_cl(0, _) -->> !.
back_prop_g_cl(N, Unis) -->> {N>0}, !, back_prop_g_cl(Unis).
back_prop_g([], []) -->> !.
back_prop_g([unify(_, X, Y, YVars)|InUnis], OutUnis) -->>
	{nonvar(Y)}, Gnd/gnd, {subsetv(YVars, Gnd)}, !,
	[add(X)]:gnd,
	[1]:count,
	back_prop_g(InUnis, OutUnis).
back_prop_g([unify(_, X, Y, YVars)|InUnis], OutUnis) -->>
	Gnd/gnd, {inv(X, Gnd)}, !,
	[add_set(YVars)]:gnd,
	[1]:count,
	back_prop_g(InUnis, OutUnis).
back_prop_g([U|InUnis], [U|OutUnis]) -->> back_prop_g(InUnis, OutUnis).
back_prop_n_cl(InUnis) -->>
	back_prop_n(InUnis, MidUnis):count(0,N),
	back_prop_n_cl(N, MidUnis).
back_prop_n_cl(0, _) -->> !.
back_prop_n_cl(N, Unis) -->> {N>0}, !, back_prop_n_cl(Unis).
back_prop_n([], []) -->> !.
back_prop_n([unify(_, X, Y, _)|InUnis], OutUnis) -->>
	{var(X), var(Y)},
	Non/nonvar, {inv(Y, Non)}, !,
	[add(X)]:nonvar,
	[1]:count,
	back_prop_n(InUnis, OutUnis).
back_prop_n([U|InUnis], [U|OutUnis]) -->> back_prop_n(InUnis, OutUnis).
trav_conj(true, _, _, _, _) -->> !,
	Uni/uninit, [add_set(Uni)]:rderef.
trav_conj((Goal,Conj), NaAr, I, J, CallList) -->>
	{varset(Goal, Vars)},
	trav_goal(Goal, NaAr, I, J, CallList, Vars),
	{J1 is J+1},
	trav_conj(Conj, NaAr, I, J1, CallList).
trav_goal(Goal, NaAr, I, J, CallList, Vars) -->>
	{call_p(Goal)}, !,
	trav_call(Goal, NaAr, I, J, CallList, Vars),
	[sub_set(Vars)]:uninit,
	[Vars]:sf.
trav_goal(A=B, _, _, _, _, Vars) -->>
	make_uni(A, B, _),
	make_uni(B, A, _),
	{term_dupset(A=B, Dups)},
	trav_goal_d(A, B, Vars, Dups),
	trav_goal_u(A, B, Vars),
	Gnd/gnd, [add_set(Gnd)]:nonvar,
	trav_goal_n(A, B),
	[sub_set(Dups)]:uninit,
	[Vars]:sf.
make_uni(X, Y, YVs) -->> {var(X)}, !,
	dref_prop_flag(X, Flag),
	{varset(Y, YVs)}, [unify(Flag, X, Y, YVs)]:uni.
make_uni(X, Y, _) -->> [].
dref_prop_flag(X,  no) -->> ConjDups/dup, {inv(X, ConjDups)}, !.
dref_prop_flag(X, yes) -->> SF/sf, {\+inv(X,SF)}, !.
dref_prop_flag(X, yes) -->> Uni/uninit, {inv(X,Uni)}, !.
dref_prop_flag(_,  no) -->> [].
trav_goal_n(A, B) -->>
	{split_unify_v(A, B, X, T)},
	trav_non(X, T),
	!.
trav_goal_n(_, _) -->> [].
trav_non(X, T) -->>
	{nonvar(T)},
	!,
	[add(X)]:nonvar.
trav_non(X, T) -->>
	{var(T)},
	Non/nonvar,
	{inv(T,Non)},
	!,
	[add(X)]:nonvar.
trav_goal_d(A, B, Vars, Dups) -->>
	{split_unify_v(A, B, X, T)},
	{varset(T, TVars)},
	trav_drf1(X, T, TVars, Vars),
	!.
trav_goal_d(A, B, Vars, Dups) -->>
	{split_unify_v(A, B, X, T)},
	{varset(T, TVars)},
	trav_drf2(X, T, TVars, Vars, Dups),
	!.
trav_goal_d(A, B, Vars, Dups) -->>
	!,
	Gnd/gnd,
	intersectv(Gnd):rderef.
trav_drf1(X, T, TVars, Vars) -->>
	SF/sf,
	{\+inv(X, SF)},
	!,
	new_dref(X, T, TVars),
	add_dref(TVars).
trav_drf1(X, T, TVars, Vars) -->>
	Uni/uninit,
	{inv(X, Uni)},
	!,
	new_dref(X, T, TVars),
	add_dref(TVars).
trav_drf2(X, T, TVars, _, _) -->>
	Drf/rderef,
	{inv(X, Drf)},
	Gnd/gnd,
	{inv(X, Gnd)},
	!,
	add_dref(TVars).
trav_drf2(X, T, TVars, _, Dups) -->>
	{Dups=[]},
	Drf/rderef,
	{inv(X, Drf)},
	SF/sf,
	{intersectv(SF, TVars, Old)},
	Uni/uninit,
	{subsetv(Old, Uni)},
	!,
	Gnd/gnd, % 24.9
	intersectv(Gnd):rderef, % 24.9
	add_dref(TVars).
new_dref(X, T, TVars) -->>
	{var(T)},
	SF/sf,
	{intersectv(TVars, SF, TSF)},
	Drf/rderef,
	Uni/uninit,
	{unionv(Drf, Uni, DU)},
	{subsetv(TSF, DU)},
	!,
	[add(X)]:rderef.
new_dref(X, T, TVars) -->>
	{nonvar(T)},
	SF/sf,
	{intersectv(TVars, SF, TSF)},
	Non/nonvar,
	Gnd/gnd,
	{unionv(Non, Gnd, NG)},
	Drf/rderef,
	{intersectv(Drf, NG, DNG)},
	{subsetv(TSF, DNG)},
	!,
	[add(X)]:rderef.
new_dref(_, _, _) -->> [].
add_dref(TVars) -->>
	SF/sf,
	Uni/uninit,
	{diffv(SF, Uni, ND)},
	{diffv(TVars, ND, D)},
	[add_set(D)]:rderef.
trav_goal_u(A, B, Vars) -->>
	{split_unify_v(A, B, X, T)},
	{varset(T, TVars)},
	trav_unif(X, T, TVars, Vars),
	!.
trav_goal_u(A, B, Vars) -->>
	[sub_set(Vars)]:uninit.
trav_unif(X, T, TVars, Vars) -->>
	Gnd/gnd, {subsetv(TVars, Gnd)},
	!,
	[add(X)]:gnd,
	[sub(X)]:uninit.
trav_unif(X, T, TVars, Vars) -->>
	Uni/uninit, {inv(X, Uni)},
	ConjDups/dup, {\+inv(X, ConjDups)},
	!,
	SF/sf, {diffv(Vars, SF, V1)},
	[add_set(V1)]:uninit,
	[sub(X)]:uninit,
	{intersectv(Vars, SF, V3)},
	[sub_set(V3)]:uninit.
trav_unif(X, T, TVars, Vars) -->>
	SF/sf, {\+inv(X,SF)},
	ConjDups/dup, {\+inv(X, ConjDups)},
	!,
	{diffv(Vars, SF, V1)},
	[add_set(V1)]:uninit,
	[sub(X)]:uninit,
	{intersectv(Vars, SF, V3)},
	[sub_set(V3)]:uninit.
trav_unif(X, T, TVars, Vars) -->>
	Gnd/gnd, {inv(X, Gnd)},
	!,
	[add_set(Vars)]:gnd,
	[sub_set(Vars)]:uninit.
trav_call(Goal, _, _, _, CallList, Vars) -->>
	{functor(Goal, N, A)},
	[fget(N/A,Def)]:defs,
	!,
	update_entry(Goal, NewEntry, Flag),
	trav_def(Goal, N/A, Def, CallList, NewEntry, Flag, Vars).
trav_call(Goal, NaAr, I, J, _, _) -->>
	spec_goal(NaAr, I, J, Goal, EGoal),
	{after(EGoal, After)},
	{rderef_set(After, ExitDrf)}, % 24.9
	{varset(EGoal, EVars)}, % 24.9
	new_drf_set(ExitDrf, EVars), % 24.9
	[add_set(ExitDrf)]:rderef, % 6.10
	{ground_set(After, Gnd)},
	[add_set(Gnd)]:gnd,
	{nonvar_set(After, Non)},
	[add_set(Non)]:nonvar,
	update_exit(EGoal).
trav_def(Goal, N/A, _, CallList, Entry, no, Vars) -->>
	!,
	[fget(N/A,Exit)]:exit,
	{get_argvars(rderef, Goal, Exit, ExitDrf)},
	{get_argvars(ground, Goal, Exit, ExitGnd)},
	{get_args(nonvar, Goal, Exit, ExitNon)},
	new_drf_gnd(ExitDrf, ExitGnd, ExitNon, Vars).
trav_def(Goal, N/A, Def, CallList, Entry, Flag, Vars) -->>
	{copy_term(Def,(Head:-Disj))}, % 24.9
	save_sets(X),
	new_sets(Head, Entry),
	trav_disj(Disj, Head, N/A, 1, CallList, OutGndH, OutNonH, OutDrfH),
	restore_sets(X),
	{map_argvars(Head, OutDrfH, Goal, OutDrfG)},
	{map_argvars(Head, OutGndH, Goal, OutGndG)},
	{map_args(Head, OutNonH, Goal, OutNonG)},
	new_drf_gnd(OutDrfG, OutGndG, OutNonG, Vars),
	update_exit(Goal).
new_drf_gnd(ExitDrf, ExitGnd, ExitNon, Vars) -->>
	new_drf_set(ExitDrf, Vars),
	[add_set(ExitGnd)]:gnd,
	[add_set(ExitNon)]:nonvar.
new_drf_set(ExitDrf, Vars) -->>
	Gnd/gnd,
	Uni/uninit,
	Drf/rderef,
	SF/sf,
	new_drf_set(Gnd, Uni, Drf, SF, ExitDrf, Vars).
new_drf_set(Gnd,   _,   _,  _,      [],    _) -->> !,
	intersectv(Gnd):rderef.
new_drf_set(Gnd, Uni, Drf, SF, ExitDrf, Vars) -->>
	intersectv(Gnd):rderef,
	{Uni=D1},
	{diffv(Vars, SF, NV)},
	{unionv(NV, D1, D2)},
	{intersectv(ExitDrf, D2, D3)},
	unionv(D3):rderef.
spec_goal(NaAr, ClNum, GNum, Goal, EGoal) -->>
	{modal_entry(Goal, _)},
	!,
	{Index = index(NaAr,ClNum,GNum)},
	[get(Index,Val)]:spec,
	functor(Goal, N, A),
	calc_entry(Goal, Entry),
	spec_goal2(Goal, N/A, Index, Val, Entry, EGoal).
spec_goal(_, _, _, Goal, Goal) -->> [].
spec_goal2(Goal, NA, Index, Val, Entry, EGoal) -->> {var(Val)}, !,
	{lattice_modes_entry(NA, Entry, Goal, F)},
	{efficient_entry(Goal, EGoal, F)},
	Val = value(Goal,Entry,EGoal).
spec_goal2(Goal, NA, Index, Val, Entry, EGoal) -->> {nonvar(Val)}, !,
	{copy_term(Val, value(Goal,LEntry,LGoal))}, % 24.9
	spec_update(Goal, NA, Index, LEntry, LGoal, Entry, EGoal).
spec_update(Goal, NA, Index, LEntry, LGoal, Entry, EGoal) -->>
	{LEntry\==Entry},
	!,
	{lattice_modes_entry(NA, Entry, Goal, F)},
	{efficient_entry(Goal, EGoal, F)},
	[set(Index,value(Goal,Entry,EGoal))]:spec.
spec_update(Goal, NA, Index, LEntry, LGoal, LEntry, LGoal) -->> [].
spec_strees([], [], _).
spec_strees([S|Strees], [SS|SStrees], Spec) :-
	spec_stree(S, SS, Spec),
	spec_strees(Strees, SStrees, Spec).
spec_stree(stree(NaAr,(Head:-Disj), M,OH, DL,SD,AR),
	   stree(NaAr,(Head:-SDisj),M,OH,SDL,SD,AR), Spec) :- !,
	spec_disj(Disj, SDisj, NaAr, 1, Spec),
	spec_strees(DL, SDL, Spec).
spec_stree(D, D, _) :- directive(D).
spec_disj(fail, fail, _, _, _).
spec_disj((Conj;Disj), (SConj;SDisj), NaAr, I, Spec) :-
	spec_conj(Conj, SConj, NaAr, I, 1, Spec),
	I1 is I+1,
	spec_disj(Disj, SDisj, NaAr, I1, Spec).
spec_conj(true, true, _, _, _, _).
spec_conj((Goal,Conj), (SGoal,SConj), NaAr, I, J, Spec) :-
	spec_goal(Goal, SGoal, NaAr, I, J, Spec),
	J1 is J+1,
	spec_conj(Conj, SConj, NaAr, I, J1, Spec).
spec_goal(Goal, SGoal, NaAr, I, J, Spec) :-
	get(Spec, index(NaAr,I,J), Val), !,
	copy_term(Val, value(Goal,_,SGoal)).
spec_goal(Goal, Goal, _, _, _, _).
save_sets(state(G,N,U,D,S)) -->>
	G/gnd,
	N/nonvar,
	U/uninit,
	D/rderef,
	S/sf.
restore_sets(state(G,N,U,D,S)) -->>
	insert(_,G):gnd,
	insert(_,N):nonvar,
	insert(_,U):uninit,
	insert(_,D):rderef,
	insert(_,S):sf.
new_sets(Head, Entry) -->>
	insert(_,G):gnd,
	insert(_,N):nonvar,
	insert(_,U):uninit,
	insert(_,D):rderef,
	insert(_,S):sf,
	{get_argvars(ground, Head, Entry, G)},
	{get_args(nonvar, Head, Entry, N)},
	{get_argvars(uninit, Head, Entry, U)},
	{get_argvars(rderef, Head, Entry, D)},
	{varset(Head, S)}.
map_argvars(G1, Set1, G2, Set2) :-
	functor(G1, Na, Ar),
	map_argvars(1, Ar, G1, Set1, G2, Bag2, []),
	sort(Bag2, Set2).
map_argvars(I, Ar, G1, Set1, G2) --> {I=<Ar},
	{arg(I, G1, A), inv(A, Set1)},
	!,
	{arg(I, G2, X)},
	varbag(X),
	{I1 is I+1},
	map_argvars(I1, Ar, G1, Set1, G2).
map_argvars(I, Ar, G1, Set1, G2) --> {I=<Ar}, !,
	{I1 is I+1},
	map_argvars(I1, Ar, G1, Set1, G2).
map_argvars(I, Ar, _, _, _) --> {I>Ar}, !.
map_args(G1, Set1, G2, Set2) :-
	functor(G1, Na, Ar),
	map_args(1, Ar, G1, Set1, G2, Bag2, []),
	sort(Bag2, Set2).
map_args(I, Ar, G1, Set1, G2) --> {I=<Ar},
	{arg(I, G1, A), inv(A, Set1)},
	{arg(I, G2, X), var(X)},
	!,
	[X],
	{I1 is I+1},
	map_args(I1, Ar, G1, Set1, G2).
map_args(I, Ar, G1, Set1, G2) --> {I=<Ar}, !,
	{I1 is I+1},
	map_args(I1, Ar, G1, Set1, G2).
map_args(I, Ar, _, _, _) --> {I>Ar}, !.
get_argvars(Type, Head, Mode, TypeSet) :-
	functor(Head, Na, Ar),
	get_argvars(1, Ar, Type, Head, Mode, Bag, []),
	sort(Bag, TypeSet).
get_argvars(I, Ar, T, Head, Mode) --> {I=<Ar},
	{arg(I, Mode, T1), greater_eq(T, T1)},
	!,
	{arg(I, Head, X)},
	varbag(X),
	{I1 is I+1},
	get_argvars(I1, Ar, T, Head, Mode).
get_argvars(I, Ar, T, Head, Mode) --> {I=<Ar}, !,
	{I1 is I+1},
	get_argvars(I1, Ar, T, Head, Mode).
get_argvars(I, Ar, _, _, _) --> {I>Ar}, !.
get_args(Type, Head, Mode, TypeSet) :-
	functor(Head, Na, Ar),
	get_args(1, Ar, Type, Head, Mode, Bag, []),
	sort(Bag, TypeSet).
get_args(I, Ar, T, Head, Mode) --> {I=<Ar},
	{arg(I, Mode, T1), greater_eq(T, T1)},
	{arg(I, Head, X), var(X)},
	!,
	[X],
	{I1 is I+1},
	get_args(I1, Ar, T, Head, Mode).
get_args(I, Ar, T, Head, Mode) --> {I=<Ar}, !,
	{I1 is I+1},
	get_args(I1, Ar, T, Head, Mode).
get_args(I, Ar, _, _, _) --> {I>Ar}, !.
update_entry(Goal, NewEntry, Flag) -->>
	calc_entry(Goal, Entry),
	{functor(Goal, Na, Ar)},
	[fget(Na/Ar,OldEntry)]:entry,
	{lub_call(OldEntry, Entry, NewEntry)},
	update_entry(Na/Ar, OldEntry, NewEntry, Flag).
update_entry(NaAr, OldEntry, NewEntry, yes) -->>
	{OldEntry\==NewEntry}, !,
	[set(NaAr,NewEntry)]:entry,
	[add(entry(NaAr))]:change.
update_entry(_, _, _, no) -->> [].
update_exit(Goal) -->>
	{functor(Goal, Na, Ar)},
	[fget(Na/Ar,OldExit)]:exit,
	!,
	calc_exit(Goal, Exit),
	{lub_call(OldExit, Exit, NewExit)},
	update_exit(Na/Ar, OldExit, NewExit).
update_exit(_) -->> [].
update_exit(NaAr, OldExit, NewExit) -->> 
	{OldExit\==NewExit}, !,
	[set(NaAr,NewExit)]:exit,
	[add(exit(NaAr))]:change.
update_exit(_, _, _) -->> [].
calc_exit(Goal, Exit) -->>
	{functor(Goal, Na, Ar)},
	{functor(Exit, Na, Ar)},
	Gnd/gnd,
	Non/nonvar,
	Drf/rderef,
	{calc_exit_2(1, Ar, Gnd, Non, Drf, Goal, Exit)}.
calc_exit_2(I, Ar, _, _, _, _, _) :- I>Ar, !.
calc_exit_2(I, Ar, Gnd, Non, Drf, Goal, Exit) :- I=<Ar, !,
	arg(I, Goal, X),
	arg(I, Exit, Y),
	varset(X, XVars),
	subset_flag(XVars, Gnd, Gf),
	subset_flag(XVars, Drf, Df),
	calc_exit_arg(Gf, Df, Y1),
	fix_nonvar(X, Non, Y1, Y),
	I1 is I+1,
	calc_exit_2(I1, Ar, Gnd, Non, Drf, Goal, Exit).
calc_exit_arg(yes, yes, gnddrf) :- !. % Argument known to be ground & rderef.
calc_exit_arg(yes,  no, ground) :- !. % Argument known to be ground.
calc_exit_arg( no, yes, rderef) :- !. % Argument known to be rderef.
calc_exit_arg( no,  no, any) :- !.    % Argument could be anything.
calc_entry(Goal, Entry) -->>
	{term_dupset(Goal, Dups)},
	Gnd/gnd,
	Non/nonvar,
	Uni/uninit,
	Drf/rderef,
	SF/sf,
	{functor(Goal, Na, Ar)},
	{functor(Entry, Na, Ar)},
	{calc_entry_2(1, Ar, Gnd, Non, Dups, Uni, Drf, SF, Goal, Entry)}.
calc_entry_2(I, Ar, _, _, _, _, _, _, _, _) :- I>Ar, !.
calc_entry_2(I, Ar, Gnd, Non, Dups, Uni, Drf, SF, Goal, Entry) :- I=<Ar,!,
	arg(I, Goal, X),
	arg(I, Entry, Y),
	varset(X, XVars),
	subset_flag(XVars, Gnd, Gf),
	var_flag(X, Vf),
	diffv(SF, Uni, T1),
	unionv(T1, Dups, Old),
	membership_flag(X, Old, Of),
	intersectv(XVars, SF, XVarsSF), % Init vars.
	subset_flag(XVarsSF, Drf, Df), % All init vars are drf.
	unionv(Gnd, Non, NG),
	intersectv(Drf, NG, NGD),
	subset_flag(XVarsSF, NGD, NGDf), % All init vars are nonvar & drf.
	calc_entry_arg(Gf, Vf, Of, Df, NGDf, Y1),
	fix_nonvar(X, Non, Y1, Y),
	I1 is I+1,
	calc_entry_2(I1, Ar, Gnd, Non, Dups, Uni, Drf, SF, Goal, Entry).
calc_entry_arg(yes,   _,   _, yes,   _, gnddrf) :- !. % Ground & rderef.
calc_entry_arg(yes,   _,   _,  no,   _, ground) :- !. % Ground argument.
calc_entry_arg( no,  no,   _,   _, yes, rderef) :- !. % Non-var is rderef.
calc_entry_arg( no,  no,   _,   _,  no, any) :- !. % Non-var is not rderef.
calc_entry_arg( no, yes,  no,   _,   _, uninit) :- !. % Non-dup uninit.
calc_entry_arg( no, yes, yes, yes,   _, rderef) :- !. % Init rderef.
calc_entry_arg( no, yes, yes,  no,   _, any) :- !. % Initialized.
fix_nonvar(X, _, Y1, Y) :- nonvar(X), !,
	add_nonvar_info(yes, Y1, Y).
fix_nonvar(X, Non, Y1, Y) :- var(X), !,
	membership_flag(X, Non, Nf),
	add_nonvar_info(Nf, Y1, Y).
add_nonvar_info( no,      Y,      Y) :- !.
add_nonvar_info(yes, rderef, nondrf) :- !.
add_nonvar_info(yes,    any, nonvar) :- !.
add_nonvar_info(yes,      Y,      Y) :- !.
lub(unknown,       X,      X) :- !.
lub(      X, unknown,      X) :- !.
lub(    any,       _,    any) :- !.
lub(      _,     any,    any) :- !.
lub(      X,       X,      X) :- !.
lub( nonvar,  ground, nonvar) :- !.
lub( ground,  nonvar, nonvar) :- !.
lub( nonvar,  nondrf, nonvar) :- !.
lub( nondrf,  nonvar, nonvar) :- !.
lub( nonvar,  gnddrf, nonvar) :- !.
lub( gnddrf,  nonvar, nonvar) :- !.
lub( ground,  nondrf, nonvar) :- !.
lub( nondrf,  ground, nonvar) :- !.
lub( ground,  gnddrf, ground) :- !.
lub( gnddrf,  ground, ground) :- !.
lub( nondrf,  gnddrf, nondrf) :- !.
lub( gnddrf,  nondrf, nondrf) :- !.
lub( rderef,  nondrf, rderef) :- !.
lub( nondrf,  rderef, rderef) :- !.
lub( rderef,  gnddrf, rderef) :- !.
lub( gnddrf,  rderef, rderef) :- !.
lub( rderef,  uninit, rderef) :- !.
lub( uninit,  rderef, rderef) :- !.
lub( uninit,  gnddrf, rderef) :- !.
lub( gnddrf,  uninit, rderef) :- !.
lub( uninit,  nondrf, rderef) :- !.
lub( nondrf,  uninit, rderef) :- !.
lub( nonvar,  rderef,    any) :- !.
lub( rderef,  nonvar,    any) :- !.
lub( nonvar,  uninit,    any) :- !.
lub( uninit,  nonvar,    any) :- !.
lub( ground,  rderef,    any) :- !.
lub( rderef,  ground,    any) :- !.
lub( ground,  uninit,    any) :- !.
lub( uninit,  ground,    any) :- !.
lub(A,B,any) :- error(['Bug in lub with ',lub(A,B,_)]).
greater_eq(ground,  gnddrf) :- !.
greater_eq(rderef,  gnddrf) :- !. % Don't put rderef>uninit here.
greater_eq(rderef,  nondrf) :- !. % (Because of how rderef prop. is calc.)
greater_eq(nonvar,  gnddrf) :- !.
greater_eq(nonvar,  nondrf) :- !.
greater_eq(nonvar,  ground) :- !.
greater_eq(     T,       T) :- !.
greater_eq(     _, unknown) :- !.
greater_eq(   any,       _) :- !.
bottom(unknown).
lub_call(Call1, Call2, Lub) :-
	functor(Call1, Na, Ar),
	functor(Call2, Na, Ar),
	functor(Lub, Na, Ar),
	lub_call(1, Ar, Call1, Call2, Lub).
lub_call(I, Ar, _, _, _) :- I>Ar, !.
lub_call(I, Ar, Call1, Call2, Lub) :- I=<Ar, !,
	arg(I, Call1, X1),
	arg(I, Call2, X2),
	arg(I, Lub, X),
	lub(X1, X2, X),
	I1 is I+1,
	lub_call(I1, Ar, Call1, Call2, Lub).
bottom_call(Na/Ar, Bottom) :-
	functor(Bottom, Na, Ar),
	bottom_call(1, Ar, Bottom).
bottom_call(I, Ar, Bottom) :- I>Ar, !.
bottom_call(I, Ar, Bottom) :- I=<Ar, !,
	bottom(B),
	arg(I, Bottom, B),
	I1 is I+1,
	bottom_call(I1, Ar, Bottom).
lattice_modes_table(Na/Ar, Table, Head, Formula) :-
	functor(Head, Na, Ar),
	get(Table, Na/Ar, Entry),
	lattice_modes_call(1, Ar, Entry, Head,    mem, Formula, true).
lattice_modes_entry(Na/Ar, Entry, Head, Formula) :-
	lattice_modes_call(1, Ar, Entry, Head, either, Formula, true).
lattice_modes_call(I, Ar, _, _, _) --> {I>Ar}, !.
lattice_modes_call(I, Ar, Value, Head, UT) --> {I=<Ar}, !,
	{arg(I, Value, T)},
	{arg(I, Head, X)},
	lattice_modes_arg(T, UT, X),
	{I1 is I+1},
	lattice_modes_call(I1, Ar, Value, Head, UT).
lattice_modes_arg( uninit, mem, X) --> !, co(uninit(X)).
lattice_modes_arg( uninit,   T, X) --> !, co(uninit(T,X)).
lattice_modes_arg( ground,   _, X) --> !, co(ground(X)).
lattice_modes_arg( rderef,   _, X) --> !, co(rderef(X)).
lattice_modes_arg( gnddrf,   _, X) --> !, co(ground(X)), co(rderef(X)).
lattice_modes_arg( nonvar,   _, X) --> !, co(nonvar(X)).
lattice_modes_arg( nondrf,   _, X) --> !, co(nonvar(X)), co(rderef(X)).
lattice_modes_arg(unknown,   _, _) --> !, co(fail).
lattice_modes_arg(    any,   _, _) --> [].
membership_flag(X, Set, yes) :- inv(X, Set), !.
membership_flag(X,   _,  no).
subset_flag(Vars, Set, yes) :- subsetv(Vars, Set), !.
subset_flag(_,   _,  no).
disjoint_flag(Vars, Set, yes) :- disjointv(Vars, Set), !.
disjoint_flag(X,   _,  no).
var_flag(X, yes) :- var(X), !.
var_flag(X,  no) :- nonvar(X), !.
term_dupset(Goal, DupSet) :-
	term_dupset_varbag(Goal, DupSet, _).
term_dupset_varset(Goal, DupSet, VarSet) :-
	term_dupset_varbag(Goal, DupSet, VarBag),
	sort(VarBag, VarSet).
term_dupset_varbag(Goal, DupSet, VarBag) :-
	varbag(Goal, VarBag),
	filter_dups(VarBag, DupBag),
	sort(DupBag, DupSet). % 24.9
