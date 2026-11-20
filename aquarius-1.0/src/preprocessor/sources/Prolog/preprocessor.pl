%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%
%
% This program pre-processes Prolog files, converting EDCG notation into
% standard Prolog.  Later it can handle other things, like conditional
% compilation and partial evaluation.
%
% Originally, we consulted everything, and used listing/0 to process the
% predicates.  In Quintus Prolog version 3, however, listing/0 only lists
% dynamic predicates, and is, therefore, not usable.  This approach will
% work on all Prologs.
%
%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%

main :- unix( argv(Files) ),
	process_files( Files ),
	halt.
main :- write( '*** Pre-processor failed.' ),
	halt.

process_files( [] ).
process_files( [File|Files] ) :-
	process_file( File ),
	process_files( Files ).

process_file( File ) :-
	accumulator_cleanup,
	see( File ),
	read( Line ),
	process_lines( Line ),
	seen.

process_lines( end_of_file ) :- !.
process_lines( Line ) :-
	process_line( Line ),
	read( Next ),
	process_lines( Next ).

process_line( end_of_file ).
process_line( (:-dynamic _) ).
process_line( (:-op(X,Y,Z)) ) :- op(X,Y,Z).
process_line( (:- prolog_flag(Flag, _, Setting)) ) :-
	prolog_flag(Flag, _, Setting).
process_line( pass_info(P) ) :- assertz( pass_info(P) ).
process_line( pass_info(P,A) ) :- assertz( pass_info(P,A) ).
process_line( acc_info(A,B,C,D,E) ) :- assertz( acc_info(A,B,C,D,E) ).
process_line( acc_info(A,B,C,D,E,F,G) ) :- assertz( acc_info(A,B,C,D,E,F,G) ).
process_line( pred_info(F,N,A) ) :- assertz( pred_info(F,N,A) ).
process_line( Clause ) :-
	expand_term( Clause, Expanded_Clause ),
	portray_clause( Expanded_Clause ).

accumulator_cleanup :-
	retractall( pass_info(_) ),
	asserta( pass_info('_dummy') ),
	retractall( pass_info(_,_) ),
	asserta( pass_info('_dummy',_) ),
	retractall( acc_info(_,_,_,_,_) ),
	asserta( acc_info('_dummy',_,_,_,_) ),
	retractall( acc_info(_,_,_,_,_,_,_) ),
	asserta( acc_info('_dummy',_,_,_,_,_,_) ),
	retractall( pred_info(_,_,_) ),
	asserta( pred_info('_dummy',_,_) ).
