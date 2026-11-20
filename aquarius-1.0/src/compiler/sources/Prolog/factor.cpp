/*
 * compiler/sources/Prolog/factor.cpp is part of Aquarius Prolog.
 *
 * Copyright (C) 1992 Peter Van Roy, Tom Getzinger.  All rights reserved.
 */

#include "config.h"
#include "compile_options.h"

% Clause head factoring:

% Collect groups of clauses whose heads can be combined in nontrivial
% fashion (with most-specific-generalization).  Then create dummy procedures
% for those groups and simplify the definition of the original predicate.

% For example, consider the predicate:
%	h([x|Y]).
%	h([y|Y]).
%	h([]).
% This factorizes to:
%	h([A|B]) :- h'(B, A).
%	h([]).
%
%	h'(B, x).
%	h'(B, y).

% This module implements the following heuristic:
% Only factor a given argument of a predicate if no non-adjacent clauses have
% a non-trivial MSG.

% The transformation will not cause solutions to be reordered on backtracking
% if the compiler option same_order_solutions is active.  If this option is
% disabled, then more aggressive factoring is done which will change the
% ordering of solutions on backtracking.  In that case, the above heuristic
% has no effect.

% This module uses the data type 'ptree(NameArity,Cls,Mode,DummyList)' to
% represent a tree of dummy predicates, where Mode=(Head:-Formula).
% This algorithm executes in O(A N log N) time where A = arity and N = number
% of clauses.

% This module may need other heuristics to avoid superfluous choice point
% creation which may slow down execution in some cases.  For example, the
% savings of multiple structure creation (how many structures are saved)
% can be weighed against the cost of creating and using the extra choice point.
% What's inside the MSG's can also be taken into account.  If they're all
% variables then deterministic selection may not be able to do much, but if
% they're all different nonvariable terms then much can be done.

% Other heuristics for future consideration:
% 1. Atoms are not factored out because it gives no performance improvement.
% 2. Factor only if there are modes.  If there are no modes, then default
%    selection has something to work on.  FAULTY HEURISTIC!  Factoring leaves
%    exactly what is required to work on.
% Possible: don't factor if there is a nonvar mode & some nonvar terms in that
% argument.  See verb_form for an example where this might help.
% Possible heuristic: factor those args with structure variables which are in
% tests beyond the MSG.  Then some determinism selection will work
% for them.
% Possible heuristic: don't factor if it's not needed to get determinism.
% How to approximate this in practice?
% Possible heuristic: don't factor if there are 'enough' tests in the clauses.

% Notes:
% 1. The call graph of this module is highly cyclic, but clean.  Termination
%    is somewhat subtle to show.
% 2. The 'match_...' predicates are also used elsewhere.  They may be better
%    off as utilities.
% 3. The transfer of modes from a predicate to its dummies is done in a naive
%    way: the same formula is used.  A later version should look inside
%    structures and lists and infer modes about them.
% 4. Atomic head arguments are NOT factored out, since this does NOT speed
%    up execution.
% 5. This module should be used before standardization is done.
% 6. Can do dereference factoring: know that arguments are dereferenced.
%    Convention that all args upon entry are always dereferenced.

% *** Entry Point:
% Factor a set of Ptrees:
factor_ptrees(Ps, Ps) :- \+compile_option(factor), !.
factor_ptrees([], []) :-   compile_option(factor), !.
factor_ptrees([D|Ps], [D|FPs]) :- compile_option(factor),
	directive(D), !,
	factor_ptrees(Ps, FPs).
factor_ptrees([P|Ps], [FP|FPs]) :- compile_option(factor), !,
	factor_dlist(P, DP),
	get_factor_args(P, Args),
	factor_args_ptree(Args, DP, FP),
	factor_ptrees(Ps, FPs).

factor_dlist(ptree(NaAr,Cls,M,D), ptree(NaAr,Cls,M,ND)) :-
	factor_ptrees(D, ND).

% Given the arguments, factor out all Args of a Ptree, and get a new Ptree:
% The DList is unchanged.
factor_args_ptree([], P, P).
factor_args_ptree([N|Args], ptree(NaAr,Cls,M,D), ptree(NaAr,NCls,M,ND)) :-
	factor_arg_cls(NaAr, N, Cls, NCls, M, Ptrees, []),
	factor_args_ptrees(Args, Ptrees, ND, D).

% Given the arguments, factor a set of Ptrees, and get a set of new Ptrees:
factor_args_ptrees(_, [], Link, Link).
factor_args_ptrees(Args, [P|Ptrees], [NP|NPtrees], Link) :-
	factor_args_ptree(Args, P, NP),
	factor_args_ptrees(Args, Ptrees, NPtrees, Link).

% Factor argument N of a procedure: (no recursive factoring)
factor_arg_cls(NaAr, N, Cls, NewCls, Mode, Ptrees, Link) :-
	check_arity(Cls, N),
	get_arg(Cls, N, Args),
	solution_order(Args, OrderArgs),
	collect_info(NaAr, OrderArgs, Info, MsgList),
	cons(Info),
	check_heuristic(MsgList),
	!,
	transform(Cls, 1, N, Info, NewCls, DummyProcs),
	keysort(DummyProcs, SortProcs),
	collect_ptrees(SortProcs, N, Mode, Ptrees, Link).
factor_arg_cls(_NaAr, _N, Cls, Cls, _Mode, Link, Link).
	% \+check_arity(Cls, N), !.

#if SAME_ORDER_SOLUTIONS
solution_order(Args, Args).
#else
solution_order(Args, Sort) :- keysort(Args, Sort).
#endif

% Succeed (& then factor the argument) only if no non-adjacent heads have
% a non-trivial MSG:
check_heuristic(MsgList) :-
	keysort(MsgList, Sort),
	\+adjacent_nontrivial(Sort).

adjacent_nontrivial([X-_,Y-_|_]) :- msg(X, Y, Z), compound(Z).
adjacent_nontrivial([_|L]) :- adjacent_nontrivial(L).

%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%

% Get arguments for factoring:

% Succeeds with list of possible argument numbers for factoring:
get_factor_args(ptree(_Name/Arity,Cls,(_:-_Form),_), Args) :-
	% \+Form=true,
	% a_head(Cls, H), functor(H, _, Arity),
	bagof(N, (range(1,N,Arity),test_arg(N,Cls)), Args), !.
get_factor_args(_, []).

% Succeeds if argument N has two similar compound values:
% Can't use setof/3 here because it combines identical elements.
test_arg(N, Cls) :-
	bagof(X-nop, H^(a_head(Cls, H),arg(N,H,X),compound(X)), SetArgs),
	keysort(SetArgs, SortArgs),
	similar_args(SortArgs), !.

% Iteratively return heads of clauses
a_head(Cls, H) :- member(Cl, Cls), split(Cl, H, _).

% Succeeds if there are two similar arguments:
similar_args([X-nop,Y-nop|_Set]) :- similar(X,Y), !.
similar_args([_|Set]) :- similar_args(Set).

% Succeeds if A and B are similar in structure:
similar(A, B) :-
	functor(A, Name, Arity),
	functor(B, Name, Arity).

%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%

% Check if argument number N =< arity of a procedure:
check_arity([Cl|_Cls], N) :-
	split(Cl, Head, _),
	functor(Head, _, Ar),
	N=<Ar.

% Collect set of ArgN-I where
% ArgN = Nth argument and I = number of head containing the argument.
get_arg(Clauses, N, Args) :-
	get_arg(Clauses, N, Args, 1).

get_arg([], _, [], _).
get_arg([Cl|Cls], N, [Arg-I|Args], I) :-
	head_arg(N, Cl, Arg),
	I1 is I+1,
	get_arg(Cls, N, Args, I1).

head_arg(N, Cl, Arg) :-
	(Cl=(H:-_)
	 -> arg(N, H, Arg)
	  ; arg(N, Cl, Arg)
	).

%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%

% This predicate collects the information necessary for the transformation:

% First collect adjacent arguments into a list Msgs with terms Msg-ClauseNums
% while the msg is not a variable or atomic.  Expand this list into clause order
% again and attach a dummy name to each clause index.  This name will be used
% for the dummy procedures to be generated.  Each element in Info is of the
% form:
% 	ClauseNum-info(Msg,Dummy,Varnum,Rank)
% where:
%	Msg = the most-specific-generalization common to the ClauseNums
%	Dummy = the name to be used for the dummy predicate
%	Varnum = the number of variables in the Msg
%	Rank = 'first' for only one ClauseNum element of a given Msg

collect_info(NaAr, Args, Info, MsgList) :-
	collect_msg(Args, MsgList),
	remove_single(MsgList, Msgs),
	list_clauses(Msgs, NaAr, Unorder, []),
	keysort(Unorder, Info).

collect_msg([], []).
collect_msg([Arg-I|Args], Collect) :-
	collect_msg(Args, Arg, [I], Collect).

collect_msg([], CurMsg, CurIs, [CurMsg-CurIs]) :-   compound(CurMsg), !.
collect_msg([], CurMsg,_CurIs,             []) :- \+compound(CurMsg), !.
collect_msg(Args,         CurMsg,_CurIs, Collect) :-
	\+compound(CurMsg), !,
	collect_msg(Args, Collect).
collect_msg([Arg-I|Args], CurMsg, CurIs, Collect) :-
	compound(CurMsg),
	msg(Arg, CurMsg, Msg),
	( nonvar(Msg)
	-> collect_msg(Args, Msg, [I|CurIs], Collect)
	 ; Collect = [CurMsg-CurIs|NewColl],
	   collect_msg(Args, Arg, [I], NewColl)
	).

% Remove singletons from list of clause sets with common msg's:
remove_single([], []).
remove_single([MI|Msgs], RMsgs) :-
	MI=(_-[_]), !,
	remove_single(Msgs, RMsgs).
remove_single([MI|Msgs], [MI|RMsgs]) :-
	\+(MI=(_-[_])), !,
	remove_single(Msgs, RMsgs).

% Go from Msg-indexed list to ClauseNum-indexed list:
list_clauses([], _) --> [].
list_clauses([Msg-Is|Msgs], NaAr) -->
	{gensym("$fac_", NaAr, Dummy)},
	{varset(Msg,VS), length(VS,V)},
	expand_clauses(Is, Msg, Dummy, V, first),
	list_clauses(Msgs, NaAr).

expand_clauses([], _, _, _, _) --> [].
expand_clauses([I|Is], Msg, Dummy, Varnum, Rank) -->
	{copy_term(Msg, Copy)}, % 24.9
	[I-info(Copy,Dummy,Varnum, Rank)],
	expand_clauses(Is, Msg, Dummy, Varnum, notfirst).

%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%

% This predicate does the actual transformation:

% Picture of the transformation:
% Original clause:
%	h(--alpha--,[x|y],--beta--) :- Body
% Transformed clause:
%	nhead(--vars1--,[A|B],--vars2--) :- dhead1(--vars1--,B,--vars2--,A).
% (only one for all original clauses matching the pattern)
% One clause of dummy procedure:
%	dhead2(--alpha--,y,--beta--,x) :- Body.
% (one for each original clause matching the pattern)

transform(Cls, _, _, [], Cls, []) :- !.
transform([Cl|Cls], I, N, [J-Q|Info], NCls, [X|Procs]) :-
	I=:=J, !,
	split(Cl, Head, Body),
	Q=info(Msg,Dummy,Varnum,Rank),
	functor(Head, Name, Arity),
	functor(NHead, Name, Arity),
	calc_darity(Head, Varnum, DArity),
	functor(DHead1, Dummy, DArity),
	functor(DHead2, Dummy, DArity),
	minimum(Arity, DArity, MinArity),
	match_most(1, N, MinArity, Head, DHead2),
	match_most(1, N, MinArity, NHead, DHead1),
	match_rest(N, Arity, Head, NHead, DHead1, DHead2, Msg),
	X=(Dummy/DArity-info2(Msg,Varnum,(DHead2:-Body))),
	(Rank=first
	 -> NCls=[(NHead:-DHead1)|NCls2]
	  ; NCls=NCls2
	),
	I1 is I+1,
	transform(Cls, I1, N, Info, NCls2, Procs).
transform([Cl|Cls], I, N, [J-Q|Info], [Cl|NCls], Procs) :-
	I<J, !,
	I1 is I+1,
	transform(Cls, I1, N, [J-Q|Info], NCls, Procs).
transform([Cl|Cls], I, N, [J-_|Info], [Cl|NCls], Procs) :-
	I>J, !,
	I1 is I+1,
	transform(Cls, I1, N, Info, NCls, Procs).

% Calculate the arity of the dummy procedure: 
calc_darity(Head, Varnum, DArity) :- 
        functor(Head, _, Arity), 
        DAr is (Arity+Varnum-1),
        maximum(DAr, Arity, DArity).    % Just in case MSG is an atom!

% Unify arguments 1 to A of two structures except argument N: 
match_most(I, _, A, _, _) :- I>A, !.
match_most(I, N, A, Head, DHead) :- I=\=N, I=<A, !,
        arg(I, Head, Arg),    
        arg(I, DHead, Arg),
        I1 is I+1,
        match_most(I1, N, A, Head, DHead).
match_most(I, N, A, Head, DHead) :- I=:=N, I=<A, !,
        I1 is I+1, 
        match_most(I1, N, A, Head, DHead).

% Alternate definition:
% match_most(I, N, A, Head, DHead) :-
% 	Nl is N-1,
% 	Nr is N+1,
% 	match_all(I, Nl, Head, DHead),
% 	match_all(Nr, A, Head, DHead).

% Unify all arguments from L to H of two structures:
match_all(L, R, _, _) :- L>R, !.
match_all(L, R, Head, DHead) :- L=<R, !,
        arg(L, Head, Arg),    
        arg(L, DHead, Arg),
        L1 is L+1,
        match_all(L1, R, Head, DHead).

% Unify all arguments from L to H of first structure with arguments
% starting at argument F of second structure:
match_offset(L, R, _, _, _) :- L>R, !.
match_offset(L, R, Head, F, DHead) :- L=<R, !,
	arg(L, Head, Arg),
	arg(F, DHead, Arg),
	L1 is L+1,
	F1 is F+1,
	match_offset(L1, R, Head, F1, DHead).

% Create the argument corresponding to the MSG 
% in the right way.  This is slightly tricky because
% the MSG can be a nested structure.
match_rest(N, A, _Head, _NHead, _DHead1, _DHead2, _Msg) :- N>A, !.
match_rest(N, A, Head, NHead, DHead1, DHead2, Msg) :- N=<A, !,
	arg(N, NHead, Msg),
	arg(N, Head, Term),
	corresponding_vars(Msg, Term, Msgvars, Termargs),
	(cons(Msgvars)
	-> NA is A+1,
	   arg(N, DHead2, A2), Termargs=[A2|ET],
	   end_fill_args(ET, DHead2, NA),
	   arg(N, DHead1, A1), Msgvars=[A1|EM],
	   end_fill_args(EM, DHead1, NA)
	;  true
	).

% Unify a list with the last arguments of a pred symbol:
end_fill_args([], _, _) :- !.
end_fill_args([X|L], Pred, I) :-
	arg(I, Pred, X),
	I1 is I+1,
	end_fill_args(L, Pred, I1).

% Traverse Msg and Term, for each variable encountered in Msg
% create an entry in Msgvars and put the corresponding term in Termargs.
% The first argument of Msgvars is the argument of the rightmost
% most-deeply-nested structure.  It replaces the argument in the head
% of the factorized predicate.
corresponding_vars(Msg, Term, Msgvars, Termargs) :-
	corr_vars(Msg, Term, [], Msgvars, [], Termargs).

corr_vars(Msg, Term, IV, OV, IT, OT) :- nonvar(Msg), !,
	functor(Msg, N, Arity),
	functor(Term, N, Arity),
	corr_args(1, Arity, Msg, Term, IV, OV, IT, OT).
corr_vars(Msg, Term, IV, [Msg|IV], IT, [Term|IT]) :- var(Msg).

corr_args(I, A, _, _, IV, IV, IT, IT) :- I>A, !.
corr_args(I, A, Msg, Term, IV, OV, IT, OT) :- I=<A, !,
	arg(I, Msg, MA),
	arg(I, Term, TA),
	corr_vars(MA, TA, IV, MV, IT, MT),
	I1 is I+1,
	corr_args(I1, A, Msg, Term, MV, OV, MT, OT).

% Identical to corr_vars, but only creates the list of variables of Msg:
msg_vars(Msg, Msgvars) :- msg_vars(Msg, [], Msgvars).

msg_vars(Msg, IV, OV) :- nonvar(Msg), !,
	functor(Msg, _, Arity),
	msg_args(1, Arity, Msg, IV, OV).
msg_vars(Msg, IV, [Msg|IV]) :- var(Msg).

msg_args(I, A, _, IV, IV) :- I>A, !.
msg_args(I, A, Msg, IV, OV) :- I=<A, !,
	arg(I, Msg, MA),
	msg_vars(MA, IV, MV),
	I1 is I+1,
	msg_args(I1, A, Msg, MV, OV).

%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%

% Collect adjacent procedures:
collect_ptrees([], _, _) --> [].
collect_ptrees([NaAr-Info2|KeyCls], N, Mode) -->
	{Info2=info2(Msg,Varnum,Cl)},
	{Mode=(H:-_)},
	{require(H, Req)},
	{before(H, Bef)},
	{make_dformula((H:-Req), NaAr, Msg, N, Varnum, (DH:-DReq))},
	{make_dformula((H:-Bef), NaAr, Msg, N, Varnum, (DH:-DBef))},
	{flat_conj((DReq,DBef), DForm)},
	[ptree(NaAr,[Cl|Proc],(DH:-DForm),[])],
	{(mode_option(H,_,_,_,_) ->
	    add_mode_option(dummy_mode(DH,DReq,DBef))
	 ;  true)},
	{collect_proc(KeyCls, NaAr, NextCls, Proc)},
	collect_ptrees(NextCls, N, Mode).

collect_proc([], _, [], []).
collect_proc([X|Cls], NaAr, [X|Cls], []) :-
	X=(NNaAr-info2(_,_,_Cl)),
	% Info2=info2(_,_,Cl),
	NaAr\==NNaAr, !.
collect_proc([X|Cls], NaAr, NewCls, [Cl|Proc]) :-
	X=(NaAr-info2(_,_,Cl)),
	collect_proc(Cls, NaAr, NewCls, Proc).

% Calculate modes of the dummy procedure:
% This propagates modes which can be propagated from the MSG and knowledge of
% the original predicate's modes.  Currently the modes uninit(X), ground(X),
% rderef(X), and var(X) from the original predicate.
% (Later this can be extended to propagate recursively defined types as well.)
% Note that this predicate takes care to order the new arguments in exactly
% the same way as transform does it, by using msg_vars and end_fill_args.
make_dformula((Head:-Form), DN/DA, Msg, Argnum, _Varnum, (DHead:-NewForm)) :-
	functor(Head, _N, A),
	functor(DHead, DN, DA),
	minimum(A, DA, Min),
        match_most(1, Argnum, Min, Head, DHead),
	arg(Argnum, Head, X),
	msg_vars(Msg, Msgvars),
	(cons(Msgvars)
	-> Msgvars=[Hd|Tl],
	   arg(Argnum, DHead, Hd),
	   NA is A+1,
	   end_fill_args(Tl, DHead, NA)
	 ; true
	),
	(type_propagate(Form, X, Type)
	-> mode_propagate(Msgvars, Type, NewForm, Form)
	 ; NewForm=Form
	).

% Calculate type to be propagated:
% It is allowed to propagate types in this way because the transformed clause
% (containing the MSG) contains only new variables.  All the old variables
% will occur only in the dummy clause.
type_propagate(Form, X, uninit) :- implies(Form, uninit(X)), !.
type_propagate(Form, X,    var) :- implies(Form, var(X)), !.
type_propagate(Form, X, ground) :- implies(Form, ground(X)), !.
type_propagate(Form, X, rderef) :- implies(Form, rderef(X)), !.

% Propagate the type to all variables in Msgvars:
mode_propagate([], _Type) --> !.
mode_propagate([V|Msgvars], Type) -->
	one_propagate(Type, V),
	mode_propagate(Msgvars, Type).

one_propagate(uninit, V) --> co(uninit(V)), !.
one_propagate(   var, V) --> co(var(V)), !.
one_propagate(ground, V) --> co(ground(V)), !.
one_propagate(rderef, V) --> co(rderef(V)), !.

%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%

% Most specific generalization:

% Useful for factorizing clause heads into common parts
% for selection into nested structures.
% For example, msg([x|Y], [y|Y], Z) gives Z = [_|Y].

msg(A, B, G) :-
	nonvar(A), nonvar(B), !,
	(functor(A, Na, Ar),
	 functor(B, Na, Ar)
	 -> A=..[Na|AArgs],
	    B=..[Na|BArgs],
	    msg_args(AArgs, BArgs, GArgs),
	    G=..[Na|GArgs]
	  ; true
	).
msg(A, B, A) :- A==B, !.
msg(A, B, _) :- \+(A==B), !.

msg_args([], [], []).
msg_args([A|AArgs], [B|BArgs], [G|GArgs]) :-
	msg(A, B, G),
	msg_args(AArgs, BArgs, GArgs).

%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%
