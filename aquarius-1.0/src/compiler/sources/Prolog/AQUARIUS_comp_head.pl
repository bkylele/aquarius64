% :- option(float).
:- option(analyze).
% :- option(comment).
% :- option(stats([c,an,t])).

%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%

% Entry point for extended DCG expansion:
:- entry((term_expansion(_,_) :- true)).

% Entry points for correct dataflow analysis:
:- entry((op_table(_,_,_) :- true)).
:- entry((range(_,_,_) :- true)).
:- entry((test_arg(_,_) :- true)).
:- entry((a_head(_,_) :- true)).
:- entry((valid_testset(_,_,_,_,_,_,_,_,_,_) :- true)).
:- entry((entry_data(_) :- true)).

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
:- dynamic('$ module'/1).
:- dynamic('$ import'/1).
:- dynamic('$ dynamic'/1).
:- dynamic('$ export'/1).

% Top level loop:
main :- set_default_options, pipe.

%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%
% Define Prolog Implementation-dependent predicates

get_cputime(0).

append(A, B, C) :- difflist(A, C, B).

q_inst_writeq(Term) :-
	copy_term(Term, Copy),
	numbervars(Copy, 0, _),
	writeq(Copy).

stats :- statistics.

%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%
