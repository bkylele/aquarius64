/*
 * compiler/sources/Prolog/absdom_product.cpp is part of Aquarius Prolog.
 *
 * Copyright (C) 1992 Thomas W. Getzinger.
 */

#include "config.h"
#include "compile_options.h"

#if FAIL && FAIL_PRODUCT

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
% Specifically, this file implements a product domain.  Currently, this is
% a product of the following domains:
%	a mode domain (from absdom_mode.cpp)
%	an aliasing domain (from absdom_aliasing.cpp)
% Others may be added later.


%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%
% Accumulator definition
%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%

%
% Define accumulators
%

pass_info( prinfo ).
pass_info( clinfo ).

acc_info( defs,     T, In, Out, table_command(T,In,Out) ).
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
pred_info( abs_int_builtin,    3, [builtins,clinfo] ).
pred_info( abs_int_unknown,    3, [clinfo]          ).


%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%
% Define format of description

#if FAIL_MODE
#  define MODES(D,M) arg(1,D,M)
#  if FAIL_ALIASING
#    define WEAK_COUPLING(D,C) arg(2,D,C)
#    if FAIL_ALIASING == 3 | FAIL_ALIASING == 5
#      define DESC_ARITY 3
#      define STRONG_COUPLING(D,C) arg(3,D,C)
#    else
#      define DESC_ARITY 2
#    endif
#  else
#    define DESC_ARITY 1
#  endif
#else
#  if FAIL_ALIASING
#    define WEAK_COUPLING(D,C) arg(1,D,C)
#    if FAIL_ALIASING == 3 | FAIL_ALIASING == 5
#      define DESC_ARITY 2
#      define STRONG_COUPLING(D,C) arg(2,D,C)
#    else
#      define DESC_ARITY 1
#    endif
#  else
#    define DESC_ARITY 0
#  endif
#endif

#define NEW_DESC(D) functor( D, desc, DESC_ARITY )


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
write_desc( Desc, ClVars, Indent ) :-
#if FAIL_MODE
	write_desc_modes( Desc, ClVars, Indent, Wrote ),
#endif
#if FAIL_ALIASING
	write_desc_aliasing( Desc, ClVars, Indent, Wrote ),
#endif
	( nonvar(Wrote) ->
	    true
	;
	    write( Indent ), write( 'TOP' ), nl
	).


%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%
%
% prepare_head( Head, PrInfo )
%
% This predicate is called before analysis begins, to obtain domain-specific
% static information (PrInfo) about a predicate (Head), that is useful in the
% analysis.  By doing this before the analysis, work that would otherwise need
% to be done each time a predicate is reanalyzed can be done once.  An example
% of this type of information is a list of variables in the head.  This
% information can be updated as each clause in the predicate is prepared.
%
% For our domain, this consists of collecting the set of variables in the
% head (i.e., sorting the arguments).

prepare_head( Head, HeadVars ) -->>
	Head =.. [_|HeadArgs],
	sort( HeadArgs, HeadVars ).

	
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
% For our domain, this collects the set of variables appearing only in the
% body.

prepare_clause( _Head, Body, BodyOnlyVars, HeadVars, HeadVars ) -->>
	varset( Body, BodyVars ),
	diffv( BodyVars, HeadVars, BodyOnlyVars ).


%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%
%
% prepare_tail( NaAr, PrInfoI, PrInfoO )
%
% This predicate is called before analysis begins, to update a predicate's
% entry description with domain-specific static information gathered using
% prepare_pred and prepare_clause.
%
% For our domain, this is not needed.

prepare_tail( _NaAr, PrInfo, PrInfo ) -->> !.

	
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
% This is done by extracting those variables known to be ground.

formulas_to_descs( Head, Entry_Formula, Exit_Formula, _, Entry_Desc,
	           Exit_Desc ) :-
	formula_to_desc( Head, Entry_Formula, Entry_Desc ),
	formula_to_desc( Head, Exit_Formula, Exit_Desc ).

formula_to_desc( _, fail, bottom ) :- !.
formula_to_desc( Head, Formula, Top_Desc ) :-
	functor( Head, _, 0 ), !,
	NEW_DESC( Top_Desc ),
#if FAIL_MODE
	top_desc_modes( Top_Desc ),
#endif
#if FAIL_ALIASING
	top_desc_aliasing( Top_Desc ),
#endif
	true.

formula_to_desc( Head, Formula, Desc ) :-
	NEW_DESC( Desc ),
#if FAIL_MODE
	formula_to_desc_modes( Head, Formula, Desc ),
#endif
#if FAIL_ALIASING
	formula_to_desc_aliasing( Head, Formula, Desc ),
#endif
	true.


%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%
%
% descs_to_formulas( Head, Entry_Desc, Exit_Desc, Entry_Formula, Exit_Formula )
%
% This predicate converts abstract descriptions (Entry_Desc and Exit_Desc)
% defined over the variables in the head of a predicate (Head) into Aquarius-
% style mode formulas (Entry_Formula and Exit_Formula).
%
% Notes:
%  1) Desc might be bottom (indicating unreachable) or variable (indicating
%     never reached).

descs_to_formulas( Head, Entry_Desc, Exit_Desc, Entry_Formula,
	           Exit_Formula ) :-
	% Convert entry description
	( Entry_Desc = bottom -> % This handles bottom and var
	    Entry_Formula = fail
	;   desc_to_formula( Head, Entry_Desc, Entry_Formula, true ) ),
	% Convert exit description
	( Exit_Desc = bottom -> % This handles bottom and var
	    Exit_Formula = fail
	;   desc_to_formula( Head, Exit_Desc, Exit_Formula, true ) ).

desc_to_formula( Head, Desc ) -->
#if FAIL_MODE
	desc_to_formula_modes( Head, Desc ),
#endif
#if FAIL_ALIASING
	desc_to_formula_aliasing( Head, Desc ),
#endif
	!.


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

less_than( bottom, _Desc2 ).
less_than( _Desc1, bottom ) :- !, fail.
less_than( Desc1, Desc2 ) :-
#if FAIL_MODE
	less_than_modes( Desc1, Desc2 ),
#endif
#if FAIL_ALIASING
	less_than_aliasing( Desc1, Desc2 ),
#endif
	true.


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
% Desc1 and Desc2.

upper_bound( bottom, Upper_Desc, Upper_Desc ).
upper_bound( Upper_Desc, bottom, Upper_Desc ).
upper_bound( Desc1, Desc2, Upper_Desc ) :-
	NEW_DESC( Upper_Desc ),
#if FAIL_MODE
	upper_bound_modes( Desc1, Desc2, Upper_Desc ),
#endif
#if FAIL_ALIASING
	upper_bound_aliasing( Desc1, Desc2, Upper_Desc ),
#endif
	true.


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
%      of the passed argument.

abs_int_entry( _Last, _Goal, _Head, _, bottom, bottom ) -->> !.
abs_int_entry( _Last, Goal, Head, _ClVars, Init_Desc, Head_Desc ) -->>
	NEW_DESC( Head_Desc ),
#if FAIL_MODE
	abs_int_entry_modes( Goal, Head, Init_Desc, Head_Desc ),
#endif
#if FAIL_ALIASING
	abs_int_entry_aliasing( Goal, Head, Init_Desc, Head_Desc ),
#endif
	true.


%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%
%
% initialize( Clause, Head_Desc, First_Desc )
%
% This predicate extends the description valid after unification with the
% head of a clause to include information obtainable from the clause. This
% can include information such as all variables in the clause, not in the
% head, are unbound.
%
% For our abstract domain, this adds mappings for body-only variables to
% 'var'.

initialize( _Clause, Desc1, Desc2 ) -->>
	New_Vars/clinfo,
	NEW_DESC( Desc2 ),
#if FAIL_MODE
	initialize_modes( New_Vars, Desc1, Desc2 ),
#endif
#if FAIL_ALIASING
	initialize_aliasing( New_Vars, Desc1, Desc2 ),
#endif
	true.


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
% For our domain, this consists of restricting the description to only those
% variables in the head of the clause.

terminate( _Clause, bottom, bottom ) -->> !.

terminate( _Clause, Last_Desc, Succ_Desc ) -->>
	Head_Vars/prinfo,
	NEW_DESC( Succ_Desc ),
#if FAIL_MODE
	terminate_modes( Head_Vars, Last_Desc, Succ_Desc ),
#endif
#if FAIL_ALIASING
	terminate_aliasing( Head_Vars, Last_Desc, Succ_Desc ),
#endif
	true.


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
% For our abstract domain, this consists of updating the variable mode
% information based on the original mode and the mode after calling the
% predicate.

abs_int_exit( _Last, _Head, _Goal, _, _Init_Desc, bottom, bottom ) -->> !.
abs_int_exit( _Last, Head, Goal, ClVars, Init_Desc, Tail_Desc, Next_Desc ) -->>
	NEW_DESC( Next_Desc ),
#if FAIL_MODE
	abs_int_exit_modes( Head, Goal, Init_Desc, Tail_Desc, Next_Desc ),
#endif
#if FAIL_ALIASING
	abs_int_exit_aliasing( Head, Goal, ClVars, Init_Desc, Tail_Desc,
			       Next_Desc ),
#endif
	true.


%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%
%
% abs_int_builtin( Call, Call_Desc, Succ_Desc )
%
% This predicate performs abstract interpretation of a built-in predicate.
% This includes unification.  For unification, the first value is always a
% variable, where the second can be either a variable or a term.
%
% For unification under our abstract domain, this consists of updating the
% ground information by comparing the two terms.
%
% For built-in predicates under our abstract domain, this consists of adding
% variables grounded by the built-in to the previous set of ground variables.

abs_int_builtin( _Call, bottom, bottom ) -->> !.

abs_int_builtin( Call, Call_Desc, Succ_Desc ) -->>
	functor( Call, =, 2 ), !,
	NEW_DESC( Succ_Desc ),
#if FAIL_MODE
	abs_int_builtin_modes( Call, Call_Desc, Succ_Desc ),
#endif
#if FAIL_ALIASING
	abs_int_builtin_aliasing( Call, Call_Desc, Succ_Desc ),
#endif
	true.

abs_int_builtin( '$name_arity'(V,_,A), Call_Desc, Succ_Desc ) -->>
	var(V), integer(A), !,
	NEW_DESC( Succ_Desc ),
#if FAIL_MODE
	abs_int_builtin_modes( '$name_arity'(V,_,A), Call_Desc, Succ_Desc ),
#endif
#if FAIL_ALIASING
	abs_int_builtin_aliasing( '$name_arity'(V,_,A), Call_Desc, Succ_Desc ),
#endif
	true.

abs_int_builtin( Call, Init_Desc, Next_Desc ) -->>
	functor( Call, Name, Arity ),
	[ fget( Name/Arity, builtin(Head,Entry_Desc,Tail_Desc) ) ] : builtins,
	abs_int_entry( fail, Call, Head, [], Init_Desc, Head_Desc ),
	( less_than( Head_Desc, Entry_Desc ) ->
	    true
	;   warning( ['Builtin ',Name,'/',Arity,' called with wrong mode: ',
	              Head_Desc] ) ),
	abs_int_exit( fail, Head, Call, [], Init_Desc, Tail_Desc, Next_Desc ).


%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%
%
% abs_int_unknown( Call, Call_Desc, Succ_Desc )
%
% This predicate performs abstract interpretation of an unknown predicate.
% This computes the worst-case results of predicate execution.
%
% For groundness, the results are the same as the initial description.  That
% is, if a variable was ground before the call, it must still be ground
% afterwords, but we can't make any assumptions about other variables.

abs_int_unknown( _Call, bottom, bottom ) -->> !.

abs_int_unknown( Call, Call_Desc, Succ_Desc ) -->> !,
	NEW_DESC( Succ_Desc ),
#if FAIL_MODE
	abs_int_unknown_modes( Call, Call_Desc, Succ_Desc ),
#endif
#if FAIL_ALIASING
	abs_int_unknown_aliasing( Call, Call_Desc, Succ_Desc ),
#endif
	true.

#if FAIL_MODE
# include "absdom_mode.cpp"
#endif

#if FAIL_ALIASING
# include "absdom_aliasing.cpp"
#endif

#endif
