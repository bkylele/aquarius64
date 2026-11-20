/*
 * compiler/sources/Prolog/fail.cpp is part of Aquarius Prolog.
 *
 * Copyright (C) 1992 Tom Getzinger.
 */

#include "config.h"
#include "compile_options.h"

#if FAIL

%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%
% Accumulator definition
%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%

%
% Define accumulators
%

% :- multifile pass_info/1, acc_info/5, acc_info/7, pred_info/3.

pass_info( preds  ). % List of predicate Name/Arities
pass_info( clinfo ).
pass_info( prinfo ).
pass_info( clvars2 ).

acc_info( predtbl,   T, In, Out, table_command(T,In,Out) ).
acc_info( spec,      T, In, Out, table_command(T,In,Out) ).

acc_info( change,    I, In, Out, set_command(I,In,Out) ).
acc_info( newcl,     T, In, Out, table_command(T,In,Out) ).
acc_info( callers,   T, In, Out, table_command(T,In,Out) ).
acc_info( called,    C, In, Out, include(C,In,Out) ).
acc_info( pritbl,    T, In, Out, table_command(T,In,Out) ). % Domain-specific
                                                            % predicate data
acc_info( clitbl,    T, In, Out, table_command(T,In,Out) ). % Domain-specific
                                                            % clause data
acc_info( builtins,  T, In, Out, table_command(T,In,Out) ).
acc_info( results,   I, In, Out, In = [I|Out] ).
acc_info( clvars,    I, In, Out, append(I,In,Out) ).
acc_info( indent,    I, In, Out, Out is In + I, 0, _ ).

% Define the accumulators needed during analysis

#define ANACC(X) [predtbl,spec,indent,clvars,callers,pritbl,clitbl,builtins|X]

pred_info( analyze,            2, [predtbl,spec,builtins] ).

% Initialization predicates

pred_info( init_preds,         2, [predtbl,callers,pritbl,clitbl] ).
pred_info( init_pred,          6, [predtbl,callers,clitbl] ).
pred_info( init_clause,        1, [predtbl,callers,called] ).
pred_info( add_calls,          2, [callers] ).

% Analysis predicates

pred_info( analyze_closure,    1, ANACC([]) ).
pred_info( new_clauses,        1, [newcl,predtbl,callers] ).
pred_info( add_clauses,        1, [newcl,predtbl] ).
pred_info( analyze_preds,      1, ANACC(([change])) ).
pred_info( analyze_disj,       6, ANACC(([change,prinfo])) ).
pred_info( process_pred,       3, ANACC(([change])) ).
pred_info( process_local_call, 7, ANACC(([change])) ).
pred_info( process_disj,       6, ANACC(([change,prinfo])) ).
pred_info( process_conj,       5, ANACC(([change,prinfo,results])) ).
pred_info( process_goals,      6, ANACC(([change,clinfo,results])) ).
pred_info( process_goal,       7, ANACC(([change,clinfo])) ).

pred_info( reanalyze,            1, ANACC([]) ).
pred_info( reanalyze_preds,      1, ANACC([change]) ).

% Utility predicates

pred_info( update_entry,       5, [predtbl,change] ).
pred_info( update_exit,        4, [predtbl,change,callers] ).

pred_info( trace_absint,       1, [indent] ).
pred_info( trace_absint,       3, [indent,clvars] ).
pred_info( indent,             0, [indent] ).

% Predicates from absdom.pl

pred_info( prepare_head,       2, [predtbl]         ).
pred_info( prepare_clause,     5, [predtbl]         ).
pred_info( prepare_tail,       3, [predtbl]         ).
pred_info( abs_int_entry,      5, [prinfo,clvars2]          ).
pred_info( initialize,         3, [prinfo,clinfo]   ).
pred_info( terminate,          3, [prinfo,clinfo]   ).
pred_info( abs_int_exit,       6, [prinfo,clvars2]          ).
pred_info( abs_int_builtin,    3, [builtins,clinfo,clvars2] ).
pred_info( abs_int_unknown,    3, [clinfo]          ).

%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%
% Abstract Interpretation Framework
%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%

analyze( Preds, Entry_Preds ) -->>
	init_absdom,
	init_preds( Preds, Entry_Preds ) :
              [ callers(_,Callers), pritbl(_,PrITbl), clitbl(_,ClITbl) ],
	analyze_closure( Entry_Preds ) :
            [ callers(Callers,_), pritbl(PrITbl,_), clitbl(ClITbl,_) ],
	reanalyze( Preds ) :
	    [ callers(Callers,_), pritbl(PrITbl,_), clitbl(ClITbl,_) ],
	term_absdom.

%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%
% Analysis initialization
%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%

% Initialize tables of information about the predicates being analyzed.
init_preds( [], _Entry_Preds ) -->> !,
	Callers/callers,
	seal( Callers ),
	ClITbl/clitbl,
	seal( ClITbl ).
init_preds( [NaAr|Preds], Entry_Preds ) -->> !,
	[ fget( NaAr, pred(_,(Head:-Disj),_,_,_,_,_) ) ] : predtbl,
	( prepare_head( Head, PrInfo1 )
        ; fatal( [ prepare_head( Head, PrInfo1 ), ' failed.' ] ) ),
	init_pred( Disj, NaAr, 1, Head, PrInfo1, PrInfo2 ),
	( prepare_tail( NaAr, PrInfo2, PrInfo3 )
        ; fatal( [ prepare_tail( NaAr, PrInfo2, PrInfo3 ), ' failed.' ] ) ),
	[ get( NaAr, PrInfo3 ) ] : pritbl,
	init_preds( Preds, Entry_Preds ).

% Initialize information for a predicate.  This consists of building a table
% of which clauses call each predicate, as well as gathering whatever domain-
% specific information is required.
init_pred( fail, _, _, _, PrInfo, PrInfo ) -->> !.
init_pred( (Conj;Disj), NaAr, ClNum, Head, PrInfo1, PrInfo3 ) -->>
	% Get clause information needed by FAIL
	init_clause( Conj ) : called( [], Called ),
	add_calls( Called, NaAr-ClNum ),
	% Get clause information needed by absdom
	[ get( NaAr-ClNum, ClInfo ) ] : clitbl,
	( prepare_clause( Head, Conj, ClInfo, PrInfo1, PrInfo2 )
        ; fatal( [ prepare_clause( Head, Conj, ClInfo, PrInfo1, PrInfo2 ),
	           ' failed.' ] ) ),
	% And handle the remaining clauses
	ClNum1 is ClNum + 1,
	init_pred( Disj, NaAr, ClNum1, Head, PrInfo2, PrInfo3 ).

% Build initial information for one clause in a predicate
init_clause( true ) -->> !.
init_clause( (Goal,Conj) ) -->>
	functor( Goal, Name, Arity ),
	[ fget( Name/Arity, _ ) ] : predtbl, !,
	[ Name/Arity ] : called,
	init_clause( Conj ).
init_clause( (_,Conj) ) -->>
	init_clause( Conj ).

% Add the calls to the callers table
add_calls( [], _Caller ) -->> !.
add_calls( [NaAr|Preds], Caller ) -->>
	[ get( NaAr, Old_Callers ) ] : callers,
	( var( Old_Callers ) ->
	    Old_Callers = [Caller]
	;   include( Caller, Old_Callers, New_Callers ),
	    [ set( NaAr, New_Callers ) ] : callers ),
	add_calls( Preds, Caller ).

%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%
% Fixpoint iteration
%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%

analyze_closure( [] ) -->> !.
analyze_closure( Preds ) -->>
	analyze_preds( Preds ) : change( [], ChgSet ),
#if DEBUG_COMPILER
	stats( an, 2.5 ),
#endif
	length( ChgSet, N ),
	comment( ['Analysis pass--changed ',N,' entry and exit modes.'] ),
	new_clauses( ChgSet ) : newcl( _, NewClTbl ),
	seal( NewClTbl ),
	clTbl_to_clList( NewClTbl, NewClauses, [] ),
	analyze_closure( NewClauses ).

analyze_preds( [] ) -->> !.
analyze_preds( [Na/Ar|Preds] ) -->>
	[ fget( Na/Ar, pred(Head,Def,_,Desc,_,_,_) ) ] : predtbl,
	process_local_call( yes, Def, Desc, Head, Na/Ar, _, _ ),
	analyze_preds( Preds ).
analyze_preds( [Na/Ar-Cls|Preds] ) -->>
	[ fget( Na/Ar, pred(_,(FHead:-Disj),_,Entry_Desc,_,_,_) ) ] : predtbl,
	[ fget( Na/Ar, PrInfo ) ] : pritbl,
	Old_Vars/clvars,
	FHead =.. [_|Head_Vars],
	insert(_,Head_Vars):clvars,
	trace_absint( 'enter ', FHead, Entry_Desc ),
	[1]:indent,
	analyze_disj( Cls, Disj, 1, FHead, Entry_Desc, Tail_Desc )
            : prinfo(PrInfo),
	[(-1)]:indent,
	trace_absint( 'exit ', FHead, Tail_Desc ),
	update_exit( Na/Ar, Tail_Desc, Succ_Desc, Changed ),
	( Changed = yes ->
	    trace_absint( 'exit description changed ', FHead, Succ_Desc )
	;   true ),
	insert(_,Old_Vars):clvars,
	analyze_preds( Preds ).

analyze_disj( [], _Disj, _, _Head, _Entry_Desc, bottom ) -->> !.
analyze_disj( [D|Ds], (_Conj;Disj), DN, Head, Entry_Desc, Tail_Desc ) -->>
	DN < D, !,
	DN1 is DN + 1,
	analyze_disj( [D|Ds], Disj, DN1, Head, Entry_Desc, Tail_Desc ).
analyze_disj( [D|Ds], (Conj;Disj), D, Head, Entry_Desc, Tail_Desc ) -->>
	process_conj( Conj, Head, D, Entry_Desc, Desc1 ),
	D1 is D+1,
	analyze_disj( Ds, Disj, D1, Head, Entry_Desc, Desc2 ),
	upper_bound( Desc1, Desc2, Tail_Desc ).

% Compute set of predicates/clauses requiring update due to changes

new_clauses( [] ) -->> !.
new_clauses( [exit(NaAr) | ChgSet ] ) -->>
	[ fget(NaAr,Callers) ] : callers, !,
	add_clauses( Callers ),
	new_clauses( ChgSet ).
new_clauses( [_|ChgSet] ) -->>
	new_clauses( ChgSet ).

add_clauses( [] ) -->> !.
add_clauses( [Pred-ClNum|Preds] ) -->>
	[ fget( Pred, pred(_,_,Reached,_,_,_,_) ) ] : predtbl,
	nonvar(Reached), !, % If this pred hasn't been seen yet, fail
	[ get( Pred, Cls ) ] : newcl,
	( var(Cls) ->
	    Cls = [ClNum]
	; ( Cls = all ->
	    true
	;   include( ClNum, Cls, NewCls ),
	    [ set( Pred, NewCls ) ] : newcl ) ),
	add_clauses( Preds ).
add_clauses( [_|Preds] ) -->>
	add_clauses( Preds ).

clTbl_to_clList( leaf ) --> !.
clTbl_to_clList( node(L,N,V,R) ) -->
	clTbl_to_clList( L ),
	( {V = all} ->
	    [N]
	;   [N-V] ),
	clTbl_to_clList( R ).

%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%
% Re-analysis pass to save intermediate results
%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%

reanalyze( Preds ) -->>
	compile_option( save_analysis_results ), !,
	asserta( compile_option(save_results_now) ),
	reanalyze_preds( Preds ) : change( [], ChgSet ),
#if DEBUG_COMPILER
	stats( an, 2.9 ),
#endif
	length( ChgSet, N ),
	( N == 0 ->
	    true
	;   error( ['Re-analysis pass--changed ',N,' entry and exit modes.']
                   ) ).
reanalyze( _ ) -->> !.

reanalyze_preds( [] ) -->> !.
reanalyze_preds( [Na/Ar|Preds] ) -->>
	[ fget( Na/Ar, pred(Head,Def,Reached,Desc,_,_,Results) ) ] : predtbl,
	( var(Reached) ->
	    true % Don't reanalyze it we didn't analyze the first time
	;   process_local_call( yes, Def, Desc, Head, Na/Ar, _, Results ),
	    Def = (_ :- Disj),
	    Head =.. [_|Head_Vars],
	    copy_term( Head_Vars+Head, New_Head_Vars+New_Head ),
	    numbervars( New_Head_Vars, 0, _ ),
	    w('% Analysis results for '), wq(New_Head), wn(':'),
	    print_analysis_results( Results, Head_Vars, Disj ) ),
	reanalyze_preds( Preds ).

print_analysis_results( [], _, _ ) :- !.
print_analysis_results( [R|Rs], HeadVars, (Cl;Cls) ) :-
	varset( Cl, ClVars0 ),
	sort( HeadVars, SVars ),
	diffv( ClVars0, SVars, ClVars1 ),
	append( HeadVars, ClVars1, ClVars ),
	copy_term( ClVars+Cl, NewClVars+NewCl ),
	numbervars( NewClVars, 0, _ ),
	w('%  Clause: '), wn(NewCl),
	print_analysis_results2( R, ClVars, Cl ),
	print_analysis_results( Rs, HeadVars, Cls ).

print_analysis_results2( [], _, _ ) :- !.
print_analysis_results2( [R|Rs], ClVars, Cl ) :-
	wn( '%    After clause initialization: ' ),
        print_analysis_result( R, ClVars ),
	print_analysis_results3( Rs, ClVars, Cl ).
    
print_analysis_results3( [], _, _ ) :- !.
print_analysis_results3( [R], ClVars, _ ) :- !,
	wn('%    After clause termination: '),
        print_analysis_result( R, ClVars ).
print_analysis_results3( [R|Rs], ClVars, (Goal,Goals) ) :-
	copy_term( ClVars+Goal, NewClVars+NewGoal ),
	numbervars( NewClVars, 0, _ ),
	w('%    After goal '), w(NewGoal), wn(': '),
        print_analysis_result( R, ClVars ),
	print_analysis_results3( Rs, ClVars, Goals ).

print_analysis_result( Desc, ClVars ) :-
	write_desc( Desc, ClVars, '%      ' ).

%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%
% Abstract interpretation of the Prolog code
%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%

%
% process_pred( Call, Call_Desc, Succ_Desc )
%
% This predicate performs abstract interpretation on the call of a predicate.
% Call_Desc is the description for variables at the time of the call.  Call is
% the predicate call.  Succ_Desc is the description resulting from the call.

process_pred( Call, Call_Desc, Succ_Desc ) -->>
	functor( Call, Name, Arity ),
%	trace_absint( 'call to predicate' ),
	[ fget( Name/Arity, pred(_,(Head:-Disj),_,_,_,_,_) ) ] : predtbl,
	update_entry( Name/Arity, Disj, Call_Desc, Desc1, Changed ),
	process_local_call( Changed, (Head:-Disj), Desc1, Call, Name/Arity,
	                    Succ_Desc, _ ).

% if entry mode didn't change, return current exit mode
process_local_call( no, _, _, _, NaAr, Succ_Desc, _ ) -->>
	[ fget( NaAr, pred(_,_,_,_,Succ_Desc,_,_) ) ] : predtbl.
	
% if entry mode changed, process the predicate definition
process_local_call( yes, (Head:-Disj), Call_Desc, Call, NaAr, Succ_Desc,
	            Results ) -->>
	Old_Vars/clvars,
	Call =.. [_|Call_Vars],
	insert(_,Call_Vars):clvars,
	trace_absint( 'enter ', Call, Call_Desc ),
	[1]:indent,
	[ fget( NaAr, PrInfo ) ] : pritbl,
	process_disj( Disj, Head, 1, Call_Desc, Desc2, Results )
            : prinfo(PrInfo),
	[(-1)]:indent,
	trace_absint( 'exit ', Call, Desc2 ),
	update_exit( NaAr, Desc2, Succ_Desc, Changed ),
	( Changed = yes ->
	    trace_absint( 'exit description changed ', Call, Succ_Desc )
	;   true ),
	insert(_,Old_Vars):clvars.

update_entry( NaAr, _Disj, New_Call_Desc, Call_Desc, Changed ) -->>
	[ fget( NaAr, pred(H,D,Reached,Old_Call_Desc,X,S,AR) ) ] : predtbl,
	( var(Reached) -> % If this is the first entry, analyze it
	    Changed = yes,
	    Call_Desc = New_Call_Desc,
	    [ set( NaAr, pred(H,D,true,New_Call_Desc,X,S,AR) ) ] : predtbl
        ;   less_than( New_Call_Desc, Old_Call_Desc ) ->
	    Changed = no,
	    Call_Desc = Old_Call_Desc
        ;   Changed = yes,
	    upper_bound( New_Call_Desc, Old_Call_Desc, Call_Desc ),
	    [ set( NaAr, pred(H,D,true,Call_Desc,X,S,AR) ) ] : predtbl ).

update_exit( NaAr, New_Succ_Desc, Succ_Desc, Changed ) -->>
	[ fget( NaAr, pred(H,D,R,E,Old_Succ_Desc,S,AR) ) ] : predtbl,
	( less_than( New_Succ_Desc, Old_Succ_Desc ) ->
	    Changed = no,
	    Succ_Desc = Old_Succ_Desc
        ;   Changed = yes,
	    [ add(exit(NaAr)) ] : change,
	    upper_bound( Old_Succ_Desc, New_Succ_Desc, Succ_Desc ),
	    [ set( NaAr, pred(H,D,R,E,Succ_Desc,S,AR) ) ] : predtbl ).

%
% process_disj( Disj, Head, CNum, Call_Desc, End_Desc, Results )
%
% This predicate performs abstract interpretation of the clauses of a predicate
% that match a given goal.
%

process_disj( fail, _Head, _CNum, Call_Desc, Call_Desc, [] ) -->> !.

process_disj( (Conj;fail), Head, CNum, Call_Desc, End_Desc, [Conj_Descs] ) -->>
	process_conj( Conj, Head, CNum, Call_Desc, End_Desc )
            : results( Conj_Descs, [] ).

process_disj( (Conj;Disj), Head, CNum, Call_Desc, End_Desc,
	      [Conj_Descs|Disj_Descs] ) -->>
    % What happens if we process non-recursive disjuncts first?
	process_conj( Conj, Head, CNum, Call_Desc, Mid_Desc )
            : results( Conj_Descs, [] ),
    % What happens if we update the exit mode after each disjunct?
	CNum1 is CNum + 1,
	process_disj( Disj, Head, CNum1, Call_Desc, Other_Desc, Disj_Descs ),
	upper_bound( Mid_Desc, Other_Desc, End_Desc ).

%
% process_conj( Conj, Head, CNum, Call_Desc, Result_Desc )
%
% This predicate performs abstract interpretation of a clause that matches
% a given goal.
%

process_conj( Conj, Head, CNum, Call_Desc, Result_Desc ) -->>
	functor( Head, Na, Ar ),
	[ fget( Na/Ar-CNum, ClInfo ) ] : clitbl,
	( initialize( (Head:-Conj), Call_Desc, First_Desc ) : clinfo(ClInfo)
        ; fatal( [ initialize( (Head:-Conj), Call_Desc, First_Desc ),
                   ' failed' ] ) ),
	( compile_option(save_results_now) ->
	    [First_Desc] : results
	;   true ),
	Old_Vars/clvars,
	varset( Conj, ClVars ),
	sort( Old_Vars, SVars ),
	diffv( ClVars, SVars, ClVars1 ),
	append( Old_Vars, ClVars1, New_Vars ),
	insert(_,New_Vars):clvars,
	trace_absint( 'analyze clause ', Conj, First_Desc ),
	[1]:indent,
	functor( Head, Name, Arity ),
	process_goals( Conj, Name/Arity, CNum, 1, First_Desc, Last_Desc )
            : clinfo(ClInfo),
	( terminate( (Head:-Conj), Last_Desc, Result_Desc ) : clinfo(ClInfo)
        ; fatal( [ terminate( (Head:-Conj), Last_Desc, Result_Desc ),
	           ' failed' ] ) ),
	( compile_option(save_results_now) ->
	    [Result_Desc] : results
	;   true ),
	[(-1)]:indent,
	trace_absint( 'after terminating clause ', Conj, Result_Desc ),
	insert(_,Old_Vars):clvars.

%
% process_goals( Goals, NaAr, CNum, GNum, First_Desc, Last_Desc )
%
% This predicate perfoms abstract interpretation on the goals in the body
% of a clause.
%

process_goals( true, _NaAr, _CNum, _GNum, Desc, Desc ) -->> !.

process_goals( (Goal,Goals), NaAr, CNum, GNum, First_Desc, Last_Desc ) -->> !,
	( Goals=true -> Last=true ; Last=fail ),
	process_goal( Goal, Last, NaAr, CNum, GNum, First_Desc, Mid_Desc ),
	( compile_option(save_results_now) ->
	    [Mid_Desc] : results
	;   true ),
	( Mid_Desc == bottom ->
	  Last_Desc = bottom
        ; GNum1 is GNum + 1,
	  process_goals( Goals, NaAr, CNum, GNum1, Mid_Desc, Last_Desc ) ).

%
% process_goal( Goal, Last, NaAr, CNum, GNum, Init_Desc, Next_Desc )
%
% This predicate performs abstract interpretation on a goal.  Init_Desc is the
% initial description for the variables in the current scope.  Goal is the
% goal to interpret.  Upon completion, Next_Desc will contain the description
% for the variables after the goal.  Last is 'true' is this is the last goal
% in the clause; otherwise, it's 'fail'.
%

% for unification, perform abstract interpretation
process_goal( X=Y, _Last, _NaAr, _CNum, _GNum, Init_Desc, Next_Desc ) -->> !,
	trace_absint( 'abs int ', (X=Y), Init_Desc ),
	ClVars/clvars,
	( abs_int_builtin( (X=Y), Init_Desc, Next_Desc ) : clvars2(ClVars)
	; fatal( [ abs_int_builtin( (X=Y), Init_Desc, Next_Desc ),
	           ' failed' ] ) ),
	trace_absint( 'retn ', (X=Y), Next_Desc ).

% for local predicate, process the definition
process_goal( Goal, Last, _NaAr, _CNum, _GNum, Init_Desc, Next_Desc ) -->>
	functor( Goal, Name, Arity ),
	[ fget( Name/Arity, pred(_,(Head:-_),_,_,_,_,_) ) ] : predtbl, !,
	trace_absint( 'abs int user pred ', Goal, Init_Desc ),
	[1]:indent,
	[ fget( Name/Arity, PrInfo ) ] : pritbl,
	ClVars/clvars,
#if FAIL_RENAME
	copy_term( Head, New_Head ),
#else
	New_Head = Head,
#endif
	( abs_int_entry( Last, Goal, New_Head, Init_Desc, New_Head_Desc )
	    : [ prinfo(PrInfo), clvars2(ClVars) ]
	; fatal( [ abs_int_entry( Last, Goal, New_Head, Init_Desc,
				  New_Head_Desc ), ' failed' ] ) ),
#if FAIL_RENAME
	rename_desc( New_Head, Head, New_Head_Desc, Head_Desc ),
#else
	Head_Desc = New_Head_Desc,
#endif
	process_pred( Head, Head_Desc, Tail_Desc ),
#if FAIL_RENAME
	rename_desc( Head, New_Head, Tail_Desc, New_Tail_Desc ),
#else
	New_Tail_Desc = Tail_Desc,
#endif
	( abs_int_exit( Last, New_Head, Goal, Init_Desc, New_Tail_Desc,
			Next_Desc ) : clvars2(ClVars)
        ; fatal( [ abs_int_exit( Last, New_Head, Goal, Init_Desc,
				 New_Tail_Desc, Next_Desc ), ' failed' ] ) ),
	[(-1)]:indent,
	trace_absint( 'retn ', Goal, Next_Desc ).

% for built-in, find best specialization, then interpret
process_goal( Goal, Last, NaAr, CNum, GNum, Init_Desc, Next_Desc ) -->>
	functor( Goal, Name, Arity ),
	[ fget( Name/Arity, _ ) ] : builtins, !,
	( modal_entry( Goal, _ ) ->
	    Index = index( NaAr, CNum, GNum ),
	    [ get( Index, Val ) ] : spec,
	    functor( Head, Name, Arity ),
	    ClVars/clvars,
	    ( abs_int_entry( Last, Goal, Head, Init_Desc, Head_Desc )
		: clvars2(ClVars)
	    ; fatal( [ abs_int_entry( Last, Goal, Head, Init_Desc,
				      Head_Desc ), ' failed' ] ) ),
	    ( var(Val) ->
		( descs_to_formulas( Head, Head_Desc, bottom, HF, _ )
	        ; fatal( [ descs_to_formulas( Head, Head_Desc, bottom, HF, _ ),
		           ' failed' ] ) ),
		Goal = Head,
		efficient_entry( Goal, ECall, HF ),
		Val = value( Goal, Init_Desc, ECall )
	    ;   Val = value( _Goal, Old_Init_Desc, Old_ECall ),
	        ( ( less_than( Old_Init_Desc, Init_Desc ),
		    less_than( Init_Desc, Old_Init_Desc ) ) ->
		    ECall = Old_ECall
		;   ( descs_to_formulas( Head, Head_Desc, bottom, HF, _ )
	            ; fatal( [ descs_to_formulas( Head, Head_Desc, bottom,
		                                  HF, _ ), ' failed' ] ) ),
		    Goal = Head,
		    efficient_entry( Goal, ECall, HF ),
		    [ set( Index, value(Goal,Init_Desc,ECall) ) ] : spec ) )
	;   ECall = Goal ),
	trace_absint( 'abs int builtin ', ECall, Init_Desc ),
	ClVars/clvars,
	( abs_int_builtin( ECall, Init_Desc, Next_Desc ) : clvars2(ClVars)
        ; fatal( [ abs_int_builtin( ECall, Init_Desc, Next_Desc ),
	           ' failed' ] ) ),
	trace_absint( 'retn ', ECall, Next_Desc ).

% for unknown predicate, handle worst-case
process_goal( Goal, _Last, _NaAr, _CNum, _GNum, Init_Desc, Next_Desc ) -->>
	trace_absint( 'abs int unknown ', Goal, Init_Desc ),
	( abs_int_unknown( Goal, Init_Desc, Next_Desc )
        ; fatal( [ abs_int_unknown( Goal, Init_Desc, Next_Desc ),
	           ' failed' ] ) ),
	trace_absint( 'retn ', Goal, Next_Desc ).

#endif
