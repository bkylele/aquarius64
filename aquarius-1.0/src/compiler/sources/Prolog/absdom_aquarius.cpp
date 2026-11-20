/*
 * compiler/sources/Prolog/absdom_aquarius.cpp is part of Aquarius Prolog.
 *
 * Copyright (C) 1992-3 Tom Getzinger.  All rights reserved.
 */

#include "config.h"
#include "compile_options.h"

#if FAIL & !FAIL_PRODUCT

%
% This file implements the operations needed to perform abstract interpretation
% using a given abstract domain.  It operates on abstract descriptions,
% which are typically represented as terms with the functor 'desc' and an
% arity sufficient to hold the number of different pieces of the description
% that are required.  These sub-descriptions could be lists of
% variable-mode pairs (see aiutil.pl), sets of variables, sets of sets of
% variables, propositional statements, or any other representation which
% simplifies the implementation of the operations for a given abstract
% domain.
%
% The specific abstract domain implemented in this file is the one from
% the Aquarius Prolog Compiler.  This abstract domain is described in "Can
% Logic Programming Execute as Fast as Imperative Programming?" by Peter Van
% Roy.  Descriptions have the following form:
%        desc( Modes, Unis )
%
% Modes is a list of variable-mode pairs, providing mode information for
% the variables in a clause.  The modes come from the product of the following
% two semi-lattices:
%
%                    any                 any
%                   /   \                 |
%               nonvar  uninit         tmpdrf
%                 |        |              |
%               ground    new          rderef
%
% Unis is a list of descriptions of the unifications that have occurred so
% far in the current clause.  This is used at the end of the clause to
% improve the exit modes (since aliasing isn't explicitly represented).
% Each entry on the list has the following form:
%        uni( D, X, T, T_Vars )
% This entry describes the unification of X (a variable) with T (a term or
% variable).  T_Vars is a list of the variables in T.  D is a flag indicating
% if this unification can be used to propagate the 'rderef' mode.  This flag
% is 'yes' if the mode of X is <= 'uninit' and X appears only once in the
% body of the clause.  Otherwise, the flag is 'no'.


%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%
% Accumulator definition
%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%

%
% Define accumulators
%

% :- multifile pass_info/1, acc_info/5, acc_info/7, pred_info/3.

pass_info( prinfo ).
pass_info( clinfo ).

acc_info( heads,    T, In, Out, table_command(T,In,Out) ).
acc_info( entry,    T, In, Out, table_command(T,In,Out) ).
acc_info( exit,     T, In, Out, table_command(T,In,Out) ).
acc_info( builtins, T, In, Out, table_command(T,In,Out) ).

pred_info( prepare_head,       2, [entry]           ).
pred_info( prepare_clause,     5, [entry]           ).
pred_info( prepare_tail,       3, [entry]           ).
pred_info( abs_int_entry,      6, [prinfo]          ).
pred_info( initialize,         3, [prinfo,clinfo]   ).
pred_info( terminate,          3, [prinfo,clinfo]   ).
pred_info( abs_int_exit,       7, [prinfo]          ).
pred_info( abs_int_builtin,    4, [builtins,clinfo] ).
pred_info( abs_int_unknown,    3, [clinfo]          ).

pred_info( update_uninit_reg_set,    4, [entry]  ).
pred_info( terminate_uninit_reg_set, 3, [prinfo] ).


%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%
%
% init_absdom
%
% This predicate performs any initialization required for the abstract domain
% implementation.  Since there are no arguments, the only impact this can have
% is on dynamic predicates.  Hopefully, people aren't using this style of
% programming, since it makes debugging with backtracking hard to do, but
% we provide the hook, just in case.

init_absdom.

%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%
%
% term_absdom
%
% This predicate performs any cleanup required for the abstract domain
% implementation.  Since there are no arguments, the only impact this can have
% is on dynamic predicates.  Hopefully, people aren't using this style of
% programming, since it makes debugging with backtracking hard to do, but
% we provide the hook, just in case.

term_absdom.


%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%
%
% write_desc( Desc, ClVars, Indent )

%
% This predicate is used to produce a human-readable form of a description.
% ClVars is a list of variables in the clause, starting with the head vars.
% Every line it writes must be preceded by Indent.  FAIL assumes this predicate
% writes its output on one or more lines.  A simple implementation of this is:
% write_desc( Desc, _, Indent ) :- write(Indent), write(Desc), nl.

write_desc( bottom, _, Indent ) :-
	write( Indent ), write( 'BOTTOM' ), nl.
write_desc( Desc, _, Indent ) :- write(Indent), write(Desc), nl.


%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%
%
% prepare_head( Head, PrInfo )
%
% This predicate is called before analysis begins, to obtain domain-specific
% static information (PrData) about a predicate (Head), that is useful in the
% analysis.  By doing this before the analysis, work that would otherwise need
% to be done each time a predicate is reanalyzed can be done once.  An example
% of this type of information is a list of variables in the head.  This
% This information can be updated as each clause in the predicate is prepared.
%
% For our domain, this consists of collecting the set of variables appearing
% in the head.  This set is whittled down by prepare_clause, so we end up with
% a list of head variables (arguments) which have the potential for being
% uninit_reg arguments.

prepare_head( Head, prinfo(URSet,_Fast) ) -->>
	( compile_option(analyze_uninit_reg) ->
	    varset( Head, URSet )
	;   URSet = [] ).

	
%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%
%
% prepare_clause( Head, Clause, ClInfo, PrInfI, PrInfO )
%
% This predicate is called before analysis begins, to obtain domain-specific
% static information (ClInfo) about a clause (Head:-Clause), that is useful in
% the analysis.  By doing this before the analysis, work that would otherwise
% need to be done each time a clause is reanalyzed can be done once.  Examples
% of this type of information are a list of variables in the clause, a list of
% duplicate variables in the clause, or other things which can be determined
% by looking at the clause, itself.
%
% For our domain, this consists of collecting a list of variables appearing
% only in the body and a list of variables than appear more than once in the
% body.

prepare_clause( Head, Body, clinfo(New_Vars,Dups), prinfo(URSetI,Fast),
	        prinfo(URSetO,Fast) ) -->>
	term_dupset( Body, Dups ),
	varset( Head, Head_Vars ),
	varset( Body, Body_Vars ),
	diffv( Body_Vars, Head_Vars, New_Vars ),
	update_uninit_reg_set( Head, Body, URSetI, URSetO ),
	update_fast_goal( Body, Fast ).

update_uninit_reg_set( _Head, _Body, [], [] ) -->> !.
update_uninit_reg_set( Head, Body, URSet1, URSet4 ) -->>
	split_conj_begin_end( Body, Begin, End ),
	varset( Begin, Begin_Vars ),
	diffv( URSet1, Begin_Vars, URSet2 ),
	term_dupset( End, End_Dups ),
	diffv( URSet2, End_Dups, URSet3 ),
	last_conj( End, Last ),
	( survive( Last ) ->
	    URSet4 = URSet3
	;   functor( Last, Na, Ar ),
	    ( [ fget( Na/Ar, _ ) ] : entry ->
		functor( Head, _, A ),
		min_integer( A, Ar, Min ),
		match_corresponding_args( 1, Min, Head, Last, URSet3, URSet4 )
	    ;   URSet4 = [] ) ).
	
% Split a conjunction into two parts, where the second part is the largest
% conjunction of which all goals but the first don't kill argument registers.
split_conj_begin_end(true, true, true).
split_conj_begin_end((Goal,Conj), true, (Goal,Conj)) :- all_survive(Conj), !.
split_conj_begin_end((Goal,Conj), (Goal,Begin), End) :-
	split_conj_begin_end(Conj, Begin, End).

all_survive(true).
all_survive((Goal,Conj)) :- survive(Goal), all_survive(Conj).

% Return the arguments of Set which are in the same position in Head and Goal.
match_corresponding_args(N, M, _, _, _, []) :- N>M, !.
match_corresponding_args(N, M, Head, Goal, Set, Out) :- N=<M,
	arg(N, Head, X), inv(X, Set),
	arg(N, Goal, Y), X==Y,
	!,
	Out = [X|Next],
	N1 is N+1,
	match_corresponding_args(N1, M, Head, Goal, Set, Next).
match_corresponding_args(N, M, Head, Goal, Set, Out) :- N=<M,
	N1 is N+1,
	match_corresponding_args(N1, M, Head, Goal, Set, Out).

update_fast_goal( true, _Fast ).
update_fast_goal( (Goal,Body), Fast ) :-
	( \+survive(Goal) ->
	    Fast = fail
	;   update_fast_goal( Body, Fast ) ).

	
%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%
%
% prepare_tail( NaAr, PrInfoI, PrInfoO )
%
% This predicate is called before analysis begins, to update a predicate's
% entry description with domain-specific static information gathered using
% prepare_pred and prepare_clause.
%
% For our domain, this consists of saving the potential uninit_reg set in the
% entry description.

prepare_tail( _NaAr, prinfo(URSet,Fast), prinfo(URSet,Fast) ) -->>
	( var(Fast) -> Fast=true ; true ).

	
%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%
%
% formulas_to_descs( Head, Entry_Formula, Exit_Formula, BindVars, Entry_Desc,
%                    Exit_Desc )
%
% This predicate converts Aquarius-style mode formulas (Entry_Formula and
% Exit_Formula) describing the state of a predicate whose head is given by Head
% into abstract descriptions (Entry_Desc and Exit_Desc).  BindVars is a set
% of variables possibly bound by the predicate.
%

formulas_to_descs( _, fail, _, _, bottom, bottom ) :- !.
formulas_to_descs( Head, Entry_Formula, Exit_Formula, BindVars,
	           desc(Entry_Modes,[],[],[]),
		   desc(Exit_Modes,[],Exit_URSet,BindVars) ) :-
	functor( Head, Na, Ar ),
	% Compute the entry modes
	ground_set( Entry_Formula, Entry_Gnd ),
	nonvar_set( Entry_Formula, Entry_Non ),
	uninit_set( Entry_Formula, Entry_Uni ),
	rderef_set( Entry_Formula, Entry_Drf ),
	empty_modes( Empty_Entry ),
	sets_to_modes( Ar, Head, Entry_Gnd, Entry_Non, Entry_Uni, Entry_Drf,
	               [], Entry_Modes, Empty_Entry ),
	% Compute the exit modes
	( Na/Ar = '$test'/2 ->
	    Exit_Gnd = [],
	    Exit_Non = [],
	    Exit_Drf = []
	;   ground_set( Exit_Formula, Exit_Gnd ),
	    nonvar_set( Exit_Formula, Exit_Non ),
	    rderef_set( Exit_Formula, Exit_Drf ) ),
	uninit_set( Exit_Formula, Exit_Uni ),
	var_mode_set(   Exit_Formula, tmpdrf, Exit_TD ),
	functor( Head, _Na, Ar ),
	empty_modes( Empty_Exit ),
	sets_to_modes( Ar, Head, Exit_Gnd, Exit_Non, Exit_Uni, Exit_Drf,
	               Exit_TD, Exit_Modes, Empty_Exit ),
	% Compute the exit uninit reg set
	uninit_set_type( reg, Entry_Formula, Exit_URSet ).

sets_to_modes( 0, _, _, _, _, _, _, Modes, Modes ) :- !.
sets_to_modes( I, Head, Gnd, Non, Uni, Drf, TD, Modes1, Modes2 ) :-
	arg( I, Head, Var ),
	( inv( Var, Uni ) ->
	    Mode = uninit*rderef
	;   ( inv( Var, Gnd ) ->
	        Mode = ground*_
	    ;   ( inv( Var, Non ) ->
	            Mode = nonvar*_
		;   Mode =    any*_ ) ),
	    ( inv( Var, Drf ) ->
		Mode = _*rderef
	    ; ( inv( Var, TD ) ->
	        Mode = _*tmpdrf
	    ;   Mode = _*any ) ) ),
	I1 is I - 1,
	set_mode( Var, Mode, Modes2, Modes3 ),
	sets_to_modes( I1, Head, Gnd, Non, Uni, Drf, TD, Modes1, Modes3 ).


%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%
%
% descs_to_formulas( Head, Entry_Desc, Exit_Desc, Entry_Formula, Exit_Formula )
%
% This predicate converts abstract descriptions (Entry_Desc and Exit_Desc)
% defined over the variables in the head of a predicate (Head) into Aquarius-
% style mode formulas (Entry_Formula and Exit_Formula).
%
% Notes:
%  1) Desc might be bottom (indicating unreachable or never reached).
%  2) Desc might not have descriptions for all variables in Head, if those
%     variables have not been encountered yet (they are uninitialized).
%
% The formulas are of the form: ground(V1),ground(V2),...,ground(Vn),true

descs_to_formulas( Head, Entry_Desc, Exit_Desc, Entry_Formula,
	           Exit_Formula ) :-
	functor( Head, _, Ar ),
	% Convert exit description
	( Exit_Desc = bottom ->
	    Exit_Formula = fail,
	    URSet = []
	;   Exit_Desc = desc(Exit_Modes,_,URSet,_),
	    lattice_modes_call( 1, Ar, Exit_Modes, Head, [],
	                        Exit_Formula, true ) ),
	% Convert entry description
	( Entry_Desc = bottom ->
	    Entry_Formula = fail
	;   Entry_Desc = desc(Entry_Modes,_,_,_),
	    lattice_modes_call( 1, Ar, Entry_Modes, Head, URSet,
	                        Entry_Formula, true ) ).

lattice_modes_call( I, Ar, _, _, _ ) --> {I>Ar}, !.
lattice_modes_call( I, Ar, Modes, Head, UR ) --> { I=<Ar }, !,
	{ arg( I, Head, X ) },
	( { mode_of( X, Mode, Modes ) } ->
	    lattice_modes_arg( Mode, UR, X )
	;   ( { inv( X, UR ) } ->
	        co(uninit(reg,X))
	    ;   co(uninit(mem,X)) ) ),
	{ I1 is I+1 },
	lattice_modes_call( I1, Ar, Modes, Head, UR ).

lattice_modes_arg(uninit*rderef, UR,  X) --> {inv(X,UR)}, !, co(uninit_reg(X)).
lattice_modes_arg(uninit*rderef,  _,  X) --> !, co(uninit(X)).
lattice_modes_arg(ground*any   ,  _,  X) --> !, co(ground(X)).
lattice_modes_arg(ground*rderef,  _,  X) --> !, co(ground(X)), co(rderef(X)).
lattice_modes_arg(nonvar*any   ,  _,  X) --> !, co(nonvar(X)).
lattice_modes_arg(nonvar*rderef,  _,  X) --> !, co(nonvar(X)), co(rderef(X)).
lattice_modes_arg(   any*rderef,  _,  X) --> !, co(rderef(X)).
lattice_modes_arg(_Other       ,  _, _X) --> [].


%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%
%
% less_than( Desc1, Desc2 )
%
% This predicate provides the order relation for values in the abstract
% domain (abstract descriptions).  It succeeds if Desc1 is <= Desc2.
% Otherwise, it fails.  It assumes that Desc1 and Desc2 are descriptions over
% the same set of variables.
%
% Desc1 is <= Desc2 iff
%    1) Desc1 = bottom, or
%    2) Mode1(V) <= Mode2(V), for each variable in Desc1 and Desc2

less_than( bottom, _Desc2 ) :- !.
less_than( desc(Modes1,_,URSet1,_), desc(Modes2,_,URSet2,_) ) :-
	check_modes( Modes1, less_than, Modes2, _ ),
	subsetv( URSet2, URSet1 ).

check_mode( less_than, Var1, Mode1, Modes2, Modes2 ) :- !,
	mode_of( Var1, Mode2, Modes2 ),
	mode_less_than( Mode1, Mode2 ).


%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%
%
% upper_bound( Desc1, Desc2, Upper_Desc )
%
% This predicate takes the least upper bound of two abstract descriptions
% (Desc1 and Desc2) and returns it as Upper_Desc.  It assumes that the set of
% variables in both descriptions are the same.
%
% The upper_bound of (bottom,X) or (X,bottom) = X
% Otherwise, take the upper bound of the modes for each variable in
% Desc1 and Desc2, and clear the Unis list (since it isn't  needed).

upper_bound( bottom, Upper_Desc, Upper_Desc ).
upper_bound( Upper_Desc, bottom, Upper_Desc ).
upper_bound( desc(Modes1,_,UR1,BV1), desc(Modes2,_,UR2,BV2),
	     desc(Upper_Modes,[],Upper_UR,Upper_BV) ) :-
	transform_modes( Modes1, upper_bound, Modes2, Upper_Modes ),
	intersectv( UR1, UR2, Upper_UR ),
	unionv( BV1, BV2, Upper_BV ).

transform_mode( upper_bound, Modes2, Var, Mode1, Upper_Mode ) :-
	mode_of( Var, Mode2, Modes2 ),
	lub_mode( Mode1, Mode2, Upper_Mode ).


%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%
%
% abs_int_entry( Last, Goal, Head, ClVars, Init_Desc, Head_Desc )
%
% This predicate performs abstract interpretation of predicate entry.
% Given the description valid before interpreting a Goal (Init_Desc), it
% computes the description valid after unification with the predicate head
% (Head_Desc).  Currently, the Head contains unique variables as arguments.
% Abstract interpretation consists of things like restricting the description
% to information about only those variables involved in the predicate and
% renaming to the names in the predicate head.
%
% If Init_Desc = bottom, bottom is returned for Head_Desc.  This shouldn't
% happen, however, since if it does there is no point in continuing with the
% predicate.  Otherwise, Head_Desc is computed as follows:
%   1) Compute the mode of each head variable from the modes and structure
%      of the passed argument.  This needs to handle variables which haven't
%      been seen before.  These are treated as if they were of mode 'new'.
%   2) Set Unis list to [].  This provides consistency when saving the
%      predicate entry description.

abs_int_entry( _Last, _Goal, _Head, _, bottom, bottom ) -->> !.
abs_int_entry( Last, Goal, Head, _ClVars, desc(Init_Modes,_,Init_URSet,_),
	       desc(Head_Modes,[],Head_URSet,[]) ) -->>
	functor( Head, _Na, Ar ),
	prinfo(Poss_URSet,Fast) / prinfo,
	( ( Last=true, Fast=true ) ->
	    vars_of_mode( New_Vars, new*rderef, Init_Modes ),
	    unionv( New_Vars, Init_URSet, URSet1 ),
	    map_args( var, Goal, URSet1, Head, URSet2 )
	;   varset( Head, URSet2 ) ),
	intersectv( Poss_URSet, URSet2, Head_URSet ),
	term_dupset( Goal, Dups ),
	init( Head, Head_Modes0 ),
	pass( 1, Ar, in, Head, Goal, Dups, Head_Modes0, Init_Modes,
	      Head_Modes ).


%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%
%
% initialize( Clause, Head_Desc, First_Desc )
%
% This predicate extends the description (Head_Desc) valid after unification
% with the head of a clause (Clause) to include information obtainable from the
% clause. This can include information such as all variables in the clause, not
% in the head, are unbound.  This is returned in First_Desc.
%
% For our abstract domain, this consists of indicating variables in the clause,
% not in the head, have mode new*rderef.

initialize( _Clause, bottom, bottom ) -->> !.
initialize( _Clause, desc(Modes,_,URSet,_),
	    desc(NewModes,[],URSet,[]) ) -->>
	clinfo(New_Vars,_) / clinfo,
	set_modes( New_Vars, new*rderef, Modes, NewModes ).


%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%
%
% terminate( Clause, Last_Desc, Succ_Desc )
%
% This predicate modifies the description valid at the end of a clause to
% include or exclude information because the clause is completed.  This can
% be such things as restricting the description to only head variables.
% Doing this reduces the amount of information saved in the predicate exit
% description and can therefore reduce the number of iterations required to
% reach a fixpoint.
%
% For our domain, this consists of propagating mode information back through
% unifications that have occurred during the clause.  Also, the Unis list is
% set to [] in order to reduce the information saved in the exit description.

terminate( _Clause, bottom, bottom ) -->> !.

terminate( Clause, desc(Last_Modes,Unis,Last_URSet,_),
	   desc(Succ_Modes,[],Succ_URSet,Succ_BV) ) -->>
	back_prop_unis_c( Last_Modes, Unis, Modes1 ),
	split( Clause, Head, _Body ),
	varset( Head, Head_Vars ),
	restrict_modes( Head_Vars, Modes1, Modes2 ),
	transform_modes( Modes2, terminate, none, Succ_Modes ),
	terminate_uninit_reg_set( Head, Last_URSet, Succ_URSet ),
	% For now, assume all variables might have been bound
	Succ_BV = Head_Vars.

back_prop_unis_c( In_Modes, Unis, Out_Modes ) :-
	back_prop_unis( Unis, Changed, In_Modes, Modes2 ),
	( Changed == yes ->
	    back_prop_unis_c( Modes2, Unis, Out_Modes )
	;   Out_Modes = Modes2 ).

back_prop_unis( [], _Changed, Modes, Modes ) :- !.
back_prop_unis( [uni(Deref_Flag,A,B,B_Vars,B_New)|Unis], Changed, In_Modes,
                Out_Modes ) :-
	mode_of( A, AM1*AM2, In_Modes ),
	lub_of_modes( B_Vars, BL1*BL2, ground*rderef, In_Modes ),
	lub_of_modes( B_New, _*NL2, new*rderef, In_Modes ),
	( ( nonvar(B), BL1=any ) ->
	    max_inst( AM1, nonvar, NAM1 )
	;   max_inst( AM1, BL1,    NAM1 ) ),
	( ( Deref_Flag, mode2_less_than( BL2, tmpdrf ), NL2=rderef ) ->
	    NAM2 = rderef
	;   NAM2 = AM2 ),
%	NAM2 = AM2,
	( ( AM1 \== NAM1 ; AM2 \== NAM2 ) ->
	    Changed = yes, set_mode( A, NAM1*NAM2, In_Modes, Modes1 )
	;   Modes1 = In_Modes ),
	( ( AM1 = ground, BL1 \== ground ) ->
	    Changed = yes,
	    ground_vars( B_Vars, Modes1, Modes2 )
	;   Modes2 = Modes1 ),
	back_prop_unis( Unis, Changed, Modes2, Out_Modes ).

ground_vars( [], Modes, Modes ) :- !.
ground_vars( [Var|Vars], In_Modes, Out_Modes ) :-
	mode_of( Var, M1*M2, In_Modes ),
	( M1 = ground ->
	    Mid_Modes = In_Modes
	;   set_mode( Var, ground*M2, In_Modes, Mid_Modes ) ),
	ground_vars( Vars, Mid_Modes, Out_Modes ).

% Following ensures an exit mode which matches Peter's
% This is also handled by abs_int_exit
transform_mode( terminate, _, _Var, uninit*rderef, any*rderef ).
transform_mode( terminate, _, _Var, Mode*tmpdrf,   Mode*any   ).
transform_mode( terminate, _, _Var, Mode,          Mode       ).

terminate_uninit_reg_set( _Head, Last_URSet, Succ_URSet ) -->>
%	functor( Head, Na, Ar ),
	Succ_URSet = Last_URSet.
%	[ fget( Na/Ar, desc(_,_,Poss_URSet,_) ) ] : entry,
%	intersectv( Poss_URSet, Last_URSet, Succ_URSet ).

%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%
%
% abs_int_exit( Last, Head, Goal, ClVars, Init_Desc, Tail_Desc, Next_Desc )
%
% This predicate performs abstract interpretation of predicate exit.
% Given the description valid before interpreting a Goal (Init_Desc) and
% the description valid after interpreting a predicate whose head is
% Head (Tail_Desc), it updates the description to reflect the state of
% things after returning from the predicate (Next_Desc).  Currently, the
% head contains unique variables.  Abstract interpretation consists of
% things like renaming the variables in Tail_Desc back to names from the
% original context, and extending the original description.
%
% For our abstract domain, this consists of copying the Unis and Dups lists
% from the initial description (calling a predicate can't affect these), and
% updating the variable mode information based on the original mode and the
% mode after calling the predicate.
%
% Note: currently, propagation of information from the predicate exit back
% to the goal arguments does not make use of duplicate variables in the
% goal.  While correct currently, making use of duplicate variables can
% improve the results.

abs_int_exit( _Last, _Head, _Goal, _, _Init_Desc, bottom, bottom ) -->> !.
abs_int_exit( Last, Head, Goal, _, desc(Init_Modes,Init_Unis,Init_URSet,_),
	      desc(Tail_Modes,_,Tail_URSet,Tail_BV),
	      desc(Next_Modes,Init_Unis,Next_URSet,[]) ) -->>
	functor( Head, _Name, Arity ),
	% Compute resulting modes
	pass( 1, Arity, out, Goal, Head, [], Init_Modes, Tail_Modes,
	      Modes1 ),
	varset( Goal, Goal_Vars ),
	% Do we need to handle worst case for aliasing?
	% Are there problems with uninit? uninit->not rderef?
	map_args( nonvar, Head, Tail_BV, Goal, Bound_Vars ),
	( modes_in( Bound_Vars, [ground*rderef,new*rderef,uninit*rderef],
	            new*rderef, Init_Modes ) ->
	    Next_Modes = Modes1
	;   worst_case_for_aliasing( Goal_Vars, Modes1, Next_Modes ) ),
	% Compute resulting Uninit_reg set
	( Last = true ->
	    map_args( var, Head, Tail_URSet, Goal, Mid_URSet ),
	    intersectv( Init_URSet, Mid_URSet, Next_URSet )
	;   Next_URSet = Init_URSet ).

% Map a set of variables between two goals:
map_args( _,       _,  [],   _,  []   ) :- !.
map_args( VarFlag, G1, Set1, G2, Set2 ) :-
	functor(G1, _Na, Ar),
	map_args(1, Ar, VarFlag, G1, Set1, G2, Bag2, []),
	varset(Bag2, Set2).

map_args(I, Ar, VF, G1, Set1, G2) --> {I=<Ar},
	{arg(I, G1, A), inv(A, Set1)},
	{arg(I, G2, X), ( var(X) ; VF=nonvar ) }, !,
	[X],
	{I1 is I+1},
	map_args(I1, Ar, VF, G1, Set1, G2).
map_args(I, Ar, VF, G1, Set1, G2) --> {I=<Ar},
	{I1 is I+1},
	map_args(I1, Ar, VF, G1, Set1, G2).
map_args(I, Ar, _, _, _, _) --> {I>Ar}, !.


%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%
%
% abs_int_builtin( Call, ClVars, Call_Desc, Succ_Desc )
%
% This predicate performs abstract interpretation of a built-in predicate.
% This includes unification.  For unification, the first value is always a
% variable, where the second can be either a variable or a term.
%
% For unification under our abstract domain, this consists of updating the
% mode information and adding a description of the unification to the Unis
% list.
%
% For built-in predicates under our abstract domain, this consists of ...

abs_int_builtin( _Call, _, bottom, bottom ) -->> !.

abs_int_builtin( (A=B), _, desc(Call_Modes,Old_Unis,URSet,_),
	                desc(Succ_Modes,New_Unis,URSet,[]) ) -->> !,
	clinfo( _, Dups ) / clinfo,
	mode_of( A, AM1*AM2, Call_Modes ),
	varset( B, B_Vars ),
	( ( mode1_less_than( AM1, uninit ), \+inv( A, Dups ),
	    modes_in( B_Vars, [nonvar*rderef,ground*rderef,new*rderef,
	                       nonvar*tmpdrf,ground*tmpdrf],
	              new*rderef, Call_Modes ) ) ->
		AD = true; AD = fail ),
	vars_of_mode( New, new*rderef, Call_Modes ),
	intersectv( New, B_Vars, B_New ),
	Unis1 = [ uni(AD,A,B,B_Vars,B_New) | Old_Unis ],
	( var(B) ->
	    mode_of( B, BM1*_BM2, Call_Modes ),
	    ( ( mode1_less_than( BM1, uninit ), \+inv( B, Dups ),
	        member( AM1*AM2,
		        [nonvar*rderef,ground*rderef,new*rderef,
			 nonvar*tmpdrf,ground*tmpdrf] ) ) ->
		BD = true; BD = fail ),
	    ( AM1=new -> A_New=[A] ; A_New=[] ),
	    New_Unis = [ uni(BD,B,A,[A],A_New) | Unis1 ],
	    unify_var_with_var( unify, A, Call_Modes, B, Call_Modes, Dups,
	                        Modes1 ),
	    unify_var_with_var( unify, B, Modes1, A, Call_Modes, Dups,
	                        Modes2 ),
%	    ( ( ( AM1=ground, AM2=rderef ) ; mode1_less_than( AM1, uninit ) ;
%		( BM1=ground, BM2=rderef ) ; mode1_less_than( BM1, uninit ) ;
	    ( ( mode1_less_than( AM1, uninit ) ;
		mode1_less_than( BM1, uninit ) ;
		( AM1=ground, BM1=ground ) ) ->
		Succ_Modes = Modes2
	    ;   worst_case_for_aliasing( [A,B], Modes2, Succ_Modes ) )
	;   New_Unis = Unis1,
	    lub_of_modes( B_Vars, BL1*_BL2, uninit*rderef, Call_Modes ),
	    unify_var_with_term( A, Call_Modes, B, Call_Modes, Modes1 ),
	    unify_term_with_var( unify, B, Modes1, A, Call_Modes, Dups,
	                         Modes2 ),
%	    term_dupset( B, B_Dups ),
%	    ( ( AM2=rderef, ( member( AM1, [ground,new,uninit] ) ;
%	        ( B_Dups == [], mode1_less_than( BL1, uninit ) ) ) ) ->
	    ( ( mode1_less_than( AM1, uninit ) ;
		AM1=ground, ( BL1=ground ; B_Vars=[] ) ) ->
		Succ_Modes = Modes2
	    ;   worst_case_for_aliasing( [A|B_Vars], Modes2, Succ_Modes ) ) ).

abs_int_builtin( Call, _, Init_Desc, Next_Desc ) -->>
	functor( Call, Name, Arity ),
	[ fget( Name/Arity, builtin(Head,Entry_Desc,Tail_Desc) ) ] : builtins,
	abs_int_entry( fail, Call, Head, Init_Desc, Head_Desc ),
	( less_than( Head_Desc, Entry_Desc ) ->
	    true
	;   warning( ['Builtin ',Name,'/',Arity,' called with wrong mode: ',
	              Head_Desc] ) ),
	abs_int_exit( fail, Head, Call, Init_Desc, Tail_Desc, Next_Desc ).


%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%
%
% abs_int_unknown( Call, Call_Desc, Succ_Desc )
%
% This predicate performs abstract interpretation of an unknown predicate.
% This computes the worst-case results of predicate execution.
%
% For our abstract domain, this consists of dropping rderef from all variables
% which aren't ground, converting uninit and new variables to any, and assuming
% all non-ground variables are bound.

abs_int_unknown( _Call, bottom, bottom ) -->> !.

abs_int_unknown( Call, desc(Call_Modes,Unis,_,_),
	               desc(Succ_Modes,Unis,[],BindVars) ) -->> !,
	varset( Call, BindVars ),
	transform_modes( Call_Modes, unknown, BindVars, Succ_Modes ).

transform_mode( unknown,  CallVars,  Var, uninit*rderef, NM ) :- !,
	( inv( Var, CallVars ) -> NM = any*any ; NM = uninit*rderef ).
transform_mode( unknown,  CallVars,  Var,    new*rderef, NM ) :- !,
	( inv( Var, CallVars ) -> NM = any*any ; NM = new*rderef ).
transform_mode( unknown, _CallVars, _Var, ground*M2,     ground*M2  ) :- !.
transform_mode( unknown, _CallVars, _Var,     M1*_,          M1*any ) :- !.


%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%
% Utility predicates
%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%


%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%
%
% init( Head, Head_Modes )

%
% This predicate returns the initial mode description  (Head_Modes) for the
% given predicate head (Head).

init( Head, Head_Modes ) :-
	functor( Head, _Name, Arity ),
	empty_modes( Empty ),
	init_arg( 1, Arity, Head, Empty, Head_Modes ).

init_arg( I, Arity, Head, Modes1, Modes3 ) :-
	I =< Arity, !,
	arg( I, Head, Var ),
	add_mode( Var, new*rderef, Modes1, Modes2 ),
	I1 is I + 1,
	init_arg( I1, Arity, Head, Modes2, Modes3 ).
init_arg( I, Arity, _, Modes, Modes ) :-
	I > Arity.


%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%
%
% pass( I, Arity, Dir, A, B, PossAlias, X, Y, NewX )
%
% This predicate updates an abstract description, based on passing information
% from one term to another term.  I is the current argument index (initially,
% it is 1).  Arity is the arity of the terms.  A is the term into which
% information is being propagating and B is the term from which the information
% is coming.  PossAlias is a list of variables in the scope of B which might
% be aliased, and therefore can't propagate the uninit mode.  X is
% the description valid for the scope in which A appears.  Y is the description
% valid for the scope in which B appears.  On exit, NewX is updated to
% describe the state of things after passing from B to A.  Dir indicates the
% direction in which information is passing.  This is 'in' for clause entry
% and 'out' for clause exit.

pass( I, Arity, Dir, A, B, PossAlias, X, Y, NewX ) :-
	I =< Arity, !,
	arg( I, A, A_Arg ),
	arg( I, B, B_Arg ),
	( var(A_Arg) ->
	    ( var(B_Arg) ->
		unify_var_with_var( Dir, A_Arg, X, B_Arg, Y, PossAlias, MidX )
	    ;   unify_var_with_term( A_Arg, X, B_Arg, Y, MidX ) )
	;   unify_term_with_var( Dir, A_Arg, X, B_Arg, Y, PossAlias, MidX ) ),
	I1 is I + 1,
	pass( I1, Arity, Dir, A, B, PossAlias, MidX, Y, NewX ).
pass( I, Arity, _, _, _, _, NewX, _, NewX ) :-
	I > Arity.


%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%
%
% unify_var_with_var( Dir, A, X, B, Y, PAV, NewX )
%
% This predicate updates mode information based on unifying a variable (A) with
% another variable (B).  X is the original mode information valid for the scope
% in which A appears.  Y is the3 mode information valid for the scope in which
% B appears.  The updated mode information is returned in NewX.  Dir is the
% direction of information propagation.  This is 'in' for predicate entry,
% 'out' for predicate exit, and 'unify' for unification.  PAV is a set of
% possibly aliased variables in the scope of B.  If B is in this set, the
% unitialized state cannot propagate to A.

unify_var_with_var( Dir, A, X, B, Y, PAV, NewX ) :-
	mode_of( A, AM1*AM2, X ),
	mode_of( B, BM1*BM2, Y ),
	( ( mode1_less_than( BM1, uninit), \+inv(B,PAV),
%	  ( Dir=unify, AM1=new ;
%	    Dir=in, mode1_less_than( AM1, uninit ) ) ) ->
	  ( member( Dir, [unify,in] ), AM1=new, BM1\==bottom ) ) ->
	    NM1 = uninit
	;   max_inst( AM1, BM1, NM1 ) ),
	uni_vv_drf( Dir, AM1, AM2, BM1, BM2, NM2 ),
	% in & BM2=tmpdrf -> rderef
	% out & ??? - see table
%	( ( AM2=rderef, ( AM1=ground ; BM2=rderef,
%	    ( Dir=in ; Dir=out; \+member(AM1,[any,nonvar]);
%		\+member(BM1,[any,nonvar]) ) ) ) ->
%	    NM2 = rderef
%	;   NM2 = any ),
	set_mode( A, NM1*NM2, X, NewX ).

%           Dir    AM1     AM2     BM1     BM2     NM2

% AM <= (ground,rderef) => rderef
uni_vv_drf( _,     bottom, rderef, _,      _,      rderef ) :- !.
uni_vv_drf( _,     ground, rderef, _,      _,      rderef ) :- !.

% Dir=out and AM2=rderef and BM2=rderef => rderef
uni_vv_drf( out,   _,      rderef,    _,   rderef, rderef ) :- !.

% AM <= (uninit,rderef) and BM2 <= tmpdrf => rderef
uni_vv_drf( _,     bottom, rderef, _,      rderef, rderef ) :- !.
uni_vv_drf( _,     new,    rderef, _,      rderef, rderef ) :- !.
uni_vv_drf( _,     uninit, rderef, _,      rderef, rderef ) :- !.
uni_vv_drf( _,     bottom, rderef, _,      tmpdrf, rderef ) :- !.
uni_vv_drf( _,     new,    rderef, _,      tmpdrf, rderef ) :- !.
uni_vv_drf( _,     uninit, rderef, _,      tmpdrf, rderef ) :- !.

% Dir=unify and BM1 <= uninit and AM2 = rderef => rderef
uni_vv_drf( unify, _,      rderef, bottom, rderef, rderef ) :- !.
uni_vv_drf( unify, _,      rderef, new,    rderef, rderef ) :- !.
uni_vv_drf( unify, _,      rderef, uninit, rderef, rderef ) :- !.

% Dir=unify and AM2=tmpdrf and BM1 <= uninit => tmpdrf
uni_vv_drf( unify, _,      tmpdrf, bottom, rderef, tmpdrf ) :- !.
uni_vv_drf( unify, _,      tmpdrf, new,    rderef, tmpdrf ) :- !.
uni_vv_drf( unify, _,      tmpdrf, uninit, rderef, tmpdrf ) :- !.

% Dir=out and AM /<= (ground,rderef) and BM2=tmpdrf => tmpdrf
uni_vv_drf( out,   _,      _,      _,      tmpdrf, tmpdrf ) :- !.

% Dir=out and AM2=tmpdrf and BM2=rderef => tmpdrf
uni_vv_drf( out,   _,      tmpdrf, _,      rderef, tmpdrf ) :- !.

% Dir=out and AM1 <= ground and AM2=tmpdrf => tmpdrf
uni_vv_drf( out,   bottom, tmpdrf, _,      _,      tmpdrf ) :- !.
uni_vv_drf( out,   ground, tmpdrf, _,      _,      tmpdrf ) :- !.

% otherwise => any
uni_vv_drf( _,     _,      _,      _,      _,      any    ) :- !.

%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%
%
% unify_var_with_term( A, X, B, Y, NewX )
%
% This predicate updates the description based on propagating information from
% a term (B) to a variable (A).  Y contains the description valid in the scope
% of B.  X contains the description valid for the scope of A.  The updated
% description is returned in NewX.

unify_var_with_term( A, X, B, Y, NewX ) :-
	mode_of( A, AM1*AM2, X ),
	varset( B, B_Vars ),
	lub_of_modes( B_Vars, BL1*BL2, ground*rderef, Y ),
	( BL1=ground ->
	    NM1 = ground
	;   max_inst( AM1, nonvar, NM1 ) ),
	uni_vt_drf( AM1, AM2, BL1, BL2, NM2 ),
	% in & all vars in B = rderef or tmpdrf -> rderef
%	( ( AM1=ground, AM2=rderef ;
%	    mode1_less_than( AM1, uninit ),
%%               modes_in( B_Vars,
%%	        [nonvar*rderef,ground*rderef,new*rderef], new*rderef, Y ) ) ->
%	        BL2 = rderef ) ->
%	    NM2 = rderef
%	;   NM2 = any ),
	set_mode( A, NM1*NM2, X, NewX ).

%           AM1     AM2     BL1     BL2     NM2
uni_vt_drf( ground, rderef, _,      _,      rderef ) :- !.
uni_vt_drf( uninit, _,      _,      rderef, rderef ) :- !.
uni_vt_drf( new,    _,      _,      rderef, rderef ) :- !.

uni_vt_drf( uninit, _,      _,      tmpdrf, rderef ) :- !.
uni_vt_drf( new,    _,      _,      tmpdrf, rderef ) :- !.

uni_vt_drf( _,      _,      _,      _,      any    ) :- !.


%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%
%
% unify_term_with_var( Dir, A, X, B, Y, PAV, NewX )
%
% This predicate updates the description based on propagating information from
% a variable (B) to a term (A).  Y contains the description valid in the scope
% of B.  X contains the description valid for the scope of A.  The updated
% description is returned in NewX.  PAV is a set of possibly aliased variables
% in the scope of B.  If B is in this set, the uninit mode cannot propagate
% to variables in A.

unify_term_with_var( Dir, A, X, B, Y, PAV, NewX ) :-
	mode_of( B, BM1*BM2, Y ),
	( ( mode1_less_than( BM1, uninit ), \+inv(B,PAV) ) ->
	    UniFlg=true ; UniFlg=fail ),
	varset( A, A_Vars ),
%	lub_of_modes( A_Vars, AL1*_AL2, uninit*rderef, X ),
	term_dupset( A, A_Dups ),
	uni_tv_drf( Dir, BM1, BM2, DF1 ),
	( ( Dir=unify, BM1=ground, BM2=rderef ) -> DF2=rderef ; DF2=any ),
	unify_term_with_var2( A_Vars, X, BM1, BM2, UniFlg, DF1, DF2,
	                      NewX, A_Dups ).

unify_term_with_var2( [], NewX, _BM1, _BM2, _, _, _, NewX, _A_Dups ) :- !.
unify_term_with_var2( [V|Vs], X, BM1, BM2, UniFlg, DF1, DF2, NewX, A_Dups ) :-
	mode_of( V, VM1*VM2, X ),
	( inv(V,A_Dups) -> VD=true ; VD=fail ),
	( ( UniFlg=true, VM1=new, VD=fail ) ->
	    NM1 = uninit
	;   max_inst_in_term( VM1, BM1, NM1 ) ),
	( ( VM1=ground, VM2=rderef
          ; DF1=rderef, VM2=rderef
          ; DF2=rderef, mode1_less_than( VM1, uninit ), VD=fail ) ->
	    NM2 = rderef
	;   NM2 = any ),
	set_mode( V, NM1*NM2, X, MidX ),
	unify_term_with_var2( Vs, MidX, BM1, BM2, UniFlg, DF1, DF2, NewX,
	                      A_Dups ).

%%           Dir    AL1     AD   BM1     BM2     DrfFlg
%uni_tv_drf( out,   _,      _,   _,      rderef, rderef ) :- !.
%uni_tv_drf( unify, _,      _,   uninit, rderef, rderef ) :- !.
%uni_tv_drf( unify, _,      _,   new,    rderef, rderef ) :- !.
%% uni_tv_drf( unify, _,      _,   ground, rderef, rderef ) :- !. % see t9
%uni_tv_drf( unify, uninit, [],  _,      rderef, rderef ) :- !.
%uni_tv_drf( unify, new,    [],  _,      rderef, rderef ) :- !.
%
%uni_tv_drf( _,     _,      _,   _,      _,      any    ) :- !.

%           Dir    BM1     BM2     DrfFlg
uni_tv_drf( out,   _,      rderef, rderef ) :- !.
uni_tv_drf( unify, uninit, rderef, rderef ) :- !.
uni_tv_drf( unify, new,    rderef, rderef ) :- !.
% uni_tv_drf( unify, ground, rderef, rderef ) :- !. % see t9

uni_tv_drf( _,     _,      _,      any    ) :- !.

%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%
%
% worst_case_for_aliasing( Uni_Vars, Old_Modes, New_Modes )
%
% This predicate updates a description (Old_Modes) based on the worst case
% that can be caused by unification.  Uni_Vars is the set of variables involved
% in the unification.  New_Modes is the updated description.

worst_case_for_aliasing( Uni_Vars, Old_Modes, New_Modes ) :-
	transform_modes( Old_Modes, worst_case_aliasing, Uni_Vars, New_Modes ).

transform_mode( worst_case_aliasing, Uni_Vars, Var, OM1*OM2, NM1*NM2 ) :- !,
	( inv( Var, Uni_Vars ) ->
	    NM1=OM1, NM2=OM2
%	    ( mode1_less_than( OM1, uninit ) ->
%		NM1=any, NM2=any
%	    ;   NM1=OM1, NM2=OM2 )
%	    ;   NM1=OM1,
%	        ( OM1 == any ->
%	            NM2=any
%		;   NM2=OM2 ) )
	;   NM1=OM1,
	    ( member( OM1, [any,nonvar] ) ->
	        NM2=any
	    ;   NM2=OM2 ) ).


%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%
% Lattice definitions
%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%


% Define ordering relation for compound mode

mode_less_than( M1*M2, N1*N2 ) :-
	mode1_less_than( M1, N1 ),
	mode2_less_than( M2, N2 ).

% Define ordering relation for 1st lattice

mode1_less_than(    any, any    ) :- !.  % equal
mode1_less_than( nonvar, nonvar ) :- !.
mode1_less_than( ground, ground ) :- !.
mode1_less_than( uninit, uninit ) :- !.
mode1_less_than(    new, new    ) :- !.
mode1_less_than( bottom, bottom ) :- !.

mode1_less_than( nonvar, any    ) :- !.  % immediately less than
mode1_less_than( ground, nonvar ) :- !.
mode1_less_than( uninit, any    ) :- !.
mode1_less_than(    new, uninit ) :- !.
mode1_less_than( bottom, ground ) :- !.
mode1_less_than( bottom, new    ) :- !.

mode1_less_than( ground, any    ) :- !.  % transitive values
mode1_less_than(    new, any    ) :- !.
mode1_less_than( bottom, nonvar ) :- !.
mode1_less_than( bottom, uninit ) :- !.
mode1_less_than( bottom, any    ) :- !.

% Define ordering relation for 2nd lattice

mode2_less_than(    any, any    ) :- !.  % equal
mode2_less_than( tmpdrf, tmpdrf ) :- !.
mode2_less_than( rderef, rderef ) :- !.

mode2_less_than( tmpdrf, any    ) :- !.  % immediately less than
mode2_less_than( rderef, tmpdrf ) :- !.

mode2_less_than( rderef, any    ) :- !.  % transitive values


% Define least upper bound for compund mode

lub_mode( M1*M2, N1*N2, L1*L2 ) :-
	lub_mode1( M1, N1, L1 ),
	lub_mode2( M2, N2, L2 ).


% Define least upper bound for 1st lattice

lub_mode1( any,    any,    any ) :- !.
lub_mode1( any,    nonvar, any ) :- !.
lub_mode1( any,    ground, any ) :- !.
lub_mode1( any,    uninit, any ) :- !.
lub_mode1( any,    new,    any ) :- !.
lub_mode1( any,    bottom, any ) :- !.

lub_mode1( nonvar, any,    any    ) :- !.
lub_mode1( nonvar, nonvar, nonvar ) :- !.
lub_mode1( nonvar, ground, nonvar ) :- !.
lub_mode1( nonvar, uninit, any    ) :- !.
lub_mode1( nonvar, new,    any    ) :- !.
lub_mode1( nonvar, bottom, nonvar ) :- !.

lub_mode1( ground, any,    any    ) :- !.
lub_mode1( ground, nonvar, nonvar ) :- !.
lub_mode1( ground, ground, ground ) :- !.
lub_mode1( ground, uninit, any    ) :- !.
lub_mode1( ground, new,    any    ) :- !.
lub_mode1( ground, bottom, ground ) :- !.

lub_mode1( uninit, any,    any    ) :- !.
lub_mode1( uninit, nonvar, any    ) :- !.
lub_mode1( uninit, ground, any    ) :- !.
lub_mode1( uninit, uninit, uninit ) :- !.
lub_mode1( uninit, new,    uninit ) :- !.
lub_mode1( uninit, bottom, uninit ) :- !.

lub_mode1( new,    any,    any    ) :- !.
lub_mode1( new,    nonvar, any    ) :- !.
lub_mode1( new,    ground, any    ) :- !.
lub_mode1( new,    uninit, uninit ) :- !.
lub_mode1( new,    new,    new    ) :- !.
lub_mode1( new,    bottom, new    ) :- !.

lub_mode1( bottom, any,    any    ) :- !.
lub_mode1( bottom, nonvar, nonvar ) :- !.
lub_mode1( bottom, ground, ground ) :- !.
lub_mode1( bottom, uninit, uninit ) :- !.
lub_mode1( bottom, new,    new    ) :- !.
lub_mode1( bottom, bottom, bottom ) :- !.

% Define least upper bound for 2nd lattice

lub_mode2( any,    any,    any    ) :- !.
lub_mode2( any,    tmpdrf, any    ) :- !.
lub_mode2( any,    rderef, any    ) :- !.

lub_mode2( tmpdrf, any,    any    ) :- !.
lub_mode2( tmpdrf, tmpdrf, tmpdrf ) :- !.
lub_mode2( tmpdrf, rderef, tmpdrf ) :- !.

lub_mode2( rderef, any,    any    ) :- !.
lub_mode2( rderef, tmpdrf, tmpdrf ) :- !.
lub_mode2( rderef, rderef, rderef ) :- !.


% Define mode of two vars, after unification

max_inst( bottom, _,      bottom ) :- !.
max_inst( _,      bottom, bottom ) :- !.
max_inst( ground, _,      ground ) :- !.
max_inst( _,      ground, ground ) :- !.
max_inst( nonvar, _,      nonvar ) :- !.
max_inst( _,      nonvar, nonvar ) :- !.
max_inst( _,      _,      any    ) :- !.

% Define mode of var in term resulting from unifying term with a var

max_inst_in_term( bottom, _,      bottom ) :- !.
max_inst_in_term( _,      bottom, bottom ) :- !.
max_inst_in_term( ground, _,      ground ) :- !.
max_inst_in_term( _,      ground, ground ) :- !.
max_inst_in_term( nonvar, _,      nonvar ) :- !.
max_inst_in_term( _,      _,      any    ) :- !.

#endif
