/*
 * compiler/sources/Prolog/compile.cpp is part of Aquarius Prolog.
 *
 * Copyright (C) 1992-3 Peter Van Roy, Tom Getzinger.  All rights reserved.
 */

#include "config.h"
#include "compile_options.h"

% Top level of the Aquarius Prolog compiler

% Operator declarations:
:- op( 700, xfx, ['\=']).
:- op( 500, yfx, [and,or,xor]).
:- op(1150,  fx, [(init_directive)]). % Same op declaration as 'dynamic'.

% The dynamic predicates:
% :- dynamic(compile_cputime/3).	% Declared in 'utility.pl'.
% :- dynamic(gensym_integer/1).		% Declared in 'utility.pl'.
:- dynamic(include_stack/1).
:- dynamic(compile_option/1).
:- dynamic(mode_option/5).
:- dynamic(modal_entry/2).
:- dynamic(save_clause/2).	 % For piped compiler.
:- dynamic(macro/6).
:- dynamic(select_option/2).     % For evaluation of determinism selection.
:- dynamic(dyn_pred/1).          % Set of declared dynamic predicates.
:- dynamic(init_clause/1).       % Set of clauses to be executed during init.
:- dynamic((init_directive)/1).  % Directive to be executed during init.

% Following added for the module system
:- dynamic('$ module'/1).
:- dynamic('$ import'/1).
:- dynamic('$ dynamic'/1).
:- dynamic('$ export'/1).

% Default compiler options for piped compiler:
% default_option(mips). % 24.9
#if BELLS_AND_WHISTLES
% 24.9 default_option(flat).	  % Flatten switch(unify) (for piped versions).
#endif
default_option(write).		  % Write out the compiled code.
% default_option(source).	  % Write source (for examples & interactive).
#ifndef PEEP
default_option(peep).		  % Do peephole optimization.
#endif
#ifndef LOW_REG
default_option(low_reg(0)).	  % Number of lowest register.
#endif
#ifndef HIGH_REG
default_option(high_reg(300)).	  % Number of highest register (mapped to mem).
#endif
#ifndef LOW_PERM
default_option(low_perm(0)).      % Number of lowest permanent variable.
#endif
default_option(compile).          % Compile the input.
default_option(factor).           % Do factoring source transformation.
% 24.9 default_option(uni).	  % Generate unify_atomic instruction.
default_option(select_limit(1)).  % Depth limit on argument selection.
#ifndef HASH_SIZE
default_option(hash_size(5)).     % Minimum size of hash table.
#endif
#ifndef FUNCTOR_LIMIT
default_option(functor_limit(5)). % Arity limit for translation of functor.
#endif
default_option(include_limit(8)). % Nesting limit for file inclusion.
#ifndef DEPTH_LIMIT
default_option(depth_limit(2)).   % Nesting limit for unification goals.
#endif
#ifndef SHORT_BLOCK
default_option(short_block(6)).   % Threshold on basic block length for shuffle.
#endif
% default_option(write_once).       % Use write-once permanent variables.
% default_option(same_number_solutions). % Retain the same number of solutions.
% default_option(same_order_solutions).   % Retain the same order of solutions.
% default_option(system(quintus)).  % For Quintus Prolog.
% 24.9 default_option(user_test_size(1,2)). % For segmenting; see segment.pl.
default_option(analyze_uninit_reg).  % Analyze may generate uninit_reg modes.
default_option(protect_builtins). % Don't allow recompilation of builtins.
default_option(arithmetic_error_check). % 24.9
default_option(float). % Enable floating point support

% Some other compiler options:
% analyze	Perform dataflow analysis on the input file, giving
%		uninit, uninit_reg, ground, rderef & nonvar modes.
% debug		Write debugging messages.
% merge_add	Peephole optimization: Merge adda and pad into push.
%		For best results this should be done in the reorderer.
% contiguous	Predicates must be contiguous (disabled).
% stats([t,c,p,s,d])	Stats in top,comp,peephole,selection,proc_code.

% Ensure that the defaults hold if an option is deleted erroneously:
#ifndef LOW_REG
low_reg(N)      :- compile_option(low_reg(M)), !, N=M.
low_reg(N)      :- default_option(low_reg(M)), !, N=M.
#endif
#ifndef HIGH_REG
high_reg(N)     :- compile_option(high_reg(M)), !, N=M.
high_reg(N)     :- default_option(high_reg(M)), !, N=M.
#endif
#ifndef LOW_PERM
low_perm(N)     :- compile_option(low_perm(M)), !, N=M.
low_perm(N)     :- default_option(low_perm(M)), !, N=M.
#endif
% align(N)        :- compile_option(align(M)), !, N=M.
% align(N)        :- default_option(align(M)), !, N=M.
% the_system(S)   :- compile_option(system(M)), !, S=M.
% the_system(S)   :- default_option(system(M)), !, S=M.
select_limit(L) :- compile_option(select_limit(M)), !, L=M. 
select_limit(L) :- default_option(select_limit(M)), !, L=M.
#ifndef DEPTH_LIMIT
depth_limit(L)  :- compile_option(depth_limit(M)), !, L=M. 
depth_limit(L)  :- default_option(depth_limit(M)), !, L=M.
#endif

arith_error_check :- compile_option(arithmetic_error_check), !.
% split_integer   :- compile_option(split_integer), !.
float		:- compile_option(float), !.
% merge_add       :- compile_option(merge_add), !.
% write_once      :- compile_option(write_once), !.
% same_number     :- compile_option(same_number_solutions), !.
% same_order      :- compile_option(same_order_solutions), !.

% Write a pragma to inform the translator about the write_once option:
% pragma_write_once(write_once)    :- !, w((:-(write_once))),    wn('.'), nl.
% pragma_write_once(_).
% pragma_no_write_once(write_once) :- !, w((:-(no_write_once))), wn('.'), nl.
% pragma_no_write_once(_).

%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%

% Piped compiler:

% Piped compiler working loop:
pipe :- prompt(_, ''), print_version, read_expand(Cl), pipe_loop(Cl),
	% This is for debugging only
	cstats(done).

#if VERSION_statistics | VERSION_i1
cstats(Text) :-
	write( '/* ' ), write(Text), nl, stats, write( ' */' ), nl.
#else
cstats(_).
#endif

pipe_loop(end_of_file) :-
	pop_incl_stack(F), !, seen, see(F),
	read_expand(Cl), pipe_loop(Cl).
pipe_loop(end_of_file) :- !.
pipe_loop(Cl) :- pipe_loop_one(Cl, NextCl), asserta(save_clause(NextCl)), fail.
pipe_loop(_) :- retract(save_clause(NextCl)), pipe_loop(NextCl).

pipe_loop_one(Cl, NextCl) :-
	collect_clauses(Cl, NextCl, Cls),
	internal_comp(Cls), !.

% Collect all the clauses to be compiled:
% All the way to the end of the file, that is.
collect_clauses(end_of_file, NextCl, Cls) :-
	pop_incl_stack(F), !, seen, see(F),
	read_expand(Cl),
	collect_clauses(Cl, NextCl, Cls).
collect_clauses(end_of_file, end_of_file, []) :- !.
collect_clauses(Cl, NextCl, Cls) :-
	one_step(Cl, MidCl, Cls, Mid),
	collect_clauses(MidCl, NextCl, Mid).

% Handle a single directive or predicate:
% Some directives are collected to be executed later.
one_step((:-D), NextCl, [(:-D)|Link], Link) :- nonvar(D), after_collect(D), !,
	handle_init(D),
	read_expand(NextCl).
one_step((:-D), NextCl, Link, Link) :- !,
	handle_dir(D),
	handle_init(D),
	read_expand(NextCl).
one_step(Cl, NextCl, [Cl|Cls], Link) :-
	getname(Cl, NaAr),
	read_clauses(NaAr, NextCl, Cls, Link).

% Read a single predicate from input:
read_clauses(NaAr, NextCl, Cls, Link) :-
        read_expand(Clause),
	getname(Clause, NA),
        (NA=NaAr
	-> Cls=[Clause|Rest],
           read_clauses(NaAr, NextCl, Rest, Link)
	;  Cls=Link,
           NextCl=Clause
	), !.

% Handle grammar rules:
read_expand(Clause) :- read(Cl), expand_term(Cl, Clause).

getname(Clause, Name/Arity) :-
	split(Clause, Head, _),
	functor(Head, Name, Arity), !.

%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%

% Handle a single directive:

handle_dir(D)     :- var(D), !, warning('Variable directive ignored').
handle_dir((A,B)) :- !, handle_dir(A), handle_dir(B).
handle_dir(D)     :- add_mode_option(D), !.
handle_dir(D)     :- add_entry_option(D), !.
handle_dir(D)     :- add_modal_entry(D), !.
handle_dir(D)     :- add_macro_def(D), !.
handle_dir(D)     :- D=..[DN|DA], handle_dir(DN, DA), !.
handle_dir(D)     :- \+init_directive(D), !,
	warning(['Non-existent directive ''',D,''' ignored']).
handle_dir(D)     :- init_directive(D), !.

handle_dir(    version,  []) :- print_version.
handle_dir(       help,  []) :- print_help.
handle_dir(helpoptions,  []) :- print_helpoptions.
handle_dir(    options,  []) :- po.
handle_dir(     option,   L) :- cox_list(L).
handle_dir(  notoption,   L) :- nox_list(L).
handle_dir(    include, [F]) :- atom(F), seeing(G), push_incl_stack(G), see(F).
handle_dir(    consult, [F]) :- atom(F), seeing(G), push_incl_stack(G), see(F).
handle_dir(    compile, [F]) :- atom(F), seeing(G), push_incl_stack(G), see(F).
#if VERSION_flatten
handle_dir(     op, [A,B,C]) :- portray_clause((:-op(A,B,C))), op(A,B,C).
#else
handle_dir(     op, [A,B,C]) :- op(A,B,C).
#endif
handle_dir(prolog_flag, [F,A,B]) :-
	(F=character_escapes
	-> copy_term([A,B], [C,D]), % 24.9
           % Don't want to instantiate the original vars.
	   prolog_flag(F,C,D)
	;  true
	).
handle_dir((dynamic),   [L]) :- check_spec_list(L), dynamic_list(L).

handle_dir((init_directive), [L]) :- check_spec_list(L), init_dir_list(L).
handle_dir(          o,   L) :- cox_list(L).
handle_dir(         no,   L) :- nox_list(L).
% handle_dir(         ex, [X]) :- ground(X), ex(X).

% Following added for the module system
handle_dir( '$ module',  [N]) :- asserta( '$ module'(N)  ).
handle_dir( '$ import',  [I]) :- asserta( '$ import'(I)  ).
handle_dir( '$ dynamic', [D]) :- asserta( '$ dynamic'(D) ).
handle_dir( '$ export',  [E]) :- asserta( '$ export'(E)  ).

check_spec_list((D1,D2)) :- check_spec_list(D1), check_spec_list(D2).
check_spec_list(N/A) :- atom(N), integer(A), A>=0.

dynamic_list((D1,D2)) :- dynamic_list(D1), dynamic_list(D2).
dynamic_list(N/A) :- functor(P, N, A), assert(dyn_pred(P)).

init_dir_list((D1,D2)) :- init_dir_list(D1), init_dir_list(D2).
init_dir_list(N/A) :- functor(P, N, A), assert(init_directive(P)).

% All directives listed here are executed after all source transformation
% and dataflow analysis, but before compilation of the predicates, i.e. they
% are executed interleaved with compile_stree.
% All directives not listed here are executed immediately upon reading them.
% Note that 'include', 'consult', 'compile', 'op', 'entry', 'mode', and
% 'dynamic' must be executed immediately, as well as 'option(analyze)',
% 'notoption(analyze)'.
after_collect((A,B)) :- !, after_collect(A), after_collect(B).
after_collect(D) :-
	nonvar(D), D=..[DN|DA],
	after_collect(DN, DA).

after_collect(    options,  []).
after_collect(     option,   L) :- \+ do_it_now(L).
% after_collect(          o,   L) :- \+ do_it_now(L).
after_collect(  notoption,   L) :- \+ do_it_now(L).
% after_collect(         no,   L) :- \+ do_it_now(L).

% Options in this list are done immediately:
do_it_now(L)   :- now_list(NL), member(X, NL), member(X, L).
do_it_now([L]) :- now_list(NL), member(X, NL), member(X, L).

now_list([arithmetic_error_check,stats(_),analyze,analyze_uninit_reg,
	  compile,comment,uni,float,factor,test,test_unify,test_arith,
	  test_typecheck,unravel(_),
#ifndef FIRSTARG
	  firstarg,
#endif
	  protect_builtins
#if FAIL
	 ,save_analysis_results
#endif
	  ]).

% 24.9
% Set correct options for the VLSI-BAM processor:
% vlsi_bam_options :-
% #if DEBUG_COMPILER
% 	comment(['Compiling for the VLSI-BAM processor']),
% #endif
% 	set_defaults, % 24.9
% 	cox_list([mips,split_integer,vlsi_bam,arithmetic_error_check,align(2)]).

% Set correct options for the MIPS processor:
% mips_options :-
% #if DEBUG_COMPILER
% 	comment(['Compiling for the MIPS processor']),
% #endif
% 	set_defaults, % 24.9
% 	cox_list([mips,arithmetic_error_check,align(1)]),
% 	nox_list([split_integer]).

% Set correct options for the SPARC processor:
% sparc_options :-
% #if DEBUG_COMPILER
% 	comment(['Compiling for the SPARC processor']),
% #endif
% 	set_defaults, % 24.9
% 	cox_list([sparc,arithmetic_error_check,align(2)]),
% 	nox_list([mips,split_integer]).

% Set correct options for the MC68020 processor:
% mc68020_options :-
% #if DEBUG_COMPILER
% 	comment(['Compiling for the MC68020 processor']),
% #endif
% 	set_defaults, % 24.9
% 	cox_list([mc68020,arithmetic_error_check,align(1)]),
% 	nox_list([mips,split_integer]).

% Set correct options for the PA-RISC processor:
% parisc_options :-
% #if DEBUG_COMPILER
% 	comment(['Compiling for the PA-RISC processor']),
% #endif
% 	set_defaults, % 24.9
% 	cox_list([parisc,arithmetic_error_check,align(1)]),
% 	nox_list([mips,split_integer]).

% Print version:
#if VERSION_flatten
print_version.
#else
print_version :- nl, print_copyright, print_date, nl.

print_copyright :- copyright(_,C), w('% '), wn(C), fail.
print_copyright.

print_date :- compiler_version(V), !, w('% Creation date '), wn(V).
print_date.
#endif

% Print help information:
print_help :-
    nl,
    wn('% List of useful directives:'),
    wn('% option(OptList)        Enable the listed options.'),
    wn('% notoption(OptList)     Disable the listed options.'),
    wn('% options                Print the current options.'),
    wn('% helpoptions            Give information about the possible options.'),
    wn('% op(A,B,C)              Operator declaration.'),
    wn('% prolog_flag(F,Old,New) Modify execution parameters of the system.'),
    wn('% dynamic(Name/Arity)    Declare a dynamic predicate.'),
    wn('% mode((Head:-Formula))  Mode information for a predicate.'),
    wn('% entry((Head:-Formula)) As above and also used for flow analysis.'),
    wn('% mode(H,R,B,A,S)        More detailed mode declaration.'),
    wn('% entry(H,R,B,A,S)       More detailed entry declaration.'),
    wn('% macro((Head:-BAMCode)) Define a predicate as BAM assembly code.'),
    wn('% include(F)             Insert the contents of file F.'),
    wn('% consult(F)             Same as include(F).'),
    wn('% compile(F)             Same as include(F).'),
    wn('% version                Print the creation date of this version.'),
    % wn('% statistics             Print compiler execution statistics.'),
    wn('% Directives normally only used by the system:'),
    wn('% modal_entry(H,Tree)    Discrimination tree for efficient builtins.'),
    nl.

print_helpoptions :-
    nl,
    wn('% List of useful options (default in parentheses):'),
    wn('% float (on)    Enable use of floating point.'),
    wn('% analyze (off) Perform flow analysis on the input program.'),
    wn('% factor (on)   Perform factoring transformation.'),
    wn('% compile (on)  Compile the input program.'),
    wn('% arithmetic_error_check (on)'),
    wn('%               Perform type checking on arithmetic operations.'),
%    wn('% same_number_solutions (on)'),
%    wn('%               Keep the same number of solutions as standard Prolog.'),
%    wn('% same_order_solutions (on)'),
%    wn('%               Keep the same order of solutions as standard Prolog.'),
    nl.

% Handle the include stack:
push_incl_stack(File) :-
	include_stack(Files),
	my_retractall(include_stack(_)),
	F = [File|Files],
	asserta(include_stack(F)),
	(length(F, N), compile_option(include_limit(M)), N>M
	-> warning(['The inclusion stack ',F,
		    nl, 'has exceeded the limit of ',M,' nested includes.'])
	;  true
	).

pop_incl_stack(File) :-
	include_stack([File|Files]),
	my_retractall(include_stack(_)),
	asserta(include_stack(Files)).

include_stack([]).

%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%

% Interactive compiler:

% Compile to a file:
% cf(F, RawCls) :- cf(F, RawCls, []).
% cf(F, RawCls, M) :- tell(F), comp(RawCls, M), !, told.
% cf(_, _, _) :- told.

% Compile to the screen:
% (Modes are added to the global database)
% comp(RawCls) :- comp(RawCls, []).

% comp(RawCls, Modes) :-
%         make_list(Modes, ML),
%         comp(RawCls, ML, Code),
%         write_source(RawCls, ML),
%         write_code(Code).

% comp(RawCls, ModeList, Code) :-
%         clr_mode,
%         add_mode_options(ModeList),
%         internal_comp(RawCls, Code).

% Compile an example predicate to the screen:
% ex(Ex) :- ex(Ex, Code, Modes), !, comp(Code, Modes).

% Compile a list of example predicates to a file:
% compex(ExampleList, File) :- tell(File), compex(ExampleList), told.

% compex([]).
% compex([X|_]) :- ex(X), fail.
% compex([_|Examples]) :- compex(Examples).

%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%

% Internal compiler:

% Compilation of a set of raw input clauses.
% The clauses may contain non-contiguous procedures.

% Write the compiled output.
internal_comp(RawCls) :- internal_comp(write, RawCls, _).

% Return the compiler output; don't write it.
internal_comp(RawCls, Code) :- internal_comp(nowrite, RawCls, Code).

% internal_comp(_, [], []) :- !.
internal_comp(WFlag, RawCls, Code) :- % cons(RawCls), !,
#if DEBUG_COMPILER
	init_stats,
#endif
	cont_cls(RawCls, Cls),
	cls_to_ptrees(Cls, Ptrees),
	dynamic_ptrees(Ptrees, DPtrees, Ds, []),  % Handle defs of dyn. preds.
	dynamic_nodef(Ds),  % Handle dyn. preds that have no defined clauses.
	init_ptrees(Ptrees, DPtrees, IPtrees), % Insert initialization pred.
	comp_steps(WFlag, IPtrees, Code).

comp_steps(WFlag) -->
#if DEBUG_COMPILER
	{stats(t,1)},
#endif
	transform_cut_ptrees,
#if DEBUG_COMPILER
	{stats(t,2)},
#endif
	factor_ptrees,
#if DEBUG_COMPILER
	{stats(t,2.5)},
#endif
	% contextCheck,
#if DEBUG_COMPILER
	{stats(t,3)},
#endif
	ptrees_to_strees,
#if DEBUG_COMPILER
	{stats(t,4)},
#endif
	flatten_strees,
#if DEBUG_COMPILER
	{stats(t,5)},
#endif
#if INLINE != 0
	inline_strees,
#endif
#if DEBUG_COMPILER
	{stats(t,6)},
#endif
	{cstats('before analyze_strees')},
	analyze_strees,
#if DEBUG_COMPILER
	{stats(t,7)},
#endif
	{cstats('before compile_strees')},
	compile_strees(WFlag),
#if DEBUG_COMPILER
	{done_stats},
#endif
	!.

% contextCheck( PTrees, PTrees ) :-
%	contextCheck( PTrees ).

% Compilation of a set of Strees.
#if VERSION_flatten
compile_strees(_, Ss, _ ) :-
	print_strees( Ss ).

print_strees([]).
print_strees([S|Ss]) :-
	directive(S),
	print_strees(Ss).
print_strees([stree(Na/_,_,_,_,_,_,_)|Ss]) :-
	is_initializer(Na),
	print_strees(Ss).
print_strees([stree(_,(Head:-Disj),_,_,DList,_,_)|Ss]) :-
	print_pred(Disj, Head),
	print_strees(DList),
	print_strees(Ss).

is_initializer(Symbol) :-
	atom_chars(Symbol, Chars),
	is_prefix("$ init", Chars).

is_prefix([], _) :- !.
is_prefix(_, []) :- !, fail.
is_prefix([C|Cs1], [C|Cs2]) :-
	is_prefix(Cs1, Cs2).

print_pred( fail, _ ).
print_pred( (Conj;Disj), Head ) :-
	portray_clause( (Head:-Conj) ),
	print_pred( Disj, Head ).
#else
compile_strees(WFlag, Ss, Code) :-
	compile_strees(Ss, peep, return, header, WFlag, Code, []).

compile_strees([], _PF, _RF, _HF, _WF) --> !.
compile_strees([S|Ss], PF, RF, HF, WF) --> {S=stree(NaAr,_,_,_,_,_,_)}, !,
	{compile_comment(NaAr)},
	{cstats(NaAr)},
#if DEBUG_COMPILER
	{print_stree(S)},
#endif
	{init_gensym},
	compile_stree_gc(S, PF, RF, HF, WF), /* 6.1.93 PVR */
	compile_strees(Ss, PF, RF, HF, WF).
compile_strees([(:-D)|Ss], PF, RF, HF, WF) --> !,
	{handle_dir(D)},
	compile_strees(Ss, PF, RF, HF, WF).

:- dynamic(save_stree/1). /* 6.1.93 PVR */

% Recover memory between each procedure compilation (6.1.93 PVR)
compile_stree_gc(S, PF, RF, HF, WF, _, _) :-
	compile_stree(S, PF, RF, HF, WF, Code, Link),
	asserta(save_stree(compile_stree(S, PF, RF, HF, WF, Code, Link))),
	fail.
compile_stree_gc(S, PF, RF, HF, WF, Code, Link) :-
	retract(save_stree(compile_stree(S, PF, RF, HF, WF, Code, Link))).

#if DEBUG_COMPILER
print_stree(S) :- compile_option(print_stree), !,
	write('% '), q_inst_writeq(S), wn('.').
print_stree(_).
#endif

compile_comment(NaAr) :- compile_option(compile), !,
	nl, comment(['Compiling ',NaAr,' ...']).
compile_comment(_).
#endif
 
% Compilation of a single procedure in flattened Stree format.
% Flags governing the compilation:
% Peephole flag:
%   PFlag = peep	full peephole optimization is done.
%   PFlag = nopeep	no peephole optimization is done.
% Return flag:
%   RFlag = return	compile return instruction when code completes.
%   RFlag = jump(L)	compile jump to end of code when code completes.
% Header flag:
%   HFlag = header	prepend a procedure header to the code.
%   HFlag = noheader	generate no header.
% Write flag:
%   WFlag = write	write the code; return nothing.
%   WFlag = nowrite	return the code; don't write it.
compile_stree(Stree, PFlag, RFlag, HFlag, WFlag, Code, Link) :-
	compile_stree(Stree, PFlag, RFlag, HFlag, C),
%	lbl_sets(C, LblSets),
%	map_external_lbls(C, LblSets, MCode, MLink),
	(WFlag = write
%	-> MLink=[], write_code(MCode), Code=Link
%	;  Code=MCode, Link=MLink
        -> write_code(C), Code=Link
        ; difflist(C,Code,Link)
	).

compile_stree(Stree, PFlag, RFlag, HFlag) -->
	{compile_stree(Stree, PFlag, RFlag, HFlag, C)},
	difflist(C).

compile_stree(Stree, PFlag, RFlag, HFlag, Code) :-
	compile_option(compile),
	builtin_recompile_error(Stree),
	!,
        calc_select_depth(Stree),
#if DEBUG_COMPILER
	stats(c,1),
#endif
	trim_stree(Stree, TrimStree),
#if DEBUG_COMPILER
	stats(c,2),
#endif
	% Run-time selection without modes:
	select_stree(TrimStree, SelStree, BList),
	SelStree = stree(NaAr,(Head:-Disj),Mode,_,DList,_,_),

	% Procedure compilation:
#if DEBUG_COMPILER
	stats(c,3),
#endif
	segment_disj(Head, Disj, SegDisj, Mode, BodyList, BList),
#if DEBUG_COMPILER
	stats(c,4),
#endif
	selection_disj(Head, SegDisj, Mode, SelDisj),
#if DEBUG_COMPILER
	stats(c,5),
#endif
	proc_header(HFlag, NaAr, UnoptCode, C1),
	proc_code(Head, SelDisj, Mode, DList, RFlag, C1, C2),

	% Clause compilation:
#if DEBUG_COMPILER
	stats(c,6),
#endif
	clause_code_list(BodyList, DList, C2, C3),

	% Handle RFlag's destination:
	end_label(RFlag, C3, []),

	% Peephole optimization:
#if DEBUG_COMPILER
	stats(c,7),
#endif
	peephole(NaAr, UnoptCode, Code, PFlag),
#if DEBUG_COMPILER
	stats(c,8),
#endif
	!.
compile_stree(_, _, _, _, []).

% Calculate selection depth:
% calc_select_depth(stree(_,(_:-D),_,_,_,SD1,_)) :-
% 	var(SD1),
%       select_limit(SD), SD<2,
% 	length_disj(D, N), N=:=2, !,
%       SD1 = 2.
calc_select_depth(stree(_,_,_,_,_,SD,_)) :-
	var(SD), !,
        select_limit(SD).
calc_select_depth(stree(_,_,_,_,_,SD,_)) :-
	nonvar(SD).

% Give a warning if the predicate being compiled is a builtin:
builtin_recompile_error(stree(N/A,_,_,_,_,_,_)) :-
	compile_option(protect_builtins),
	functor(G, N, A),
	builtin(G),
	!,
	warning(['The predicate ',N/A,' is a builtin.  It is not compiled.']),
	fail.
builtin_recompile_error(_).

% Trim the mode of an stree:
trim_stree(stree(NA,HD,M,OH,DL,SD,AR),stree(NA,HD,TM,OH,DL,SD,AR)) :-
	trim_mode(M,TM).

% Handle HFlag:
proc_header(noheader,      _) --> !.
proc_header(header,    Na/Ar) --> [procedure(Na/Ar),entry(Na/Ar,Ar)].

% Handle RFlag:
% Dummies have a jump to this label instead of a return.
% end_label(return)    --> [].
end_label(return)    --> [return].
end_label(jump(Lbl)) --> [label(Lbl)].

% 'Heuristic' run-time selection:
% When the mode is weak (e.g. flow analysis isn't always able to do a good job)
% this routine 'enriches' an stree by adding a choice between var(X) and
% nonvar(X).  The number of levels of enrichment is given by select_limit.
% A heuristic that generalizes the WAM's first argument selection is used to
% choose which argument will be enriched.  A select limit of 1 already improves
% on WAM selection.
% Compilation time of an stree goes up rapidly with the selection limit.
% Each choice is routed to a duplicate of the original code.  To do this
% without duplicating the whole predicate the stree's disjunction is first
% naively split into heads and bodies.  Only the heads are duplicated.
select_stree(Stree, SelStree, BodyList) :-
        Stree = stree(Na/Ar, (H:-Disj), (H:-F), _OH, DL, SD, AR),
	SD>0,                      % Select only if depth limit not reached
        Ar>0,                      % Select only if arity>0
	length_disj(Disj, N), N>1, % Select only if >1 clauses

	% Find the set of arguments that it's good to select with,
	% i.e. that are arguments of a unification not known to succeed,
	% i.e. in the unification neither argument is known to be unbound.
        segment_all_disj(Disj, H, F, TestDisj, BodyList, GoodVars),

	% Make sure that the number of good variables implied nonvar
	% is less than the depth limit & return the other good variables.
	% If analysis didn't create enough nonvar modes, then selection
	% will create more up to the selection limit.
	% If argument 1 is in NotNV, then it is used in selection, even
	% if that makes the total number of nonvars greater than SL.
	not_nonvar(GoodVars, F, NotNV, NV),
	select_limit(SL),
	( NV<SL
	; arg(1, H, A1), inv(A1, NotNV)
	),

	% Use the lowest numbered good variable that
	% is not implied nonvar or unbound:
	range_option(1, I, Ar),
	arg(I, H, X),
	memberv(X, NotNV),
	!,
	comment(['Doing selection on argument ',I,' of ',Na/Ar]),
	asserta(select_option(H, I)),
        subsume(var(X),    TestDisj, VDisj), standard_disj(VDisj, VarDisj),
        subsume(nonvar(X), TestDisj, NDisj), standard_disj(NDisj, NonDisj),
        new_head("$v_",  H, [], H1), functor(H1, Na1, Ar1),
        new_head("$nv_", H, [], H2), functor(H2, Na2, Ar2),
	% DL is needed in three strees, since each can have calls to nested
	% strees.  This leads to some code duplication, which is reduced by
	% peep_uniq.  Alas, the increase in compilation time remains.
	SD1 is SD-1,
	after(var(X), VarF),
	after(nonvar(X), NonvarF),
	combine_formula(VarF, F, VF),
	combine_formula(NonvarF, F, NF),
        VarStr = stree(Na1/Ar1, (H1:-VarDisj), (H1:-VF), [], DL, SD1, AR),
        NonStr = stree(Na2/Ar2, (H2:-NonDisj), (H2:-NF),[], DL, SD1, AR),
	add_mode_option(H, H1, true, VarF, yes),
	add_mode_option(H, H2, true, NonvarF, yes),
        standard_disj((var(X),H1;nonvar(X),H2), NewDisj),
        SelStree = stree(Na/Ar,(H:-NewDisj),(H:-F),[],
	                 [VarStr,NonStr|DL],SD,AR),
	!.
% Default if no selection done:
select_stree(Stree, Stree, []).

% Calculate the subset of the good variables not implied nonvar
% and the number of good variables implied nonvar:
not_nonvar(GoodVars, Form, NotNV, NV) :-
	not_nonvar(GoodVars, Form, NotNV, 0, NV).

not_nonvar([], _, [], N, N).
not_nonvar([X|Vars], Form, NotNV, I, N) :- implies(Form, nonvar(X)), !,
	I1 is I+1,
	not_nonvar(Vars, Form, NotNV, I1, N).
not_nonvar([X|Vars], Form, [X|NotNV], I, N) :-
	not_nonvar(Vars, Form, NotNV, I, N).

% For evaluation of determinism selection:
% Allow all arguments, or allow only first argument:
#ifndef FIRSTARG
range_option(_, I, _) :- compile_option(firstarg), !, I=1.
range_option(L, I, H) :- range(L, I, H).
#else
# if FIRSTARG == 1
range_option(_, 1, _).
# else
range_option(L, I, H) :- range(L, I, H).
# endif
#endif

%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%

% Handle compiler options:

% Add a modal_entry, which contains a discrimination tree of entry points for
% predicates (usually builtins).  This allows more efficient compilation of
% builtins by replacing the expensive general case by a cheaper alternative.
add_modal_entry(modal_entry(Head,Tree)) :- check_modal_entry(Head, Tree), !,
	my_retractall(modal_entry(Head,_)),
	asserta(modal_entry(Head,Tree)).
add_modal_entry(modal_entry(_,_)).

clr_modal_entry :- my_retractall(modal_entry(_,_)).

check_modal_entry(H, T) :-
	nonvar(H), nonvar(T), check_tree_entry(T), !.
check_modal_entry(H, _) :-
	error(['Modal entry ',H,' has incorrect syntax.']), fail.

check_tree_entry(entry(E)) :- nonvar(E).
check_tree_entry(mode(F,True,False)) :-
	nonvar(F), nonvar(True), nonvar(False),
	check_tree_entry(True),
	check_tree_entry(False).

% Add an external entry point and its mode to the global data base:
% An entry is a mode declaration with the additional task of being
% a starting point for flow analysis.
add_entry_option(entry(H,R,B,A,S)) :-
	add_mode_option(mode(H,R,B,A,S)),
	nox(entry(H,_)),
	translate((R,B), TB),
	flat_conj(TB, FB),
	logical_simplify(FB, SB),
	asserta(compile_option(entry(H,SB))).
add_entry_option(entry((H:-B))) :- 
	add_mode_option(mode((H:-B))),
	nox(entry(H,_)),
	translate(B, TB),
	flat_conj(TB, FB),
	logical_simplify(FB, SB),
	asserta(compile_option(entry(H,SB))).
add_entry_option(entry(Name/Arity)) :-
	atom(Name), nonnegative(Arity),
	functor(H, Name, Arity),
	add_mode_option(mode((H:-true))),
	nox(entry(H,_)),
	asserta(compile_option(entry(H,true))).

clr_entry :- my_retractall(compile_option(entry(_,_))).

% Add/clear mode options in global data base:
% Parameters: mode(Head,Require,Before,After,Survive).
add_mode_option(mode(true)) :- !.
% Both uninit & deref are required modes for external input:
add_mode_option(mode((H:-F))) :- check_non_builtin(H), !,
	my_retractall(mode_option(H,_,_,_,_)),
	make_req_bef(F, Req, Bef),
	keep_uninit(H, Req, KReq),
	asserta(mode_option(H,KReq,Bef,true,n)).
add_mode_option(mode(_)).
% Enter modes generated by flow analysis:
% Only uninit modes are required modes for flow analysis.
add_mode_option(analyze_mode(H,R,B,A)) :- check_non_builtin(H), !,
	survive(H, S),
	my_retractall(mode_option(H,_,_,_,_)),
	keep_uninit(H, R, KR),
	keep_uninit(H, B, KB),
	translate(KR, TR), flat_conj(TR, FR), logical_simplify(FR, SReq),
	translate(KB, TB), flat_conj(TB, FB), logical_simplify(FB, SBef),
	translate(A, TA), flat_conj(TA, FA), logical_simplify(FA, SAft),
	asserta(mode_option(H,SReq,SBef,SAft,S)).
add_mode_option(analyze_mode(_,_,_,_)).
% Enter require & before modes generated for internal dummy predicates:
% Require dereference mode becomes a Before dereference mode.
% (This is done in flatten & factor)
add_mode_option(dummy_mode(H,R,B)) :- check_non_builtin(H), !,
	survive(H, S),
	after(H, SAft),
	my_retractall(mode_option(H,_,_,_,_)),
	keep_uninit(H, R, KR), split_deref(KR, D, R2),
	keep_uninit(H, B, KB),
	translate(R2,     TR), flat_conj(TR, FR), logical_simplify(FR, SReq),
	translate((D,KB), TB), flat_conj(TB, FB), logical_simplify(FB, SBef),
	asserta(mode_option(H,SReq,SBef,SAft,S)).
add_mode_option(dummy_mode(_,_,_)).
add_mode_option(mode(H,RR,BB,A,S)) :- check_non_builtin(H), !,
	my_retractall(mode_option(H,_,_,_,_)),
	check_req_bef(RR, BB, R, B, H),
	keep_uninit(H, R, KR), translate(KR, TR), logical_simplify(TR, STR),
	keep_uninit(H, B, KB), translate(KB, TB), logical_simplify(TB, STB),
	translate(A, TA), logical_simplify(TA, STA),
	asserta(mode_option(H,STR,STB,STA,S)).
add_mode_option(mode(_,_,_,_,_)).

% Make sure only uninit and deref modes are Require modes.
check_req_bef(RR, BB, R, B, H) :-
	split_uninit_deref(RR, R, B1),
	squeeze_conj(B1, B2),
	warning_req(B2, H),
	squeeze_conj((B2,BB), B).

warning_req(true, _) :- !.
warning_req(   _, H) :-
   functor(H, N, A),
   warning(['Illegal Require modes converted to Before in ',N/A,'.',nl,
            'Require modes can only be uninit(X), uninit_reg(X) or deref(X).']).

% Create a new mode by supplementing an old one with an extra formula:
% Needs to be used whenever a new stree is created by source transformation.
% Require dereference mode becomes a Before dereference mode.
% AFlag (yes/no) determines whether the After mode is copied too.
add_mode_option(OldHead, NewHead, Req, Bef, AFlag) :-
	mode_option(OldHead,R,B,A,S), !,
	split_deref(R, D, R2),
	split_deref(Req, Deref, Req2),
	flat_conj((Req2,R2), NewR),
	flat_conj((Deref,D,Bef,B), NewB),
	make_after(AFlag, A, NewA),
	add_mode_option(mode(NewHead,NewR,NewB,NewA,S)).
add_mode_option(_, NewHead, Req, Bef, _) :-
	split_deref(Req, Deref, NewR),
	flat_conj((Deref,Bef), NewB),
	add_mode_option(mode(NewHead,NewR,NewB,true,n)).

make_after(yes, After, After).
make_after( no,     _,  true).

make_req_bef(Form, SReq, SBef) :-
	translate(Form, TForm),
	flat_conj(TForm, FForm),
	split_uninit_deref(FForm, Req, Bef),
	logical_simplify(Req, SReq),
	logical_simplify(Bef, SBef).

% add_mode_options([]) :- !.
% add_mode_options([(H:-B)|ML]) :- !,
% 	add_mode_option(mode((H:-B))),
% 	add_mode_options(ML).
% add_mode_options([true|ML]) :- !,
% 	add_mode_options(ML).
% add_mode_options([M|ML]) :-
% 	add_mode_option(M),
% 	add_mode_options(ML).

clr_mode :- my_retractall(mode_option(_,_,_,_,_)).

% Make sure that no modes are added for builtins (they would override
% the modes in the tables):
check_non_builtin(Head) :-
	nonvar(Head),
	functor(Head, N, A),
	check_nb(Head,
		 ['Attempt to give modes for builtin ',N/A,' is ignored.']).

check_nb(_, _) :- \+compile_option(protect_builtins), !.
check_nb(Head, L) :- builtin(Head), !, warning(L), fail.
check_nb(_, _).

% Add/remove a compiler option:
o(Option)  :- nonvar(Option), cox(Option, _), po, !.
no(Option) :- nonvar(Option), nox(Option, _), po, !.
co(Option) :- nonvar(Option), cox(Option, true), po, !.
po         :- pox(Opts), write('% Options = '), write(Opts), nl, pmodes, !.

pmodes :-
	mode_option(A,B,C,D,E),
	w('% '), q_inst_writeq(mode(A,B,C,D,E)),nl,fail. % 24.9
pmodes :-
	modal_entry(A,B),
	w('% '), q_inst_writeq(modal_entry(A,B)), nl, fail. % 24.9
pmodes.

% Add an option:
ox(Option) :- ox(Option, _).

ox(Option, true) :-
	compile_option(Option), !.
ox(Option, false) :-
	\+compile_option(Option),
	% pragma_write_once(Option),
	asserta(compile_option(Option)).

% Remove an option:
nox(Option) :- nox(Option, _).

nox(Option, true) :-
	copy_term(Option, Op), % 24.9
	compile_option(Op), !,
	% pragma_no_write_once(Option),
	my_retractall(compile_option(Option)).
nox(Option, false) :-
	\+compile_option(Option).

nox_list([]) :- !.
nox_list([Opt|Opts]) :- !, nox_list(Opt), nox_list(Opts).
nox_list(Opt) :- \+list(Opt), !, nox(Opt).

my_retractall(C) :-
	retractall(C).
	% % copy_term(C, D),
	% % retract(D),
	% % fail.
	% bagof(C, true, [D]), % 24.9
	% retract(D), !,
	% my_retractall(C).
% my_retractall(_).

% Change/add an option:
% Add if it doesn't exist, change if it does.
cox(Option) :- cox(Option, true).
cox(Option, true) :-
	atomic(Option),
	compile_option(Option), !.
cox(Option, Exists) :-
	functor(Option, N, A),
	functor(Dummy, N, A),
	nox(Dummy, Exists), !,
	ox(Option, _).
cox(Option, _) :-
	ox(Option).

cox_list([]) :- !.
cox_list([Opt|Opts]) :- !, cox_list(Opt), cox_list(Opts).
cox_list(Opt) :- \+list(Opt), !, cox(Opt).

% Make a list of all options:
pox(Opts) :- setof(Opt, compile_option(Opt), Opts).

% Set default options (for the default processor, which is MIPS): (24.9)
% Does the correct thing for each system.
%set_defaults :- compile_option(system(cprolog)),  !, cdefault.
%set_defaults :- compile_option(system(quintus)),  !, qdefault.
%set_defaults :- compile_option(system(aquarius)), !, adefault.

set_default_options :-
	my_retractall(compile_option(_)),
	my_retractall(mode_option(_,_,_,_,_)),
	my_retractall(modal_entry(_,_)),
	default_option(X),
	asserta(compile_option(X)),
	fail.
set_default_options.

% For piped use under Aquarius Prolog:
%adefault :-
%	qdefault,
%	cox(system(aquarius)).

% For piped use under C-Prolog:
%cdefault :-
%	qdefault,
%	cox(system(cprolog)).

% For interactive use:
% interactive_default(cprolog)  :- cdefault,
% #if BELLS_AND_WHISTLES
% 	nox(flat),
% #endif
% 	po.
% interactive_default(quintus)  :- qdefault,
% #if BELLS_AND_WHISTLES
% 	nox(flat),
% #endif
% 	po.
% interactive_default(aquarius) :- adefault,
% #if BELLS_AND_WHISTLES
% 	nox(flat),
% #endif
% 	po.

%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%

% Handle macro definitions:
% Macros give the expansion of a call into BAM assembly instructions.
% An attempt to give a macro definition of a built-in predicate is ignored.

add_macro_def(macro((H:-B))) :- check_macro_def(H), !,
	my_retractall(macro(H,_,_,_,_,_)),
	conjlist(B, BL, []),
	remove_double_indirect(H, NewH, NewBL, BL),
	varset(NewBL, Vars),
	difflist(NewBL, Code, Link),
	macro_varlist(NewBL, Varlist, Varlink),
	asserta(macro(NewH,Code,Link,Varlist,Varlink,Vars)).
add_macro_def(macro(_)).

% Add move instructions for all arguments except outputs.
% These move instructions catch the indirections created by the dereference
% chain transformation, thus eliminating any possibility of double indirections
% in the resulting code.  If there are no indirections, then preferred register
% allocation removes the moves.
remove_double_indirect(OldH, NewH) -->
	{functor(OldH, Na, Ar)},
	{functor(NewH, Na, Ar)},
        {require(OldH, Req)},
        {uninit_set_type(reg, Req, Set)},
	match_heads(1, Ar, OldH, NewH, Set).

match_heads(I, Ar, _, _, _) --> {I>Ar}, !.
match_heads(I, Ar, OldH, NewH, Set) --> {I=<Ar},
	{arg(I, OldH, X)},
	{inv(X, Set)},
	!,
	{arg(I, NewH, X)},
	{I1 is I+1},
	match_heads(I1, Ar, OldH, NewH, Set).
match_heads(I, Ar, OldH, NewH, Set) --> {I=<Ar},
	{arg(I, NewH, X)},
	{arg(I, OldH, Y)},
	[move(X,Y)],
	{I1 is I+1},
	match_heads(I1, Ar, OldH, NewH, Set).

check_macro_def(Head) :-
	nonvar(Head),
	functor(Head, N, A),
	check_nb(Head,
	  ['Attempt to give macro definition for builtin ',N/A,' is ignored.']).

% Correctness of this varlist generation depends on the fact that for all
% instructions the output is written rightmost.  This means that a varbag
% that keeps the order is correct.
macro_varlist([move(A,B)|List]) --> {var(A),var(B)}, !,
	[pref,A,B],
	macro_varlist(List).
macro_varlist([label(_)|List]) --> !,
	macro_varlist(List).
macro_varlist([I|List]) --> {branch(I,Lbls)}, !,
	{varbag(I,Vars)},
	{diffbag(Vars, Lbls, Ls)},
	difflist(Ls),
	macro_varlist(List).
macro_varlist([I|List]) -->
	varbag(I),
	macro_varlist(List).
macro_varlist([]) --> [].

% Difference of two bags, keeping the order of the first:
diffbag([], _, []).
diffbag([X|B1], B2, B) :- memberv(X, B2), !, diffbag(B1, B2, B).
diffbag([X|B1], B2, [X|B]) :- diffbag(B1, B2, B).

%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%

% External labels:

% Convert all references to external labels (i.e. labels that do not occur in
% the procedure being compiled--they are always of the form N/A) to e(N/A).
% This is because some assemblers (such as MIPS) have limited range for
% branches.  The translator must therefore be able to distinguish
% between internal and external labels.

% The most recent back-end (Sep. 91) does not require this pass, since it
% resolves branch length on its own.

% Labels 'fail' and those of the form l(_,_) are always internal to a procedure,
% so to save time they are not stored in the set of local labels.
% Labels of the form _/_ that do not occur in a procedure are external.
% Only labels of the form _/_ are stored in the set of local labels.

% Create a correspondence between each procedure and the set of its local
% labels (minus labels of the form l(_,_)):
lbl_sets(Code, Tree) :- lbl_sets(Code, Tree, _).

lbl_sets([procedure(P)|Code], Tree, PrevLbls) :- !,
	seal(PrevLbls),
	get(Tree, P, Lbls),   % Insert new procedure in Tree.
	get(Lbls, P, dummy),  % Insert label P in procedure's set.
	lbl_sets(Code, Tree, Lbls).
lbl_sets([label(NA)|Code], Tree, Lbls) :- NA=(_/_), !,
	get(Lbls, NA, dummy), % Insert label NA in procedure's set.
	lbl_sets(Code, Tree, Lbls).
lbl_sets([_|Code], Tree, Lbls) :-
	lbl_sets(Code, Tree, Lbls).
lbl_sets([], Tree, Lbls) :-
	seal(Tree), seal(Lbls).

% Map all external labels in a list of instructions to their replacement:
% map_external_lbls(Code, Tree) --> map_external_lbls(Code, Tree, _).

% map_external_lbls([procedure(P)|Code], Tree, _) --> !,
% 	{fget(Tree, P, ProcLbls)}, % Get the set of local labels for proc. P.
% 	[procedure(P)],
% 	map_external_lbls(Code, Tree, ProcLbls).
% map_external_lbls([I|Code], Tree, ProcLbls) -->
% 	{map_external_lbls_i(I, M, ProcLbls)}, [M],
% 	map_external_lbls(Code, Tree, ProcLbls).
% map_external_lbls([], _, _) --> [].

% map_external_lbls_i(I, M, ProcLbls) :- map_branches(I, ILs, M, MLs), !,
% 	map_the_lbls(ILs, MLs, ProcLbls).
% map_external_lbls_i(I, I, _).

% map_the_lbls([NA|ILs], [Ext|MLs], ProcLbls) :- NA=(_/_),
% 	\+fget(ProcLbls, NA, _),
% 	!,
% 	Ext = e(NA),
% 	map_the_lbls(ILs, MLs, ProcLbls).
% map_the_lbls([L|ILs], [L|MLs], ProcLbls) :-
% 	map_the_lbls(ILs, MLs, ProcLbls).
% map_the_lbls([], [], _).

%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%

% Dynamic predicates:
% The existence of dynamic predicates in the source program must be handled
% carefully: calls to declared dynamic predicates are replaced by calls to
% '$ call_dynamic', definitions of declared dynamic predicates are created
% by '$ assertz'.  Also, some directives (declared in init_directive) are also
% executed at run-time.

% Pass an allowed directive to the run-time initialization:
% If any directive in D is not allowed, then nothing is passed to run-time.
handle_init(D) :- init_directives(D), !, translate(D, T), add_init(T).
handle_init(_).

init_directives(D) :- var(D), !.
init_directives((A,B)) :- !, init_directives(A), init_directives(B).
init_directives(D) :- init_directive(D).

% Clause C is to be executed during initialization:
add_init(C) :- assertz(init_clause(C)).

% Make sure dynamic predicate definitions are created during execution:
% Remove them from ptrees to be compiled inline.
% Also collect all dynamic predicates with defined clauses.
dynamic_ptrees([P|Ps], DPs) --> {dynamic_ptree(P, NA)}, !,
	[NA], dynamic_ptrees(Ps, DPs).
dynamic_ptrees([P|Ps], [P|DPs]) --> dynamic_ptrees(Ps, DPs).
dynamic_ptrees([], []) --> [].

dynamic_ptree(ptree(NA,Cls,_,_), NA) :-
	NA=N/A, functor(F, N, A), dyn_pred(F), !,
	add_pred(Cls).

add_pred([]).
add_pred([C|Cls]) :- add_init('$ assertz'(C)), add_pred(Cls).

% Make sure dynamic predicates that have no defined clauses are marked
% as dynamic at run-time, to avoid an 'unknown predicate' error.
dynamic_nodef(Ds) :-
	dyn_pred(D),
	functor(D, N, A),
	\+member(N/A, Ds),
	add_init('$ declare_dynamic'(N/A)),
	fail.
dynamic_nodef(_).

% Add initialization predicate to the ptrees:
% A single-clause predicate '$ init_(NaAr)' is added that does all run-time
% initialization, where NaAr (if it exists) is the name of the first predicate.
% If there are other clauses in the program, then the init clause is
% added as the last clause.  Hence, it is the first clause only if the program
% has no defined clauses.
init_ptrees(Ps, DPs, IPs) :- init_ptree(Ps, I), !, append(DPs, I, IPs).

init_ptree(Ps, I) :-
	( bagof(C, init_clause(C), Cls) -> true
	; Cls=[]
	),
	( first_name(Ps, NaAr) ->
	  genatom("$ init_", NaAr, Init)
	; Init = '$ init'
	),
	list_to_conj(Cls, Conj),
	cls_to_ptrees([(Init:-Conj)], I).

first_name([ptree(NaAr,_,_,_)|_], NaAr) :- !.
first_name([_|Ps], NaAr) :- first_name(Ps, NaAr).

%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%
