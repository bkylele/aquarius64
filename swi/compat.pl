% SWI-Prolog compatibility shims for the Aquarius compiler.
% Nothing here changes the compiler's sources; these definitions only
% supply Quintus/C-Prolog built-ins that SWI-Prolog lacks.

% utility.pl defines its own ground/1 and compound/1 (absent from 1990
% C-Prolog).  Allow those definitions to replace the SWI built-ins in
% module user; their meaning is the same.
:- redefine_system_predicate(ground(_)).
:- redefine_system_predicate(compound(_)).

% Quintus save/2: save(File, Return) writes a saved state; Return is 0
% in the saving process and 1 when the saved state is restarted.  The
% top level (creator/1 in compiler.pl) runs the compiler only in the
% restarted state.  Under SWI-Prolog the compiler runs directly from
% the loaded sources (or from a qsave_program/2 state), so behave as a
% restarted state.
save(_, 1).

% C-Prolog garbage collector switches (directives gc and nogc):
gc   :- set_prolog_flag(gc, true).
nogc :- set_prolog_flag(gc, false).

% In C-Prolog and Quintus Prolog, arg/3 simply fails when the term is
% not compound.  SWI-Prolog raises a type error instead.
:- redefine_system_predicate(arg(_,_,_)).
arg(N, T, A) :- system:compound(T), system:arg(N, T, A).
