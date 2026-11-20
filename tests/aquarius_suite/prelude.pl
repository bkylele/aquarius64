% Quintus/Aquarius dialect settings for running the Aquarius 1.0 tests under SWI-Prolog.
:- set_prolog_flag(character_escapes, false).   % no \ escapes in quoted atoms
:- set_prolog_flag(back_quotes, symbol_char).   % tests use ` as an operator
:- set_prolog_flag(double_quotes, codes).
option(_). notoption(_). entry(_).              % Aquarius compiler directives
:- op(0, xfx, as).                              % SWI-only operators
:- op(0, fx, $).
