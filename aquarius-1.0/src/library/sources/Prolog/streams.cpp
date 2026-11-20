/*
 * library/sources/Prolog/streams.cpp is part of Aquarius Prolog.
 *
 * Copyright (C) 1992 Ralph Clarke Haygood.
 */

#include "config.h"
#include "memory.h"



% open/3

:- entry(open(A,B,C),(deref(A),deref(B),deref(C)),true,ground(C),n).
open(FileName, Mode, Stream) :-
	'$ open'(FileName, Mode, Stream, open(FileName, Mode, Stream)).

:- mode('$ open'(A,B,C,D),(deref(A),deref(B),deref(C)),true,ground(C),n).
'$ open'(FileName, Mode, Stream, Goal) :-
	'$ absolute_file_name *2'(FileName, AbsoluteFileName, Goal),
	'$ open 1'(AbsoluteFileName, Mode, Stream, Goal).

:- mode('$ open 1'(A,B,C,D),(deref(A),deref(B),deref(C)),atom(A),ground(C),n).
'$ open 1'(_, Mode, _, Goal) :-
	var(Mode), !,
	'$ handle_error'(500, [], Goal).
'$ open 1'(AbsoluteFileName, Mode, Stream, Goal) :-
	'$ is_legal_mode'(Mode), !,
	'$ open 1 2'(AbsoluteFileName, Mode, Stream, Goal).
'$ open 1'(_, Mode, _, Goal) :-
	'$ handle_error'(380, [Mode], Goal).

:- mode('$ open 1 2'(A,B,C,D),(deref(A),deref(B),deref(C)),
	(atom(A),(B==read;B==write;B==append)),ground(C),n).
'$ open 1 2'(AbsoluteFileName, Mode, Stream, Goal) :-
	( var(Stream) ->
	    '$ open 1 2 *3'(AbsoluteFileName, Mode, X, Goal), Stream = X
	; '$ is_standard_stream'(Stream) ->
	    '$ open 1 2 *3'(AbsoluteFileName, Mode, X, Goal),
	    ( Stream = X -> true
	    ; '$ close'(X, _)
	    )
	; Stream = '$ stream'(StreamId) ->
	    ( var(StreamId) ->
		'$ open 1 2 *3'(AbsoluteFileName, Mode, X, Goal), Stream = X
	    ; nonnegative(StreamId) ->
		'$ open 1 2 *3'(AbsoluteFileName, Mode, X, Goal),
		( Stream = X -> true
		; '$ close'(X, _)
		)
	    ; '$ handle_error'(360, Stream, Goal)
	    )
	; '$ handle_error'(360, [Stream], Goal)
	).

:- mode('$ open 1 2 *3'(A,B,C,D),(deref(A),deref(B),uninit(C)),
	(atom(A),(B==read;B==write;B==append)),(ground(C),rderef(C)),n).
'$ open 1 2 *3'(user, read,   user_input,  _) :- !.
'$ open 1 2 *3'(user, write,  user_output, _) :- !.
'$ open 1 2 *3'(user, append, user_output, _) :- !.
'$ open 1 2 *3'(AbsoluteFileName, Mode, '$ stream'(StreamId), _) :-
#if NOFOREIGN
	write('*** general file and stream handling unavailable ***'), nl,
	abort.
#else
	'$ call_foreign'('! open_stream'(AbsoluteFileName, Mode, File)),
	File \== 0, !,
	'# get_clock, increment_clock'(X), StreamId = X,
	'$ get_state_block'(File, StateBlock),
	'# get_stream_list'(List),
	'# make_stream_block'(File, AbsoluteFileName, Mode, StreamId,
			      StateBlock, 0, List, StreamBlock),
	( List \== 0 ->
	    '# set_stream_block_arg'(
	      STREAM_BLOCK_PRECEDING_STREAM_BLOCK_OFFSET,
	      List,
	      StreamBlock)
	; true
	),
	'# set_stream_list'(StreamBlock).
'$ open 1 2 *3'(AbsoluteFileName, read, _, Goal) :-
	'$ call_foreign'('! is_present'(AbsoluteFileName, no)), !,
	'$ handle_error'(610, AbsoluteFileName, Goal).
'$ open 1 2 *3'(AbsoluteFileName, read, _, Goal) :-
	'$ call_foreign'('! is_readable'(AbsoluteFileName, no)), !,
	'$ handle_error'(620, AbsoluteFileName, Goal).
'$ open 1 2 *3'(AbsoluteFileName, write, _, Goal) :-
	'$ call_foreign'('! is_writable'(AbsoluteFileName, no)), !,
	'$ handle_error'(630, AbsoluteFileName, Goal).
'$ open 1 2 *3'(AbsoluteFileName, append, _, Goal) :-
	'$ call_foreign'('! is_writable'(AbsoluteFileName, no)), !,
	'$ handle_error'(630, AbsoluteFileName, Goal).
'$ open 1 2 *3'(AbsoluteFileName, _, _, Goal) :-
	'$ handle_error'(600, AbsoluteFileName, Goal).
#endif



:- mode('$ open_standard_stream'(A),deref(A),
	(A==user_input;A==user_output;A==user_error),true,n).
'$ open_standard_stream'(user_input) :-
#if NOFOREIGN
	File = 0,
#else
	'$ call_foreign'('! input_stream'(File)),
#endif
	'$ stream_id'(user_input, StreamId),
	'$ get_state_block'(File, StateBlock),
	'# get_stream_list'(List),
	'# make_stream_block'(File, user, read, StreamId, StateBlock, 0, List,
			      StreamBlock),
	( List \== 0 ->
	    '# set_stream_block_arg'(
	      STREAM_BLOCK_PRECEDING_STREAM_BLOCK_OFFSET,
	      List,
	      StreamBlock)
	; true
	),
	'# set_stream_list'(StreamBlock).
'$ open_standard_stream'(user_output) :-
#if NOFOREIGN
	File = 0,
#else
	'$ call_foreign'('! output_stream'(File)),
#endif
	'$ stream_id'(user_output, StreamId),
	'$ get_state_block'(File, StateBlock),
	'# get_stream_list'(List),
	'# make_stream_block'(File, user, write, StreamId, StateBlock, 0, List,
			      StreamBlock),
	( List \== 0 ->
	    '# set_stream_block_arg'(
	      STREAM_BLOCK_PRECEDING_STREAM_BLOCK_OFFSET,
	      List,
	      StreamBlock)
	; true
	),
	'# set_stream_list'(StreamBlock).
'$ open_standard_stream'(user_error) :-
#if NOFOREIGN
	File = 0,
#else
	'$ call_foreign'('! error_stream'(File)),
#endif
	'$ stream_id'(user_error, StreamId),
	'$ get_state_block'(File, StateBlock),
	'# get_stream_list'(List),
	'# make_stream_block'(File, user, write, StreamId, StateBlock, 0, List,
			      StreamBlock),
	( List \== 0 ->
	    '# set_stream_block_arg'(
	      STREAM_BLOCK_PRECEDING_STREAM_BLOCK_OFFSET,
	      List,
	      StreamBlock)
	; true
	),
	'# set_stream_list'(StreamBlock).



:- mode('$ get_state_block'(A,B),uninit(B),(ground(A),rderef(A)),
	(ground(B),rderef(B)),n).
'$ get_state_block'(File, StateBlock) :-
#if NOFOREIGN
	!, Terminal = 1,
#else
	'$ call_foreign'('! terminal'(File, Terminal)), Terminal =\= 0, !,
#endif
	'# get_terminal_list'(List),
	'$ get_state_block'(List, 0, Terminal, StateBlock).
'$ get_state_block'(_, StateBlock) :-
	'# make_state_block'(0, 0, 0, 1, 0, X), StateBlock = X.

:- mode('$ get_state_block'(A,B,C,D),(deref(C),uninit(D)),
	(ground(A),rderef(A),ground(B),rderef(B),integer(C)),true,n).
'$ get_state_block'(TerminalBlock, PrecedingTerminalBlock, Terminal,
		    StateBlock) :-
	TerminalBlock == 0, !,
	'# make_state_block'(1, 0, 0, 1, 0, X), StateBlock = X,
	'# make_terminal_block'(Terminal, StateBlock, PrecedingTerminalBlock,
				NewTerminalBlock),
	'# set_state_block_arg'(STATE_BLOCK_TERMINAL_BLOCK_OFFSET,
				StateBlock,
				NewTerminalBlock),
	( PrecedingTerminalBlock \== 0 ->
	    '# set_terminal_block_arg'(
	      TERMINAL_BLOCK_NEXT_TERMINAL_BLOCK_OFFSET,
	      PrecedingTerminalBlock,
	      NewTerminalBlock)
	; '# set_terminal_list'(NewTerminalBlock)
	).
'$ get_state_block'(TerminalBlock, _, Terminal, StateBlock) :-
	'# get_terminal_block_arg'(TERMINAL_BLOCK_TERMINAL_OFFSET,
				   TerminalBlock,
				   Terminal1),
	( Terminal =:= Terminal1 ->
	    '# get_terminal_block_arg'(TERMINAL_BLOCK_STATE_BLOCK_OFFSET,
				       TerminalBlock,
				       X), StateBlock = X,
	    '# get_state_block_arg'(STATE_BLOCK_REFERENCE_COUNT_OFFSET,
				    StateBlock,
				    ReferenceCount),
	    ReferenceCount1 is ReferenceCount+1,
	    '# set_state_block_arg'(STATE_BLOCK_REFERENCE_COUNT_OFFSET,
				    StateBlock,
				    ReferenceCount1)
	; % Terminal =\= Terminal1 ->
	    '# get_terminal_block_arg'(
	      TERMINAL_BLOCK_NEXT_TERMINAL_BLOCK_OFFSET,
	      TerminalBlock,
	      NextTerminalBlock),
	    '$ get_state_block'(NextTerminalBlock, TerminalBlock, Terminal,
				StateBlock)
	).



% open_null_stream/1

:- entry(open_null_stream(A),deref(A),true,ground(A),n).
open_null_stream(Stream) :-
#if NOFOREIGN
	write('*** general file and stream handling unavailable ***'), nl,
	abort.
#else
	'$ call_foreign'('! null_device_name'(NullDeviceName)),
	'$ open 1 2'(NullDeviceName, append, Stream, open_null_stream(Stream)).
#endif



% set_input/1

:- entry(set_input(A),deref(A),true,true,n).
set_input(Stream) :-
	'$ set_input'(Stream, set_input(Stream)).

:- mode('$ set_input'(A,B),deref(A),true,true,n).
'$ set_input'(Stream, Goal) :-
	( nonvar(Stream) ->
	    ( '$ is_standard_stream'(Stream) ->
		( '$ is_current_input_stream'(Stream) ->
		    '$ set_input 1'(Stream)
		; '$ handle_error'(660, Stream, Goal)
		)
	    ; Stream = '$ stream'(StreamId) ->
		( nonvar(StreamId) ->
		    ( nonnegative(StreamId) ->
			( '$ is_current_input_stream'(Stream) ->
			    '$ set_input 1'(Stream)
			; '$ handle_error'(660, Stream, Goal)
			)
		    ; '$ handle_error'(360, Stream, Goal)
		    )
		; '$ handle_error'(500, [], Goal)
		)
	    ; '$ handle_error'(360, [Stream], Goal)
	    )
	; '$ handle_error'(500, [], Goal)
	).

:- mode('$ set_input 1'(A),deref(A),ground(A),true,n).
'$ set_input 1'(Stream) :-
	'$ find_stream_block'(Stream, StreamBlock),
	'# set_current_input_stream'(StreamBlock).



% set_output/1

:- entry(set_output(A),deref(A),true,true,n).
set_output(Stream) :-
	'$ set_output'(Stream, set_output(Stream)).

:- mode('$ set_output'(A,B),deref(A),true,true,n).
'$ set_output'(Stream, Goal) :-
	( nonvar(Stream) ->
	    ( '$ is_standard_stream'(Stream) ->
		( '$ is_current_output_stream'(Stream) ->
		    '$ set_output 1'(Stream)
		; '$ handle_error'(670, Stream, Goal)
		)
	    ; Stream = '$ stream'(StreamId) ->
		( nonvar(StreamId) ->
		    ( nonnegative(StreamId) ->
			( '$ is_current_output_stream'(Stream) ->
			    '$ set_output 1'(Stream)
			; '$ handle_error'(670, Stream, Goal)
			)
		    ; '$ handle_error'(360, Stream, Goal)
		    )
		; '$ handle_error'(500, [], Goal)
		)
	    ; '$ handle_error'(360, [Stream], Goal)
	    )
	; '$ handle_error'(500, [], Goal)
	).

:- mode('$ set_output 1'(A),deref(A),ground(A),true,n).
'$ set_output 1'(Stream) :-
	'$ find_stream_block'(Stream, StreamBlock),
	'# set_current_output_stream'(StreamBlock).



% current_input/1

:- entry(current_input(A),deref(A),true,ground(A),n).
current_input(Stream) :-
	( var(Stream) ->
	    '$ current_input *1'(X), Stream = X
	; '$ is_standard_stream'(Stream) ->
	    '$ current_input *1'(X), Stream = X
	; Stream = '$ stream'(StreamId) ->
	    ( var(StreamId) ->
		'$ current_input *1'(X), Stream = X
	    ; nonnegative(StreamId) ->
		'$ current_input *1'(X), Stream = X
	    ; '$ handle_error'(360, Stream, Goal)
	    )
	; '$ handle_error'(360, [Stream], Goal)
	).

:- mode('$ current_input *1'(A),uninit(A),true,ground(A),n).
'$ current_input *1'(Stream) :-
	'# get_current_input_stream'(StreamBlock),
	'# get_stream_block_arg'(STREAM_BLOCK_STREAM_ID_OFFSET,
				 StreamBlock,
				 StreamId),
	'$ id_stream'(StreamId, Stream).



% current_output/1

:- entry(current_output(A),deref(A),true,ground(A),n).
current_output(Stream) :-
	( var(Stream) ->
	    '$ current_output *1'(X), Stream = X
	; '$ is_standard_stream'(Stream) ->
	    '$ current_output *1'(X), Stream = X
	; Stream = '$ stream'(StreamId) ->
	    ( var(StreamId) ->
		'$ current_output *1'(X), Stream = X
	    ; nonnegative(StreamId) ->
		'$ current_output *1'(X), Stream = X
	    ; '$ handle_error'(360, Stream, Goal)
	    )
	; '$ handle_error'(360, [Stream], Goal)
	).

:- mode('$ current_output *1'(A),uninit(A),true,ground(A),n).
'$ current_output *1'(Stream) :-
	'# get_current_output_stream'(StreamBlock),
	'# get_stream_block_arg'(STREAM_BLOCK_STREAM_ID_OFFSET,
				 StreamBlock,
				 StreamId),
	'$ id_stream'(StreamId, Stream).



% flush_output/1

:- entry(flush_output(A),deref(A),true,true,n).
flush_output(Stream) :-
	( nonvar(Stream) ->
	    ( '$ is_standard_stream'(Stream) ->
		( '$ is_current_output_stream'(Stream) ->
		    '$ flush_output 1'(Stream)
		; '$ handle_error'(670, Stream, flush_output(Stream))
		)
	    ; Stream = '$ stream'(StreamId) ->
		( nonvar(StreamId) ->
		    ( nonnegative(StreamId) ->
			( '$ is_current_output_stream'(Stream) ->
			    '$ flush_output 1'(Stream)
			; '$ handle_error'(670, Stream, flush_output(Stream))
			)
		    ; '$ handle_error'(360, Stream, flush_output(Stream))
		    )
		; '$ handle_error'(500, [], flush_output(Stream))
		)
	    ; '$ handle_error'(360, [Stream], flush_output(Stream))
	    )
	; '$ handle_error'(500, [], flush_output(Stream))
	).

:- mode('$ flush_output 1'(A),deref(A),ground(A),true,n).
'$ flush_output 1'(Stream) :-
#if NOFOREIGN
	true.
#else
	'$ find_stream_block'(Stream, StreamBlock),
	'# get_stream_block_arg'(STREAM_BLOCK_FILE_OFFSET,
				 StreamBlock,
				 File),
	'$ call_foreign'('! flush_stream'(File)).
#endif



% ttyflush/1

ttyflush :-
	'$ flush_output 1'(user_output).



% close/1

:- entry(close(A),deref(A),true,true,n).
close(FileNameOrStream) :-
	var(FileNameOrStream), !,
	'$ handle_error'(500, [], close(FileNameOrStream)).
close(Stream) :-
	'$ is_standard_stream'(Stream), !,
	'$ close_stream 1'(Stream).
close(Stream) :-
	Stream = '$ stream'(StreamId), !,
	( nonvar(StreamId) ->
	    ( nonnegative(StreamId) ->
		( '$ is_current_stream'(Stream) ->
		    '$ close_stream 1'(Stream)
		; true
		)
	    ; '$ handle_error'(360, Stream, close(Stream))
	    )
	; '$ handle_error'(500, [], close(Stream))
	).
close(FileName) :-
	atom(FileName), !,
	'$ close_file_name 1'(FileName).
close(FileName) :-
	FileName = library(LibraryName), !,
	( nonvar(LibraryName) ->
	    ( atom(LibraryName) ->
		'$ close_file_name 1'(FileName)
	    ; '$ handle_error'(340, FileName, close(FileName))
	    )
	; '$ handle_error'(500, [], close(FileName))
	).
close(FileNameOrStream) :-
	'$ handle_error'(370, [FileNameOrStream], close(FileNameOrStream)).

:- mode('$ close_stream 1'(A),deref(A),ground(A),true,n).
'$ close_stream 1'(Stream) :-
	'$ close'(Stream, Flag),
	( Flag == yes ->
	    ( '# recorded 1 *2 *3'('$ seeing', X1, RefId1),
	      (_, Stream) = X1 ->
		'$ erase 1'(RefId1)
	    ; true
	    ),
	    ( '# recorded 1 *2 *3'('$ telling', X2, RefId2),
	      (_, Stream) = X2 ->
		'$ erase 1'(RefId2)
	    ; true
	    )
	; true
	).

:- mode('$ close_file_name 1'(A),deref(A),ground(A),true,n).
'$ close_file_name 1'(FileName) :-
	'# recorded 1 *2 *3'('$ seeing', X1, RefId1),
	(FileName, Stream1) = X1, !,
	'$ close'(Stream1, Flag1),
	( Flag1 == yes ->
	    '$ erase 1'(RefId1)
	; true
	),
	( '# recorded 1 *2 *3'('$ telling', X2, RefId2),
	  (FileName, Stream2) = X2 ->
	    '$ close'(Stream2, Flag2),
	    ( Flag2 == yes ->
		'$ erase 1'(RefId2)
	    ; true
	    )
	; true
	).
'$ close_file_name 1'(FileName) :-
	'# recorded 1 *2 *3'('$ telling', X1, RefId1),
	(FileName, Stream1) = X1, !,
	'$ close'(Stream1, Flag1),
	( Flag1 == yes ->
	    '$ erase 1'(RefId1)
	; true
	),
	( '# recorded 1 *2 *3'('$ seeing', X2, RefId2),
	  (FileName, Stream2) = X2 ->
	    '$ close'(Stream2, Flag2),
	    ( Flag2 == yes ->
		'$ erase 1'(RefId2)
	    ; true
	    )
	; true
	).
'$ close_file_name 1'(FileName) :-
	'$ handle_error'(390, FileName, close(FileName)).

:- mode('$ close'(A,B),(deref(A),uninit(B)),ground(A),
	((B==yes;B==no),deref(B)),n).
'$ close'(user_input,  no) :- !.
'$ close'(user_output, no) :- !.
'$ close'(user_error,  no) :- !.
'$ close'(Stream, yes) :-
#if NOFOREIGN
	write('*** general file and stream handling unavailable ***'), nl,
	abort.
#else
	'$ find_stream_block'(Stream, StreamBlock), !,
	'# get_stream_block_arg'(STREAM_BLOCK_MODE_OFFSET,
				 StreamBlock,
				 Mode),
	( Mode == read ->
	    '# get_current_input_stream'(X),
	    ( '# compare_addresses'(X, StreamBlock, Y), Y == = ->
		'$ find_stream_block'(user_input, UserInputBlock),
		'# set_current_input_stream'(UserInputBlock)
	    ; true
	    )
	; % ( Mode == write ; Mode == append ) ->
	    '# get_current_output_stream'(X),
	    ( '# compare_addresses'(X, StreamBlock, Y), Y == = ->
		'$ find_stream_block'(user_output, UserOutputBlock),
		'# set_current_output_stream'(UserOutputBlock)
	    ; true
	    )
	),
	'# get_stream_block_arg'(STREAM_BLOCK_FILE_OFFSET,
				 StreamBlock,
				 File),
	'$ call_foreign'('! close_stream'(File)),
	'$ delete_stream'(StreamBlock).
'$ close'(_, no).

:- mode('$ delete_stream'(A),true,(ground(A),rderef(A)),true,n).
'$ delete_stream'(StreamBlock) :-
	'# get_stream_block_arg'(STREAM_BLOCK_PRECEDING_STREAM_BLOCK_OFFSET,
				 StreamBlock,
				 PrecedingStreamBlock),
	'# get_stream_block_arg'(STREAM_BLOCK_NEXT_STREAM_BLOCK_OFFSET,
				 StreamBlock,
				 NextStreamBlock),
	( PrecedingStreamBlock \== 0 ->
	  '# set_stream_block_arg'(STREAM_BLOCK_NEXT_STREAM_BLOCK_OFFSET,
				   PrecedingStreamBlock,
				   NextStreamBlock)
	; '# set_stream_list'(NextStreamBlock)
	),
	( NextStreamBlock \== 0 ->
	  '# set_stream_block_arg'(STREAM_BLOCK_PRECEDING_STREAM_BLOCK_OFFSET,
				   NextStreamBlock,
				   PrecedingStreamBlock)
	; true
	),
	'# get_stream_block_arg'(STREAM_BLOCK_STATE_BLOCK_OFFSET,
				 StreamBlock,
				 StateBlock),
	'# free_stream_block'(StreamBlock),
	'# get_state_block_arg'(STATE_BLOCK_REFERENCE_COUNT_OFFSET,
				StateBlock,
				ReferenceCount),
	( ReferenceCount =:= 0 ->
	    '# free_state_block'(StateBlock)
	; ReferenceCount =:= 1 ->
	    '# get_state_block_arg'(STATE_BLOCK_TERMINAL_BLOCK_OFFSET,
				    StateBlock,
				    TerminalBlock),
	    '# free_state_block'(StateBlock),
	    '# get_terminal_block_arg'(
	      TERMINAL_BLOCK_PRECEDING_TERMINAL_BLOCK_OFFSET,
	      TerminalBlock,
	      PrecedingTerminalBlock),
	    '# get_terminal_block_arg'(
	      TERMINAL_BLOCK_NEXT_TERMINAL_BLOCK_OFFSET,
	      TerminalBlock,
	      NextTerminalBlock),
	    ( PrecedingTerminalBlock \== 0 ->
		'# set_terminal_block_arg'(
		  TERMINAL_BLOCK_NEXT_TERMINAL_BLOCK_OFFSET,
		  PrecedingTerminalBlock,
		  NextTerminalBlock)
	    ; '# set_terminal_list'(NextTerminalBlock)
	    ),
	    ( NextTerminalBlock \== 0 ->
		'# set_terminal_block_arg'(
		  TERMINAL_BLOCK_PRECEDING_TERMINAL_BLOCK_OFFSET,
		  NextTerminalBlock,
		  PrecedingTerminalBlock)
	    ; true
	    ),
	    '# free_terminal_block'(TerminalBlock)
	; % ReferenceCount > 1 ->
	    ReferenceCount1 is ReferenceCount-1,
	    '# set_state_block_arg'(STATE_BLOCK_REFERENCE_COUNT_OFFSET,
				    StateBlock,
				    ReferenceCount1)
	).
#endif



% current_stream/3

:- entry(current_stream(A,B,C),(deref(A),deref(B),deref(C)),true,
	 (atom(A),(B==read;B==write;B==append),ground(C)),n).
current_stream(AbsoluteFileName, Mode, Stream) :-
	( var(Stream) ->
	    '$ current_stream *3'(AbsoluteFileName, Mode, X), Stream = X
	; '$ is_standard_stream'(Stream) ->
	    '$ current_stream 3'(AbsoluteFileName, Mode, Stream)
	; Stream = '$ stream'(StreamId) ->
	    ( var(StreamId) ->
		'$ current_stream *3'(AbsoluteFileName, Mode, X), Stream = X
	    ; nonnegative(StreamId) ->
		'$ current_stream 3'(AbsoluteFileName, Mode, Stream)
	    ; '$ handle_error'(360, Stream,
			       current_stream(AbsoluteFileName, Mode, Stream))
	    )
	; '$ handle_error'(360, [Stream],
			   current_stream(AbsoluteFileName, Mode, Stream))
	).

:- mode('$ current_stream *3'(A,B,C),(deref(A),deref(B),uninit(C)),true,
	(atom(A),(B==read;B==write;B==append),ground(C),rderef(C)),n).
'$ current_stream *3'(AbsoluteFileName, Mode, Stream) :-
	var(Mode), !,
	'$ current_stream *2 *3'(AbsoluteFileName, X, Stream), Mode = X.
'$ current_stream *3'(AbsoluteFileName, Mode, Stream) :-
	'$ is_legal_mode'(Mode), !,
	'$ current_stream *2 *3'(AbsoluteFileName, X, Stream), Mode == X.
'$ current_stream *3'(AbsoluteFileName, Mode, _) :-
	'$ handle_error'(380, [Mode],
			 current_stream(AbsoluteFileName, Mode, _)).

:- mode('$ current_stream 3'(A,B,C),(deref(A),deref(B),deref(C)),ground(C),
	(atom(A),(B==read;B==write;B==append)),n).
'$ current_stream 3'(AbsoluteFileName, Mode, Stream) :-
	var(Mode), !,
	'$ current_stream *2 3'(AbsoluteFileName, X, Stream), Mode = X.
'$ current_stream 3'(AbsoluteFileName, Mode, Stream) :-
	'$ is_legal_mode'(Mode), !,
	'$ current_stream *2 3'(AbsoluteFileName, X, Stream), Mode == X.
'$ current_stream 3'(AbsoluteFileName, Mode, Stream) :-
	'$ handle_error'(380, [Mode],
			 current_stream(AbsoluteFileName, Mode, Stream)).

:- mode('$ current_stream *2 *3'(A,B,C),(deref(A),uninit(B),uninit(C)),true,
	(atom(A),(B==read;B==write;B==append),deref(B),ground(C),rderef(C)),n).
'$ current_stream *2 *3'(AbsoluteFileName, Mode, Stream) :-
	var(AbsoluteFileName), !,
	'$ current_stream *1 *2 *3'(X, Mode, Stream), AbsoluteFileName = X.
'$ current_stream *2 *3'(AbsoluteFileName, Mode, Stream) :-
	atom(AbsoluteFileName), !,
	'$ current_stream *1 *2 *3'(X, Mode, Stream), AbsoluteFileName == X.
'$ current_stream *2 *3'(AbsoluteFileName, _, _) :-
	'$ handle_error'(345, [AbsoluteFileName],
			 current_stream(AbsoluteFileName, _, _)).

:- mode('$ current_stream *2 3'(A,B,C),(deref(A),uninit(B),deref(C)),ground(C),
	(atom(A),(B==read;B==write;B==append),deref(B)),n).
'$ current_stream *2 3'(AbsoluteFileName, Mode, Stream) :-
	var(AbsoluteFileName), !,
	'$ current_stream *1 *2 3'(X, Mode, Stream), AbsoluteFileName = X.
'$ current_stream *2 3'(AbsoluteFileName, Mode, Stream) :-
	atom(AbsoluteFileName), !,
	'$ current_stream *1 *2 3'(X, Mode, Stream), AbsoluteFileName == X.
'$ current_stream *2 3'(AbsoluteFileName, _, Stream) :-
	'$ handle_error'(345, [AbsoluteFileName],
			 current_stream(AbsoluteFileName, _, Stream)).

:- mode('$ current_stream *1 *2 *3'(A,B,C),(uninit(A),uninit(B),uninit(C)),
	true,(atom(A),deref(A),(B==read;B==write;B==append),deref(B),
	ground(C),rderef(C)),n).
'$ current_stream *1 *2 *3'(AbsoluteFileName, Mode, Stream) :-
	'$ current_stream'(StreamBlock),
	'# get_stream_block_arg'(STREAM_BLOCK_ABSOLUTE_FILE_NAME_OFFSET,
				 StreamBlock,
				 X), AbsoluteFileName = X,
	'# get_stream_block_arg'(STREAM_BLOCK_MODE_OFFSET,
				 StreamBlock,
				 Y), Mode = Y,
	'# get_stream_block_arg'(STREAM_BLOCK_STREAM_ID_OFFSET,
				 StreamBlock,
				 StreamId),
	'$ id_stream'(StreamId, Stream).

:- mode('$ current_stream *1 *2 3'(A,B,C),(uninit(A),uninit(B),deref(C)),
	ground(C),(atom(A),deref(A),(B==read;B==write;B==append),deref(B)),n).
'$ current_stream *1 *2 3'(AbsoluteFileName, Mode, Stream) :-
	'$ find_stream_block'(Stream, StreamBlock),
	'# get_stream_block_arg'(STREAM_BLOCK_ABSOLUTE_FILE_NAME_OFFSET,
				 StreamBlock,
				 X), AbsoluteFileName = X,
	'# get_stream_block_arg'(STREAM_BLOCK_MODE_OFFSET,
				 StreamBlock,
				 Y), Mode = Y.


:- mode('$ current_stream'(A),uninit(A),true,(ground(A),rderef(A)),n).
'$ current_stream'(StreamBlock) :-
	'# get_stream_list'(List),
	List \== 0,
	'$ current_stream'(List, StreamBlock).

:- mode('$ current_stream'(A,B),uninit(B),(ground(A),rderef(A)),true,n).
'$ current_stream'(CurrentStreamBlock, StreamBlock) :-
	StreamBlock = CurrentStreamBlock.
'$ current_stream'(CurrentStreamBlock, StreamBlock) :-
	'# get_stream_block_arg'(STREAM_BLOCK_NEXT_STREAM_BLOCK_OFFSET,
				 CurrentStreamBlock,
				 NextStreamBlock),
	NextStreamBlock \== 0,
	'$ current_stream'(NextStreamBlock, StreamBlock).



% character_count/2, line_count/2, line_position/2

:- entry(character_count(A,B),(deref(A),deref(B)),true,nonnegative(B),n).
character_count(Stream, CharacterCount) :-
	'$ stream_property'(Stream, character_count, CharacterCount,
			    character_count(Stream, CharacterCount)).

:- entry(line_count(A,B),(deref(A),deref(B)),true,nonnegative(B),n).
line_count(Stream, LineCount) :-
	'$ stream_property'(Stream, line_count, LineCount,
			    line_count(Stream, LineCount)).

:- entry(line_position(A,B),(deref(A),deref(B)),true,nonnegative(B),n).
line_position(Stream, LinePosition) :-
	'$ stream_property'(Stream, line_position, LinePosition,
			    line_position(Stream, LinePosition)).

:- mode('$ stream_property'(A,B,C,D),(deref(A),deref(B),deref(C)),
	(B==character_count;B==line_count;B==line_position),true,n).
'$ stream_property'(Stream, Property, Value, Goal) :-
	( nonvar(Stream) ->
	    ( '$ is_standard_stream'(Stream) ->
		( '$ is_current_stream'(Stream) ->
		    '$ stream_property 1'(Stream, Property, Value, Goal)
		; '$ handle_error'(650, Stream, Goal)
		)
	    ; Stream = '$ stream'(StreamId) ->
		( nonvar(StreamId) ->
		    ( nonnegative(StreamId) ->
			( '$ is_current_stream'(Stream) ->
			  '$ stream_property 1'(Stream, Property, Value, Goal)
			; '$ handle_error'(650, Stream, Goal)
			)
		    ; '$ handle_error'(360, Stream, Goal)
		    )
		; '$ handle_error'(500, [], Goal)
		)
	    ; '$ handle_error'(360, [Stream], Goal)
	    )
	; '$ handle_error'(500, [], Goal)
	).

:- mode('$ stream_property 1'(A,B,C,D),(deref(A),deref(B),deref(C)),
	(ground(A),(B==character_count;B==line_count;B==line_position)),true,
	n).
'$ stream_property 1'(Stream, Property, Value, _) :-
	var(Value), !,
	'$ stream_property 1 *2'(Stream, Property, X), Value = X.
'$ stream_property 1'(Stream, Property, Value, _) :-
	nonnegative(Value), !,
	'$ stream_property 1 *2'(Stream, Property, X), Value =:= X.
'$ stream_property 1'(_, _, Value, Goal) :-
	'$ handle_error'(110, [Value], Goal).

:- mode('$ stream_property 1 *2'(A,B,C),(deref(A),deref(B),uninit(C)),
	(ground(A),(B==character_count;B==line_count;B==line_position)),true,
	n).
'$ stream_property 1 *2'(Stream, Property, Value) :-
	'$ find_stream_block'(Stream, StreamBlock),
	'# get_stream_block_arg'(STREAM_BLOCK_STATE_BLOCK_OFFSET,
				 StreamBlock,
				 StateBlock),
	( Property == character_count ->
	    '# get_state_block_arg'(STATE_BLOCK_CHARACTER_COUNT_OFFSET,
				    StateBlock,
				    X), Value = X
	; Property == line_count ->
	    '# get_state_block_arg'(STATE_BLOCK_LINE_COUNT_OFFSET,
				    StateBlock,
				    X), Value = X
	; % Property == line_position ->
	    '# get_state_block_arg'(STATE_BLOCK_LINE_POSITION_OFFSET,
				    StateBlock,
				    X), Value = X
	).



:- mode('$ at_end_of_file'(A),deref(A),ground(A),true,n).
'$ at_end_of_file'(Stream) :-
#if NOFOREIGN
	fail.
#else
	'$ find_stream_block'(Stream, StreamBlock),
	'# get_stream_block_arg'(STREAM_BLOCK_FILE_OFFSET,
				 StreamBlock,
				 File),
	'# get_stream_block_arg'(STREAM_BLOCK_STATE_BLOCK_OFFSET,
				 StreamBlock,
				 StateBlock),
	'# get_state_block_arg'(STATE_BLOCK_REFERENCE_COUNT_OFFSET,
				StateBlock,
				ReferenceCount),
	( ReferenceCount =:= 0 ->
	    '$ call_foreign'('! at_end_of_file'(File, yes))
	; % ReferenceCount > 0 ->
	    '$ call_foreign'('! clear_end_of_file'(File)),
	    fail
	).
#endif

:- mode('$ is_terminal'(A,B),(deref(A),uninit(B)),ground(A),true,n).
'$ is_terminal'(Stream, LinePosition) :-
	'$ find_stream_block'(Stream, StreamBlock),
	'# get_stream_block_arg'(STREAM_BLOCK_STATE_BLOCK_OFFSET,
				 StreamBlock,
				 StateBlock),
	'# get_state_block_arg'(STATE_BLOCK_REFERENCE_COUNT_OFFSET,
				StateBlock,
				ReferenceCount),
	ReferenceCount > 0,
	'# get_state_block_arg'(STATE_BLOCK_LINE_POSITION_OFFSET,
				StateBlock,
				X), LinePosition = X.



% see/1

:- entry(see(A),deref(A),true,true,n).
see(FileNameOrStream) :-
	var(FileNameOrStream), !,
	'$ handle_error'(500, [], see(FileNameOrStream)).
see(Stream) :-
	'$ is_standard_stream'(Stream), !,
	( '$ is_current_input_stream'(Stream) ->
	    '$ set_input 1'(Stream)
	; '$ handle_error'(660, Stream, see(Stream))
	).
see(Stream) :-
	Stream = '$ stream'(StreamId), !,
	( nonvar(StreamId) ->
	    ( nonnegative(StreamId) ->
		( '$ is_current_input_stream'(Stream) ->
		    '$ set_input 1'(Stream)
		; '$ handle_error'(660, Stream, see(Stream))
		)
	    ; '$ handle_error'(360, Stream, see(Stream))
	    )
	; '$ handle_error'(500, [], see(Stream))
	).
see(FileName) :-
	atom(FileName), !,
	'$ see_file_name 1'(FileName).
see(FileName) :-
	FileName = library(LibraryName), !,
	( nonvar(LibraryName) ->
	    ( atom(LibraryName) ->
		'$ see_library_file_name 1'(FileName)
	    ; '$ handle_error'(340, FileName, see(FileName))
	    )
	; '$ handle_error'(500, [], see(FileName))
	).
see(FileNameOrStream) :-
	'$ handle_error'(370, [FileNameOrStream], see(FileNameOrStream)).

:- mode('$ see_file_name 1'(A),deref(A),atom(A),true,n).
'$ see_file_name 1'(FileName) :-
	'# recorded 1 *2 *3'('$ seeing', X, _), (FileName, Stream) = X, !,
	'$ set_input 1'(Stream).
'$ see_file_name 1'(FileName) :-
	Goal = see(FileName),
	'$ absolute_file_name 1 *2'(FileName, AbsoluteFileName, Goal),
	'$ open 1 2 *3'(AbsoluteFileName, read, Stream, Goal),
	'$ record 1 *3'(a, '$ seeing', (FileName, Stream), _),
	'$ set_input 1'(Stream).

:- mode('$ see_library_file_name 1'(A),deref(A),(A=library(A1),atom(A1)),true,
	n).
'$ see_library_file_name 1'(FileName) :-
	'# recorded 1 *2 *3'('$ seeing', X, _), (FileName, Stream) = X, !,
	'$ set_input 1'(Stream).
'$ see_library_file_name 1'(FileName) :-
	Goal = see(FileName),
	'$ arg 1 2 *3'(1, FileName, LibraryName),
	'$ absolute_library_file_name 1 *2'(LibraryName, AbsoluteFileName,
					    Goal),
	'$ open 1 2 *3'(AbsoluteFileName, read, Stream, Goal),
	'$ record 1 *3'(a, '$ seeing', (FileName, Stream), _),
	'$ set_input 1'(Stream).



'$ see_user' :-
	'$ open_standard_stream'(user_input),
	'$ record 1 *3'(a, '$ seeing', (user, user_input), _),
	'$ set_input 1'(user_input).



% tell/1

:- entry(tell(A),deref(A),true,true,n).
tell(FileNameOrStream) :-
	var(FileNameOrStream), !,
	'$ handle_error'(500, [], tell(FileNameOrStream)).
tell(Stream) :-
	'$ is_standard_stream'(Stream), !,
	( '$ is_current_output_stream'(Stream) ->
	    '$ set_output 1'(Stream)
	; '$ handle_error'(660, Stream, see(Stream))
	).
tell(Stream) :-
	Stream = '$ stream'(StreamId), !,
	( nonvar(StreamId) ->
	    ( nonnegative(StreamId) ->
		( '$ is_current_output_stream'(Stream) ->
		    '$ set_output 1'(Stream)
		; '$ handle_error'(670, Stream, tell(Stream))
		)
	    ; '$ handle_error'(360, Stream, tell(Stream))
	    )
	; '$ handle_error'(500, [], tell(Stream))
	).
tell(FileName) :-
	atom(FileName), !,
	'$ tell_file_name 1'(FileName).
tell(FileName) :-
	FileName = library(LibraryName), !,
	( nonvar(LibraryName) ->
	    ( atom(LibraryName) ->
		'$ tell_library_file_name 1'(FileName)
	    ; '$ handle_error'(340, FileName, tell(FileName))
	    )
	; '$ handle_error'(500, [], tell(FileName))
	).
tell(FileNameOrStream) :-
	'$ handle_error'(370, [FileNameOrStream], tell(FileNameOrStream)).

:- mode('$ tell_file_name 1'(A),deref(A),atom(A),true,n).
'$ tell_file_name 1'(FileName) :-
	'# recorded 1 *2 *3'('$ telling', X, _), (FileName, Stream) = X, !,
	'$ set_output 1'(Stream).
'$ tell_file_name 1'(FileName) :-
	Goal = tell(FileName),
	'$ absolute_file_name 1 *2'(FileName, AbsoluteFileName, Goal),
	'$ open 1 2 *3'(AbsoluteFileName, write, Stream, Goal),
	'$ record 1 *3'(a, '$ telling', (FileName, Stream), _),
	'$ set_output 1'(Stream).

:- mode('$ tell_library_file_name 1'(A),deref(A),(A=library(A1),atom(A1)),true,
	n).
'$ tell_library_file_name 1'(FileName) :-
	'# recorded 1 *2 *3'('$ telling', X, _), (FileName, Stream) = X, !,
	'$ set_output 1'(Stream).
'$ tell_library_file_name 1'(FileName) :-
	Goal = tell(FileName),
	'$ arg 1 2 *3'(1, FileName, LibraryName),
	'$ absolute_library_file_name 1 *2'(LibraryName, AbsoluteFileName,
					    Goal),
	'$ open 1 2 *3'(AbsoluteFileName, write, Stream, Goal),
	'$ record 1 *3'(a, '$ telling', (FileName, Stream), _),
	'$ set_output 1'(Stream).



'$ tell_user' :-
	'$ open_standard_stream'(user_output),
	'$ record 1 *3'(a, '$ telling', (user, user_output), _),
	'$ set_output 1'(user_output).



% seeing/1

:- entry(seeing(A),deref(A),true,ground(A),n).
seeing(FileNameOrStream) :-
	var(FileNameOrStream), !,
	'$ seeing *1'(X), FileNameOrStream = X.
seeing(FileNameOrStream) :-
	atom(FileNameOrStream), !,
	'$ seeing *1'(X), FileNameOrStream = X.
seeing(Stream) :-
	Stream = '$ stream'(StreamId), !,
	( var(StreamId) ->
	    '$ seeing *1'(X), Stream = X
	; nonnegative(StreamId) ->
	    '$ seeing *1'(X), Stream = X
	; '$ handle_error'(360, Stream, seeing(Stream))
	).
seeing(FileName) :-
	FileName = library(LibraryName), !,
	( var(LibraryName) ->
	    '$ seeing *1'(X), FileName = X
	; atom(LibraryName) ->
	    '$ seeing *1'(X), FileName = X
	; '$ handle_error'(340, FileName, seeing(FileName))
	).
seeing(FileNameOrStream) :-
	'$ handle_error'(370, [FileNameOrStream], seeing(FileNameOrStream)).

:- mode('$ seeing *1'(A),uninit(A),true,(ground(A),rderef(A)),n).
'$ seeing *1'(FileNameOrStream) :-
	'$ current_input *1'(Stream),
	( '# recorded 1 *2 *3'('$ seeing', X, _), (FileName, Stream) = X ->
	    FileNameOrStream = FileName
	; FileNameOrStream = Stream
	).



% telling/1

:- entry(telling(A),deref(A),true,ground(A),n).
telling(FileNameOrStream) :-
	var(FileNameOrStream), !,
	'$ telling *1'(X), FileNameOrStream = X.
telling(FileNameOrStream) :-
	atom(FileNameOrStream), !,
	'$ telling *1'(X), FileNameOrStream = X.
telling(Stream) :-
	Stream = '$ stream'(StreamId), !,
	( var(StreamId) ->
	    '$ telling *1'(X), Stream = X
	; nonnegative(StreamId) ->
	    '$ telling *1'(X), Stream = X
	; '$ handle_error'(360, Stream, telling(Stream))
	).
telling(FileName) :-
	FileName = library(LibraryName), !,
	( var(LibraryName) ->
	    '$ telling *1'(X), FileName = X
	; atom(LibraryName) ->
	    '$ telling *1'(X), FileName = X
	; '$ handle_error'(340, FileName, telling(FileName))
	).
telling(FileNameOrStream) :-
	'$ handle_error'(370, [FileNameOrStream], telling(FileNameOrStream)).

:- mode('$ telling *1'(A),uninit(A),true,(ground(A),rderef(A)),n).
'$ telling *1'(FileNameOrStream) :-
	'$ current_output *1'(Stream),
	( '# recorded 1 *2 *3'('$ telling', X, _), (FileName, Stream) = X ->
	    FileNameOrStream = FileName
	; FileNameOrStream = Stream
	).



% seen/0

seen :-
	'$ current_input *1'(Stream),
	'$ close_stream 1'(Stream),
	'$ set_input 1'(user_input).



% told/0

told :-
	'$ current_output *1'(Stream),
	'$ close_stream 1'(Stream),
	'$ set_output 1'(user_output).



:- mode('$ is_legal_mode'(A),deref(A),nonvar(A),
	((A==read;A==write;A==append),deref(A)),n).
'$ is_legal_mode'(read).
'$ is_legal_mode'(write).
'$ is_legal_mode'(append).



:- mode('$ is_standard_stream'(A),deref(A),nonvar(A),(atom(A),deref(A)),n).
'$ is_standard_stream'(user_input ).
'$ is_standard_stream'(user_output).
'$ is_standard_stream'(user_error ).



:- mode('$ stream_id'(A,B),(deref(A),uninit(B)),ground(A),integer(B),n).
'$ stream_id'(user_input,  -1).
'$ stream_id'(user_output, -2).
'$ stream_id'(user_error,  -3).
'$ stream_id'('$ stream'(StreamId), StreamId).


:- mode('$ id_stream'(A,B),(deref(A),uninit(B)),integer(A),
	(ground(B),rderef(B)),n).
'$ id_stream'(-1, user_input ) :- !.
'$ id_stream'(-2, user_output) :- !.
'$ id_stream'(-3, user_error ) :- !.
'$ id_stream'(StreamId, '$ stream'(StreamId)).



:- mode('$ is_current_stream'(A),deref(A),ground(A),deref(A),n).
'$ is_current_stream'(Stream) :-
	'$ find_stream_block'(Stream, _).


:- mode('$ is_current_input_stream'(A),deref(A),ground(A),deref(A),n).
'$ is_current_input_stream'(Stream) :-
	'$ find_stream_block'(Stream, StreamBlock),
	'# get_stream_block_arg'(STREAM_BLOCK_MODE_OFFSET,
				 StreamBlock,
				 X), X == read.


:- mode('$ is_current_output_stream'(A),deref(A),ground(A),deref(A),n).
'$ is_current_output_stream'(Stream) :-
	'$ find_stream_block'(Stream, StreamBlock),
	'# get_stream_block_arg'(STREAM_BLOCK_MODE_OFFSET,
				 StreamBlock,
				 X), ( X == write ; X == append ).



:- mode('$ find_stream_block'(A,B),(deref(A),uninit(B)),ground(A),
	(ground(B),rderef(B)),n).
'$ find_stream_block'(Stream, StreamBlock) :-
	'$ stream_id'(Stream, StreamId),
	'# get_stream_list'(List),
	List \== 0,
	'$ find_stream_block'(List, StreamId, StreamBlock).

:- mode('$ find_stream_block'(A,B,C),(deref(B),uninit(C)),
	(ground(A),rderef(A),integer(B)),true,n).
'$ find_stream_block'(CurrentStreamBlock, StreamId, StreamBlock) :-
	'# get_stream_block_arg'(STREAM_BLOCK_STREAM_ID_OFFSET,
				 CurrentStreamBlock,
				 X), X =:= StreamId, !,
	StreamBlock = CurrentStreamBlock.
'$ find_stream_block'(CurrentStreamBlock, StreamId, StreamBlock) :-
	'# get_stream_block_arg'(STREAM_BLOCK_NEXT_STREAM_BLOCK_OFFSET,
				 CurrentStreamBlock,
				 NextStreamBlock),
	NextStreamBlock \== 0,
	'$ find_stream_block'(NextStreamBlock, StreamId, StreamBlock).



% absolute_file_name/2

:- entry(absolute_file_name(A,B),(deref(A),deref(B)),true,atom(B),n).
absolute_file_name(FileName, AbsoluteFileName) :-
	'$ absolute_file_name'(FileName, AbsoluteFileName,
			       absolute_file_name(FileName, AbsoluteFileName)).

:- mode('$ absolute_file_name'(A,B,C),(deref(A),deref(B)),true,atom(B),n).
'$ absolute_file_name'(FileName, AbsoluteFileName, Goal) :-
	var(AbsoluteFileName), !,
	'$ absolute_file_name *2'(FileName, X, Goal), AbsoluteFileName = X.
'$ absolute_file_name'(FileName, AbsoluteFileName, Goal) :-
	atom(AbsoluteFileName), !,
	'$ absolute_file_name *2'(FileName, X, Goal), AbsoluteFileName == X.
'$ absolute_file_name'(_, AbsoluteFileName, Goal) :-
	'$ handle_error'(345, [AbsoluteFileName], Goal).

:- mode('$ absolute_file_name *2'(A,B,C),(deref(A),uninit(B)),true,
	(atom(B),deref(B)),n).
'$ absolute_file_name *2'(FileName, AbsoluteFileName, Goal) :-
	( nonvar(FileName) ->
	    ( atom(FileName) ->
		'$ absolute_file_name 1 *2'(FileName, AbsoluteFileName, Goal)
	    ; FileName = library(LibraryName) ->
		( nonvar(LibraryName) ->
		    ( atom(LibraryName) ->
			'$ absolute_library_file_name 1 *2'(LibraryName, 
							    AbsoluteFileName,
							    Goal)
		    ; '$ handle_error'(340, FileName, Goal)
		    )
		; '$ handle_error'(500, [], Goal)
		)
	    ; '$ handle_error'(340, FileName, Goal)
	    )
	; '$ handle_error'(500, [], Goal)
	).

:- mode('$ absolute_file_name 1 *2'(A,B,C),(deref(A),uninit(B)),atom(A),
	(atom(B),deref(B)),n).
'$ absolute_file_name 1 *2'(user, user, _) :- !.
'$ absolute_file_name 1 *2'(FileName, AbsoluteFileName, Goal) :-
#if NOFOREIGN
	write('*** general file and stream handling unavailable ***'), nl,
	abort.
#else
	'$ call_foreign'('! absolute_file_name'(FileName, AbsoluteFileName)),
	( AbsoluteFileName \== '' ->
	    true
	; '$ handle_error'(695, FileName, Goal)
	).
#endif

:- mode('$ absolute_library_file_name 1 *2'(A,B,C),(deref(A),uninit(B)),
	atom(A),(atom(B),deref(B)),n).
'$ absolute_library_file_name 1 *2'(LibraryName, AbsoluteFileName, _) :-
#if NOFOREIGN
	write('*** general file and stream handling unavailable ***'), nl,
	abort.
#else
	'$ current_predicate *1 2'(_, library_directory(_)),
	call(library_directory(LibraryDirectory)),
	atom(LibraryDirectory),
	'$ call_foreign'('! file_name'(LibraryDirectory, LibraryName,
				       LibraryFileName)),
	'$ call_foreign'('! absolute_file_name'(LibraryFileName,
						AbsoluteFileName)),
	'$ call_foreign'('! is_present'(AbsoluteFileName, yes)), !.
'$ absolute_library_file_name 1 *2'(LibraryName, _, Goal) :-
	'$ handle_error'(350, LibraryName, Goal).
#endif
