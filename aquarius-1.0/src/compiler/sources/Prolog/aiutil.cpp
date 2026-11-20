/*
 * compiler/sources/Prolog/aiutil.cpp is part of Aquarius Prolog.
 *
 * Copyright (C) 1992 Tom Getzinger.
 */

#include "config.h"
#include "compile_options.h"

#if FAIL

%
% aiutil.pl
%
% This file contains a collection of utility predicates useful for abstract
% interpretation.
%

%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%
% Accumulator definition
%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%

%
% Define accumulators
%

% :- multifile pass_info/1, acc_info/5, acc_info/7, pred_info/3.

acc_info( indent,    I, In, Out, Out is In + I ).
acc_info( clvars,    I, In, Out, append(I,In,Out) ).

pred_info( trace_absint, 1, [indent] ).
pred_info( trace_absint, 3, [indent,clvars] ).
pred_info( indent,       0, [indent] ).

%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%
% Utilities for display
%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%

#if DEBUG_COMPILER
trace_absint( Action, Term, Desc ) -->>
	( compile_option(stats(L)) -> true; L=[] ),
	( ( member(ai,L) ; L = ai ) ->
%	    copy_term( Term+Desc, New_Term+New_Desc ),
%	    numbervars( New_Desc, 0, Last ),
%	    numbervars( New_Term, Last, _ ),
%	    w('% ' ), indent, w(Action), w(New_Term), w(' with '),
%	    w(New_Desc), nl
	    ClVars/clvars,
	    copy_term( ClVars+Term, New_ClVars+New_Term ),
	    numbervars( New_ClVars, 0, _ ),
	    w('% '), indent, w(Action), w(New_Term), w(' with '), nl,
	    write_desc( Desc, ClVars, '%     ' )
	;   true ).
#else
trace_absint( _, _, _ ) -->> !.
#endif

#if DEBUG_COMPILER
trace_absint( Action ) -->>
	( compile_option(stats(L)) -> true; L=[] ),
	( ( member(ai,L) ; L = ai ) ->
	    w('% '), indent, wn(Action)
	;   true ).
#else
trace_absint( _ ) -->> !.
#endif

#if DEBUG_COMPILER
indent -->>
	I/indent,
	w('('),w(I),w(') ').
%	indent(I).

indent( 0 ) :- !.
indent( I ) :- I>0, !,
	w( ' ' ),
	I1 is I - 1,
	indent( I1 ).
#endif

%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%
% Utilities for manipulating Prolog source
%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%

% Calculate the set of variables in Goal that occur more than once:
% Also calculate the set or bag of variables in Goal.
% (Also used in clause_code.pl)
term_dupset(Goal, DupSet) :-
	term_dupset_varbag(Goal, DupSet, _).

term_dupset_varset(Goal, DupSet, VarSet) :-
	term_dupset_varbag(Goal, DupSet, VarBag),
	sort(VarBag, VarSet).

term_dupset_varbag(Goal, DupSet, VarBag) :-
	varbag(Goal, VarBag),
	filter_dups(VarBag, DupSet).


%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%
% Utilities for manipulating mode information.  A 'Mode' here means any
% description for a single variable.  Modes are provided as lists of
% variable/mode pairs in the following format: [V1-M1,V2-M2,...].  These
% modes must form a semi-lattice, with an ordering relation (mode_less_than)
% and a least upper bound operation (lub_mode).
%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%


% empty_modes( Empty_Modes )
%
% This predicate returns an empty set of modes

empty_modes( _Empty ).


% check_modes( Modes, Checker, Args_Out, Args_In )
%
% This predicate checks that all modes in Modes satisfy the condition given
% by Checker.  Args_In and Args_Out provide extra arguments for the checking
% predicate.  Args_Out from one call to check_more is passed as Args_In to the
% next (i.e., it is a DCG accumulator).

check_modes( Leaf, _ ) --> {var(Leaf)}, !.
check_modes( leaf, _ ) --> !.
check_modes( node(Left,Var,Mode,Right), Checker ) --> !,
	check_modes( Left, Checker ),
	check_mode( Checker, Var, Mode ),
	check_modes( Right, Checker ).

	
% transform_modes( Old_Modes, Transformer, Args, New_Modes )
%
% This predicate transforms all modes in Old_Modes as specified by Transformer.
% Args provides extra arguments for the transforming predicate.  The new mods
% are returned in New_Modes.

transform_modes( Leaf, _, _, Leaf ) :- var(Leaf), !.
transform_modes( leaf, _, _, leaf ) :- !.
transform_modes( node(OldL,Var,Old_Mode,OldR), Transformer, Args,
	         node(NewL,Var,New_Mode,NewR) ) :- !,
	transform_modes( OldL, Transformer, Args, NewL ),
	transform_mode( Transformer, Args, Var, Old_Mode, New_Mode ),
	transform_modes( OldR, Transformer, Args, NewR ).


% mode_of( Var, Mode, Modes )
%
% This predicate returns the mode of a variable, if it is in the list of modes.
% Otherwise, it fails.

mode_of( Var, Mode, Modes ) :-
	fget( Modes, Var, Mode ).


% vars_of_mode( Vars, Mode, Modes )
%
% This predicate returns a set (sorted list) of variables of a given mode,
% from a list of modes.

vars_of_mode( Vars, Mode, Modes ) :-
	vars_of_mode2( Modes, Mode, Vars, [] ).

vars_of_mode2( Leaf, _ ) --> {var(Leaf)}, !.
vars_of_mode2( leaf, _ ) --> !.
vars_of_mode2( node(L,Var,Mode,R), M ) -->
	vars_of_mode2( L, M ),
	( {Mode=M} -> [Var]; [] ),
	vars_of_mode2( R, M ).


% vars_less_than_mode( Vars, Mode, Modes )
%
% This predicate returns a set (sorted list) of variables whose modes are
% less than or equal to a given mode, from a list of modes.

vars_less_than_mode( Vars, Mode, Modes ) :-
	vars_less_than_mode2( Modes, Mode, Vars, [] ).

vars_less_than_mode2( Leaf, _ ) --> {var(Leaf)}, !.
vars_less_than_mode2( leaf, _ ) --> !.
vars_less_than_mode2( node(L,Var,Mode,R), M ) -->
	vars_less_than_mode2( L, M ),
	( {mode_less_than( Mode, M )} -> [Var]; [] ),
	vars_less_than_mode2( R, M ).


% add_mode( Var, Mode, Old_Modes, New_Modes )
%
% This predicate updates a list of modes to indicate that a variable is a
% given mode.  The old modes must not include the variable.

add_mode( Var, Mode, Modes, Modes ) :-
	get( Modes, Var, Mode ).


% set_mode( Var, Mode, Old_Modes, New_Modes )
%
% This predicate updates a list of modes to indicate that a variable is a
% given mode.  This works regardless of whether or not the variable is in
% the old list of modes.

set_mode( Var, Mode, Old_Modes, New_Modes ) :-
	set( Old_Modes, Var, Mode, New_Modes ).
	

% set_modes( Vars, Mode, Old_Modes, New_Modes )
%
% This predicate updates a list of modes to indicate that all variables in a
% list are a given mode.  This works regardless of whether or not the
% variables are in the old list of modes.
% Note: we can optimize if Vars is sorted.

set_modes( [], _Mode, Modes, Modes ) :- !.
set_modes( [Var|Vars], Mode, Old_Modes, New_Modes ) :-
	set_mode( Var, Mode, Old_Modes, Modes1 ),
	set_modes( Vars, Mode, Modes1, New_Modes ).


% add_new_vars( Vars, Mode, Old_Modes, New_Modes )
%
% This predicate sets the mode of each variables in a given list to the
% given mode if the variable doesn't already have a mode.
% Note: we can optimize if Vars is sorted.

add_new_vars( [], _Mode, Modes, Modes ) :- !.
add_new_vars( [Var|Vars], Mode, Old_Modes, New_Modes ) :-
	( mode_of( Var, _Mode, Old_Modes ) ->
	    Mid_Modes = Old_Modes
	;   set_mode( Var, Mode, Old_Modes, Mid_Modes ) ),
	add_new_vars( Vars, Mode, Mid_Modes, New_Modes ).


% modes_in( Vars, Test, New_Mode, Modes )
%
% This predicate returns successfully if the modes of variables in a given
% list are in a given set of modes (Test).  New_Mode is used as the mode for
% any variable not appearing in the given mode list.  Modes gives the modes of
% the variables.
% Note: We can optimize if Vars is sorted.

modes_in( [], _Modes, _New_Mode, _Var_Modes ) :- !.
modes_in( [Var|Vars], Modes, New_Mode, Var_Modes ) :- !,
	( mode_of( Var, Var_Mode, Var_Modes ); Var_Mode = New_Mode ), !,
	member( Var_Mode, Modes ),
	modes_in( Vars, Modes, New_Mode, Var_Modes ).


% modes_less( Vars, Mode, New_Mode, Modes )
%
% This predicate returns successfully if the modes of variables in a given list
% are less than or equal to a given mode.  New_Mode is used as the mode for
% any variable not appearing in the given list.
% Note: We can optimize if Vars is sorted.

modes_less( [], _Mode, _New_Mode, _Modes ) :- !.
modes_less( [Var|Vars], Mode, New_Mode, Modes ) :- !,
	( mode_of( Var, Var_Mode, Modes ); Var_Mode = New_Mode ), !,
	mode_less_than( Var_Mode, Mode ),
	modes_less( Vars, Mode, New_Mode, Modes ).


% lub_of_modes( Var_Set, Lub_Mode, Empty_Mode, Modes )
%
% This predicate returns the least upper bound of the modes for a set of
% variables.  Empty_Mode is the mode returned if Var_Set is empty.
% Note: We can optimize if Var_Set is sorted.

lub_of_modes( [], Empty_Mode, Empty_Mode, _ ) :- !.
lub_of_modes( [Var], Var_Mode, _, Modes ) :- !,
	mode_of( Var, Var_Mode, Modes ).
lub_of_modes( [Var|Vars], Lub_Mode, _, Modes ) :-
	mode_of( Var, Var_Mode, Modes ),
	lub_of_modes( Vars, Mode1, _, Modes ),
	lub_mode( Var_Mode, Mode1, Lub_Mode ).

% restrict_modes( Var_Set, Old_Modes, New_Modes )
%
% This predicate restricts the modes to only those variables in the given
% list.
% Note: We can optimize if Var_Set is sorted.

restrict_modes( Var_Set, Old_Modes, New_Modes ) :-
	restrict_modes2( Var_Set, Old_Modes, New_Modes ).

restrict_modes2( [], _, New_Modes ) :- !,
	seal(New_Modes).
restrict_modes2( [Var|Vars], Old_Modes, New_Modes ) :-
	fget( Old_Modes, Var, Mode ),
	get( New_Modes, Var, Mode ),
	restrict_modes2( Vars, Old_Modes, New_Modes ).


%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%
% Utilities for manipulating mode formulas
%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%

% Get the set of variables of a given mode implied by a mode formula:
var_mode_set( Form, Mode, ModeSet ) :-
	var_mode_bag( Form, Mode, Bag, [] ),
	sort( Bag, MSet ),
	filter_vars( MSet, ModeSet ).

var_mode_bag( (A;B), Mode ) --> !,
	{ var_mode_set( A, Mode, NA ) },
	{ var_mode_set( B, Mode, NB ) },
	{ intersectv( NA, NB, N ) },
	difflist( N ).
var_mode_bag( (A,B), Mode ) --> !,
	var_mode_bag( A, Mode ),
	var_mode_bag( B, Mode ).
var_mode_bag( X,     Mode ) --> { X =.. [Mode,Y] }, !, [Y].
var_mode_bag( _,     _    ) --> [].

% Get the set of sets of variables of a given mode implied by a mode formula:
% i.e., given mode(A,B),mode(B,C,D), return [[A,B],[B,C,D]]
vars_mode_set( Form, Mode, ModeSet ) :-
	vars_mode_bag( Form, Mode, Bag, [] ),
	sort( Bag, ModeSet ).

vars_mode_bag( (A;B), Mode ) --> !,
	{ vars_mode_set( A, Mode, NA ) },
	{ vars_mode_set( B, Mode, NB ) },
	{ intersection( NA, NB, N ) },
	difflist( N ).
vars_mode_bag( (A,B), Mode ) --> !,
	vars_mode_bag( A, Mode ),
	vars_mode_bag( B, Mode ).
vars_mode_bag( X,     Mode ) --> { X =.. [Mode|Y] }, !,
	{ sort( Y, SY ) },
	[SY].
vars_mode_bag( _,     _    ) --> [].

#endif
