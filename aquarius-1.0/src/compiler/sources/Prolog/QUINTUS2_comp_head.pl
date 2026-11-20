
%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%

% Don't complain about output format from listing/0.
:- no_style_check(single_var).

% Entry point for extended DCG expansion:
%%:- entry((term_expansion(_,_) :- true)).

% Entry points for correct dataflow analysis:
%%:- entry((op_table(_,_,_) :- true)).
%%:- entry((range(_,_,_) :- true)).
%%:- entry((test_arg(_,_) :- true)).
%%:- entry((a_head(_,_) :- true)).
%%:- entry((valid_testset(_,_,_,_,_,_,_,_,_,_) :- true)).
%%:- entry((entry_data(_) :- true)).

% Operator declarations:
:- op(1200, xfx, ['-->>']).   % Same as ':-'.
:- op( 850, xfx, [':']).      % Slightly tighter than ',' and '\+'.
:- op( 700, xfx, ['\=']).
:- op( 500, yfx, [and,or,xor]).
:- op(1150,  fx, [(init_directive)]). % Same op declaration as 'dynamic'.

% The dynamic predicates: (needed for Quintus only)
:- dynamic(compile_cputime/3).        % See stats in 'utility'.
:- dynamic(gensym_integer/1).         % See gensym in 'utility'.
:- dynamic(include_stack/1).
:- dynamic(compile_option/1).
:- dynamic(mode_option/5).
:- dynamic(modal_entry/2).
:- dynamic(save_clause/2).       % For piped compiler.
:- dynamic(macro/6).
:- dynamic(select_option/2).     % For evaluation of determinism selection.
:- dynamic(dyn_pred/1).          % Set of declared dynamic predicates.
:- dynamic(init_clause/1).       % Set of clauses to be executed during init.
:- dynamic((init_directive)/1).    % Directive that is allowed during init.
:- dynamic(global_copy/1).
:- dynamic('$ module'/1).          % For the module system.
:- dynamic('$ import'/1).
:- dynamic('$ export'/1).

% Top level loop:
main :- set_default_options, pipe, halt.
main :- wn('*** Fatal error in compiler').

%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%
% Define Prolog Implementation-dependent predicates

create(FileName) :-
	save(FileName, 1), !,
	main,
	halt.
create(_).

get_cputime(Time) :-
	statistics(runtime,[Time,_]). % 1st arg is absolute, 2nd is relative.

ground(A) :- nonvar(A), functor(A, _, N), ground(N, A).

ground(0, _) :- !.
ground(N, A) :- N>0, !,
	arg(N, A, X),
	ground(X),
	N1 is N-1,
	ground(N1, A).

nil(X)  :- atom(X), X=[].
cons(X) :- nonvar(X), X=[_|_].
list(X) :- (nil(X); cons(X)).
structure(X) :- nonvar(X), \+atomic(X), \+X=[_|_].

denumerable(X) :- atom(X), !.
denumerable(X) :- integer(X), !.

negative(X) :- integer(X), X<0.
nonnegative(X) :- integer(X), X>=0.

compound(X)  :- nonvar(X), \+atomic(X).

simple(X) :- var(X), !.
simple(X) :- atomic(X), !.

append(A, B, C) :- difflist(A, C, B).

q_inst_writeq(Term) :-
	copy_term(Term, Copy),
	numbervars(Copy, 0, _),
	writeq(Copy).

stats :- statistics.
%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%
