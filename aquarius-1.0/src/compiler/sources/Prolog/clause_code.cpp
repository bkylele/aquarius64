/*
 * compiler/sources/Prolog/clause_code.cpp is part of Aquarius Prolog.
 *
 * Copyright (C) 1992 Peter Van Roy, Tom Getzinger.  All rights reserved.
 */

#include "config.h"
#include "compile_options.h"

% Clause code generation:

% This module does a case analysis to generate code for uninitialized
% variables.  There are 4 x 3 possibilities: The predicate requires an init,
% an uninit(reg), or an uninit(mem) variable.  It also is given one of these
% three (uninit(reg)'s are recognized in two varieties).

% Originally, all new variables in unified terms were created as uninit
% in var mode.  Better is only to create as uninit those variables which
% are required by a goal to be uninitialized.  This is done through the
% passed argument aun, the set of required uninitialized variables
% for all arguments in a body, which is passed from body into goal and unify.
% Meaning: aun = variables that are allowed to be uninitialized.
% Only variables in this set are allowed to be created as uninit, since they
% can be fruitfully used as uninit.

% Notes:
% 1. Any variable X that is var(X) which is passed to a user-defined predicate 
%    must have the var(X) formula removed after the predicate, since we don't
%    know if the predicate instantiates any arguments.  All other tests remain
%    true, because they start with an instantiated variable which can't change.
% 2. Steps 1,2,3 could be interleaved: pre - call_move - post for each
%    argument.  If done, this must be signaled to regalloc.
% 3. In combination with procedure selection code generation, this module
%    could use more information on which registers contain which arguments.
%    Presently it assumes that procedure selection changes no argument
%    registers.
% 4. This module does not instantiate any variables in the input clause.
% 5. The calls to 'univ' can be rewritten in a more verbose style using
%    indexing.  Transformation should be able to take care of this.

%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%

% *** Entry 1: Accepts a list of clauses in body((H:-B),Entries) form.
% These clauses are given labels to identify them.
% This routine accepts the list of bodies created by segment.pl.
% For each body, there is a list of entries with a label and a mode formula
% valid at the entry.
% Small blocks of code are created for each entry to initialize the uninits
% that need it, i.e. those that aren't required uninit for the body or else
% that don't occur in some other entry. 
clause_code_list([], _) --> !.
% The body has been called at least once:
clause_code_list([body((H:-B),Entries)|Bodies], DList) -->
	{nonvar(Entries)}, !,
#if DEBUG_COMPILER
	{entry_comment(H, B, Entries)},
#endif
	{split_uninit_list(Entries, UMSets, URSets, UForms, IForms)},

	% Calculate & initialize the extra uninits:
	% {uninit_allowset(B, DList, UReq)},
	% {intersectv_list([UReq|USets], UIn)},
	{intersectv_list(UMSets, UMIn)},
	{intersectv_list(URSets, URIn)},
	{functor(H, N, A)},
	insert_uninit(UMSets, H, UMIn, Entries, N/A),
	% Init. of uninit(reg) is not necessary as long as their use
	% is restricted to returning last call arguments.

	% Calculate the new formula for the body:
	{intersect_formula_list(IForms, Finit)},
	{uninit_origins(UForms, Origins)},
	{make_uninit_mem_formula(UMIn, Origins, MidF, Finit)},
	{make_uninit_reg_formula(URIn, NewF, MidF)},

	[label(N/A)],
	clause_code((H:-B), DList, return, NewF),
	clause_code_list(Bodies, DList).
% The body has not been called at all,
% therefore it is not necessary to compile it:
clause_code_list([body((_H:-_B),Entries)|Bodies], DList) -->
	{var(Entries)}, !,
	clause_code_list(Bodies, DList).

#if DEBUG_COMPILER
entry_comment(H, B, Entries) :- compile_option(entry_comment), !,
	length(Entries, _),
	comment(H, ['(',B,') is called with ',Entries]).
entry_comment(_, _, _) :- \+compile_option(entry_comment), !.
#endif

% From the entries, extract: (1) sets of uninit vars, (2) uninit formulas, and
% (3) remaining formulas.
split_uninit_list([], [], [], [], []).
split_uninit_list([entry(_,F)|Fs], [UMVs|UMSets], [URVs|URSets], [UF|UFs],
		  [IF|IFs]) :-
	split_uninit(F, UF, IF),
	uninit_set_type(mem, UF, UMVs),
	uninit_set_type(reg, UF, URVs),
	split_uninit_list(Fs, UMSets, URSets, UFs, IFs).

% Insert code for each entry to initialize the correct uninit variables,
% and then jump to the body.
insert_uninit([], _, _, [], _) --> [].
insert_uninit([Us|USets], Head, UIn, [entry(Lbl,_)|Es], NaAr) -->
	{diffv(Us, UIn, Xs)},
	[label(Lbl)],
	init_code_block(Xs, Head),
	[jump(NaAr)],
	insert_uninit(USets, Head, UIn, Es, NaAr).

init_code_block([], _) --> [].
init_code_block([X|Xs], Head) -->
	{find_arg(N, Head, X)}, !,
#ifdef LOW_REG
	{R is LOW_REG + N - 1},
#else
	{low_reg(L), R is L+N-1},
#endif
	pragma_tag(R, var),
	[move(R,[R])],
	init_code_block(Xs, Head).
init_code_block([X|Xs], Head) -->
	{error(Head, ['Variable ',X,' is not initialized.'])},
	init_code_block(Xs, Head).

% Make a new formula containing the right uninit modes:
make_uninit_mem_formula([], _) --> [].
make_uninit_mem_formula([X|Vars], Origins) -->
	{member_origin(X-Set, Origins)}, !,
	co(uninit(mem,X,Set)),
	make_uninit_mem_formula(Vars, Origins).
make_uninit_mem_formula([X|Vars], Origins) -->
	co(uninit(X)),
	make_uninit_mem_formula(Vars, Origins).

make_uninit_reg_formula([]) --> [].
make_uninit_reg_formula([X|Vars]) -->
	co(uninit(reg,X)),
	make_uninit_reg_formula(Vars).

member_origin(X-Set, [Y-S|_]) :- X==Y, !, Set=S.
member_origin(X-Set, [_|Origins]) :- member_origin(X-Set, Origins).

% Calculate the origin sets (the arguments of the unifications where they
% could have been created) for all uninitialized variables:
% This is necessary because each entry to the body may have created the same
% uninitialized variable in a different unification.  Whenever a variable is
% passed as an argument then all uninits containing it in their origin sets
% have to be initialized.
uninit_origins(Fs, Origins) :-
	origin_fragments(Fs, Fragments, []),
	keysort(Fragments, Sort),
	origin_merge(Sort, Origins).

% List all known origin sets of uninitialized variables:
origin_fragments([]) --> [].
origin_fragments([F|Fs]) --> origin_formula(F), origin_fragments(Fs).

origin_formula((A,B)) --> !, origin_formula(A), origin_formula(B).
origin_formula(uninit(mem,X,Set)) --> !, [X-Set].
origin_formula(_Goal) --> [].

% Merge origin set fragments together:
origin_merge([], []).
origin_merge([X-_Set|Frags], Origins) :-
	origin_merge(Frags, X, _S, Origins, []).

origin_merge([], X, S) --> [X-S].
origin_merge([Y-T|Frags], X, S) --> {X==Y}, !,
	{append(T, S, Sp)},
	origin_merge(Frags, X, Sp).
origin_merge([Y-T|Frags], X, S) --> {X\==Y}, !,
	[X-S],
	origin_merge(Frags, Y, T).

%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%

% *** Entry 2: Accepts a single clause in any form.
% Return Flag:
%   RFlag = return:	return to caller after execution.
%   RFlag = jump(L):	jump to L after execution.
clause_code(Clause, DList, RFlag, InF) -->
	clause_code(Clause, DList, RFlag, InF, _OutF).

clause_code(Clause, DList, RFlag, InF, OutF) -->
	{standard_form(Clause, Head, Body)},
	{logical_simplify(InF, SimpInF)},
	clause_code_3((Head:-Body), DList, RFlag, SimpInF, OutF). 

% Generate code and do register allocation for a clause in standard form.
clause_code_3(_Cl, _DList, _RFlag, fail, fail) --> !, [fail].
clause_code_3(Cl, DList, RFlag, InF, OutF) -->
	{\+InF=fail},
	[A],
	{copy_term([Cl|InF], [CopyCl|CopyInF])}, % 24.9
	% {comment(['Compiling clause ',CopyCl,' with formula ',CopyInF])},
	clause(CopyCl, DList, NCl, CopyInF, CopyOutF),
	{copy_term([CopyCl|CopyOutF], [Cl|OutF])}, % 24.9
	[D],
	return_jump(RFlag),
	{clause_allocate(NCl, EnvNeeded, NumPerms)},
	{environment(EnvNeeded, NumPerms, A, D)}, !.

% Handle distinction dummy/nodummy clauses:
return_jump(return)    --> [return].
return_jump(jump(Lbl)) --> [jump(Lbl)].

% Insertion of environment instructions:
environment(no,  _, nop, nop).
environment(yes, N, allocate(N), deallocate(N)).

%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%

% Declarations for clause code generation:

acc_info(  sf, X,  In,  Out, includev(X,In,Out)).
acc_info(  vl, V, Out,   In, Out=[V|In]).
acc_info(code, I, Out,   In, Out=[I|In]).
acc_info(init, I, Out,   In, Out=[I|In]).
acc_info(form, F, InF, OutF, update_formula(F,InF,OutF)).
acc_info(fixp, _, In, Out, In=Out). % FixPerms for write-once permanents.
acc_info(repp, _, In, Out, In=Out). % ReplacePerms for them.
acc_info(fixi, Vs, In, Out, unionv(In,Vs,Out)). % FixInit for uninit mem vars.
acc_info(repi, Vs, In, Out, unionv(In,Vs,Out)). % Replacements for them.
acc_info(umem, X, Out, In, Out=[X|In]). % Vars previously uninit mem.
% Calculate global perms:
acc_info(vars,  Vs, In, Out, unionv(In,Vs,Out)). % Variables
acc_info(half,  Vs, In, Out, unionv(In,Vs,Out)). % Half-permanents
acc_info(perms, Vs, In, Out, unionv(In,Vs,Out)). % Permanents
% Calculate allowed uninit vars:
acc_info(varbag, X, Out, In, Out=[X|In]).
acc_info(uvars, Vs, In, Out, unionv(Vs,In,Out)).
acc_info(dlist_acc, _, In, Out, In=Out).

pass_info(dlist).
pass_info(gperms).
pass_info(aun). % Set of vars allowed to be created as uninitialized.
pass_info(voids). % Set of void variables in the clause.

pred_info(body,3,[gperms,aun,dlist,voids,fixp,repp,fixi,repi,sf,form,code]).

% For write-once permanents:
pred_info(perm_c,2, [gperms,          fixp,repp,fixi,repi,  sf,form,code]).
pred_info(  perm,2, [gperms,          fixp,repp,            sf,form,code]).
pred_info( update_mapping, 3, [fixp,repp]).
pred_info(init_extra_vars, 3, [                          vl,sf,form,code]).
pred_info( init_extra_var, 3, [                          vl,sf,form,code]).

% For goal compilation:
pred_info(         goal_c, 5, [aun,dlist,umem,fixi,repi,    sf,form,code]).
pred_info(           goal, 5, [aun,dlist,umem,fixi,         sf,form,code]).
pred_info(x_call_moves_post_c2, 2, [          fixi,repi,            code]).
pred_info(       the_call, 5, [    dlist,                      form,code]).
pred_info(call_instruction,2, [    dlist,                           code]).
pred_info(parameter_setup, 3, [                          vl,sf,form,code]).
pred_info(       args_pre, 3, [          umem,           vl,sf,form,code]).
pred_info(    one_arg_pre, 4, [          umem,           vl,sf,form,code]).
pred_info(   args_post_c2, 2, [               fixi,repi,    sf,form,code]).
pred_info(      args_post, 3, [                          vl,sf,form,code]).
pred_info(   one_arg_post, 4, [                          vl,sf,form,code]).
pred_info(    init_uninit, 1, [                          vl,sf,form,code]).
pred_info(init_uninit_set, 2, [                          vl,sf,form,code]).
pred_info(    init_uninit, 2, [                          vl,sf,     code,init]).

% Calculate global perms:
pred_info(gpermvars, 1, [vars,half,perms]).
pred_info(gpermstep, 1, [vars,half,perms]).
pred_info(gpermsurv, 1, [vars,half      ]).

% Calculate allowed uninit vars:
pred_info(uninit_allowbag, 1, [dlist_acc,varbag,uvars]).
pred_info(     unify_vars, 1, [                 uvars]).
pred_info(  unify_collect, 1, [          varbag,uvars]).
pred_info(     req_uninit, 1, [          varbag      ]).

% External: (defined in unify.pl)
pred_info(new_var_nf, 1, [    sf,vl,     code]).
pred_info(   new_var, 1, [    sf,vl,form,code]).
pred_info(   new_var, 2, [    sf,vl,form,code]).
pred_info(create_arg, 2, [    sf,vl,form,code]).
pred_info(   unify_g, 2, [aun,sf,   form,code,fixi]).
pred_info(unify_goal, 2, [aun,sf,   form,code]).
pred_info(pragma_tag, 2, [code]).
% External: (defined in conditions.pl)
pred_info(      remove_vars, 0, [form]).
pred_info(remove_all_uninit, 0, [form]).
pred_info(    remove_uninit, 1, [form]).
pred_info(    remove_uninit, 2, [form]).

%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%

% Generate code for a clause:
% The clause must be in standard form.

clause((Head:-Body), DList, (Head:-NewBody), InF, OutF) -->
	% Calculate the variables allowed to be uninit:
	{uninit_set_type(reg, InF, URegs)},
	head_moves_pre(Head, URegs, SF, HVl),
	{find_gperms((Head:-Body), Ps)},
	{uninit_allowset(Body, DList, Aun)}, % Aun = Allowed to be uninit.
	% Calculate void variables in the clause:
	{varbag((Head:-Body), VB)},
	{filter_uniq(VB, Voids)},
	body(Body, no, NBody, Ps, Aun, DList, Voids,
	     [], _, [], _, [], FixI, [], RepI, SF, _OutSF, InF, OutF),
	head_moves_post_c(Head, URegs, RVl, FixI, RepI),
	{flat_conj(('$varlist'(HVl),NBody,'$varlist'(RVl)), NewBody)}.

% Calculate the set of variables that are allowed to be created
% as uninit.  These include the required uninit variables in:
% (1) goals in $body,
% (2) goals in strees in the dlist + required modes of the stree itself.
% Do NOT include vars in a unify goal's term that are also in a later goal.
uninit_allowset(Body, DList, Set) :-
	uninit_allowbag(Body, DList, _, Bag, [], [], _),
	sort(Bag, Set).

uninit_allowbag((A,B)) -->> !, uninit_allowbag(A), uninit_allowbag(B).
uninit_allowbag((A;B)) -->> !, uninit_allowbag(A), uninit_allowbag(B).
uninit_allowbag('$body'((_:-Body),_,_)) -->> !, uninit_allowbag(Body).
uninit_allowbag(Goal) -->>
	{functor(Goal, N, A)},
	DList/dlist_acc,
	{member(stree(N/A,(Head:-Disj),(H:-F),_,DL,_,_), DList)},
	!,
	{copy_term((H:-F),(Goal:-Form))}, % 24.9
	uninit_bag(Form):varbag,
	{copy_term((Head:-Disj), (Goal:-Body))}, % 24.9
	% An example of a different use of an accumulator:
	insert(_, DL):dlist_acc,
	uninit_allowbag(Body),
	insert(_, DList):dlist_acc.
uninit_allowbag(Goal) -->>
	{require(Goal, Req)}, uninit_bag(Req):varbag.

%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%

% *** Generate code for the body:
% Quad encapsulation with split_formula, efficient_entry, map_terms,
% and goal_c to ensure:
% (1) Independence of formula manipulation,
% (2) Implementation of efficient entry point choice (usu. for builtins).
% (3) Implementation of write-once permanents,
% (4) Reduction of new var dereference chain length (flow analysis consistency).
body(_, _, fail) -->> InF/form, {InF=fail}, !,
	[fail]:code.
body(true, no, '$varlist'(Vl)) -->> !,
	init_uninit([]):vl(Vl,[]).
% This clause handles cases when EGoal is a single goal and a conjunction:
% Possible problems if new vars are introduced in EGoal,
% that is, allowed uninits and permanents.
body((Goal,Body), no, NBody) -->> !,
	efficient_entry(Goal, EGoal):[voids,form,sf],
	{flat_conj(EGoal, FEGoal)},
	{union_conj_eff(FEGoal, Body, NewBody, EFlags)},
	body(NewBody, EFlags, NBody).
body((Goal,Body), (yes,EFlags), (VGoal,NGoal,XGoal,AGoal,NBody)) -->>
#if DEBUG_COMPILER
	stats(goal,Goal),
#endif
	%********************
	% 1. Keep the mode formula for the goal as simple as possible, since
	% otherwise execution time goes up by a large factor.  Also, split off
	% irrelevant 'var' goals to keep them from being removed in goal.
	insert(InF, AdjInGoalF):form,
	SoFar/sf,
	{split_formula(_, SoFar, Goal, InF, InGoalF, RestF)},
#if DEBUG_COMPILER
	stats(x,8),
#endif
	{last_goal_adjust(Body, InGoalF, RestF, AdjInGoalF, AdjRestF)},
#if DEBUG_COMPILER
	stats(x,9),
#endif
	    %****************
	    % 2. Handle write-once permanent variables:
	    % (Deref chain mapping done in perm_c/2, which calls perm/2.)
	    perm_c(Goal, VGoal),
#if DEBUG_COMPILER
	stats(x,10),
#endif
	    F/fixp, R/repp,
	    {map_terms(F, R, Goal, PGoal)},
#if DEBUG_COMPILER
	stats(x,11),
#endif
	    map_terms(F, R):form,
#if DEBUG_COMPILER
	stats(x,12),
#endif
		%************
		% 3. Reduce length of deref. chain for new vars:
		% This is necessary to be consistent with flow analysis.
		% (Deref chain mapping done in goal_c/5, which calls goal/5.)
		Form/form,
		{uninit_bag_type(mem, Form, U1)},
#if DEBUG_COMPILER
	stats(x,13),
#endif
		    %********
		    % 4. Compile the goal:
	            goal_c(PGoal, NGoal, Data1, Data2, After):umem(U2,U1),
		    %********
		{sort(U2, USet)},
		make_indirect(USet, Ind),
		append(USet):fixi,
		append(Ind):repi,
		x_call_moves_post_c2(Data1, XGoal),
		args_post_c2(Data2, AGoal),
		[After]:form, % Must be done after args_post.  WHY?
			      % Seems to lead to deref bug of C in test71.pl.
		% [USet]:fixi,
		% [Ind]:repi,
		%************
	    map_terms(R, F):form,
	    %****************
	insert(OutGoalF, OutF):form,
	{combine_formula(OutGoalF, AdjRestF, OutF)},
	%********************
	body(Body, EFlags, NBody).

% Add all remaining uninit goals to the last goal's formula:
% This ensures all uninits are init before the last goal, for tail call opt.
last_goal_adjust(true, InGoalF, RestF, AdjInGoalF, AdjRestF) :- !,
	split_uninit(RestF, UnF, AdjRestF),
	combine_formula(UnF, InGoalF, AdjInGoalF).
last_goal_adjust(Body, InGoalF, RestF, InGoalF, RestF) :- \+Body=true, !.

% Flags those goals that have already been expanded in efficient_entry:
union_conj_eff((A,B), Body, (A,NewBody), (yes,EFlags)) :-
	union_conj_eff(B, Body, NewBody, EFlags).
union_conj_eff(true,  Body, Body, no).

%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%

% Dereference chain transformation:

% Bypass the extra link in the dereference chain caused by the binding of
% new variables (incl. uninit mem).  Every occurrence X of a new variable
% that has been initialized is replaced by [X] (an extra indirection).
% This speeds up later dereferencing of that value & also guarantees
% that all variables considered dereferenced by flow analysis are really so.
% For correctness, 'pref' allocation is not done for variables that get an
% extra indirection.

% For each goal in the clause:
goal_c(PGoal, NewNGoal, Data1, Data2, After) -->>
	I/fixi, {cons(I)}, !,
	R/repi,
	goal(PGoal, NGoal, Data1, Data2, After):[code(Code,[])],
	% Replace variable by an extra indirection:
	map_instr_list(Code, I, R):code,
	{map_varlist(NGoal, NewNGoal, I)}.
goal_c(PGoal, NGoal, Data1, Data2, After) -->>
	goal(PGoal, NGoal, Data1, Data2, After).

% head_moves_post generates code, so it too must do mapping:
head_moves_post_c(Head, URegs, NewVL, I, R) -->
	{cons(I)}, !,
	{head_moves_post(Head, URegs, VL, Code, [])},
	map_instr_list(Code, I, R),
	{map_varlist_list(VL, NewVL, I)}.
head_moves_post_c(Head, URegs, VL, _, _) -->
	head_moves_post(Head, URegs, VL).

% perm/2 generates code too, so it must also do indirection mapping:
perm_c(Goal, NewVGoal) -->>
	I/fixi, {cons(I)}, !,
	R/repi,
	perm(Goal, VGoal):[code(Code,[])],
	map_instr_list(Code, I, R):code,
	{map_varlist(VGoal, NewVGoal, I)}.
perm_c(Goal, VGoal) -->>
	perm(Goal, VGoal).

% x_call_moves_post/6 generates code after the call, so it must also do mapping:
% Must do this in two steps since it must use the UPDATED fixi and repi.
% 1. Save the arguments in goal/4:
x_call_moves_post_c1(Goal, URegs, data(Goal, URegs)).

% 2. Do x_call_moves_post/6 with updated fixi & repi in body/2:
x_call_moves_post_c2(data(Goal, URegs), VGoal) -->>
	I/fixi, {cons(I)}, !,
	R/repi,
	x_call_moves_post(Goal, URegs):[vl(Vl,[]),code(Code,[])],
	map_instr_list(Code, I, R):code,
	{map_varlist_goal(Vl, VGoal, I)}.
x_call_moves_post_c2(data(Goal, URegs), '$varlist'(Vl)) -->> !,
	x_call_moves_post(Goal, URegs):[vl(Vl,[]),code].
x_call_moves_post_c2(none, '$varlist'([])) -->> [].

% args_post/3 generates code after the call, so it must also do mapping:
% Must do this in two steps since it must use the UPDATED fixi and repi.
% 1. Save the arguments in goal/4:
args_post_c1(Flags, Args, NArgs, data(Flags,Args,NArgs)).

% 2. Do args_post with updated fixi & repi in body/2:
args_post_c2(data(Flags,Args,NArgs), VGoal) -->>
	I/fixi, {cons(I)}, !,
	R/repi,
	args_post(Flags, Args, NArgs):[vl(Vl,[]),code(Code,[])],
	map_instr_list(Code, I, R):code,
	{map_varlist_goal(Vl, VGoal, I)}.
args_post_c2(data(Flags,Args,NArgs), '$varlist'(Vl)) -->> !,
	args_post(Flags, Args, NArgs):vl(Vl,[]).
args_post_c2(none, '$varlist'([])) -->> [].

make_indirect([], []).
make_indirect([X|USet], [[X]|Ind]) :- make_indirect(USet, Ind).

% Remove 'pref' annotation if one of the preferred variables is an indirection:
% Create a new varlist to replace the old one.
map_varlist(Body, Varlist, I) :-
	bodylist(Body, VL, []),
	map_varlist_goal(VL, Varlist, I).

map_varlist_goal(VL, '$varlist'(NewVL,Link), I) :-
	map_varlist_list(VL, I, NewVL, Link).

map_varlist_list(VL, NewVL, I) :-
	map_varlist_list(VL, I, NewVL, []).

map_varlist_list([], _) --> [].
map_varlist_list([X,Y,Z|VL], I) -->
	{X==pref},
	{(memberv(Y, I) ; memberv(Z, I))},
	!,
	[Y,Z],
	map_varlist_list(VL, I).
map_varlist_list([X|VL], I) --> [X],
	map_varlist_list(VL, I).

%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%

% *** Generate code for goals where each argument has 3x3 possibilities:
% Method: 
%	0. get required modes of the goal from tables.
%	1. call one_arg_pre for all Arg-NewArg pairs.
%	2. generate code for the call itself.
%	3. add pred's "after" modes to current formula.
%	4. call one_arg_post for all Arg-NewArg pairs.
% Wrapped calls ('$body' calls created by segment.pl)
% need minimal support (i.e. only passing arguments):
goal(G, '$varlist'(V1), Data, none, true) -->>
	{call_p(G)},
	{unwrap_goal(G, Goal, yes)}, !,
	% {varbag(Goal, Varbag)},
	init_uninit(Goal):vl(V1,V2),
	{functor(Goal, N, A)},
	{gensym("$e_", N/A, Np)},
	unwrap_form(G, Np/A):form,
	Form/form,
	{uninit_set_type(reg, Form, URegs)},
	x_call_moves_pre(Goal, URegs, V2, V3):code,
	{fence_if_die(Goal, V3, [])},
	[call(Np/A)]:code,
	{x_call_moves_post_c1(Goal, URegs, Data)},
	unionv(URegs):sf,
	remove_vars,
	remove_all_uninit.
% Standard calls need lots of support:
goal(G, VarList, none, Data, After) -->>
	{call_p(G)},
	{unwrap_goal(G, Goal, no)}, !,
	{functor(Goal, N, _A)},
	{Goal=..[N|Args]},
	{VarList=('$varlist'(Vpre),VT,'$varlist'(Vm),VGoal)},
	parameter_setup(Goal, Flags, IReq):vl(Vpre,Vm1),
#if DEBUG_COMPILER
	stats(x,15),
#endif
	args_pre(Flags, Args, NArgs):vl(Vm1,[]),
#if DEBUG_COMPILER
	MyF/form, 
	{stats(x,data16(ireq(IReq),form(MyF)))},
#endif
	{NGoal=..[N|NArgs]},
	rtests_m(IReq, VT):[form,code],
#if DEBUG_COMPILER
	stats(x,17),
#endif
	warn_fail(G):form,
	%% {append(Args, NArgs, AllArgs)},
	init_uninit(pair(Args,NArgs)):vl(Vm,[]),
#if DEBUG_COMPILER
	stats(x,18),
#endif
	the_call(Goal, NGoal, VGoal, Flags, NArgs),
	remove_all_uninit,
	{after(Goal, TAfter)},
	{tmpdrf_to_rderef(TAfter, After)},
	{map_vars(Args, NArgs, After, NAfter)},
	% Use logical_simplify here?
	[NAfter]:form,
	{args_post_c1(Flags, Args, NArgs, Data)}.
	% args_post(Flags, Args, NArgs):vl(Vpost,[]).
% Unification goal:
goal(X=T, '$varlist'(Vlist), none, none, true) -->>
	% {unify_p(X=T)}, !,
	% unify handles all explicit variables in X=T:
	%%%{varbag(X=T, Varbag)},
	init_uninit(X=T):vl(Vlist,Vmid),
	unify_g(X=T, Vmid).

tmpdrf_to_rderef( true, true ).
tmpdrf_to_rderef( tmpdrf(X), rderef(X) ).
tmpdrf_to_rderef( (X,Y), (RX,RY) ) :-
	tmpdrf_to_rderef( X, RX ),
	tmpdrf_to_rderef( Y, RY ).
tmpdrf_to_rderef( (X;Y), (RX;RY) ) :-
	tmpdrf_to_rderef( X, RX ),
	tmpdrf_to_rderef( Y, RY ).
tmpdrf_to_rderef( X, X ).

% Ensure that there are no double indirections in unify code:
% This ensures correctness; maybe more efficient code would result if
% some of the cases are handled in the write-once permanent transformation.
unify_g(X=T, Vm) -->> {var(X), compound(T)},
	I/fixi, {memberv(X, I)}, % X will have an extra indirection.
	F/form, {\+implies(F,unbound(X))}, % X needs read-mode unification.
	!,
	unify_goal((X=Z,Z=T), Vm).
unify_g(T=X, Vm) -->> {var(X), compound(T)},
	I/fixi, {memberv(X, I)}, % X will have an extra indirection.
	F/form, {\+implies(F,unbound(X))}, % X needs read-mode unification.
	!,
	unify_goal((X=Z,Z=T), Vm).
unify_g(X=T, Vm) -->> unify_goal(X=T, Vm).

% When the mode formula becomes fail:
warn_fail(G, InF, InF) :- InF=fail, !,
	warning(['Bad require modes--the goal ',G,' can never be reached.']).
warn_fail(_, InF, InF).

% Unwrap the possible wrapping done in segment.pl:
unwrap_goal('$body'((Goal:-_),_,_), Goal, yes) :- !.
unwrap_goal(Goal, Goal, no).

% Attach the mode formula to the end of the Forms list:
unwrap_form('$body'((_Goal:-_),_,Entries), NpAr, F, F) :- !,
	end_of_list(Entries, E), E=[entry(NpAr,F)|_].
unwrap_form(_, _, F, F).

end_of_list(L, E) :- var(L), !, L=E.
end_of_list(L, E) :- nonvar(L), !, L=[_|T], end_of_list(T, E).

% Initialize all uninitialized variables in a formula which are not in 
% the term T.  The variables in T are assumed to be taken care of elsewhere.
% For calls T contains both Args and NArgs, which are handled by args_pre and
% args_post.
% For unifications T contains all of the variables in the unification.
init_uninit(T) -->> InF/form,
	{varbag(T, VB)},
	init_uninit(VB, InF):init(Init,[]),
	remove_uninit(Init).

init_uninit(L, (A,B)) -->> !, init_uninit(L, A), init_uninit(L, B).
init_uninit(L,  Goal) -->> {an_uninit_mode(Goal,mem,V), \+memberv(V,L)}, !,
	pragma_tag(V, var),
	[V]:init, [V]:vl, [V]:sf, [move(V,[V])]:code.
init_uninit(L,  Goal) -->> {an_uninit_mode(Goal,reg,V), \+memberv(V,L)}, !,
	[V]:init, new_var_nf(V).
init_uninit(_L,  _Goal) -->> [].

% Initialize a set of uninit variables:
init_uninit_set([], _) -->> !.
init_uninit_set([V|Vars], UMSet) -->> {inv(V,UMSet)}, !,
	pragma_tag(V, var),
	[V]:vl, [V]:sf, [move(V,[V])]:code,
	init_uninit_set(Vars, UMSet).
init_uninit_set([V|Vars], UMSet) -->> {\+inv(V,UMSet)}, !,
	new_var_nf(V),
	init_uninit_set(Vars, UMSet).

macro_expand(Head, Code, Link, Varlist, Varlink, InSF, OutSF) :-
	macro(Head, Code, Link, Varlist, Varlink, Vars),
	sort(Vars, Vs),
	unionv(Vs, InSF, OutSF).

% *** The call itself:
% Compile the call itself & return the modified goal needed for regalloc.
% A call that is expanded: (usually a built-in)
% (It is assumed the expanded call will do no unification.)
the_call(Goal, NGoal, VGoal, _, _NArgs) -->>
	expand(Goal, NGoal, VGoal):[form,code], !.
the_call(_, NGoal, '$varlist'(V1,V3), _, _) -->>
	macro_expand(NGoal):[code,vl(V1,V2),sf], !,
	{fence_if_die(NGoal, V2, V3)}.
% A call with fixed registers that is not expandable:
the_call(_, NGoal, '$varlist'(V1), Flags, NArgs) -->>
	{\+anyregs(NGoal)}, !,
#ifdef LOW_REG
	{L = LOW_REG},
#else
	{low_reg(L)},
#endif
	call_moves_pre(L, Flags, NArgs, V1, V2):code,
	{fence_if_die(NGoal, V2, V3)},
	{functor(NGoal, N, A)},
#if DEBUG_COMPILER
	stats(x,19),
#endif
	call_instruction(N/A, NGoal),
	call_moves_post(L, Flags, NArgs, V3, []):code,
	remove_vars.
% A call with any registers that is not expandable:
the_call(_, NGoal, NGoal, _, _) -->>
	{anyregs(NGoal)}, !,
	[call(NGoal)]:code,
	{functor(NGoal, _, _A)},
	remove_vars.

% Choose between standard call (needing allocate),
% one level simple_call (which doesn't need allocate),
% and inline compilation of a dummy stree:
call_instruction(NaAr, _) -->> DList/dlist,
	{S=stree(NaAr,_,_,_,_,_,_)},
	{member(S, DList)}, !,
	compile_stree(S, nopeep, jump(_), noheader):code.
call_instruction(NaAr, Goal) -->> {survive(Goal)}, !, [simple_call(NaAr)]:code.
call_instruction(NaAr, Goal) -->> {\+survive(Goal)}, !, [call(NaAr)]:code.

% *** Preamble to goal parameter passing:
% Calculate flags; initialize the uninit vars that need it;
% and return the required initialized modes.
parameter_setup(Goal, Flags, IReq) -->>
	{functor(Goal, N, A)},
	{Goal=..[N|Args]},

	% Initialize duplicate arguments that are uninitialized,
	% i.e. first occurrences and given uninitialized variables. 
	Form1/form,
	SF1/sf,
	{uninit_set(Form1, USet)},
	{uninit_set_type(mem, Form1, UMSet)},
	{term_dupset_varset(Goal, DSet, VSet)},
	{diffv(VSet, SF1, New)},
	{unionv(New, USet, X)},
	{intersectv(DSet, X, InitSet)},
	{warn_dup_uninit(Goal, InitSet)},
	init_uninit_set(InitSet, UMSet),
	remove_uninit(InitSet),

	% Get flags of given arguments:
	Form2/form,
	SF2/sf,
	{uninit_set_type(reg, Form2, GRSet)},
	{uninit_set_type(mem, Form2, GMSet)},
	{get_given_flags(GRSet, GMSet, SF2, Args, Flags)},

	% Get flags of required arguments:
	{require(Goal, Req)},
	{split_uninit(Req, UReq, IReq)},
	{uninit_set_type(reg, UReq, RRSet)},
	{uninit_set_type(mem, UReq, RMSet)},
	{get_req_flags(RRSet, RMSet, Args, Flags)},

	% Warning if a required uninit is given an init:
	{warn_req_uninit(1, Goal, Flags, N/A)}.

warn_dup_uninit(_, []) :- !.
warn_dup_uninit(Goal, [X]) :- !,
	comment(Goal, ['Argument ',X,' of ',Goal,' is duplicated.']).
warn_dup_uninit(Goal, S) :- cons(S), !,
	comment(Goal, ['Arguments ',S,' of ',Goal,' are duplicated.']).

warn_req_uninit(_, _, [], _) :- !.
warn_req_uninit(I, Goal, [flag(ini,mem)|Flags], NaAr) :- !,
	arg(I, Goal, X),
	warning(Goal, ['Argument ',X,' of ',Goal,
		       ' is given an init but requires an uninit.']),
	I1 is I+1,
	warn_req_uninit(I1, Goal, Flags, NaAr).
warn_req_uninit(I, Goal, [_|Flags], NaAr) :-
	I1 is I+1,
	warn_req_uninit(I1, Goal, Flags, NaAr).

% Type of argument a predicate is given:
get_given_flags(_, _, _, [], []) :- !.
get_given_flags(GRSet, GMSet, InSF, [A|Args], [flag(F,_)|Flags]) :-
	get_given_one(GRSet, GMSet, InSF, A, F),
	get_given_flags(GRSet, GMSet, InSF, Args, Flags).

% Order is important here:
% In particular, an uninit(mem) variable may or may not be an element of SF.
% The argument of reg(_) gives the origin of an uninit reg argument: either
% it comes from an uninit mode, or it is simply because the arg it notin SF.
% In the first case, need to pass result out from register.
% In the second case, allowed initialize the variable first.
% (Study this difference more.)
get_given_one(_GR, _GM, _SF, A, ini) :- nonvar(A), !.
get_given_one(_GR, GM, _SF, A, mem) :- var(A), inv(A, GM), !.
get_given_one(_GR, _GM, SF, A, ini) :- var(A), inv(A, SF), !.
get_given_one(_GR, _GM, SF, A, reg(sf)) :- var(A), \+inv(A, SF), !.
get_given_one(GR, _GM, _SF, A, reg(uni)) :- var(A), inv(A, GR), !.

% Type of argument a predicate is required to have:
get_req_flags(_, _, [], []) :- !.
get_req_flags(RRSet, RMSet, [A|Args], [flag(_,F)|Flags]) :-
	get_req_one(RRSet, RMSet, A, F),
	get_req_flags(RRSet, RMSet, Args, Flags).

% Order is important here:
get_req_one(_RR, RM, A, mem) :- inv(A, RM), !.
get_req_one(RR, _RM, A, reg) :- inv(A, RR), !.
get_req_one(_RR, _RM, _A, ini). % Defaulty case.

% *** Set up the arguments for the call:
args_pre([], [], []) -->> !.
args_pre([flag(F1,F2)|Flags], [A|Args], [B|NArgs]) -->>
	one_arg_pre(F1, F2, A, B),
	args_pre(Flags, Args, NArgs).

% *** Fix up arguments after the call:
args_post([], [], []) -->> !.
args_post([flag(F1,F2)|Flags], [A|Args], [B|NArgs]) -->>
	one_arg_post(F1, F2, A, B),
	args_post(Flags, Args, NArgs).

% Information about the arguments for one_arg_pre and one_arg_post:

% It is important to remember that the sf values are updated in
% args_pre and args_post; it is not done in call_moves_pre or call_moves_post.
% The given type reg(T) gives the source of the uninit-ness: T in {uni, sf}.
% Reg(uni) arguments are handled differently from reg(sf) arguments; both ways
% are correct, but sometimes one is more efficient than the other.
% The use of new_var(A,B) with two arguments reduces the number of references
% to the environment (e.g. in (main:-a(X),a(Y),b(X,Y))).

% First argument:
% reg(T) argument A is given uninit(reg,A) OR (var(A) & A notin InSF) (1st occ).
% mem	 argument A is given uninit(mem,A).
% ini	 argument A is given an initialized argument (default).

% Second argument:
% reg	predicate requires uninit(reg,A).
% mem	predicate requires uninit(mem,A).
% ini	predicate requires an initialized argument (default).

% Before the call operation:
% (Uninit modes are removed in goal, not here.)
% (Umem vars are those with an extra link.)
one_arg_pre(reg(_),reg, A,A) -->> !.
one_arg_pre(mem,reg, A,_B) -->> !,
	[A]:umem.
one_arg_pre(ini,reg, _A,_B) -->> !.
one_arg_pre(reg(uni),mem, _A,B) -->> !, [B]:sf,
	[B]:umem,
	[B,B]:vl,
        {tag(var, Tvar)},
        [move(Tvar^r(h),B),adda(r(h),1,r(h))]:code,
#if HEAP_ALIGN_2
	[pad(1)]:code,
#endif
	true.
one_arg_pre(reg(sf), mem, A,B) -->> !, [A,B]:sf,
	[A,B]:umem,
	[A,pref,A,B,B]:vl,
        {tag(var, Tvar)},
        [move(Tvar^r(h),A),move(Tvar^r(h),B),adda(r(h),1,r(h))]:code,
#if HEAP_ALIGN_2
	[pad(1)]:code,
#endif
	true.
one_arg_pre(mem,mem, A,A) -->> !,
	[A]:umem.
one_arg_pre(ini,mem, _A,B) -->> !, [B]:sf,
	[B]:umem,
        [B,B]:vl,
        {tag(var, Tvar)},
        [move(Tvar^r(h),B),adda(r(h),1,r(h))]:code,
#if HEAP_ALIGN_2
	[pad(1)]:code,
#endif
	combine_formula(uninit(B)):form.
one_arg_pre(reg(uni),ini, _A,B) -->> !,
	[B]:umem,
	new_var(B).
one_arg_pre(reg(sf), ini, A,B) -->> !,
	[A,B]:umem,
	new_var(A, B).
one_arg_pre(mem,ini, A,B) -->> !, [B]:sf,
	[A,B]:umem,
	[A,pref,A,B]:vl,
	pragma_tag(A, var),
	[move(A,[A]),move(A,B)]:code,
	combine_formula((deref(A),var(A),A==B)):form.
one_arg_pre(ini,ini, A,B) -->> !,
	{varset(A, AVars)},
	SF/sf, {diffv(AVars, SF, New)},
	difflist(New):umem,
	create_arg(A, B).

% After the call operation:
one_arg_post(reg(_),reg, A,A) -->> !, [A]:sf.
% After the call A is still an uninit mem:
one_arg_post(mem,reg, A,B) -->> !, [B]:sf, [B,A]:vl, [move(B,A)]:code.
one_arg_post(ini,reg, A,B) -->> !, [B]:sf, unify(B=A):[sf,vl,form,code].
one_arg_post(reg(uni),mem, A,B) -->> !, [A]:sf, [B,A]:vl, [move(B,A)]:code.
one_arg_post(reg(sf), mem, _,_) -->> !.
one_arg_post(mem,mem, _,_) -->> !.
one_arg_post(ini,mem, A,B) -->> !, unify(B=A):[sf,vl,form,code].
one_arg_post(reg(uni),ini, A,B) -->> !, [A]:sf, [B,A]:vl, [move(B,A)]:code.
one_arg_post(reg(sf), ini, _,_) -->> !.
one_arg_post(mem,ini, _,_) -->> !.
one_arg_post(ini,ini, _,_) -->> !.

%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%

% Utilities for moving arguments to and from registers & variables
% for the head & for body goals.
% Note the special handling of uninitialized register arguments.

% Generate a sequence of moves to successive argument registers: (not used)
%call_moves(_, []) --> !.
%call_moves(I, [X|NArgs]) --> !,
%	[move(X,r(I))],
%	{I1 is I+1},
%	call_moves(I1, NArgs).

% Generate code for head:
% Generate a sequence of moves from registers to non-uninit(reg) variables:
% Return OutSF and Varlist (uninit(reg) arguments are not in them).
head_moves_pre(Head, URegs, OutSF, VL) -->
	{Head=..[_H|Args]},
#ifdef LOW_REG
	{L = LOW_REG},
#else
        {low_reg(L)},
#endif
        head_moves_pre_2(Args, L, URegs, VL),
        {sort(Args, ArgVars)},
	{diffv(ArgVars, URegs, OutSF)}.

head_moves_pre_2([], _, _, []) --> !.
head_moves_pre_2([X|NArgs], I, URegs, VL) --> {inv(X, URegs)}, !,
	{I1 is I+1},
	head_moves_pre_2(NArgs, I1, URegs, VL).
head_moves_pre_2([X|NArgs], I, URegs, [pref,r(I),X|VL]) -->
	[move(r(I),X)],
	{I1 is I+1},
	head_moves_pre_2(NArgs, I1, URegs, VL).

% Generate a sequence of moves from uninit(reg) variables to the registers
% that must contain their values:
head_moves_post(Head, URegs, VL) -->
	head_moves_post_2(URegs, Head, VL).

head_moves_post_2([], _, []) --> [].
head_moves_post_2([X|URegs], Head, [pref,X,R|VL]) -->
	{head_reg(Head, X, R)},
	[move(X,R)],
	head_moves_post_2(URegs, Head, VL).

% Generate a sequence of moves to from vars to non-uninit(reg) arg. registers:
% This is done BEFORE the call instruction.
x_call_moves_pre(Head, URegs, VL, L) -->
	{varset(Head, HVars)},
	{diffv(HVars, URegs, CallSet)},
	x_call_moves_pre_2(CallSet, Head, VL, L).

x_call_moves_pre_2([], _, VL, VL) --> [].
x_call_moves_pre_2([X|Set], Head, [pref,X,R|VL], L) -->
	{head_reg(Head, X, R)},
	[move(X,R)],
	x_call_moves_pre_2(Set, Head, VL, L).

% Generate a sequence of moves from uninit(reg) argument registers to vars:
% This is done AFTER the call instruction.
x_call_moves_post(Head, URegs, VL, L) -->
	x_call_moves_post_2(URegs, Head, VL, L).

x_call_moves_post_2([], _, VL, VL) --> [].
x_call_moves_post_2([X|URegs], Head, [pref,R,X|VL], L) -->
	{head_reg(Head, X, R)},
	[move(R,X)],
	x_call_moves_post_2(URegs, Head, VL, L).

% Generate a sequence of moves to non-uninit(reg) argument registers:
% This is done BEFORE the call instruction.
call_moves_pre(_, [], [], VL, VL) --> !.
call_moves_pre(I, [flag(_,reg)|Flags], [_|NArgs], VL, L) --> !,
	{I1 is I+1},
	call_moves_pre(I1, Flags, NArgs, VL, L).
call_moves_pre(I, [_|Flags], [X|NArgs], [pref,X,r(I)|VL], L) -->
	[move(X,r(I))],
	{I1 is I+1},
	call_moves_pre(I1, Flags, NArgs, VL, L).

% Generate a sequence of moves from uninit(reg) argument registers:
% This is done AFTER the call instruction.
call_moves_post(_, [], [], VL, VL) --> !.
call_moves_post(I, [flag(_,reg)|Flags], [X|NArgs], [pref,r(I),X|VL], L) --> !,
	[move(r(I),X)],
	{I1 is I+1},
	call_moves_post(I1, Flags, NArgs, VL, L).
call_moves_post(I, [_|Flags], [_|NArgs], VL, L) -->
	{I1 is I+1},
	call_moves_post(I1, Flags, NArgs, VL, L).

%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%

% Extension of clause_code to handle write-once permanent variables.

% Two routines are defined in this section: perm/2 and find_gperms/2.
% Perm/2 ensures that global permanent variables in a goal are
% renamed if binding to them could take place.  Old permanent
% variables are dereferenced into the extra variables.

% Notes:
% 1. The permanents that should be renamed are the initialized global perms
%    that are in:
%    1. If   survive(Goal) then (vars to be dereffed) U (bindset)
%    2. If \+survive(Goal) then (vars to be dereffed)
%    where:
%       (vars to be dereffed) = (required dereffed) - (already dereffed)
%    Justification: binding of a survive goal arg changes the value in the
%    current environment, so it requires a new permanent.  Binding of a
%    \+survive goal arg doesn't change the value in the current environment,
%    so it doesn't need to be renamed in the current environment.
% 2. During execution of body/2, accumulators form and goal are kept with
%    their original variables & only mapped for goal/2.  Accumulators vl, sf,
%    and code always use extra variables.
% 3. Initialization of global permanent variables is not done here, which
%    should be ok, since this code only initializes the variables which it
%    creates, i.e. extra variables.

% Rename the permanent variables in a goal if necessary &
% generate a move(Pi,Ei) or deref(Pi,Ei) for them.
% The mapping Q->Qp from old permanents to new permanents
% is represented as a pair of lists Q and Qp.
% Mapping is done efficiently by continuing to use the original Perms
% set instead of continually updating it for each goal.
#if WRITE_ONCE
perm(Goal, '$varlist'(VList)) -->>
	!,
	Form/form,
	{vars_to_rename(Goal, Form, Vs)},
	Perms/gperms,
	{intersectv(Vs, Perms, Ws)},
	SoFar/sf,
	{intersectv(Ws, SoFar, Q)},
	{copy_term(Q, X), sort(X, Qp)}, % 24.9
	update_mapping(Q, Qp, Qold),
	init_extra_vars(Q, Qp, Qold):vl(VList,[]).
#else
perm(_Goal, '$varlist'([])) -->>
	!.
#endif

% The permanents that should be renamed are
% the initialized global perms that are in:
% 1. If   survive(Goal) then (vars to be dereffed) U (bindset)
% 2. If \+survive(Goal) then (vars to be dereffed)
% where:
% (vars to be dereffed) = (required dereffed) - (already dereffed)
vars_to_rename(Goal, Form, Vs) :-
	survive(Goal), !,
	vars_to_be_dereffed(Goal, Form, Ds),
	bindset(Goal, Form, Bs),
	unionv(Ds, Bs, Vs).
vars_to_rename(Goal, Form, Vs) :-
	\+survive(Goal), !,
	vars_to_be_dereffed(Goal, Form, Vs).

vars_to_be_dereffed(Goal, Form, Ds) :-
	require(Goal, Req),
	split_deref(Req, DReq),
	varset(DReq, Rs),
	not_deref(Rs, Form, Ds).

not_deref([], _, []) :- !.
not_deref([X|Xs], F, [X|Ns]) :- \+implies(F, deref(X)), !, not_deref(Xs, F, Ns).
not_deref([_|Xs], F, Ns) :- not_deref(Xs, F, Ns).

% Update the mapping f1:IF->IR to f2:OF->OR with a new mapping f3:Q->Qp.
% I.e. if X maps to Xold in f1, and f3 maps X to Xp,
% then f2 will also map X to Xp.
% Also returns the mapping f4:Q->Qold.
update_mapping(Q, Qp, Qold, IF, OF, IR, OR) :-
	map_terms(IF, IR, Q, Qold),
	map_terms(Qold, Qp, IR, MR),
	sort(Q, Qs), % TG 3/22/93 Added sorts for diffv
	sort(IF, IFs),
	diffv(Qs, IFs, QOUT),
	map_terms(Q, Qp, QOUT, QOUTp),
	append(QOUTp, MR, OR),
	append(QOUT, IF, OF).

% Insert a move or deref instruction to initialize the extra vars:
init_extra_vars([], [], []) -->> !.
init_extra_vars([X|Q], [Xp|Qp], [Xold|Qold]) -->>
	init_extra_var(X, Xp, Xold),
	init_extra_vars(Q, Qp, Qold).

init_extra_var(X, Xp, Xold) -->>
	Form/form,
	{implies(Form, deref(X))}, !,
	[Xp]:sf,
	[pref,Xold,Xp]:vl,
	[move(Xold,Xp)]:code.
init_extra_var(X, Xp, Xold) -->>
	[Xp]:sf,
	[pref,Xold,Xp]:vl,
	[deref(Xold,Xp)]:code,
	[deref(X)]:form.

%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%

% Find all the global permanent variables:
% (Note that this work is repeated in a more refined way by clause_allocate
% which will in addition find the local permanents and the extra vars which
% are permanent.)

find_gperms(Cl, Perms) :-
	split(Cl, Head, Body),
        varset(Head, HVars),
	gpermvars(Body, HVars, _Vars, [], _Half, [], Perms).

gpermvars(true) -->> !.
gpermvars((Goal,Body)) -->>
	gpermstep(Goal),
	gpermsurv(Goal),
        gpermvars(Body).

% Step over a single goal in the permanent variable calculation:
gpermstep(Goal) -->>
	{varset(Goal, GVars)},
	Half/half,
        {intersectv(GVars, Half, P)},
	[P]:perms,
	[GVars]:vars.

gpermsurv(Goal) -->> {survive(Goal)}, !.
gpermsurv(Goal) -->> {\+survive(Goal)}, !, Vars/vars, [Vars]:half.

%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%

% Replace a call by a more efficient version of the call:
% The modal_entry/2 predicate is entered as a compiler directive.
% It defines a tree of specialized entry points for any goal.
% This is used to replace calls to builtins by faster versions,
% depending on the input mode.

% Used in body predicate of clause_code:
% To get a better specialization, this entry point adds uninit and void modes
% to Form.
efficient_entry(Goal, EGoal, Voids, Form, Form, SF, SF) :-
	modal_entry(Goal, Tree),
	add_uninit_void(Goal, SF, Voids, Form, NewF),
	tree_trav_entry(Tree, NewF, EGoal),
	!,
#if DEBUG_COMPILER
	comment(['Replaced ',Goal,' by ',EGoal]),
	comment(Goal, ['The mode formula at this point is ',NewF]),
#endif
	true.
efficient_entry(Goal, Goal, _Voids, Form, Form, SF, SF).

% Used in flow analyzer:
% This entry point assumes that Form is as general as possible.
efficient_entry(Goal, EGoal, Form) :-
	modal_entry(Goal, Tree),
	tree_trav_entry(Tree, Form, EGoal),
	!,
#if DEBUG_COMPILER
	comment(['During analysis, replaced ',Goal,' by ',EGoal]),
	comment(Goal, ['The mode formula at this point is ',Form]),
#endif
	true.
efficient_entry(Goal, Goal, _).

tree_trav_entry(entry(EGoal), _, EGoal).
tree_trav_entry(mode(F,True,False), Form, EGoal) :-
	(implies(Form, F)
	-> tree_trav_entry(True, Form, EGoal)
	;  tree_trav_entry(False, Form, EGoal)
	).

% Add modes for goal arguments determined to be uninit or void:
% 1. uninit(either,X) modes are added for first-use singleton variables X that
%    do not have existing uninit modes.  An uninit(either,X) mode implies both
%    uninit(mem) and uninit(reg).
% 2. void(X) modes are added for void variables in the goal.
add_uninit_void(Goal, SF, Voids, InF, OutF) :-
	% Calculate (uniqvars(Goal) - SF)
	var_args(Goal, Set),
	term_dupset(Goal, Dups),
	diffv(Set, Dups, U1),
	diffv(U1, SF, Uni1),
	% Uninits = (uniqvars(Goal) - SF) - already_uninit
	uninit_set(InF, Uni2),
	diffv(Uni1, Uni2, Uni),
	make_uninit(Uni, F1, true),
	% GVoids = vars(Goal) n Voids = (uniqvars(Goal) - SF) n Voids
	intersectv(Uni1, Voids, GVoids),
	make_voids(GVoids, F2, F1),
	union_formula(F2, InF, F3),
	squeeze_conj(F3, OutF).

make_uninit([]) --> [].
make_uninit([X|Uni]) --> co(uninit(either,X)), make_uninit(Uni).

make_voids([]) --> [].
make_voids([X|GVoids]) --> co(void(X)), make_voids(GVoids).

%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%
