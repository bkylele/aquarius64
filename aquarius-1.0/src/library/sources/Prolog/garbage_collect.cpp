/*
 * library/sources/Prolog/garbage_collect.cpp is part of Aquarius Prolog.
 *
 * Copyright (C) 1992 Ralph Clarke Haygood, Thomas W. Getzinger.
 */

#include "config.h"
#include "types.h"



% garbage_collect/0

#if GC
garbage_collect :-
	'@ garbage_collect'.
#else
garbage_collect :-
	write('*** garbage collection unavailable ***'), nl,
	abort.
#endif



% statistics/2

:- entry(statistics(A,B),deref(A),true,
	 (ground(A),(atom(A);structure(A)),list(B)),n).

statistics( runtime, [Total,Increment] ) :-
        '$ call_foreign'( '! statistics'( STATS_RUNTIME, 0,
		Total, Increment, _ ) ).
statistics( memory, [Size,0] ) :-
        '$ call_foreign'( '! statistics'( STATS_TOTAL_MEMORY, 0,
		Size, _, _ ) ).
statistics( core, [Size,0] ) :-
        '$ call_foreign'( '! statistics'( STATS_TOTAL_MEMORY, 0,
		Size, _, _ ) ).
statistics( overflows, [Time] ) :-
	'$ call_foreign'( '! statistics'( STATS_TOTAL_OVERFLOW, 0,
		Time, _, _ ) ).
statistics( memory(Section), [Active,Free] ) :-
	'$ section_number'( Section, Number ),
        '$ call_foreign'( '! statistics'( STATS_MEMORY, Number,
		Active, Free, _ ) ).
statistics( garbage_collections(Section), [Count,Freed,Time] ) :-
	'$ section_number'( Section, Number ),
        '$ call_foreign'( '! statistics'( STATS_GARBAGE_COLLECTION, Number,
		Count, Freed, Time ) ).
statistics( shifts(Section), [Count,Time] ) :-
	'$ section_number'( Section, Number ),
        '$ call_foreign'( '! statistics'( STATS_OVERFLOW, Number,
		Count, Time, _ ) ).
statistics( Specifier, Statistics ) :-
	\+ '$ is_legal_statistics_specifier'(Specifier), !,
	'$ handle_error'(410, [Specifier], statistics(Specifier, Statistics)).
statistics( Specifier, Statistics ) :-
	\+ is_list(Statistics),
	'$ handle_error'(175, [Statistics], statistics(Specifier, Statistics)).

'$ is_legal_statistics_specifier'( runtime ).
'$ is_legal_statistics_specifier'( memory ).
'$ is_legal_statistics_specifier'( core ).
'$ is_legal_statistics_specifier'( overflows ).
'$ is_legal_statistics_specifier'( memory(Section) ) :-
	'$ section_number'( Section, _ ).
'$ is_legal_statistics_specifier'( garbage_collections(Section) ) :-
	'$ section_number'( Section, _ ).
'$ is_legal_statistics_specifier'( shifts(Section) ) :-
	'$ section_number'( Section, _ ).

'$ section_number'( firm_heap,   FIRM_HEAP   ).
'$ section_number'( system_heap, SYSTEM_HEAP ).
'$ section_number'( atom_table,  ATOM_TABLE  ).
'$ section_number'( heap,        HEAP        ).
'$ section_number'( trail,       TRAIL       ).
'$ section_number'( stack,       STACK       ).
#if SDA
'$ section_number'( sda_queue,   SDA_QUEUE   ).
#endif



% statistics/0

:- entry(statistics,true,true,true,n).

statistics :-
	% Get the various values that we need
	statistics(              runtime,             [Rtime|_]  ),
	statistics(              memory,              [Mtotal|_] ),
	statistics(              overflows,           [Otime|_]  ),
	statistics(              memory(firm_heap),   FHmem      ),
	statistics( garbage_collections(firm_heap),   FHgc       ),
	statistics(              shifts(firm_heap),   FHov       ),
	statistics(              memory(system_heap), SHmem      ),
%	statistics( garbage_collections(system_heap), SHgc       ),
	statistics(              shifts(system_heap), SHov       ),
	statistics(              memory(atom_table),  ATmem      ),
%	statistics( garbage_collections(atom_table),  ATgc       ),
	statistics(              shifts(atom_table),  ATov       ),
	statistics(              memory(heap),        Hmem       ),
	statistics( garbage_collections(heap),        Hgc        ),
	statistics(              shifts(heap),        Hov        ),
	statistics(              memory(trail),       Tmem       ),
	statistics( garbage_collections(trail),       Tgc        ),
	statistics(              shifts(trail),       Tov        ),
	statistics(              memory(stack),       Smem       ),
%	statistics( garbage_collections(stack),       Sgc        ),
	statistics(              shifts(stack),       Sov        ),
#if SDA
	statistics(              memory(sda_queue),   SQmem      ),
%	statistics( garbage_collections(sda_queue),   SQgc       ),
	statistics(              shifts(sda_queue),   SQov       ),
#endif

	% Generate the 'pretty' output
	'$ current_output *1'(Output),
	'$ set_output 1'(user_output),
	nl,
	write( 'memory section     total bytes    active      free   shifts   time spent' ), nl,
	write( '-----------------  ----------- --------- ---------   ------   ----------' ), nl,
	write( '   system space' ), nl,
	'$ statistics_memory'( 'firm heap  ', FHmem, FHov ),
	'$ statistics_memory'( 'system heap', SHmem, SHov ),
	'$ statistics_memory'( 'atom table ', ATmem, ATov ),
	write( '   global space' ), nl,
	'$ statistics_memory'( 'heap       ',  Hmem,  Hov ),
	'$ statistics_memory'( 'trail      ',  Tmem,  Tov ),
#if SDA
	'$ statistics_memory'( 'SDA queue  ', SQmem, SQov ),
#endif
	write( '   local space' ), nl,
	'$ statistics_memory'( 'stack      ',  Smem,  Sov ),
	write( 'memory (total)       ' ),
	'$ statistics_integer'( Mtotal ), nl,
	nl,
	write( 'memory section   garbage collections   bytes freed   time spent' ), nl,
	write( '--------------   -------------------   -----------   ----------' ), nl,
	'$ statistics_gc'( 'firm heap', FHgc ),
	'$ statistics_gc'( 'heap     ',  Hgc ),
	'$ statistics_gc'( 'trail    ',  Tgc ),
	format( '~n~3d seconds runtime, ~3d seconds handling overflows~n',
	        [Rtime,Otime] ),
	'$ set_output 1'(Output),

	% And clean up any mess we made.
	fail.
statistics.

'$ statistics_memory'( Section, [Active,Free], [Count,Time] ) :-
	Size is Active + Free,
	format( '      ~a    ', Section ),
	'$ statistics_integer'( Size   ), write( ' ' ),
	'$ statistics_integer'( Active ), write( ' ' ),
	'$ statistics_integer'( Free   ), write( '' ),
	'$ statistics_integer'( Count  ), write( '   ' ),
	'$ statistics_time'( Time ), nl.

'$ statistics_gc'( Section, [Count,Bytes,Time] ) :-
	format( '   ~a               ', Section ),
	'$ statistics_integer'( Count ), write( '     ' ),
	'$ statistics_integer'( Bytes ), write( '   ' ),
	'$ statistics_time'( Time ), nl.

'$ statistics_integer'( Int ) :- Int < 10, !, format( '        ~d', Int ).
'$ statistics_integer'( Int ) :- Int < 100, !, format( '       ~d', Int ).
'$ statistics_integer'( Int ) :- Int < 1000, !, format( '      ~d', Int ).
'$ statistics_integer'( Int ) :- Int < 10000, !, format( '     ~d', Int ).
'$ statistics_integer'( Int ) :- Int < 100000, !, format( '    ~d', Int ).
'$ statistics_integer'( Int ) :- Int < 1000000, !, format( '   ~d', Int ).
'$ statistics_integer'( Int ) :- Int < 10000000, !, format( '  ~d', Int ).
'$ statistics_integer'( Int ) :- Int < 100000000, !, format( ' ~d', Int ).
'$ statistics_integer'( Int ) :-                      format( '~d', Int ).

'$ statistics_time'( Time ) :-  Time < 10000, !, format( '     ~3d', Time ).
'$ statistics_time'( Time ) :-  Time < 100000, !, format( '    ~3d', Time ).
'$ statistics_time'( Time ) :-  Time < 1000000, !, format( '   ~3d', Time ).
'$ statistics_time'( Time ) :-  Time < 10000000, !, format( '  ~3d', Time ).
'$ statistics_time'( Time ) :-  Time < 100000000, !, format( ' ~3d', Time ).
'$ statistics_time'( Time ) :-                        format( '~3d', Time ).
