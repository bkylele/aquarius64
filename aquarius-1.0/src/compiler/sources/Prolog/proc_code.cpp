/*
 * compiler/sources/Prolog/proc_code.cpp is part of Aquarius Prolog.
 *
 * Copyright (C) 1992 Peter Van Roy, Tom Getzinger.  All rights reserved.
 */

#include "config.h"
#include "compile_options.h"

% Procedure code generation:

% Generates compiled code for procedure selection.
% This module uses clause compilation as a primitive operation.

proc_code(Head, Disj, Modes, DList, RFlag) -->
	{copy_term(Modes, (Head:-InF))}, % 24.9
	code(Head, InF, DList, RFlag, Disj), !.

% Three cases:
% 1. Generate deterministic selection:
code(Head, InF, DList, RFlag, '$case'(Name,Ident,Case)) --> !,
#if DEBUG_COMPILER
	{stats(d, det_code)},
#endif
	det_code(Head, InF, DList, RFlag, Name, Ident, Case).
% 2. Generate a choice-block:
code(Head, InF, DList, RFlag, Disj) -->
	{disj_p(Disj)}, !,
#if DEBUG_COMPILER
	{stats(d, choice_block)},
#endif
	choice_block(Head, InF, DList, RFlag, Disj).
% 3. A single clause:
code(Head, InF, DList, RFlag, Goal) -->
	{\+disj_p(Goal)},
	{\+Goal='$case'(_,_,_)}, !,
	{flat_conj(Goal, SGoal)},
#if DEBUG_COMPILER
	{stats(d, clause_code)},
#endif
	clause_code((Head:-SGoal), DList, RFlag, InF).

%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%

% Management of choice points:

% This code calculates the minimal sets of registers that must be saved by the
% first choice and restored by the following choices.  The minimal set to be
% saved is all argument variables used in choices after the first
% and all argument variables that are uninit mem vars, minus all argument
% vars that are uninit reg vars.
% The minimal set to be restored by a clause is all argument variables
% used in the clause and all argument variables that are uninit mems, minus all
% argument vars that are uninit reg vars.
% Also inserts dereferencing instructions for those predicates in Disj which
% need them (i.e. those requiring deref arguments).  This avoids
% superfluous dereferencing on backtracking.
choice_block(Head, InF, DList, RFlag, Disj) -->
	{require_derefs(Disj, InF, DVars)},
	insert_derefs(Head, DVars, InF, MidF),
	{split_disj(Disj, _, Rest)},
	{varset_disj(Rest, DisjVars)},
	{uninit_set_type(mem, InF, UMSet)},
	{uninit_set_type(reg, InF, URSet)},
	{unionv(UMSet, DisjVars, SV)},
	{diffv(SV, URSet, SaveVars)},
	{varset_numset(Head, SaveVars, All)},
	choice_block(Head, MidF, All, UMSet,URSet, DList, RFlag, Disj, _, 0, _N).

choice_block(_Head, _F, _A, _U,_R, _DL, _RFlag, fail,    _, N, N) --> {N=0}, !, [fail].
choice_block(_Head, _F, _A, _U,_R, _DL, _RFlag, fail, fail, N, N) --> {N>0}, !, [].
choice_block(Head, F, A, U,R, DL, RFlag, (D;Disj), EntryLbl, I1, N) --> !,
	{I is I1+1},
	[label(EntryLbl)],
	{functor(Head, _, _Arity)},
	cp_instr(A, U, R, D, Head, I, N, Disj, RetryLbl),
#if DEBUG_COMPILER
	{stats(d, I)},
#endif
	code(Head, F, DL, RFlag, D),
	choice_block(Head, F, A, U,R, DL, RFlag, Disj, RetryLbl, I, N).
choice_block(Head, F, A, U,R, DL, RFlag, Goal, EntryLbl, I, N) -->
	{\+disj_p(Goal)}, !,
	choice_block(Head, F, A, U,R, DL, RFlag, (Goal;fail), EntryLbl, I, N).

cp_instr(  _, _, _, _,    _, 1, _, fail,   _) --> !.
cp_instr(All, _, _, _,    _, I, N,    _, Lbl) --> {I=:=1}, !,
	[choice(I/N,All,Lbl)].
cp_instr(All, U, R, D, Head, I, N,    _, Lbl) --> {I>1}, !,
	{varset_conj(D, DVars)},
	{unionv(U, DVars, RV)},
	{diffv(RV, R, RestoreVars)},
	{varset_numset(Head, RestoreVars, DNums)},
	{format_numset(All, DNums, Nums)},
	[choice(I/N,Nums,Lbl)].

% Given a head containing variable arguments and a set of variables this
% predicate constructs a set of registers numbers corresponding to the
% variables in the head that are part of the variable set.
varset_numset(Head, VarSet, NumSet) :-
	functor(Head, _, Arity),
#ifdef LOW_REG
	Low = LOW_REG,
#else
	low_reg(Low),
#endif
	varset_numset(1, Arity, Head, VarSet, Low, NumSet).

varset_numset(I, Arity, _Head, _VarSet, _Low, []) :- I>Arity, !.
varset_numset(I, Arity, Head, VarSet, Low, NumSet) :- I=<Arity, !,
	arg(I, Head, A),
	N is Low+(I-1),
	incl_if_inv(A, VarSet, N, NumSet, NumSet2),
	I1 is I+1,
	varset_numset(I1, Arity, Head, VarSet, Low, NumSet2).

incl_if_inv(A, VarSet, N) -->   {inv(A, VarSet)}, !, [N].
incl_if_inv(A, VarSet, _N) --> {\+inv(A, VarSet)}, !.

% Calculate the set of variables needed by a disjunction:
varset_disj(Disj, Set) :- varbag_disj(Disj, Bag, []), sort(Bag, Set).

varbag_disj((A;B)) --> !, varbag_disj(A), varbag_disj(B).
varbag_disj(Conj) --> varbag_conj(Conj).

% Calculate the set of variables needed by a conjunction:
% Recognize that '$body' goals need different handling.
varset_conj(Conj, Set) :- varbag_conj(Conj, Bag, []), sort(Bag, Set).

varbag_conj((A,B)) --> !, varbag_conj(A), varbag_conj(B).
varbag_conj('$body'(_,Vars,_)) --> !, difflist(Vars).
varbag_conj(Goal) --> varbag(Goal).

% Format the set of register numbers to be restored so that
% they correspond positionally to the set that was saved.  This is used to tell
% choices after the first what part of the choice point they need to load
% in.  Otherwise they don't know what to restore from a choice point.
format_numset([N|Try], [N|Nums], [N|Out]) :- !,
	format_numset(Try, Nums, Out).
format_numset([N|Try], [M|Nums], [no|Out]) :- N<M, !,
	format_numset(Try, [M|Nums], Out).
format_numset([_N|Try], [], [no|Out]) :- !, format_numset(Try, [], Out).
format_numset([], [], []).

% *** Could be a little sharper by keeping track of SoFar variables too ***
% Gather all required dereferencing instructions in a formula:
% Stop gathering at a unification goal that may be aliased, since any
% dereferencing done before that has to be repeated anyway.  Continue
% gathering when encountering other goals, including unification goals
% that are not aliased (i.e. which have an uninit argument).
require_derefs(Disj, Form, ReqDeref) :-
	get_kind_d(Disj, Form, deref, DBag, []),
	sort(DBag, ReqDeref).

% Traverse the disjunction:
get_kind_d((A;B), F, K) --> !, get_kind_c(A, F, K), get_kind_d_stop(A, B, F, K).
get_kind_d(A, F, K) --> get_kind_c(A, F, K).

% This predicate can be removed if register lifetime analysis is done in peep:
% Don't continue to later conj's if this one stops with an always-executed cut.
get_kind_d_stop(A, _, _, _) --> {success_to_cut(A)}, !.
get_kind_d_stop(_, B, F, K) -->
	get_kind_d(B, F, K).

% Peephole has a lower-level version of this:
success_to_cut('$cut_shallow'(_)).
success_to_cut('$cut_deep'(_)).
success_to_cut(('$cut_shallow'(_),_)).
success_to_cut(('$cut_deep'(_),_)).
success_to_cut((G,Conj)) :- succeeds(G), success_to_cut(Conj).

% Traverse a conjunction:
get_kind_c((A,B), F, K) --> !, get_kind_g(A, K), get_kind_c_stop(A, B, F, K).
get_kind_c(A, _, K) --> get_kind_g(A, K).

% Don't continue to later goals if the unification goal is a non-trivial one.
get_kind_c_stop(X=Y, _, F, _) -->
	{\+implies(F, (uninit(any,X);uninit(any,Y)))}, !.
get_kind_c_stop(_, B, F, K) -->
	get_kind_c(B, F, K).

get_kind_g(Goal, K) --> {require(Goal, Req)}, filter_kind(Req, K).

% Extract all arguments of dereference modes:
filter_kind((A,B), K) --> !, filter_kind(A, K), filter_kind(B, K).
filter_kind((A;B), K) --> !, filter_kind(A, K), filter_kind(B, K).
filter_kind(deref(X),  deref) --> {var(X)}, !, [X].
filter_kind(rderef(X), deref) --> {var(X)}, !, [X].
% filter_kind(Uninit, uninit) --> {an_uninit_mode(Uninit,mem,X), var(X)}, !,[X].
filter_kind(_, _) --> [].

% Insert dereferencing instructions:
insert_derefs(Head, DVars, InF, OutF) -->
	{varset(Head, HVars)},
	{intersectv(DVars, HVars, HDVars)},
	insert_derefs_loop(Head, HDVars, InF, OutF).

insert_derefs_loop(_Head, [], InF, InF) --> !.
insert_derefs_loop(Head, [X|Vars], InF, OutF) -->
	{head_reg(Head, X, Rx)},
	rtest(deref(X), Rx, InF, MidF, fail),
	insert_derefs_loop(Head, Vars, MidF, OutF).

%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%

% Generate deterministic code for a test-set:

% This predicate is testset-dependent.
% Given: Name, Ident of test-set, and Case into test+body.
det_code(Head, InF, DList, RFlag, Type, v(A), Case) --> 
	{type(Type)}, !,
#if DEBUG_COMPILER
	{stats(d, Type)},
#endif
	{head_reg(Head, A, Ra)},
	rtest(deref(A), Ra, InF, MidF, fail),
	{type_test(Type, A, Test)},
	rtest_in(Test, Ra, MidF, _, False),
	{logical_simplify(not(Test), NotT)},
	choice(true, Head, Test, MidF, DList, RFlag, Case,_True),
	choice(false,Head, NotT, MidF, DList, RFlag, Case,False).
det_code(Head, InF, DList, RFlag, comparison(Cond,arith), v(A,B), Case) --> !,
#if DEBUG_COMPILER
	{stats(d, comparison(Cond,arith))},
#endif
	{head_reg(Head, A, Ra)},
	{head_reg(Head, B, Rb)},
	rtest(deref(A), Ra, InF, MF1, fail),
	rtest(deref(B), Rb, MF1, MF2, fail),
	expand_cmp_det(Cond, A, B, Ra, Rb, true, True, MF2, OutF),
	{arith_test(Test, A, B, Cond)},
	{logical_simplify(not(Test), NotT)},
	choice(false,Head, NotT, OutF, DList, RFlag, Case,_False),
	choice(true, Head, Test, OutF, DList, RFlag, Case,True).
#if BAM_MODS
det_code(Head, InF, DList, RFlag, hash, v(A), Case) --> !,
# if DEBUG_COMPILER
	{stats(d, hash)},
# endif
	{head_reg(Head, A, Ra)},
	rtest(deref(A), Ra, InF, MidF, fail),
	pragma_tag_form(Ra, MidF, OutF),
	[hash(Ra,HTable)],
	insert(ElseCode, ELink),
	hash_table(Head, OutF, DList, RFlag, Case, Else, 0, Len, HTable, []),
	% The test does not hold beyond the hash table:
	{code(Head, MidF, DList, RFlag, Else, ElseCode, ELink)}.
det_code(Head, InF, DList, RFlag, switch, v(A), Case) --> !,
# if DEBUG_COMPILER
	{stats(d, switch)},
# endif
	{head_reg(Head, A, Ra)},
	rtest(deref(A), Ra, InF, OutF, fail),
	[switch(Ra,SwitchList,ElseLabel)],
	switch_list(Head, OutF, DList, RFlag, Case, Else, SwitchList, []),
	[label(ElseLabel)],
	code(Head, OutF, DList, RFlag, Else).
#else
det_code(Head, InF, DList, RFlag, hash(Type), v(A), Case) --> !,
# if DEBUG_COMPILER
	{stats(d, hash(Type))},
# endif
	{head_reg(Head, A, Ra)},
	rtest(deref(A), Ra, InF, MidF, fail),
	{type_test(Type, A, Test)},
	rtest_if_structure(Type, Test, Ra, MidF, OutF, SkipLbl),
	[hash(Type,Ra,HTable)],
	[label(SkipLbl)],
	insert(ElseCode, ELink),
	hash_table(Head, OutF, DList, RFlag, Case, Else, 0, Len, HTable, []),
	% The test does not hold beyond the hash table:
	{code(Head, MidF, DList, RFlag, Else, ElseCode, ELink)}.
det_code(Head, InF, DList, RFlag, switch(Type), v(A), Case) -->
	{tag(Type, Tag)}, !,
# if DEBUG_COMPILER
	{stats(d, switch(Type))},
# endif
	{head_reg(Head, A, Ra)},
	rtest(deref(A), Ra, InF, OutF, fail),
	[switch(Tag,Ra,VarLbl,TypeLbl,Other)],
	{type_test(Type, A, Test)},
	{disj_test(var(A), Test, VorT), not_test(VorT, NVorT)}, 
	% This order avoids an extraneous jump in VLSI-BAM translation:
	choice(other,Head, NVorT,  OutF, DList, RFlag, Case,Other),
	choice(var,  Head, var(A), OutF, DList, RFlag, Case,VarLbl),
	choice(Type, Head, Test,   OutF, DList, RFlag, Case,TypeLbl).
#endif
det_code(Head, InF, DList, RFlag, equal, v(A,B), Case) --> !,
#if DEBUG_COMPILER
	{stats(d, equal)},
#endif
	{head_reg(Head, A, Ra)},
	{head_reg(Head, B, Rb)},
	rtest(deref(A), Ra,  InF,  MidF, fail),
	rtest(deref(B), Rb, MidF, MidF2, fail),
	[equal(Ra,Rb,False)],
	choice(true, Head, A==B,  MidF2, DList, RFlag, Case, _True),
	choice(false,Head, A\==B, MidF2, DList, RFlag, Case, False).
det_code(Head, InF, DList, RFlag, equal(atomic,Atomic), v(A), Case) --> !,
#if DEBUG_COMPILER
	{stats(d, equal(atomic,Atomic))},
#endif
	{head_reg(Head, A, Ra)},
	rtest(deref(A), Ra, InF, MidF, fail),
	{atomic_word(Atomic, W)},
	[equal(Ra,W,False)],
	choice(true, Head, A=Atomic,  MidF, DList, RFlag, Case, _True),
	choice(false,Head, A\=Atomic, MidF, DList, RFlag, Case, False).
det_code(Head, InF, DList, RFlag, equal(structure,Na/Ar), v(A), Case) --> !,
#if DEBUG_COMPILER
	{stats(d, equal(structure,Na/Ar))},
#endif
	{head_reg(Head, A, Ra)},
	rtests((deref(A),structure(A)), Ra, InF, MidF, fail),
	{tag(atom, Tatm)},
	pragma_tag(Ra, structure),
#if HEAP_ALIGN_2
	[pragma(align(Ra,2))],
#endif
        [equal([Ra],Tatm^(Na/Ar),False)],
	choice(true, Head,     '$name_arity'(A,Na,Ar),  MidF, DList, RFlag,
	       Case, _True),
	choice(false,Head, not('$name_arity'(A,Na,Ar)), MidF, DList, RFlag,
	       Case, False).

% The hash table type test is only needed for structures:
rtest_if_structure(structure, Test, Ra, InF, OutF, Lbl) --> !,
	rtest(Test, Ra, InF, OutF, Lbl).
rtest_if_structure(    _Other, _Test, _Ra, InF, InF, _Lbl) --> !.

% add_align --> {align(K), K>1}, !, [align(K)].
% add_align --> [].

atomic_word(A, Tag^A) :- atomic(A), !, term_tag(A, Tag).

%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%

% Insert the code for one choice of a multiway branch.
% Label = branch label (= 'fail' if choice and else case don't exist)

% First clause used in compilation of arg builtin:
choice(Direc, Head, Test, InF, _DList, _RFlag, _Case, fail) -->
	{mutex(Test, InF, left)}, !,
#if DEBUG_COMPILER
	{comment(Head, ['Mutex of ',Test,' and ',InF,' in choice'])},
	{stats(d, Direc/Test-mutex_fail)},
#endif
	[fail].
% Direc exists--use T instead of Test:
choice(Direc, Head, Test, InF, DList, RFlag, Case, Label) -->
	{choice('$test'(Direc,_Preamble,T,Bindvars,Code), Case)}, !,
	[label(Label)],
	update_head(Bindvars, T, InF, OutF, DList, RFlag,
		    Head, NewHead),
	{subsume(T, Code, SCode)},
#if DEBUG_COMPILER
	{stats(d, Direc/Test)},
#endif
	code(NewHead, OutF, DList, RFlag, SCode).
choice(Direc, _Head, Test, _InF, _DList, _RFlag, Case, fail) -->
	{\+choice('$test'(Direc,_Preamble,_T,_Bindvars,_), Case)}, 
	{choice('$else'(_,_,fail), Case)}, !,
#if DEBUG_COMPILER
	{stats(d, Direc/Test-else_fail)},
#endif
	[fail].
% In this case T doesn't exist so Test is used instead:
choice(Direc, Head, Test, InF, DList, RFlag, Case, Label) -->
	{\+choice('$test'(Direc,_Preamble,_T,_Bindvars,_), Case)}, 
	{choice('$else'(_EPreamble,EBindvars,Code), Case)},
	{\+(Code=fail)}, !,
	[label(Label)],
	update_head(EBindvars, Test, InF, OutF, DList, RFlag,
		    Head, NewHead),
	{subsume(Test, Code, SCode)},
#if DEBUG_COMPILER
	{stats(d, Direc/Test)},
#endif
	code(NewHead, OutF, DList, RFlag, SCode).

choice(Choice, Choice) :- \+Choice=(_;_).
choice(Choice, Choice) :- \+Choice=(_;_).
choice(Choice, (_;Disj)) :- choice(Choice, Disj).
choice(Choice, (Disj;_)) :- choice(Choice, Disj).

%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%

#if BAM_MODS
% Switch list is a collection of tag tests
switch_list(_Head, _InF, _DList, _RFlag, '$else'(_,_,Else),
	     Else, SL, SL) --> !.
switch_list(Head, InF, DList, RFlag, ('$test'(X,_,Test,BindVars,Code);Case),
	    Else, SL1, SL3) --> !,
	[label(Label)],
	{test_to_disj(Test,_,Disj)},
	{switch_tags(Disj,Label,SL1,SL2)},
	update_head(Bindvars, Test, InF, OutF, DList, RFlag, Head, NewHead),
	code(NewHead, OutF, DList, RFlag, Code),
	switch_list(Head, InF, DList, RFlag, Case, Else, SL2, SL3).

switch_tags(fail, _) --> !.
switch_tags((Test;Disj), Label) -->
	{tag(Test,Tag)},
	[Tag-Label],
	switch_tags(Disj, Label).
#endif

% Hash table is a collection of pairs:
hash_table(_Head, _InF, _DList, _RFlag,
	   '$else'(_,_,Else), Else, Len, Len,
	   HLink, HLink) --> !.
hash_table(Head, InF, DList, RFlag,
	   ('$test'(X,_,Test,Bindvars,Code);Case), Else, In, Out,
	   [E-Lbl|HT], HLink) --> !,
	{make_hash_entry(X,E)},
	{In1 is In+1},
	[label(Lbl)],
	update_head(Bindvars, Test, InF, OutF, DList, RFlag, Head, NewHead),
	% {subsume(InF, Code, SCode)},
	code(NewHead, OutF, DList, RFlag, Code),
	hash_table(Head, InF, DList, RFlag, Case, Else, In1, Out, HT, HLink).

make_hash_entry(    A,      Tag^A) :- atomic(A), !, term_tag(A, Tag).
make_hash_entry((N/A), Tatm^(N/A)) :- tag(atom, Tatm).

% Handle tests that bind:
% This code is unfinished, as the scheme for binding tests has not yet been
% designed satisfactorily.  Currently it just updates the modes.
% For tests that bind, insert code that does the binding necessary.
% Binding may create new variables.  These are added to the clause head
% that is passed to further code generation.
% For tests that do not bind, do nothing.
update_head([], Test, InF, OutF, _DList, _RFlag, Head, Head) --> !,
	{update_formula(Test, InF, OutF)}.
update_head(Bindvars, Test, InF, OutF, _DList, _RFlag, Head, Head) -->
	{\+Bindvars=[]}, !,
	{update_formula(Test, InF, OutF)}.

%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%

% Determine the register corresponding to the given variable's position
% in the head:
head_reg(Head, Arg, Reg) :- var(Arg), !,
	functor(Head, _, Arity),
	head_reg(1, Arity, Head, Arg, WhichReg),
#ifdef LOW_REG
	R is WhichReg + LOW_REG - 1,
#else
	low_reg(L),
	R is WhichReg+L-1,
#endif
	Reg=r(R).
head_reg(_Head, Arg, (Tag^Arg)) :- atomic(Arg), !,
	term_tag(Arg, Tag).
head_reg(_Head, Arg, r(complex_type_error)) :- compound(Arg), !.

head_reg(I, Max, _Head, _Var, WhichReg) :- I>Max, !, WhichReg=r(arity_error).
head_reg(I, Max, Head, Var, WhichReg) :- I=<Max,
	arg(I, Head, Arg),
	Arg==Var, !,
	WhichReg=I.
head_reg(I, Max, Head, Var, WhichReg) :- I=<Max,
	arg(I, Head, Arg),
	Arg\==Var, !,
	I1 is I+1,
	head_reg(I1, Max, Head, Var, WhichReg).

% Determine the set of registers in a head corresponding to a set of arguments:
head_regs(Head, Args, Regs) :- 
	head_regs(Head, Args, Regs, []).

head_regs(Head, Args, Regs, Link) :- 
	functor(Head, _, Arity),
#ifdef LOW_REG
	L = LOW_REG,
#else
	low_reg(L),
#endif
	head_regs(Arity, Head, L, Args, Regs, Link).

head_regs(I, _, _, _) --> {I=<0}, !.
head_regs(I, Head, L, Args) --> {I>0, arg(I,Head,X), inv(X,Args)}, !,
	[r(R)],
	{I1 is I-1},
	{R is I+L-1},
	head_regs(I1, Head, L, Args).
head_regs(I, Head, L, Args) --> {I>0}, !,
	{I1 is I-1},
	head_regs(I1, Head, L, Args).

%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%
