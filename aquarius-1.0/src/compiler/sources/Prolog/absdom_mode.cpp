/*
 * compiler/sources/Prolog/absdom_mode.cpp is part of Aquarius Prolog.
 *
 * Copyright (C) 1992 Thomas W. Getzinger.
 */

#include "config.h"
#include "compile_options.h"

#if FAIL && FAIL_PRODUCT && FAIL_MODE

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
% This file implements mode domains as part of a product domain (see
% absdom_product.cpp).  Mode domains capture mappings from variables to modes.
% The set of modes supported defines the domain being implemented.  The domains
% are numbered from 1 to 6, to correspond with my dissertation.  The sets of
% modes supported are:
% 1: {any,ground}
% 2: {any,nonvar,ground}
% 3: {any,ground,var}
% 4: {any,nonvar,ground,var}
% 5: {any,nonvar,ground,nv_vargs,var}
% 6: P({ground,ngv,var})
%
% To select a domain, define FAIL_MODE to the appropriate number.

#if FAIL_MODE == 6
# define GROUND   4
# define NGV      2
# define VAR      1
# define NOGROUND 3
# define GV       5
# define NONVAR   6
# define ANY      7
# define BOTTOM   0
#else
# define GROUND   ground
# define VAR      var
# define NONVAR   nonvar
# define ANY      any
#endif


%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%
%
% top_desc_modes( Top )
%
% This predicate can be used to test if a description is equivalent to 'top'
% or to return a top description.  Usually, 'top' will be given by the atom,
% top.  This should be tested for (returned by) the first clause, followed by
% a cut.  If there are other descriptions equivalent to 'top', they should be
% tested for in subsequent clauses.  This ensures that using this predicate
% to obtain a 'top' description will only succeed once.

top_desc_modes( Top ) :- % What if there are variables in the scope?
#if FAIL_MODE == 1
	MODES( Top, [] ).
#else
	MODES( Top, leaf ).
#endif


%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%
%
% write_desc_modes( Desc, ClVars, Indent, Wrote )
%
% This predicate is used to produce a human-readable form of the mode
% information in a description (Desc).  ClVars is a list of variables in the
% clause, starting with the head vars.  Every line it writes must be preceded
% by Indent.  FAIL assumes this predicate writes its output on one or more
% lines.  Wrote must be bound to true if anything is written.  A simple
% implementation of this is:
% write_desc_modes( Desc, _, Indent, true ) :- write(Indent), write(Desc), nl.

write_desc_modes( _, [], _, _ ) :- !.
#if FAIL_MODE == 1
write_desc_modes( Desc, _, _, _ ) :-
	MODES( Desc, [] ), !.
#endif
write_desc_modes( Desc, ClVars, Indent, true ) :-
	MODES( Desc, Modes ),
	write( Indent ),
	write_vars( ClVars, 0, Modes ),
	nl.

write_vars( [], _, _ ).
write_vars( [V|Vs], I, Modes ) :-
#if FAIL_MODE == 1
	( memberv( V, Modes ) ->
	    format( "~q=~q ", ['$VAR'(I),ground] )
#else
	( mode_of( V, M, Modes ) ->
# if FAIL_MODE == 6
	    name_of_mode( M, Name ),
# else
	    Name = M,
# endif
	    format( "~q=~q ", ['$VAR'(I),Name] )
#endif
	;
	    true
	),
	I1 is I + 1,
	write_vars( Vs, I1, Modes ).


%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%
%
% formula_to_desc_modes( Head, Formula, Desc )
%
% This predicate converts Aquarius-style mode formulas (Formula) describing the
% state of a predicate whose head is given by Head into abstract descriptions
% (Desc).  This predicate constructs the mode portion of the description.

formula_to_desc_modes( Head, Formula, Desc ) :-
	MODES( Desc, Modes ),
#if FAIL_MODE == 1
	ground_set( Formula, Modes ).
#else
	functor( Head, _, Arity ),
	ground_set( Formula, Ground ),
	nonvar_set( Formula, Nonvar ),
	var_mode_set( Formula, var, Var ),
	empty_modes( Empty_Modes ),
	sets_to_modes( Arity, Head, Ground, Nonvar, Var, Empty_Modes, Modes ).

sets_to_modes( 0, _, _, _, _, Modes, Modes ) :- !.
sets_to_modes( I, Head, Ground, Nonvar, Var, Modes1, Modes3 ) :-
	arg( I, Head, Arg ),
	( inv( Arg, Ground ) ->
	    Mode = GROUND
# if FAIL_MODE != 3
	; inv( Arg, Nonvar ) ->
	    Mode = NONVAR
# endif
# if FAIL_MODE != 2
	; inv( Arg, Var ) ->
	    Mode = VAR
# endif
	;
	    Mode = ANY
	),
	set_mode( Arg, Mode, Modes1, Modes2 ),
	I1 is I - 1,
	sets_to_modes( I1, Head, Ground, Nonvar, Var, Modes2, Modes3 ).
#endif


%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%
%
% desc_to_formula_modes( Head, Desc )
%
% This predicate converts abstract descriptions (Desc) defined over the
% variables in the head of a predicate (Head) into Aquarius-style mode
% formulas.  The formula is constructed as a DCG accumulator.

desc_to_formula_modes( Head, Desc ) -->
	{MODES( Desc, Modes )},
#if FAIL_MODE == 1
	ground_formula( Modes ).
#else
	{functor( Head, _, Ar )},
	desc_to_formula_modes( 1, Ar, Head, Modes ).
#endif

#if FAIL_MODE == 1
ground_formula( [] ) --> !.
ground_formula( [Var|Vars] ) -->
	co( ground(Var) ),
	ground_formula( Vars ).
#else
desc_to_formula_modes( I, Ar, _, _ ) --> {I>Ar}, !.
desc_to_formula_modes( I, Ar, Head, Modes ) --> {I=<Ar}, !,
	{ arg( I, Head, Arg ) },
	{ mode_of( Arg, Mode, Modes ) },
	mode_to_formula( Mode, Arg ),
	{ I1 is I + 1 },
	desc_to_formula_modes( I1, Ar, Head, Modes ).

# if FAIL_MODE == 6
mode_to_formula( VAR,      X ) --> co( var(X)    ).
mode_to_formula( NGV,      X ) --> co( nonvar(X) ), co( ngv(X)      ).
mode_to_formula( NOGROUND, X ) -->                  co( noground(X) ).
mode_to_formula( GROUND,   X ) --> co( ground(X) ).
mode_to_formula( GV,       X ) -->                  co( gv(X)       ).
mode_to_formula( NONVAR,   X ) --> co( nonvar(X) ).
mode_to_formula( ANY,      X ) --> !.
# else
mode_to_formula( ground, X ) --> co( ground(X) ).
#  if FAIL_MODE != 3
mode_to_formula( nonvar, X ) --> co( nonvar(X) ).
#  endif
#  if FAIL_MODE == 5
mode_to_formula( nv_vargs, X ) --> co( nonvar(X) ), % Let's keep everyone happy
				   co( nv_vargs(X) ).
#  endif
#  if FAIL_MODE != 2
mode_to_formula( var, X ) --> co( var(X) ).
#  endif
mode_to_formula( _, _ ) --> !.
# endif
#endif


%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%
%
% less_than_modes( Desc1, Desc2 )
%
% This predicate provides the order relation for the mode information in the
% abstract descriptions.  It succeeds if Desc1 is <= Desc2.  Otherwise, it
% fails.  It assumes that Desc1 and Desc2 are descriptions over the same set
% of variables.

less_than_modes( Desc1, Desc2 ) :-
	MODES( Desc1, Modes1 ),
	MODES( Desc2, Modes2 ),
#if FAIL_MODE == 1
	subsetv( Modes2, Modes1 ).
#else
	check_modes( Modes1, less_than, Modes2, _ ).

check_mode( less_than, Var1, Mode1, Modes2, Modes2 ) :- !,
	mode_of( Var1, Mode2, Modes2 ),
	mode_less_than( Mode1, Mode2 ).
#endif


%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%
%
% upper_bound( Desc1, Desc2, Upper_Desc )
%
% This predicate takes the least upper bound of the mode information in two
% abstract descriptions (Desc1 and Desc2) and returns it in Upper_Desc.  It
% assumes that the set of variables in both descriptions are the same.

upper_bound_modes( Desc1, Desc2, Upper_Desc ) :-
	MODES( Desc1, Modes1 ),
	MODES( Desc2, Modes2 ),
	MODES( Upper_Desc, Upper_Modes ),
#if FAIL_MODE == 1
	intersectv( Modes1, Modes2, Upper_Modes ).
#else
	transform_modes( Modes1, upper_bound, Modes2, Upper_Modes ).

transform_mode( upper_bound, Modes2, Var, Mode1, Upper_Mode ) :-
	mode_of( Var, Mode2, Modes2 ),
	lub_mode( Mode1, Mode2, Upper_Mode ).
#endif


%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%
%
% abs_int_entry_modes( Goal, Head, Init_Desc, Head_Desc )
%
% This predicate performs abstract interpretation of predicate entry for modes.
% Given the description valid before interpreting a Goal (Init_Desc), it
% computes the mode portion of the description valid after unification with
% the predicate head (Head_Desc).  Currently, the Head contains unique
% variables as arguments.  Abstract interpretation consists of things like
% restricting the description to information about only those variables
% involved in the predicate and renaming to the names in the predicate head.
%
% The mode of each head variable is computed from the modes and structure
% of the passed argument.

abs_int_entry_modes( Goal, Head, Init_Desc, Head_Desc ) :-
	functor( Head, _Name, Arity ),
	MODES( Init_Desc, Init_Modes ),
	MODES( Head_Desc, Head_Modes ),
#if FAIL_MODE == 1
	Head_Modes0 = [],
#else
	empty_modes( Head_Modes0 ),
#endif
	pass_in_modes( Arity, Head, Goal, Init_Modes, Head_Modes0,
	               Head_Modes ).

pass_in_modes( 0, _, _, _, Modes, Modes ) :- !.
pass_in_modes( Ar, Head, Goal, Init_Modes, Modes1, Modes3 ) :-
	arg( Ar, Goal, Goal_Arg ),
#if FAIL_MODE == 1
	varset( Goal_Arg, Goal_Vars ),
	( subsetv( Goal_Vars, Init_Modes ) ->
	    arg( Ar, Head, Head_Arg ),
	    includev( Head_Arg, Modes1, Modes2 )
	;
	    Modes2 = Modes1
	),
#else
	term_mode( Goal_Arg, Init_Modes, Mode ),
	arg( Ar, Head, Head_Arg ),
	set_mode( Head_Arg, Mode, Modes1, Modes2 ),
#endif
	Ar1 is Ar - 1,
	pass_in_modes( Ar1, Head, Goal, Init_Modes, Modes2, Modes3 ).


%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%
%
% initialize_modes( New_Vars, Head_Desc, First_Desc )
%
% This predicate extends the description valid after unification with the
% head of a clause to include information obtainable from the clause. This
% can include information such as all variables in the clause, not in the
% head, are unbound.
%
% For our abstract domain, this adds mappings for body-only variables to
% 'var' or 'any'.

initialize_modes( New_Vars, Head_Desc, First_Desc ) :-
	MODES( Head_Desc, Head_Modes ),
	MODES( First_Desc, First_Modes ),
#if FAIL_MODE == 1
	Head_Modes = First_Modes.
#else
# if FAIL_MODE == 2
	set_modes( New_Vars, any, Head_Modes, First_Modes ).
# else
	set_modes( New_Vars, VAR, Head_Modes, First_Modes ).
# endif
#endif


%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%
%
% terminate_modes( Head_Vars, Last_Desc, Succ_Desc )
%
% This predicate modifies the description valid at the end of a clause to
% include or exclude mode information because the clause is completed.  This
% can be such things as restricting the description to only head variables.
% Doing this reduces the amount of information saved in the predicate exit
% description and can therefore reduce the number of iterations required to
% reach a fixpoint.
%
% For our domain, this consists of restricting the mode information within the
% description to only those variables in the head of the clause.

terminate_modes( Head_Vars, Last_Desc, Succ_Desc ) :-
	MODES( Last_Desc, Last_Modes ),
	MODES( Succ_Desc, Succ_Modes ),
#if FAIL_MODE == 1
	intersectv( Head_Vars, Last_Modes, Succ_Modes ).
#else
	restrict_modes( Head_Vars, Last_Modes, Succ_Modes ).
#endif


%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%
%
% abs_int_exit_modes( Head, Goal, Init_Desc, Tail_Desc, Next_Desc )
%
% This predicate performs abstract interpretation of predicate exit.
% Given the description valid before interpreting a Goal (Init_Desc) and
% the description valid after interpreting a predicate whose head is
% Head (Tail_Desc), it updates the mode information within the description to
% reflect the state of things after returning from the predicate (Next_Desc).
% Currently, the head contains unique variables.  Abstract interpretation
% consists of things like renaming the variables in Tail_Desc back to names
% from the original context, and extending the original description.
%
% For our abstract domain, this consists of updating the variable mode
% information based on the original mode and the mode after calling the
% predicate.

abs_int_exit_modes( Head, Goal, Init_Desc, Tail_Desc, Next_Desc ) :-
	functor( Head, _Name, Arity ),
	MODES( Init_Desc, Init_Modes ),
	MODES( Tail_Desc, Tail_Modes ),
	MODES( Next_Desc, Next_Modes ),
	pass_out_modes( Arity, Head, Goal, Init_Desc, Init_Modes, Tail_Modes,
			Modes1 ),
#if FAIL_MODE <= 2
	Next_Modes = Modes1.
#else
	varset( Goal, Goal_Vars ),
	( modes_in( Goal_Vars, [GROUND], GROUND, Init_Modes ) ->
	    Next_Modes = Modes1
	;
	    worst_case_for_aliasing( Goal_Vars, Init_Desc, Modes1, Next_Modes )
	).
#endif

pass_out_modes( 0, _, _, _, Modes, _, Modes ) :- !.
pass_out_modes( Ar, Head, Goal, Init_Desc, Init_Modes, Tail_Modes,
		Next_Modes ) :-
	arg( Ar, Goal, Goal_Arg ),
	arg( Ar, Head, Head_Arg ),
#if FAIL_MODE == 1
	( memberv( Head_Arg, Tail_Modes ) ->
	    varset( Goal_Arg, Goal_Vars ),
	    equivalent_vars( Goal_Vars, Eqv_Vars, Init_Desc ),
	    unionv( Eqv_Vars, Init_Modes, Modes1 )
	;
	    Modes1 = Init_Modes
	),
#else
	mode_of( Head_Arg, Tail_Mode, Tail_Modes ),
	( var(Goal_Arg) ->
	    mode_of( Goal_Arg, Init_Mode, Init_Modes ),
	    equivalent_vars( [Goal_Arg], Eqv_Vars, Init_Desc ),
	    unify_modes( Eqv_Vars, Init_Modes, Tail_Mode, Next_Mode ),
	    set_modes( Eqv_Vars, Next_Mode, Init_Modes, Modes1 )
	;
	    varset( Goal_Arg, Goal_Vars ),
	    pass_out_term( Goal_Vars, Init_Desc, Tail_Mode, Init_Modes,
			   Modes1 )
	),
#endif
	Ar1 is Ar - 1,
	pass_out_modes( Ar1, Head, Goal, Init_Desc, Modes1, Tail_Modes,
			Next_Modes ).

#if FAIL_MODE != 1
pass_out_term( [], _, _, Modes, Modes ).
pass_out_term( [V|Vs], Init_Desc, Tail_Mode, Modes1, Modes3 ) :-
	mode_of( V, Init_Mode, Modes1 ),
	unify_mode_term( Tail_Mode, Init_Mode, Mode1 ),
	equivalent_vars( [V], Eqv_Vars, Init_Desc ),
	excludev( V, Eqv_Vars, Eqv_Vars2 ),
	unify_modes( Eqv_Vars2, Init_Modes, Mode1, Next_Mode ),
	set_modes( Eqv_Vars, Next_Mode, Modes1, Modes2 ),
	pass_out_term( Vs, Init_Desc, Tail_Mode, Modes2, Modes3 ).

unify_modes( [], _, Mode, Mode ).
unify_modes( [V|Vs], Modes, M1, M3 ) :-
	mode_of( V, M, Modes ),
	unify_mode( M1, M, M3 ),
	unify_modes( Vs, Modes, M2, M3 ).
#endif


%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%
%
% abs_int_builtin_modes( Call, Call_Desc, Succ_Desc )
%
% This predicate performs abstract interpretation of a built-in predicate.
% This includes unification.  For unification, the first value is always a
% variable, where the second can be either a variable or a term.
%
% For unification under our abstract domain, this consists of updating the
% mode information by comparing the two terms.

abs_int_builtin_modes( (A=B), Call_Desc, Succ_Desc ) :- !,
	MODES( Call_Desc, Call_Modes ),
	MODES( Succ_Desc, Succ_Modes ),
#if FAIL_MODE == 1
	varset( B, B_Vars ),
	( memberv( A, Call_Modes ) ->
	    equivalent_vars( B_Vars, Eqv_Vars, Call_Desc ),
	    unionv( Eqv_Vars, Call_Modes, Succ_Modes )
	; subsetv( B_Vars, Call_Modes ) ->
	    equivalent_vars( [A], Eqv_Vars, Call_Desc ),
	    unionv( Eqv_Vars, Call_Modes, Succ_Modes )
	;
	    Succ_Modes = Call_Modes
	).
#else
	mode_of( A, AM, Call_Modes ),
	( var(B) ->
	    mode_of( B, BM, Call_Modes ),
	    sort( [A,B], Vars ),
	    equivalent_vars( Vars, Eqv_Vars, Call_Desc ),
	    unify_modes( Eqv_Vars, Call_Modes, AM, NM ),
	    set_modes( Eqv_Vars, NM, Call_Modes, Modes1 ),
# if FAIL_MODE == 2
	    Succ_Modes = Modes1
# else
	    ( ( AM = GROUND, BM = GROUND ) ->
		Succ_Modes = Modes1
	    ;
		worst_case_for_aliasing( Vars, Call_Desc, Modes1, Succ_Modes )
	    )
# endif
	; % nonvar(B)
	    varset( B, B_Vars ),
	    lub_of_modes( B_Vars, BL, GROUND, Call_Modes ),
	    ( BL = GROUND ->
		BM = GROUND
# if FAIL_MODE == 5
	    ; var_args( B, Call_Modes ) -> % What if A is an arg of B?
		BM = nv_vargs
# endif
# if FAIL_MODE == 6
	    ; mode_less_than( BL, NOGROUND ) ->
		BM = NGV
# endif
	    ;
# if FAIL_MODE == 3
		BM = any
# else
		BM = NONVAR
# endif
	    ),
	    equivalent_vars( [A], A_Vars, Call_Desc ),
	    unify_modes( A_Vars, Call_Modes, BM, NM ),
	    set_modes( A_Vars, NM, Call_Modes, Modes1 ),
	    pass_out_term( B_Vars, Call_Desc, AM, Modes1, Modes2 ),
# if FAIL_MODE == 2
	    Succ_Modes = Modes1
# else
	    ( ( AM = GROUND, BL = GROUND ) ->
		Succ_Modes = Modes2
	    ;
		worst_case_for_aliasing( [A|B_Vars], Call_Desc, Modes2,
					 Succ_Modes )
	    )
# endif
	).
#endif

abs_int_builtin_modes( '$name_arity'(V,_,A), Call_Desc, Succ_Desc ) :-
	var(V), integer(A), !,
	MODES( Call_Desc, Call_Modes ),
#if FAIL_MODE == 1
	MODES( Succ_Desc, Succ_Modes ),
	( A == 0 ->
	    equivalent_vars( [V], Eqv_Vars, Call_Desc ),
	    unionv( Eqv_Vars, Call_Modes, Succ_Modes )
	;
	    Succ_Modes = Call_Modes
	).
#else
	mode_of( V, VM, Call_Modes ),
	(
# if FAIL_MODE != 2
	  VM = VAR ->
	    Succ_Desc = bottom
	;
# endif
	  VM = GROUND ->
	    Succ_Desc = Call_Desc
	;
	    MODES( Succ_Desc, Succ_Modes ),
	    equivalent_vars( [V], Eqv_Vars, Call_Desc ),
	    ( A == 0 ->
		set_modes( Eqv_Vars, GROUND, Call_Modes, Modes1 )
	    ; % A > 0 (nonvar)
# if FAIL_MODE == 3
		set_modes( Eqv_Vars, any, Call_Modes, Modes1 )
# else
#  if FAIL_MODE == 6
		NM is VM /\ \(VAR),
		unify_modes( Eqv_Vars, Call_Modes, NM, NM2 ),
		set_modes( Eqv_Vars, NM2, Call_Modes, Modes1 )
#  else
		unify_modes( Eqv_Vars, Call_Modes, nonvar, NM ),
	        set_modes( Eqv_Vars, NM, Call_Modes, Modes1 )
#  endif
# endif
	    ),
	    Succ_Modes = Modes1
	).
#endif

#if FAIL_MODE == 5
var_args( Term, Modes ) :-
	functor( Term, _, Ar ),
	Ar > 0,
	var_args( Ar, Term, Modes ).

var_args( 0, _, _ ) :- !.
var_args( I, Term, Modes ) :-
	arg( I, Term, Arg ),
	var( Arg ),
	mode_of( Arg, var, Modes ),
	I1 is I + 1,
	var_args( I1, Term, Modes ).
#endif


%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%
%
% abs_int_unknown_modes( Call, Call_Desc, Succ_Desc )
%
% This predicate performs abstract interpretation of an unknown predicate.
% This computes the worst-case results of predicate execution.

% NOTE: This doesn't handle variable equivalence!

abs_int_unknown_modes( Call, Call_Desc, Succ_Desc ) :- !,
	MODES( Call_Desc, Call_Modes ),
	MODES( Succ_Desc, Succ_Modes ),
#if FAIL_MODE == 1
	Call_Modes = Succ_Modes.
#else
	transform_modes( Call_Modes, unknown, none, Succ_Modes ).

transform_mode( unknown, _, _Var, VAR,      ANY    ) :- !.
# if FAIL_MODE == 5
transform_mode( unknown, _, _Var, nv_vargs, nonvar ) :- !.
# endif
# if FAIL_MODE == 6
transform_mode( unknown, _, _Var, NGV,      NONVAR ) :- !.
transform_mode( unknown, _, _Var, NOGROUND, ANY    ) :- !.
transform_mode( unknown, _, _Var, GV,       ANY    ) :- !.
# endif
transform_mode( unknown, _, _Var, Mode,     Mode   ) :- !.
#endif


%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%
% Utility predicates
%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%


%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%
%
% term_mode( Term, Modes, Mode )
%
% This predicate computes the Mode of a Term, given the modes (Modes)
% of variables appearing in the term.

#if FAIL_MODE != 1
term_mode( Term, Modes, Mode ) :-
	( var(Term) ->
	    mode_of( Term, Mode, Modes )
	;
	    varset( Term, Term_Vars ),
	    ( modes_in( Term_Vars, [GROUND], GROUND, Modes ) ->
		Mode = GROUND
# if FAIL_MODE == 5
	    ; var_args( Term, Modes ) ->
		Mode = nv_vargs
# endif
# if FAIL_MODE == 6
	    ; ( lub_of_modes( Term_Vars, LM, VAR, Modes ),
		  mode_less_than( LM, NOGROUND ) ) ->
		Mode = NGV
# endif
	    ;
# if FAIL_MODE == 3
		Mode = ANY
# else
		Mode = NONVAR
# endif
	    )
	).
#endif


%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%
%
% worst_case_for_aliasing( Uni_Vars, Init_Desc, Old_Modes, New_Modes )
%
% This predicate updates a description based on the worst case that can be
% caused by unification/binding.  Uni_Vars is the set of variables involved
% in the unification/binding.  Init_Desc is the description before the
% unification/binding.  Old_Modes is the mode description after the
% unification/binding, ignoring aliasing.  New_Modes is the updated mode
% description, including the effects of aliasing.

% NOTE: This doesn't handle variable equivalence!

#if FAIL_MODE > 2
worst_case_for_aliasing( Uni_Vars, Init_Desc, Old_Modes, New_Modes ) :-
	MODES( Init_Desc, Init_Modes ),
	bound_vars( Uni_Vars, Init_Modes, Old_Modes, Bound_Vars, [] ),
	transform_modes( Old_Modes, worst_case_aliasing,
			 args(Uni_Vars,Bound_Vars,Init_Desc), New_Modes ).

% Get the set of possibly further instantiated variables
bound_vars( [], _, _ ) --> !.
bound_vars( [V|Vs], Init_Modes, Succ_Modes ) -->
	(
	    { mode_of( V, M, Init_Modes) },
	    { mode_of( V, M, Succ_Modes) },
	    { unmodified_mode( M ) }, !
	;
	    [V]
	),
	bound_vars( Vs, Init_Modes, Succ_Modes ).

% These modes indicate no further instantiation occurred
unmodified_mode( GROUND   ).
unmodified_mode( VAR      ).
# if FAIL_MODE == 5
unmodified_mode( nv_vargs ).
# endif
# if FAIL_MODE == 6
unmodified_mode( GV       ).
# endif
	
transform_mode( worst_case_aliasing, args(Uni_Vars,Bound_Vars,Init_Desc), Var,
		OM, NM ) :- !,
	(   inv( Var, Uni_Vars ), !,
	    % Vars in unification already handled -- no change
	    NM = OM
	;
	    coupled_vars( Var, Coupled_Vars, Init_Desc ),
	    disjointv( Coupled_Vars, Bound_Vars ), !,
	    % Var is independent of bound vars -- no change
	    NM = OM
	;
	    % Var may be coupled with possibly bound var (isn't approximation
	    % great?) -- assume further instantiation
	    worst_case_mode( OM, NM )
	).

worst_case_mode( VAR,      ANY    ) :- !.
# if FAIL_MODE == 5
worst_case_mode( nv_vargs, NONVAR ) :- !.
# endif
# if FAIL_MODE == 6
worst_case_mode( NGV,      NONVAR ) :- !.
worst_case_mode( NOGROUND, ANY    ) :- !.
worst_case_mode( GV,       ANY    ) :- !.
# endif
worst_case_mode( Mode,     Mode   ) :- !.

#endif


%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%
%
% ground_vars( Desc, Vars )
%
% This predicate returns the set of variables which are known to be ground.

ground_vars( bottom, [] ) :- !.
ground_vars( Desc, Vars ) :-
	MODES( Desc, Modes ),
#if FAIL_MODE == 1
	Vars = Modes.
#else
	check_modes( Modes, ground, [], Vars ).

check_mode( ground, Var, GROUND, GV1, GV2 ) :- !,
	includev( Var, GV1, GV2 ).
check_mode( ground, _, _, GV, GV ) :- !.
#endif


%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%
% Lattice definitions
%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%

#if FAIL_MODE == 6

% Define names for the modes

name_of_mode( BOTTOM,   bottom   ) :- !.
name_of_mode( VAR,      var      ) :- !.
name_of_mode( NGV,      ngv      ) :- !.
name_of_mode( NOGROUND, noground ) :- !.
name_of_mode( GROUND,   ground   ) :- !.
name_of_mode( GV,       gv       ) :- !.
name_of_mode( NONVAR,   nonvar   ) :- !.
name_of_mode( ANY,      any      ) :- !.

#endif

% Define ordering relation for modes

#if FAIL_MODE > 1 && FAIL_MODE < 6

mode_less_than( any,      any      ) :- !.  % equal
# if FAIL_MODE != 3
mode_less_than( nonvar,   nonvar   ) :- !.
# endif
# if FAIL_MODE == 5
mode_less_than( nv_vargs, nv_vargs ) :- !.
# endif
mode_less_than( ground,   ground   ) :- !.
# if FAIL_MODE != 2
mode_less_than( var,      var      ) :- !.
# endif

# if FAIL_MODE != 3
mode_less_than( nonvar,   any      ) :- !.  % immediately less than
mode_less_than( ground,   nonvar   ) :- !.
# endif
# if FAIL_MODE == 5
mode_less_than( nv_vargs, nonvar   ) :- !.
# endif
# if FAIL_MODE != 2
mode_less_than( var,      any      ) :- !.
# endif

# if FAIL_MODE == 5
mode_less_than( nv_vargs, any      ) :- !.  % transitive values
# endif
mode_less_than( ground,   any      ) :- !.

#endif

#if FAIL_MODE == 6

mode_less_than( X, Y ) :-
	X /\ \(Y) =:= 0.

#endif

% Define least upper bound for modes

#if FAIL_MODE > 1 && FAIL_MODE < 6

lub_mode( any,      any,      any      ) :- !.
# if FAIL_MODE != 3
lub_mode( nonvar,   any,      any      ) :- !.
# endif
# if FAIL_MODE == 5
lub_mode( nv_vargs, any,      any      ) :- !.
# endif
lub_mode( ground,   any,      any      ) :- !.
# if FAIL_MODE != 2
lub_mode( var,      any,      any      ) :- !.
# endif

# if FAIL_MODE != 3
lub_mode( any,      nonvar,   any      ) :- !.
lub_mode( nonvar,   nonvar,   nonvar   ) :- !.
#  if FAIL_MODE == 5
lub_mode( nv_vargs, nonvar,   nonvar   ) :- !.
#  endif
lub_mode( ground,   nonvar,   nonvar   ) :- !.
#  if FAIL_MODE != 2
lub_mode( var,      nonvar,   any      ) :- !.
#  endif
# endif

# if FAIL_MODE == 5
lub_mode( any,      nv_vargs, any      ) :- !.
lub_mode( nonvar,   nv_vargs, nonvar   ) :- !.
lub_mode( nv_vargs, nv_vargs, nv_vargs ) :- !.
lub_mode( ground,   nv_vargs, nonvar   ) :- !.
lub_mode( var,      nv_vargs, any      ) :- !.
# endif

lub_mode( any,      ground,   any      ) :- !.
# if FAIL_MODE != 3
lub_mode( nonvar,   ground,   nonvar   ) :- !.
# endif
# if FAIL_MODE == 5
lub_mode( nv_vargs, ground,   nonvar   ) :- !.
# endif
lub_mode( ground,   ground,   ground   ) :- !.
# if FAIL_MODE != 2
lub_mode( var,      ground,   any      ) :- !.
# endif

# if FAIL_MODE != 2
lub_mode( any,      var,      any      ) :- !.
#  if FAIL_MODE != 3
lub_mode( nonvar,   var,      any      ) :- !.
#  endif
#  if FAIL_MODE == 5
lub_mode( nv_vargs, var,      any      ) :- !.
#  endif
lub_mode( ground,   var,      any      ) :- !.
lub_mode( var,      var,      var      ) :- !.
# endif

#endif

#if FAIL_MODE == 6

lub_mode( M1, M2, UM ) :-
	UM is M1 \/ M2.

#endif

% Define unification for modes

#if FAIL_MODE > 1 && FAIL_MODE < 6

unify_mode( any,      any,      any      ) :- !.
# if FAIL_MODE != 3
unify_mode( nonvar,   any,      nonvar   ) :- !.
# endif
# if FAIL_MODE == 5
unify_mode( nv_vargs, any,      nonvar   ) :- !.
# endif
unify_mode( ground,   any,      ground   ) :- !.
# if FAIL_MODE != 2
unify_mode( var,      any,      any      ) :- !.
# endif

# if FAIL_MODE != 3
unify_mode( any,      nonvar,   nonvar   ) :- !.
unify_mode( nonvar,   nonvar,   nonvar   ) :- !.
#  if FAIL_MODE == 5
unify_mode( nv_vargs, nonvar,   nonvar   ) :- !.
#  endif
unify_mode( ground,   nonvar,   ground   ) :- !.
#  if FAIL_MODE != 2
unify_mode( var,      nonvar,   nonvar   ) :- !.
#  endif
# endif

# if FAIL_MODE == 5
unify_mode( any,      nv_vargs, nonvar   ) :- !.
unify_mode( nonvar,   nv_vargs, nonvar   ) :- !.
unify_mode( nv_vargs, nv_vargs, nv_vargs ) :- !.
unify_mode( ground,   nv_vargs, ground   ) :- !.
unify_mode( var,      nv_vargs, nonvar   ) :- !. % In case X=t(X)
# endif

unify_mode( any,      ground,   ground   ) :- !.
# if FAIL_MODE != 3
unify_mode( nonvar,   ground,   ground   ) :- !.
# endif
# if FAIL_MODE == 5
unify_mode( nv_vargs, ground,   ground   ) :- !.
# endif
unify_mode( ground,   ground,   ground   ) :- !.
# if FAIL_MODE != 2
unify_mode( var,      ground,   ground   ) :- !.
# endif

# if FAIL_MODE != 2
unify_mode( any,      var,      any      ) :- !.
#  if FAIL_MODE != 3
unify_mode( nonvar,   var,      nonvar   ) :- !.
#  endif
#  if FAIL_MODE == 5
unify_mode( nv_vargs, var,      nonvar   ) :- !. % In case t(X)=X
#  endif
unify_mode( ground,   var,      ground   ) :- !.
unify_mode( var,      var,      var      ) :- !.
# endif
#endif

#if FAIL_MODE == 6

unify_mode( VAR,      VAR,      VAR      ) :- !.
unify_mode( NGV,      VAR,      NGV      ) :- !.
unify_mode( GROUND,   VAR,      GROUND   ) :- !.
unify_mode( NOGROUND, VAR,      NOGROUND ) :- !.
unify_mode( GV,       VAR,      GV       ) :- !.
unify_mode( NONVAR,   VAR,      NONVAR   ) :- !.
unify_mode( ANY,      VAR,      ANY      ) :- !.

unify_mode( VAR,      NGV,      NGV      ) :- !.
unify_mode( NGV,      NGV,      NONVAR   ) :- !.
unify_mode( GROUND,   NGV,      GROUND   ) :- !.
unify_mode( NOGROUND, NGV,      NONVAR   ) :- !.
unify_mode( GV,       NGV,      NONVAR   ) :- !.
unify_mode( NONVAR,   NGV,      NONVAR   ) :- !.
unify_mode( ANY,      NGV,      NONVAR   ) :- !.

unify_mode( VAR,      GROUND,   GROUND   ) :- !.
unify_mode( NGV,      GROUND,   GROUND   ) :- !.
unify_mode( GROUND,   GROUND,   GROUND   ) :- !.
unify_mode( NOGROUND, GROUND,   GROUND   ) :- !.
unify_mode( GV,       GROUND,   GROUND   ) :- !.
unify_mode( NONVAR,   GROUND,   GROUND   ) :- !.
unify_mode( ANY,      GROUND,   GROUND   ) :- !.

unify_mode( VAR,      NOGROUND, NOGROUND ) :- !.
unify_mode( NGV,      NOGROUND, NONVAR   ) :- !.
unify_mode( GROUND,   NOGROUND, GROUND   ) :- !.
unify_mode( NOGROUND, NOGROUND, ANY      ) :- !.
unify_mode( GV,       NOGROUND, ANY      ) :- !.
unify_mode( NONVAR,   NOGROUND, NONVAR   ) :- !.
unify_mode( ANY,      NOGROUND, ANY      ) :- !.

unify_mode( VAR,      GV,       GV       ) :- !.
unify_mode( NGV,      GV,       NONVAR   ) :- !.
unify_mode( GROUND,   GV,       GROUND   ) :- !.
unify_mode( NOGROUND, GV,       ANY      ) :- !.
unify_mode( GV,       GV,       GV       ) :- !.
unify_mode( NONVAR,   GV,       NONVAR   ) :- !.
unify_mode( ANY,      GV,       ANY      ) :- !.

unify_mode( VAR,      NONVAR,   NONVAR   ) :- !.
unify_mode( NGV,      NONVAR,   NONVAR   ) :- !.
unify_mode( GROUND,   NONVAR,   GROUND   ) :- !.
unify_mode( NOGROUND, NONVAR,   NONVAR   ) :- !.
unify_mode( GV,       NONVAR,   NONVAR   ) :- !.
unify_mode( NONVAR,   NONVAR,   NONVAR   ) :- !.
unify_mode( ANY,      NONVAR,   NONVAR   ) :- !.

unify_mode( VAR,      ANY,      ANY      ) :- !.
unify_mode( NGV,      ANY,      NONVAR   ) :- !.
unify_mode( GROUND,   ANY,      GROUND   ) :- !.
unify_mode( NOGROUND, ANY,      ANY      ) :- !.
unify_mode( GV,       ANY,      ANY      ) :- !.
unify_mode( NONVAR,   ANY,      NONVAR   ) :- !.
unify_mode( ANY,      ANY,      ANY      ) :- !.

#endif

% Define unification of a variable with a term (gives mode of variable
% in a term, after unification)

%unify_mode_term( Var_Mode, Term_Var_Mode, Next_Mode ).

#if FAIL_MODE > 1 && FAIL_MODE < 6

unify_mode_term( any,      any,      any      ) :- !.
# if FAIL_MODE != 3
unify_mode_term( nonvar,   any,      any      ) :- !.
# endif
# if FAIL_MODE == 5
unify_mode_term( nv_vargs, any,      any      ) :- !.
# endif
unify_mode_term( ground,   any,      ground   ) :- !.
# if FAIL_MODE != 2
unify_mode_term( var,      any,      any      ) :- !.
# endif

# if FAIL_MODE != 3
unify_mode_term( any,      nonvar,   nonvar   ) :- !.
unify_mode_term( nonvar,   nonvar,   nonvar   ) :- !.
#  if FAIL_MODE == 5
unify_mode_term( nv_vargs, nonvar,   nonvar   ) :- !.
#  endif
unify_mode_term( ground,   nonvar,   ground   ) :- !.
#  if FAIL_MODE != 2
unify_mode_term( var,      nonvar,   nonvar   ) :- !.
#  endif
# endif

# if FAIL_MODE == 5
unify_mode_term( any,      nv_vargs, nonvar   ) :- !.
unify_mode_term( nonvar,   nv_vargs, nonvar   ) :- !.
unify_mode_term( nv_vargs, nv_vargs, nonvar   ) :- !. % In case t(X)=t(t(X))
unify_mode_term( ground,   nv_vargs, ground   ) :- !.
unify_mode_term( var,      nv_vargs, nv_vargs ) :- !.
# endif

unify_mode_term( any,      ground,   ground   ) :- !.
# if FAIL_MODE != 3
unify_mode_term( nonvar,   ground,   ground   ) :- !.
# endif
# if FAIL_MODE == 5
unify_mode_term( nv_vargs, ground,   ground   ) :- !.
# endif
unify_mode_term( ground,   ground,   ground   ) :- !.
# if FAIL_MODE != 2
unify_mode_term( var,      ground,   ground   ) :- !.
# endif

# if FAIL_MODE != 2
unify_mode_term( any,      var,      any      ) :- !.
#  if FAIL_MODE != 3
unify_mode_term( nonvar,   var,      any      ) :- !.
#  endif
#  if FAIL_MODE == 5
unify_mode_term( nv_vargs, var,      var      ) :- !.
#  endif
unify_mode_term( ground,   var,      ground   ) :- !.
unify_mode_term( var,      var,      any      ) :- !. % in case X=t(X)
# endif

#endif

#if FAIL_MODE == 6

unify_mode_term( VAR,      VAR,      VAR      ) :- !.
unify_mode_term( NGV,      VAR,      ANY      ) :- !.
unify_mode_term( GROUND,   VAR,      GROUND   ) :- !.
unify_mode_term( NOGROUND, VAR,      ANY      ) :- !.
unify_mode_term( GV,       VAR,      GV       ) :- !.
unify_mode_term( NONVAR,   VAR,      ANY      ) :- !.
unify_mode_term( ANY,      VAR,      ANY      ) :- !.

unify_mode_term( VAR,      NGV,      NGV      ) :- !.
unify_mode_term( NGV,      NGV,      NONVAR   ) :- !.
unify_mode_term( GROUND,   NGV,      GROUND   ) :- !.
unify_mode_term( NOGROUND, NGV,      NONVAR   ) :- !.
unify_mode_term( GV,       NGV,      NONVAR   ) :- !.
unify_mode_term( NONVAR,   NGV,      NONVAR   ) :- !.
unify_mode_term( ANY,      NGV,      NONVAR   ) :- !.

unify_mode_term( VAR,      GROUND,   GROUND   ) :- !.
unify_mode_term( NGV,      GROUND,   GROUND   ) :- !.
unify_mode_term( GROUND,   GROUND,   GROUND   ) :- !.
unify_mode_term( NOGROUND, GROUND,   GROUND   ) :- !.
unify_mode_term( GV,       GROUND,   GROUND   ) :- !.
unify_mode_term( NONVAR,   GROUND,   GROUND   ) :- !.
unify_mode_term( ANY,      GROUND,   GROUND   ) :- !.

unify_mode_term( VAR,      NOGROUND, NOGROUND ) :- !.
unify_mode_term( NGV,      NOGROUND, ANY      ) :- !.
unify_mode_term( GROUND,   NOGROUND, GROUND   ) :- !.
unify_mode_term( NOGROUND, NOGROUND, ANY      ) :- !.
unify_mode_term( GV,       NOGROUND, ANY      ) :- !.
unify_mode_term( NONVAR,   NOGROUND, ANY      ) :- !.
unify_mode_term( ANY,      NOGROUND, ANY      ) :- !.

unify_mode_term( VAR,      GV,       GV       ) :- !.
unify_mode_term( NGV,      GV,       ANY      ) :- !.
unify_mode_term( GROUND,   GV,       GROUND   ) :- !.
unify_mode_term( NOGROUND, GV,       ANY      ) :- !.
unify_mode_term( GV,       GV,       GV       ) :- !.
unify_mode_term( NONVAR,   GV,       ANY      ) :- !.
unify_mode_term( ANY,      GV,       ANY      ) :- !.

unify_mode_term( VAR,      NONVAR,   NONVAR   ) :- !.
unify_mode_term( NGV,      NONVAR,   NONVAR   ) :- !.
unify_mode_term( GROUND,   NONVAR,   GROUND   ) :- !.
unify_mode_term( NOGROUND, NONVAR,   NONVAR   ) :- !.
unify_mode_term( GV,       NONVAR,   NONVAR   ) :- !.
unify_mode_term( NONVAR,   NONVAR,   NONVAR   ) :- !.
unify_mode_term( ANY,      NONVAR,   NONVAR   ) :- !.

unify_mode_term( VAR,      ANY,      ANY      ) :- !.
unify_mode_term( NGV,      ANY,      ANY      ) :- !.
unify_mode_term( GROUND,   ANY,      GROUND   ) :- !.
unify_mode_term( NOGROUND, ANY,      ANY      ) :- !.
unify_mode_term( GV,       ANY,      ANY      ) :- !.
unify_mode_term( NONVAR,   ANY,      ANY      ) :- !.
unify_mode_term( ANY,      ANY,      ANY      ) :- !.

#endif

#endif
