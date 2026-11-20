/*
 * compiler/sources/Prolog/absdom_aliasing.cpp is part of Aquarius Prolog.
 *
 * Copyright (C) 1992 Thomas W. Getzinger.
 */

#include "config.h"
#include "compile_options.h"

#if FAIL && FAIL_PRODUCT && FAIL_ALIASING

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
% This file implements aliasing domains as part of a product domain (see
% absdom_product.cpp).  Aliasing domains capture coupling between syntactic
% variables, caused by the sharing (aliasing) of semantic variables.
% The following domains are implemented:
%
% 1: possible dependence (weak coupling) of variables is captured as the
%    set of possibly dependent variables (variables not in the set are
%    definitely independent).
%
% 2: possible dependence of variables is captured by partitioning the non-
%    ground variables into mutually exclusive sets of weakly coupled
%    variables.  Two variables in different sets are definitely independent.
%    A variable appearing in a singleton set is independent of all other
%    variables.
%
% 3: possible dependence is captured as in domain 2.  Strong coupling is
%    added.  Strong coupling is captured by partitioning the non-ground
%    variables into equivalence classes, that is, sets of variables whose
%    values are identical.
%
% 4: possible dependence is captured as a set of variable pairs.  The pairs
%    are reflexive, but not necessarily transitive.  A pair, (X,X), indicates
%    a non-linear variable.
%
% 5: possible dependence is captured as a set of variables pairs, as in
%    domain 4, except non-linearity isn't captured.  Strong coupling is
%    captured as in domain 3.


%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%
%
% top_desc_aliasing( Top )
%
% This predicate can be used to test if a description is equivalent to 'top'
% or to return a top description.  Usually, 'top' will be given by the atom,
% top.  This should be tested for (returned by) the first clause, followed by
% a cut.  If there are other descriptions equivalent to 'top', they should be
% tested for in subsequent clauses.  This ensures that using this predicate
% to obtain a 'top' description will only succeed once.

top_desc_aliasing( Top ) :-
	% What if there are variables in the scope?
	% Then, we wouldn't call this.
	WEAK_COUPLING( Top, [] ),
#if FAIL_ALIASING == 3 | FAIL_ALIASING == 5
	STRONG_COUPLING( Top, [] ),
#endif
	true.


%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%
%
% write_desc_aliasing( Desc, ClVars, Indent, Wrote )
%
% This predicate is used to produce a human-readable form of the aliasing
% information in a description (Desc).  ClVars is a list of variables in the
% clause, starting with the head vars.  Every line it writes must be preceded
% by Indent.  FAIL assumes this predicate writes its output on one or more
% lines.  Wrote must be bound to true if anything is written.  A simple
% implementation of this is:
% write_desc_aliasing( Desc, _, Indent, true ) :-
%	write(Indent), write(Desc), nl.

write_desc_aliasing( Desc, ClVars, Indent, Wrote ) :-
	WEAK_COUPLING( Desc, Coupling ),
	(
	    Coupling == [], !
	;
	    Wrote = true,
	    copy_term( ClVars+Coupling, NewVars+NewCoupling ),
	    numbervars( NewVars, 0, _ ),
# if FAIL_ALIASING == 1
	    write( Indent ),
	    write( 'Coupled: ' ),
	    write_vars( NewCoupling ),
	    nl
# endif
# if FAIL_ALIASING == 2 | FAIL_ALIASING == 3
	    write_coupling( NewCoupling, Indent, 'Coupled:     ' )
# endif
# if FAIL_ALIASING == 4 | FAIL_ALIASING == 5
	    write_coupling( NewCoupling, Indent )
# endif
	),
# if FAIL_ALIASING == 3 | FAIL_ALIASING == 5
	STRONG_COUPLING( Desc, SCoupling ),
	(
	    SCoupling == [], !
	;
	    Wrote = true,
	    copy_term( ClVars+SCoupling, NewVars2+NewSCoupling ),
	    numbervars( NewVars2, 0, _ ),
	    write_coupling( NewSCoupling, Indent, 'Equivalent:  ' )
	),
# endif
	true.	

# if FAIL_ALIASING == 2 | FAIL_ALIASING == 3 | FAIL_ALIASING == 5
write_coupling( [], _, _ ).
write_coupling( [[V]|Cs], Indent, Coupled ) :-
	write( Indent ), write( 'Independent: ' ), write( V ), nl,
	write_coupling( Cs, Indent, Coupled ).
write_coupling( [C|Cs], Indent, Coupled ) :-
	write( Indent ), write( Coupled ), write_vars( C ), nl,
	write_coupling( Cs, Indent, Coupled ).
# endif

#if FAIL_ALIASING == 4 | FAIL_ALIASING == 5
write_coupling( [], _ ).
write_coupling( [V-Vs|Cs], Indent ) :-
	write( Indent ), write( V ), write( ' is coupled with ' ),
	write_vars( Vs ),
	nl,
	write_coupling( Cs, Indent ).
#endif

write_vars( [] ).
write_vars( [V|Vs] ) :-
	write( V ),
	write( ' ' ),
	write_vars( Vs ).


%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%
%
% formula_to_desc_aliasing( Head, Formula, Desc )
%
% This predicate converts Aquarius-style mode formulas (Formula) describing the
% state of a predicate whose head is given by Head into abstract descriptions
% (Desc).  This predicate constructs the aliasing portion of the description.

formula_to_desc_aliasing( Head, Formula, Desc ) :-
	% Get information from the description
	WEAK_COUPLING( Desc, Coupling ),
	ground_vars( Desc, Ground_Vars ),
	vars_mode_set( Formula, coupled, Coupled_Vars ),
# if FAIL_ALIASING == 3 | FAIL_ALIASING == 5
	STRONG_COUPLING( Desc, SCoupling ),
	equivalence_classes( Formula, [], SCoupling ),
# endif
# if FAIL_ALIASING == 1
	Coupling = Coupled_Vars.
# endif
# if FAIL_ALIASING == 2 | FAIL_ALIASING == 3
	all_coupled_vars( Coupled_Vars, All_Coupled_Vars ),
	% Get the set of variables in the head
	Head =.. [_|Head_Vars],
	sort( Head_Vars, Head_Var_Set ),
	% Treat all variables that are not ground and not coupled as indep.
	diffv( Head_Var_Set, Ground_Vars, Ind1 ),
	diffv( Ind1, All_Coupled_Vars, Ind_Vars ),
	vars_to_coupling_groups( Ind_Vars, Coupling, Coupled_Vars ).
# endif
# if FAIL_ALIASING == 4 | FAIL_ALIASING == 5
	coupling_to_coupling_graph( Coupled_Vars, CG, [] ),
#  if FAIL_ALIASING == 4
	vars_mode_set( Formula, nonlinear, Nonlinear_Vars ),
	nonlinear_to_coupling_graph( Nonlinear_Vars, Coupling, CG ).
#  else
	Coupling = Coupled_Vars.
#  endif
# endif

# if FAIL_ALIASING == 2 | FAIL_ALIASING == 3
vars_to_coupling_groups( [] ) --> !.
vars_to_coupling_groups( [V|Vs] ) -->
	[[V]],
	vars_to_coupling_groups( Vs ).
# endif

# if FAIL_ALIASING == 3 | FAIL_ALIASING == 5
equivalence_classes( (A==B,Formula), ECs1, ECs3 ) :- !,
	sort( [A,B], EC ),
	add_equivalence( ECs1, ECs2, EC ),
	equivalence_classes( Formula, ECs2, ECs3 ).
equivalence_classes( (_,Formula), ECs1, ECs2 ) :- !,
	equivalence_classes( Formula, ECs1, ECs2 ).
equivalence_classes( _Formula, ECs, ECs ) :- !.

add_equivalence( [], [NewEC], NewEC ) :- !.
add_equivalence( [EC1|ECs1], ECs2, NewEC ) :-
	( disjointv( EC1, NewEC ) ->
	    ECs2 = [EC1|ECs3],
	    add_equivalence( ECs1, ECs3, NewEC )
	;
	    unionv( EC1, NewEC, NewEC2 ),
	    add_equivalence( ECs1, ECs2, NewEC2 )
	).
# endif

#if FAIL_ALIASING == 4 | FAIL_ALIASING == 5
coupling_to_coupling_graph( [] ) --> !.
coupling_to_coupling_graph( [Vs|Cs] ) -->
	( { Vs == [] } ->
	    {true}
# if FAIL_ALIASING == 5
	; { Vs = [_] } ->
	    {true}
# endif
	; % { Vs = [_,_|_] } ->
	    { sort( Vs, SVs ) },
	    add_coupling( SVs )
	),
	coupling_to_coupling_graph( Cs ).

# if FAIL_ALIASING == 4
nonlinear_to_coupling_graph( [] ) --> !.
nonlinear_to_coupling_graph( [V|Vs], CG1, CG3 ) :-
	add_coupling_to_var( CG1, V, [V], CG2 ),
	nonlinear_to_coupling_graph( Vs, CG2, CG3 ).
# endif
#endif


%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%
%
% desc_to_formula_aliasing( Head, Desc )
%
% This predicate converts abstract descriptions (Desc) defined over the
% variables in the head of a predicate (Head) into Aquarius-style mode
% formulas.  The formula is constructed as a DCG accumulator.

desc_to_formula_aliasing( _Head, Desc ) -->
	{WEAK_COUPLING( Desc, Coupling )},
	coupling_formula( Coupling ),
# if FAIL_ALIASING == 3 | FAIL_ALIASING == 5
	{STRONG_COUPLING( Desc, SCoupling )},
	equivalence_formula( SCoupling ),
# endif
	{true}.

# if FAIL_ALIASING == 1
coupling_formula( Coupling ) -->
	co( coupled(Coupling) ).
# endif
# if FAIL_ALIASING == 2 | FAIL_ALIASING == 3
coupling_formula( [] ) --> !.
coupling_formula( [[Var]|Rest] ) --> !,
	co( ind(Var) ),
	coupling_formula( Rest ).
coupling_formula( [Coupled_Vars|Rest] ) -->
        co( coupled(Coupled_Vars) ), 
        coupling_formula( Rest ).
# endif
# if FAIL_ALIASING == 4 | FAIL_ALIASING == 5
coupling_formula( [] ) --> !.
coupling_formula( [V-C|VCs] ) -->
	coupling_formula2( C, V ),
	coupling_formula( VCs ).

coupling_formula2( [], _ ) --> !.
coupling_formula2( [V|Vs], CV ) -->
	(
#  if FAIL_ALIASING == 4
	  {CV == V} ->
	    co( nonlinear(CV) )
	;
#  endif
	  {CV @< V} ->
	    co( coupled([CV,V]) )
	;
	    {true}
	),
	coupling_formula2( Vs, CV ).
#endif

# if FAIL_ALIASING == 3 | FAIL_ALIASING == 5
equivalence_formula( [] ) --> !.
equivalence_formula( [EC|ECs] ) -->
	equivalence_formula2( EC ),
	equivalence_formula( ECs ).

equivalence_formula2( [] ) --> !.
equivalence_formula2( [_] ) --> !.
equivalence_formula2( [V1,V2|Vs] ) -->
	co( V1==V2 ),
	equivalence_formula2( [V2|Vs] ).
# endif


%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%
%
% less_than_aliasing( Desc1, Desc2 )
%
% This predicate provides the order relation for the aliasing information in
% the abstract descriptions.  It succeeds if Desc1 is <= Desc2.  Otherwise, it
% fails.  It assumes that Desc1 and Desc2 are descriptions over the same set
% of variables.

less_than_aliasing( Desc1, Desc2 ) :-
	WEAK_COUPLING( Desc1, C1 ),
	WEAK_COUPLING( Desc2, C2 ),
	coupling_less_than( C1, C2 ),
# if FAIL_ALIASING == 3 | FAIL_ALIASING == 5
	STRONG_COUPLING( Desc1, SC1 ),
	STRONG_COUPLING( Desc2, SC2 ),
	equivalence_less_than( SC1, SC2 ),
# endif
	true.

# if FAIL_ALIASING == 1
coupling_less_than( C1, C2 ) :-
	subsetv( C1, C2 ).
# endif
# if FAIL_ALIASING == 2 | FAIL_ALIASING == 3
coupling_less_than( [], _C2 ) :- !.
coupling_less_than( _C1, [] ) :- !, fail.
coupling_less_than( [C1|C1s], C2s ) :-
	coupling_is_covered( C2s, C1 ),
	coupling_less_than( C1s, C2s ).
# endif
# if FAIL_ALIASING == 4 | FAIL_ALIASING == 5
coupling_less_than( [], _ ) :- !.
coupling_less_than( _, [] ) :- !, fail.
coupling_less_than( [V1-C1|VCs1], [V2-C2|VCs2] ) :-
	( V1 == V2 ->
	    subsetv( C1, C2 ),
	    coupling_less_than( VCs1, VCs2 )
	; V1 @< V2 ->
	    fail
	; % V1 @> V2 ->
	    coupling_less_than( [V1-C1|VCs1], VCs2 )
	).
# endif

# if FAIL_ALIASING == 3 | FAIL_ALIASING == 5
equivalence_less_than( _SC1, [] ) :- !.
equivalence_less_than( [], _SC2 ) :- !, fail.
equivalence_less_than( SC1s, [SC2|SC2s] ) :-
	coupling_is_covered( SC1s, SC2 ),
	equivalence_less_than( SC1s, SC2s ).
# endif

# if FAIL_ALIASING == 2 | FAIL_ALIASING == 3 | FAIL_ALIASING == 5
% coupling_is_covered( CGs, CG ) succeeds if CG is "covered" by a coupling
% group in CGs.
coupling_is_covered( [], _C1 ) :- fail.
coupling_is_covered( [C2|C2s], C1 ) :-
	(
	    subsetv( C1, C2 ), !
	;
	    coupling_is_covered( C2s, C1 )
	).
# endif


%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%
%
% upper_bound_aliasing( Desc1, Desc2, Upper_Desc )
%
% This predicate takes the least upper bound of the aliasing information in
% two abstract descriptions (Desc1 and Desc2) and returns it in Upper_Desc.  It
% assumes that the set of variables in both descriptions are the same.

upper_bound_aliasing( Desc1, Desc2, Upper_Desc ) :-
	WEAK_COUPLING( Desc1, C1 ),
	WEAK_COUPLING( Desc2, C2 ),
	WEAK_COUPLING( Upper_Desc, UC ),
	combine_coupling( C1, C2, UC ),
# if FAIL_ALIASING == 3 | FAIL_ALIASING == 5
	STRONG_COUPLING( Desc1, SC1 ),
	STRONG_COUPLING( Desc2, SC2 ),
	STRONG_COUPLING( Upper_Desc, USC ),
	upper_bound_equivalence( SC1, SC2, USC ),
# endif
	true.

# if FAIL_ALIASING == 1
combine_coupling( C1, C2, UC ) :-
	unionv( C1, C2, UC ).
# endif
# if FAIL_ALIASING == 2 | FAIL_ALIASING == 3
% Combine two sets of coupling groups.  1st two args = sets of coupling
% groups.  3rd arg returns combined set of coupling groups.
%
combine_coupling( [] ) --> !.
combine_coupling( [CG|CGs] ) -->
	add_coupling( CG ),
	combine_coupling( CGs ).
# endif
# if FAIL_ALIASING == 4 | FAIL_ALIASING == 5
combine_coupling( [], CL, CL ) :- !.
combine_coupling( CL, [], CL ) :- !.
combine_coupling( [V1-C1|C1s], [V2-C2|C2s], [UV-UC|UCs] ) :-
	( V1 == V2 ->
	    UV = V1,
	    unionv( C1, C2, UC ),
	    combine_coupling( C1s, C2s, UCs )
	; V1 @< V2 ->
	    UV = V1,
	    UC = C1,
	    combine_coupling( C1s, [V2-C2|C2s], UCs )
	; % V1 @> C2 ->
	    combine_coupling( [V1-C1|C1s], C2s, UCs )
	).
# endif

# if FAIL_ALIASING == 3 | FAIL_ALIASING == 5
upper_bound_equivalence( [], _, [] ) :- !.
upper_bound_equivalence( _, [], [] ) :- !.
upper_bound_equivalence( SC1, SC2, USC ) :-
	upper_bound_equivalence2( SC1, SC2, USC, [] ).

upper_bound_equivalence2( [], _ ) --> !.
upper_bound_equivalence2( [SC1|SC1s], SC2s ) -->
	upper_bound_equivalence3( SC2s, SC1 ),
	upper_bound_equivalence2( SC1s, SC2s ).

upper_bound_equivalence3( [], _ ) --> !.
upper_bound_equivalence3( [SC2|SC2s], SC1 ) -->
	{ intersectv( SC2, SC1, SCI ) },
	( { SCI == [] } ->
	    {true}
	; { SCI = [_] } ->
	    {true}
	;
	    [SCI]
	),
	upper_bound_equivalence3( SC2s, SC1 ).
# endif


%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%
%
% abs_int_entry_aliasing( Goal, Head, Init_Desc, Head_Desc )
%
% This predicate performs abstract interpretation of predicate entry for
% aliasing.  Given the description valid before interpreting a Goal
% (Init_Desc), it computes the description valid after unification with the
% predicate head (Head_Desc).  Currently, the Head contains unique variables as
% arguments.  Abstract interpretation consists of things like restricting the
% description to information about only those variables involved in the
% predicate and renaming to the names in the predicate head.
%

abs_int_entry_aliasing( Goal, Head, Init_Desc, Head_Desc ) :-
# if FAIL_ALIASING == 4 | FAIL_ALIASING == 5
	% Let's get a unique set of variables
	copy_term( Head+Head_Desc, NewHead+NewHead_Desc ), % May not work!
# else
	NewHead = Head,
	NewHead_Desc = Head_Desc,
# endif
	NewHead =.. [_|Head_Vars],
	varset( Goal, Goal_Vars ),
	init_aliasing( NewHead, Head_Desc0 ),
	pass_aliasing( NewHead, Goal, Head_Vars, Goal_Vars,
		       Head_Desc0, Init_Desc, NewHead_Desc ),
# if FAIL_ALIASING == 4 | FAIL_ALIASING == 5
	% Let's rename the variables
	Head = NewHead,
	Head_Desc = NewHead_Desc. % There must be a better way!
# else
	true.
# endif


%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%
%
% initialize_aliasing( New_Vars, Head_Desc, First_Desc )
%
% This predicate extends the description valid after unification with the
% head of a clause to include information obtainable from the clause. This
% can include information such as all variables in the clause, not in the
% head, are unbound.
%
% For our abstract domain, this adds the variables appearing only in the
% body as independent variables.

initialize_aliasing( New_Vars, Head_Desc, First_Desc ) :-
        WEAK_COUPLING( Head_Desc, Head_C ),
	WEAK_COUPLING( First_Desc, First_C ),
# if FAIL_ALIASING == 1 | FAIL_ALIASING == 4 | FAIL_ALIASING == 5
	First_C = Head_C,
# endif
# if FAIL_ALIASING == 2 | FAIL_ALIASING == 3
	vars_to_coupling_groups( New_Vars, First_C, Head_C ),
# endif
# if FAIL_ALIASING == 3 | FAIL_ALIASING == 5
	STRONG_COUPLING( Head_Desc, SCoupling ),
	STRONG_COUPLING( First_Desc, SCoupling ),
# endif
	true.


%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%
%
% terminate_aliasing( Head_Vars, Last_Desc, Succ_Desc )
%
% This predicate modifies the description valid at the end of a clause to
% include or exclude aliasing information because the clause is completed.
% This can be such things as restricting the description to only head
% variables.  Doing this reduces the amount of information saved in the
% predicate exit description and can therefore reduce the number of iterations
% required to reach a fixpoint.
%
% For our domain, this consists of restricting the aliasing information to only
% those variables in the head of the clause.

terminate_aliasing( Head_Vars, Last_Desc, Succ_Desc ) :-
	WEAK_COUPLING( Last_Desc, Last_C ),
	WEAK_COUPLING( Succ_Desc, Succ_C ),
	restrict_coupling( Last_C, Head_Vars, Succ_C, [] ),
# if FAIL_ALIASING == 3 | FAIL_ALIASING == 5
	STRONG_COUPLING( Last_Desc, Last_SC ),
	STRONG_COUPLING( Succ_Desc, Succ_SC ),
	restrict_equivalence( Last_SC, Head_Vars, Succ_SC, [] ),
# endif
	true.

% restrict_coupling( CG, Vars, CG_Out, CG_Accum )
% Restrict coupling groups (CG) to variables in Vars.

# if FAIL_ALIASING == 4 | FAIL_ALIASING == 5
restrict_coupling( [], _ ) --> !.
restrict_coupling( [V-C|Cs], Vars ) -->
	( { memberv( V, Vars ) } ->
	    { intersectv( C, Vars, C2 ) },
	    ( { C2 == [] } ->
		{true}
	    ;
		[V-C2]
	    )
	;
	    {true}
	),
	restrict_coupling( Cs, Vars ).
# else
restrict_coupling( [], _ ) --> !.
restrict_coupling( [CG|CGs], Vars ) -->
	{intersectv( Vars, CG, NewCG )},
	( {NewCG == []} ->
	    {true}
	;
	    [NewCG]
	),
	restrict_coupling( CGs, Vars ).
# endif

# if FAIL_ALIASING == 3 | FAIL_ALIASING == 5
restrict_equivalence( [], _ ) --> !.
restrict_equivalence( [EC|ECs], Vars ) -->
	{intersectv( Vars, EC, NewEC )},
	( {NewEC == []} ->
	    {true}
	; {NewEC = [_]} ->
	    {true}
	;
	    [NewEC]
	),
	restrict_equivalence( ECs, Vars ).
# endif


%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%
%
% abs_int_exit_aliasing( Head, Goal, ClVars, Init_Desc, Tail_Desc, Next_Desc )
%
% This predicate performs abstract interpretation of predicate exit.
% Given the description valid before interpreting a Goal (Init_Desc) and
% the description valid after interpreting a predicate whose head is
% Head (Tail_Desc), it updates the description to reflect the state of
% things after returning from the predicate (Next_Desc).  Currently, the
% head contains unique variables.  Abstract interpretation consists of
% things like renaming the variables in Tail_Desc back to names from the
% original context, and extending the original description.

abs_int_exit_aliasing( Head, Goal, ClVars, Init_Desc, Tail_Desc, Next_Desc ) :-
# if FAIL_ALIASING == 4 | FAIL_ALIASING == 5
	% Let's get a unique set of variables
	copy_term( Head+Tail_Desc, NewHead+NewTail_Desc ),
# else
	NewHead = Head,
	NewTail_Desc = Tail_Desc,
# endif
	varset( NewHead+ClVars, AllVars ), % 5 onlu
        pass_aliasing( Goal, NewHead, ClVars, All_Vars, Init_Desc,
		       NewTail_Desc, Next_Desc ).
	% No need to rename the variables, since we're exiting


%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%
%
% abs_int_builtin_aliasing( Call, Call_Desc, Succ_Desc )
%
% This predicate performs abstract interpretation of a built-in predicate.
% This includes unification.  For unification, the first value is always a
% variable, where the second can be either a variable or a term.

abs_int_builtin_aliasing( A=B, Call_Desc, Succ_Desc ) :-
	WEAK_COUPLING( Call_Desc, Call_C ),
	WEAK_COUPLING( Succ_Desc, Succ_C ),
# if FAIL_ALIASING == 3 | FAIL_ALIASING == 5
	STRONG_COUPLING( Call_Desc, Call_SC ),
	STRONG_COUPLING( Succ_Desc, Succ_SC ),
# endif
	varset( B, B_Vars ),
	ground_vars( Call_Desc, Call_Gnd ),
	( memberv( A, Call_Gnd ) ->
	    remove_ground_from_coupling( Call_C, B_Vars, Succ_C ),
# if FAIL_ALIASING == 3 | FAIL_ALIASING == 5
	    ground_equivalent( Call_SC, B_Vars, Succ_SC, [] ),
# endif
	    true
	; subsetv( B_Vars, Call_Gnd ) ->
	    remove_ground_from_coupling( Call_C, [A], Succ_C ),
# if FAIL_ALIASING == 3 | FAIL_ALIASING == 5
	    ground_equivalent( Call_SC, [A], Succ_SC, [] ),
# endif
	    true
	;
# if FAIL_ALIASING == 4 | FAIL_ALIASING == 5
	    remove_ground_from_unis( [uni(A,B,[A],B_Vars)], Call_Gnd, Unis ),
	    % Following is very similar to pass_coupling
	    linked_multi_vars( Unis, LMVs ),
#  if FAIL_ALIASING == 4
	    C1 = Call_C,
#  else
	    includev( A, B_Vars, Uni_Vars ),
	    diffv( Uni_Vars, Call_Gnd, Uni_Vars2 ),
	    add_nonlinear( Uni_Vars2, Call_C, C1 ),
#  endif
	    coupling_linked_vars( Unis, C1, LMVs, LVs2 ),
	    add_coupling_to_var( LVs2, A, [A], LVs3 ),
	    add_links_down( Unis, LVs3, C1, C2 ),
	    coupling_linked_vars( Unis, C2, LMVs, LVs4 ),
	    add_links_up( Unis, LVs4, C2, C3 ),
#  if FAIL_ALIASING == 4
	    Succ_C = C3,
#  else
	    remove_nonlinear( C3, Succ_C ),
#  endif
# else
	    includev( A, B_Vars, AB_Vars ),
	    diffv( AB_Vars, Call_Gnd, New_Coupling ),
	    add_coupling( New_Coupling, Succ_C, Call_C ),
# endif
# if FAIL_ALIASING == 3 | FAIL_ALIASING == 5
	    ( nonvar(B) ->
		Succ_SC = Call_SC
	    ;
		sort( [A,B], Vars ),
		add_equivalence( Call_SC, Succ_SC, Vars )
	    ),
# endif
	    true
	).

# if FAIL_ALIASING == 5
add_nonlinear( [], C, C ).
add_nonlinear( [V|Vs], C1, C3 ) :-
	add_coupling_to_var( C1, V, [V], C2 ),
	add_nonlinear( Vs, C2, C3 ).

remove_nonlinear( [], [] ).
remove_nonlinear( [V-C|Cs], [V-C2|Cs2] ) :-
	excludev( V, C, C2 ),
	remove_nonlinear( Cs, Cs2 ).
# endif

# if FAIL_ALIASING == 3 | FAIL_ALIASING == 5
ground_equivalent( [], _ ) --> !.
ground_equivalent( [EC|ECs], Vars ) -->
	( {disjointv( EC, Vars )} ->
	    [EC]
	;
	    {true}
	),
	ground_equivalent( ECs, Vars ).
# endif


%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%
%
% abs_int_unknown_aliasing( Call, Call_Desc, Succ_Desc )
%
% This predicate performs abstract interpretation of an unknown predicate.
% This computes the worst-case results of predicate execution.
    
abs_int_unknown( Call, Call_Desc, Succ_Desc ) :-
	WEAK_COUPLING( Call_Desc, Call_C ),
	WEAK_COUPLING( Succ_Desc, Succ_C ),
	varset( Call, Call_Vars ),
	ground_vars( Call_Desc, Call_Gnd ),
	diffv( Call_Vars, Call_Gnd, Nonground_Vars ),
	( Nonground_Vars = [_,_|_] ->
	    add_coupling( Nonground_Vars, Succ_C, Call_C )
	;
	    Succ_C = Call_C
	),
# if FAIL_ALIASING == 3 | FAIL_ALIASING == 5
	STRONG_COUPLING( Call_Desc, SC ),
	STRONG_COUPLING( Succ_Desc, SC ),
# endif
	true.
    

%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%
% Utility predicates
%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%

%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%
%
% equivalent_vars( Vars, Equiv_Vars, Desc )
%
% This predicate returns the set (Equiv_Vars) of all variables equivalent with
% any variable in a given set (Vars), as describe by Desc.

#if FAIL_ALIASING == 3 | FAIL_ALIASING == 5
equivalent_vars( Vs, EVs, Desc ) :-
	STRONG_COUPLING( Desc, SC ),
	equivalent_vars( Vs, EVs, SC, Vs ).

equivalent_vars( [], EVs, _, EVs ).
equivalent_vars( [V|Vs], EVs3, SC, EVs1 ) :-
	equiv_vars( SC, V, EVs ),
	unionv( EVs1, EVs, EVs2 ),
	equivalent_vars( Vs, EVs3, SC, EVs2 ).
#else
equivalent_vars( Vs, Vs, _ ).
#endif


%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%
%
% coupled_vars( Var, Coupled_Vars, Desc )
%
% This predicate returns the set (Coupled_Vars) of all variables coupled with
% a given variable (Var) in the given description (Desc).

# if FAIL_ALIASING == 1
coupled_vars( V, CV, Desc ) :-
	WEAK_COUPLING( Desc, WC ),
	( memberv( V, WC ) ->
	    CV = WC
	;
	    CVs2 = []
	).
# endif
# if FAIL_ALIASING >= 2
coupled_vars( V, CV, Desc ) :-
	WEAK_COUPLING( Desc, WC ),
#  if FAIL_ALIASING == 2 | FAIL_ALIASING == 3
	cpl_vars( WC, [V], CV ).
#  else
	cpl_vars( WC, V, CV ).
#  endif
#endif


%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%
%
% init_aliasing( Head, Head_Desc )
%
% This predicate returns the initial description (Head_Desc) for the
% given predicate head (Head).
%
% This consists of a description in which all head variables are independent.

init_aliasing( Head, Head_Desc ) :-
	NEW_DESC( Head_Desc ),
	WEAK_COUPLING( Head_Desc, Coupling ),
# if FAIL_ALIASING == 1 | FAIL_ALIASING == 4 | FAIL_ALIASING == 5
	Coupling = [],
# endif
# if FAIL_ALIASING == 2 | FAIL_ALIASING == 3
	Head =.. [_|Head_Vars],
	vars_to_coupling_groups( Head_Vars, Coupling, [] ),
# endif
# if FAIL_ALIASING == 3 | FAIL_ALIASING == 5
	STRONG_COUPLING( Head_Desc, [] ),
# endif
	true.


%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%
%
% pass_aliasing( A, B, A_Vars, NLVars, X, Y, NewX )
%
% This predicate updates an abstract description, based on passing information
% from one term to another term.  A is the term into which information is being
% propagating and B is the term from which the information is coming.  X is the
% description valid for the scope in which A appears.  Y is the description
% valid for the scope in which B appears.  On exit, NewX is updated to describe
% the state of things after passing from B to A.

pass_aliasing( A, B, A_Vars, NLVars, X, Y, NewX ) :-
	WEAK_COUPLING( X, XC1 ),
	WEAK_COUPLING( NewX, XC5 ),
	WEAK_COUPLING( Y, YC ),
	functor( A, _, Arity ),
	linearize_unification( Arity, A, B, Unis, [] ),
	ground_vars( NewX, Gnd ),
	remove_ground_from_unis( Unis, Gnd, Unis2 ),
	remove_ground_from_coupling( XC1, Gnd, XC2 ),
# if FAIL_ALIASING == 5
	add_nonlinear( NLVars, XC2, XC3 ),
# else
	XC3 = XC2,
# endif
	pass_coupling( Unis2, XC3, YC, XC4 ),
# if FAIL_ALIASING == 4 | FAIL_ALIASING == 5
	restrict_coupling( XC4, A_Vars, XC5, [] ),
# else
	XC5 = XC4,
# endif
# if FAIL_ALIASING == 3 | FAIL_ALIASING == 5
	STRONG_COUPLING( X, XSC1 ),
	STRONG_COUPLING( NewX, XSC2 ),
	STRONG_COUPLING( Y, YSC ),
	ground_vars( Y, Y_Gnd ),
	pass_equivalence( Unis2, XSC1, Gnd, YSC, Y_Gnd, XSC2 ),
# endif
	true.

linearize_unification( 0, _, _ ) --> !.
linearize_unification( I, A, B ) -->
	{arg( I, A, A_Arg )},
	{arg( I, B, B_Arg )},
	( ( {nonvar(A_Arg), nonvar(B_Arg)} ) ->
	    {functor( A_Arg, Name, Arity )},
	    {functor( B_Arg, Name, Arity )},
	    linearize_unification( Arity, A_Arg, B_Arg )
	;
	    {varset( A_Arg, A_Vars )},
	    {varset( B_Arg, B_Vars )},
	    [ uni(A_Arg,B_Arg,A_Vars,B_Vars) ]
	),
	{I1 is I - 1},
	linearize_unification( I1, A, B ).

% Remove grounded vars from linearized unification list
remove_ground_from_unis( [], _, [] ).
remove_ground_from_unis( [uni(XT,YT,XVs,YVs)|Unis], GVs, Unis2 ) :-
	diffv( XVs, GVs, XVs2 ),
	diffv( YVs, GVs, YVs2 ),
	( ( XVs2 == [] ; YVs == [] ) ->
	    Unis2 = Unis3
	;
	    Unis2 = [uni(XT,YT,XVs2,YVs2)|Unis3]
	),
	remove_ground_from_unis( Unis, GVs, Unis3 ).

% Remove grounded vars from coupling
# if FAIL_ALIASING == 1
remove_ground_from_coupling( CVs1, GVs, CVs2 ) :-
	diffv( CVs1, GVs, CVs2 ).
# endif
# if FAIL_ALIASING == 2 | FAIL_ALIASING == 3
remove_ground_from_coupling( [], _, [] ).
remove_ground_from_coupling( [CG1|CGs], GVs, CGs2 ) :-
	diffv( CG1, GVs, CG2 ),
	( CG2 == [] ->
	    CGs2 = CGs3
	;
	    CGs2 = [CG2|CGs3]
	),
	remove_ground_from_coupling( CGs, GVs, CGs3 ).
# endif
#if FAIL_ALIASING == 4 | FAIL_ALIASING == 5
remove_ground_from_coupling( [], _, [] ).
remove_ground_from_coupling( [V1-C1|Cs], GVs, Cs2 ) :-
	( memberv( V1, GVs ) ->
	    Cs2 = Cs3
	;
	    diffv( C1, GVs, C2 ),
	    ( C2 == [] ->
		Cs2 = Cs3
	    ;
		Cs2 = [V1-C2|Cs3]
	    )
	),
	remove_ground_from_coupling( Cs, GVs, Cs3 ).
#endif

# if FAIL_ALIASING == 1
pass_coupling( [], XC, _, XC ) :- !.
pass_coupling( Unis, XC1, YC, XC3 ) :-
	arg_dup_vars( Unis, [], [], Dup_Vars ),
	unionv( Dup_Vars, YC, Coupled_Vars ),
	pass_coupling2( Unis, Coupled_Vars, XC1, XC3 ).

pass_coupling2( [], _, XC, XC ).
pass_coupling2( [uni(_,_,X_Vars,Y_Vars)|Unis], Coupled_Vars, XC1, XC3 ) :-
	( disjointv( Y_Vars, Coupled_Vars ) ->
	    XC2 = XC1
	;
	    unionv( X_Vars, XC1, XC2 )
	),
	pass_coupling2( Unis, Coupled_Vars, XC2, XC3 ).

arg_dup_vars( [], _, DVs, DVs ).
arg_dup_vars( [uni(_,_,_,Y_Vars)|Unis], Arg_Vars, DVs1, DVs3 ) :-
	intersectv( Y_Vars, Arg_Vars, New_DVs ),
	unionv( DVs1, New_DVs, DVs2 ),
	uionv( Y_Vars, Arg_Vars, Arg_Vars2 ),
	arg_dup_vars( Unis, Arg_Vars2, DVs3 ).
# endif

# if FAIL_ALIASING == 2 | FAIL_ALIASING == 3
pass_coupling( [], XC, _, XC ) :- !.
pass_coupling( [uni(_,_,X_Vars,Y_Vars)|Unis], XC1, YC, XC3 ) :-
	cpl_vars( YC, Y_Vars, Coupled_Vars ),
	% Find any new coupling caused by Y variable coupling.  Handles
	% possible non-linearity, also.
	new_coupling( Unis, Coupled_Vars, X_Vars, NewC ),
	( NewC = [_,_|_] ->
	    add_coupling( NewC, XC2, XC1 )
	;
	    XC2 = XC1
	),
	pass_coupling( Unis, XC2, YC, XC3 ).
# endif

#if FAIL_ALIASING == 4 | FAIL_ALIASING == 5
pass_coupling( Unis, XC1, YC, XC2 ) :-
	unionv( XC1, YC, CC1 ),
	linked_multi_vars( Unis, LMVs ),
	coupling_linked_vars( Unis, CC1, LMVs, LVs2 ),
	add_links_down( Unis, LVs2, CC1, CC3 ),
	coupling_linked_vars( Unis, CC3, LMVs, LVs3 ),
	add_links_up( Unis, LVs3, CC3, CC4 ),
# if FAIL_ALIASING == 4
	XC2 = CC4.
# else
	remove_nonlinear( CC4, XC2 ).
# endif

% Compute 1st half of link (p. 24 of Jones & Sondergaard)
linked_multi_vars( Unis, LMVs ) :-
	multi_vars( Unis, [], [], MVs ),
	linked_multi_vars( Unis, MVs, [], LMVs ).

% Find variables appearing multiple times in the unifier
% (assumes Y is call atom).
multi_vars( [], _, MVs, MVs ).
multi_vars( [uni(X,Y,_,_)|Unis], Vars, MVs1, MVs4 ) :-
	term_dupset( X=Y, DVs ),
	varset( X=Y, Vs ),
	intersectv( Vs, Vars, PVs ), % Seen previously
	unionv( MVs1, DVs, MVs2 ),
	unionv( MVs2, PVs, MVs3 ),
	unionv( Vars, Vs, Vars2 ),
	multi_vars( Unis, Vars2, MVs3, MVs4 ).

linked_multi_vars( [], _, LMVs, LMVs ).
linked_multi_vars( [uni(_,_,X_Vars,Y_Vars)|Unis], MVs, LMVs1, LMVs4 ) :-
	intersectv( Y_Vars, MVs, YLMVs ), % These are Us
	add_multi_links( X_Vars, YLMVs, LMVs1, LMVs2 ),
	intersectv( X_Vars, MVs, XLMVs ),
	add_multi_links( Y_Vars, XLMVs, LMVs2, LMVs3 ),
	linked_multi_vars( Unis, MVs, LMVs3, LMVs4 ).

% Compute 2nd half of link (p. 24 of Jones & Sondergaard)
coupling_linked_vars( [], _, LVs1, LVs2 ) :-
	warshall( LVs1, LVs2 ). % Transitive closure
coupling_linked_vars( [uni(_,_,X_Vars,Y_Vars)|Unis], Phi, LVs1, LVs4 ) :-
	find_linking_vars( Phi, Y_Vars, Us1, [] ),
	add_multi_links( X_Vars, Us1, LVs1, LVs2 ),
	find_linking_vars( Phi, X_Vars, Us2, [] ),
	add_multi_links( Y_Vars, Us2, LVs2, LVs3 ),
	coupling_linked_vars( Unis, Phi, LVs3, LVs4 ).

% Find all vars which link to a var in the 2nd set
find_linking_vars( [], _ ) --> !.
find_linking_vars( [V-Ls|Phi], Vs ) -->
	( { disjointv( Ls, Vs ) } ->
	    {true}
	;
	    [V]
	),
	find_linking_vars( Phi, Vs ).

% add_multi_links( Xs, Us, old LMVs, new LMVs )
add_multi_links( [], _, LMVs, LMVs ).
add_multi_links( [V|Vs], Vs2, LMVs1, LMVs3 ) :-
	add_links( Vs2, V, LMVs1, LMVs2 ),
	add_multi_links( Vs, Vs2, LMVs2, LMVs3 ).

% Add links from vars in first set to var in 2nd arg.
add_links( [], _, LMVs, LMVs ).
add_links( [V|Vs], V2, LMVs1, LMVs3 ) :-
	add_coupling_to_var( LMVs1, V, [V2], LMVs2 ),
	add_links( Vs, V2, LMVs2, LMVs3 ).

% Compute 1st half of close (p. 24 of Jones & Sondergaard)
add_links_down( [], _, Phi, Phi ).
add_links_down( [uni(_,_,X_Vars,Y_Vars)|Unis], LVs, Phi1, Phi4 ) :-
	( X_Vars = [X] ->
	    linked_vars( LVs, X, [], Zs ),
	    add_cross_links( Y_Vars, Zs, Phi1, Phi2 )
	;
	    Phi2 = Phi1
	),
	( Y_Vars = [Y] ->
	    linked_vars( LVs, Y, [], Zs2 ),
	    add_cross_links( X_Vars, Zs2, Phi2, Phi3 )
	;
	    Phi3 = Phi2
	),
	add_links_down( Unis, LVs, Phi3, Phi4 ).

linked_vars( [], _ ) --> !.
linked_vars( [V1-L1|Ls], V ) -->
	( {V == V1} ->
	    unionv( L1 )
	;
	    {true}
	),
	linked_vars( Ls, V ).

% Compute 2nd half of close (p. 24 of Jones & Sondergaard)
add_links_up( [], _, Phi, Phi ).
add_links_up( [uni(_,_,X_Vars,Y_Vars)|Unis], LVs, Phi1, Phi4 ) :-
	( X_Vars = [X] ->
	    add_links_up( Y_Vars, X, LVs, Phi1, Phi2 )
	;
	    Phi2 = Phi1
	),
	( Y_Vars = [Y] ->
	    add_links_up( X_Vars, Y, LVs, Phi2, Phi3 )
	;
	    Phi3 = Phi2
	),
	add_links_up( Unis, LVs, Phi3, Phi4 ).

add_links_up( [], _, _, Phi, Phi ).
add_links_up( [U|Us], X, LVs, Phi1, Phi3 ) :-
	linked_vars( LVs, U, [], Zs ),
	add_bilinks( Zs, X, Phi1, Phi2 ),
	add_links_up( Us, X, LVs, Phi2, Phi3 ).

add_bilinks( [], _, Phi, Phi ).
add_bilinks( [Z|Zs], X, Phi1, Phi4 ) :-
	add_coupling_to_var( Phi1, X, [Z], Phi2 ),
	add_coupling_to_var( Phi2, Z, [X], Phi3 ),
	add_bilinks( Zs, X, Phi3, Phi4 ).

add_cross_links( [], _, Phi, Phi ).
add_cross_links( [U|Us], Zs, Phi1, Phi3 ) :-
	add_cross_links2( Zs, U, Phi1, Phi2 ),
	add_cross_links( Us, Zs, Phi2, Phi3 ).

add_cross_links2( [], _, Phi, Phi ).
add_cross_links2( [Z|Zs], U, Phi1, Phi4 ) :-
	add_coupling_to_var( Phi1, U, [Z], Phi2 ),
	add_coupling_to_var( Phi2, Z, [U], Phi3 ),
	add_cross_links2( Zs, U, Phi3, Phi4 ).

#endif

#if FAIL_ALIASING == 3 | FAIL_ALIASING == 5
pass_equivalence( [], XSC, _, _, _, XSC ).
pass_equivalence( [uni(XT,YT,_,_)|Unis], XSC1, XG, YSC, YG, XSC3 ) :-
	pass_equivalence( Unis, XT, YT, XSC1, XG, YSC, YG, XSC2 ),
	pass_equivalence( Unis, XSC2, XG, YSC, YG, XSC3 ).

pass_equivalence( [], _, _, XSC, _, _, _, XSC ).
pass_equivalence( [uni(XT1,YT1,_,_)|Unis],
		  XT2, YT2, XSC1, XG, YSC, YG, XSC3 ) :-
	( terms_equivalent( YT1, YT2, YSC, YG ) ->
	    add_term_equivalence( XT1, XT2, XSC1, XG, XSC2 )
	;
	    XSC2 = XSC1
	),
	pass_equivalence( Unis, XT2, YT2, XSC2, XG, YSC, YG, XSC3 ).

terms_equivalent( T1, T2, SC, GV ) :-
	var(T1), var(T2), !,
	(
	    memberv( T1, GV ), !, memberv( T2, GV ), !
	;
	    equiv_vars( SC, T1, EV1 ),
	    memberv( T2, EV1 )
	).
terms_equivalent( T1, T2, SC, GV ) :-
	nonvar(T1), nonvar(T2), !,
	functor( T1, N, Arity ),
	functor( T2, N, Arity ),
	terms_equivalent( Arity, T1, T2, SC, GV ).

terms_equivalent( 0, T1, T2, SC, _ ) :- !.
terms_equivalent( I, T1, T2, SC, GV ) :-
	arg( I, T1, A1 ),
	arg( I, T2, A2 ),
	terms_equivalent( A1, A2, SC, GV ),
	I1 is I - 1,
	terms_equivalent( I1, T1, T2, SC, GV ).

% Find all vars equivalent with a given var
equiv_vars( [], V, [V] ).
equiv_vars( [EC|ECs], V, EV ) :-
	( memberv( V, EC ) ->
	    EV = EC
	;
	    equiv_vars( ECs, V, EV )
	).

add_term_equivalence( T1, T2, SC1, GV, SC2 ) :-
	var(T1), var(T2), !,
	( memberv( T1, GV ) ->
	    SC2 = SC1
	; memberv( T2, GV ) ->
	    SC2 = SC1
	;
	    sort( [T1,T2], Vars ),
	    add_equivalence( SC1, SC2, Vars )
	).
add_term_equivalence( T1, T2, SC1, GV, SC2 ) :-
	nonvar(T1), nonvar(T2), !,
	functor( T1, N, Arity ),
	functor( T2, N, Arity ),
	add_term_equivalence( Arity, T1, T2, SC1, GV, SC2 ).

add_term_equivalence( 0, T1, T2, SC, _, SC ) :- !.
add_term_equivalence( I, T1, T2, SC1, GV, SC3 ) :-
	arg( I, T1, A1 ),
	arg( I, T2, A2 ),
	add_term_equivalence( A1, A2, SC1, GV, SC2 ),
	I1 is I - 1,
	add_term_equivalence( I1, T1, T2, SC2, GV, SC3 ).
# endif

% Find all variables coupled with any variables in a set
# if FAIL_ALIASING == 1
cpl_vars( CVs1, Vs, CVs2 ) :-
	( intersectv( CVs1, Vs ) ->
	    CVs2 = CVs1
	;
	    CVs2 = []
	).
# endif
# if FAIL_ALIASING == 2 | FAIL_ALIASING == 3
cpl_vars( [], Vs, Vs ).
cpl_vars( [CG|CGs], Vs, CV2 ) :-
	( disjointv( CG, Vs ) ->
	    CV1 = Vs
	;
	    unionv( CG, Vs, CV1 )
	),
	cpl_vars( CGs, CV1, CV2 ).
# endif
# if FAIL_ALIASING == 4 | FAIL_ALIASING == 5
cpl_vars( [], _V, [] ).
cpl_vars( [V1-C1|Cs], V, CV ) :-
	( V == V1 ->
	    CV = C1
	;
	    cpl_vars( Cs, V, CV )
	).
# endif

# if FAIL_ALIASING == 2 | FAIL_ALIASING == 3
% Find all variables which are coupled (not independent)
all_coupled_vars( CGs, CVs ) :-
	all_coupled_vars( CGs, CVs, [] ).

all_coupled_vars( [], CVs, CVs ) :- !.
all_coupled_vars( [CG|CGs], CV1, CV3 ) :-
	unionv( CG, CV3, CV2 ),
	all_coupled_vars( CGs, CV1, CV2 ).

% Find new coupling caused by a set of unifications
new_coupling( [], _, XC, XC ).
new_coupling( [uni(_,_,X_Vars,Y_Vars)|Unis], YCVs, XCV1, XCV3 ) :-
	( disjointv( Y_Vars, YCVs ) ->
	    XCV2 = XCV1
	;
	    unionv( XCV1, X_Vars, XCV2 )
	),
	new_coupling( Unis, YCVs, XCV2, XCV3 ).

% Add coupling between a set of variables to a coupling.
% 1st arg is a set of variables, which are now coupled.
% 2nd arg returns coupling, after including coupling from 1st arg.
% 3rd arg is original coupling.
%
add_coupling( NewCoupling, CG2, CG1 ) :-
	add_coupling( CG1, NewCoupling, CG2, [] ).
add_coupling( [], NewCoupling ) --> [NewCoupling].
add_coupling( [CG|CGs], NewCoupling ) -->
	( {disjointv( CG, NewCoupling )} ->
	    [CG],
	    add_coupling( CGs, NewCoupling )
	;
	    {unionv( CG, NewCoupling, NewCoupling2 )},
	    add_coupling( CGs, NewCoupling2 )
	).
# endif
# if FAIL_ALIASING == 4 | FAIL_ALIASING == 5
add_coupling( NewCoupling ) -->
	add_coupling( NewCoupling, NewCoupling ).

add_coupling( [], _ ) --> !.
add_coupling( [V|Vs], CVs, C3, C1 ) :-
	add_coupling_to_var( C1, V, CVs, C2 ),
	add_coupling( Vs, CVs, C3, C2 ).

add_coupling_to_var( [], V, C, [V-C] ) :- !.
add_coupling_to_var( [V1-C1|VCs], V2, C2, [AV-AC|ACs] ) :-
	( V1 == V2 ->
	    AV = V1,
	    unionv( C1, C2, AC ),
	    ACs = VCs
	; V1 @< V2 ->
	    AV = V1,
	    AC = C1,
	    add_coupling_to_var( VCs, V2, C2, ACs )
	; % V1 @> V2 ->
	    AV = V2,
	    AC = C2,
	    ACs = [V1-C1|VCs]
	).
# endif
#endif
