:- op( 700, xfx, ['\=']).
:- op( 500, yfx, [and,or,xor]).
:- op(1150,  fx, [(init_directive)]). % Same op declaration as 'dynamic'.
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
:- dynamic('$ module'/1).
:- dynamic('$ import'/1).
:- dynamic('$ dynamic'/1).
:- dynamic('$ export'/1).
default_option(write).		  % Write out the compiled code.
default_option(peep).		  % Do peephole optimization.
default_option(compile).          % Compile the input.
default_option(factor).           % Do factoring source transformation.
default_option(select_limit(1)).  % Depth limit on argument selection.
default_option(include_limit(8)). % Nesting limit for file inclusion.
default_option(analyze_uninit_reg).  % Analyze may generate uninit_reg modes.
default_option(protect_builtins). % Don't allow recompilation of builtins.
default_option(arithmetic_error_check). % 24.9
default_option(float). % Enable floating point support
select_limit(L) :- compile_option(select_limit(M)), !, L=M. 
select_limit(L) :- default_option(select_limit(M)), !, L=M.
arith_error_check :- compile_option(arithmetic_error_check), !.
float		:- compile_option(float), !.
pipe :- prompt(_, ''), print_version, read_expand(Cl), pipe_loop(Cl),
	cstats(done).
cstats(_).
pipe_loop(end_of_file) :-
	pop_incl_stack(F), !, seen, see(F),
	read_expand(Cl), pipe_loop(Cl).
pipe_loop(end_of_file) :- !.
pipe_loop(Cl) :- pipe_loop_one(Cl, NextCl), asserta(save_clause(NextCl)), fail.
pipe_loop(_) :- retract(save_clause(NextCl)), pipe_loop(NextCl).
pipe_loop_one(Cl, NextCl) :-
	collect_clauses(Cl, NextCl, Cls),
	internal_comp(Cls), !.
collect_clauses(end_of_file, NextCl, Cls) :-
	pop_incl_stack(F), !, seen, see(F),
	read_expand(Cl),
	collect_clauses(Cl, NextCl, Cls).
collect_clauses(end_of_file, end_of_file, []) :- !.
collect_clauses(Cl, NextCl, Cls) :-
	one_step(Cl, MidCl, Cls, Mid),
	collect_clauses(MidCl, NextCl, Mid).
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
read_clauses(NaAr, NextCl, Cls, Link) :-
        read_expand(Clause),
	getname(Clause, NA),
        (NA=NaAr
	-> Cls=[Clause|Rest],
           read_clauses(NaAr, NextCl, Rest, Link)
	;  Cls=Link,
           NextCl=Clause
	), !.
read_expand(Clause) :- read(Cl), expand_term(Cl, Clause).
getname(Clause, Name/Arity) :-
	split(Clause, Head, _),
	functor(Head, Name, Arity), !.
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
handle_dir(     op, [A,B,C]) :- op(A,B,C).
handle_dir(prolog_flag, [F,A,B]) :-
	(F=character_escapes
	-> copy_term([A,B], [C,D]), % 24.9
	   prolog_flag(F,C,D)
	;  true
	).
handle_dir((dynamic),   [L]) :- check_spec_list(L), dynamic_list(L).
handle_dir((init_directive), [L]) :- check_spec_list(L), init_dir_list(L).
handle_dir(          o,   L) :- cox_list(L).
handle_dir(         no,   L) :- nox_list(L).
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
after_collect((A,B)) :- !, after_collect(A), after_collect(B).
after_collect(D) :-
	nonvar(D), D=..[DN|DA],
	after_collect(DN, DA).
after_collect(    options,  []).
after_collect(     option,   L) :- \+ do_it_now(L).
after_collect(  notoption,   L) :- \+ do_it_now(L).
do_it_now(L)   :- now_list(NL), member(X, NL), member(X, L).
do_it_now([L]) :- now_list(NL), member(X, NL), member(X, L).
now_list([arithmetic_error_check,stats(_),analyze,analyze_uninit_reg,
	  compile,comment,uni,float,factor,test,test_unify,test_arith,
	  test_typecheck,unravel(_),
	  protect_builtins
	  ]).
print_version :- nl, print_copyright, print_date, nl.
print_copyright :- copyright(_,C), w('% '), wn(C), fail.
print_copyright.
print_date :- compiler_version(V), !, w('% Creation date '), wn(V).
print_date.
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
    nl.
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
internal_comp(RawCls) :- internal_comp(write, RawCls, _).
internal_comp(RawCls, Code) :- internal_comp(nowrite, RawCls, Code).
internal_comp(WFlag, RawCls, Code) :- % cons(RawCls), !,
	cont_cls(RawCls, Cls),
	cls_to_ptrees(Cls, Ptrees),
	dynamic_ptrees(Ptrees, DPtrees, Ds, []),  % Handle defs of dyn. preds.
	dynamic_nodef(Ds),  % Handle dyn. preds that have no defined clauses.
	init_ptrees(Ptrees, DPtrees, IPtrees), % Insert initialization pred.
	comp_steps(WFlag, IPtrees, Code).
comp_steps(WFlag) -->
	transform_cut_ptrees,
	factor_ptrees,
	ptrees_to_strees,
	flatten_strees,
	{cstats('before analyze_strees')},
	analyze_strees,
	{cstats('before compile_strees')},
	compile_strees(WFlag),
	!.
compile_strees(WFlag, Ss, Code) :-
	compile_strees(Ss, peep, return, header, WFlag, Code, []).
compile_strees([], _PF, _RF, _HF, _WF) --> !.
compile_strees([S|Ss], PF, RF, HF, WF) --> {S=stree(NaAr,_,_,_,_,_,_)}, !,
	{compile_comment(NaAr)},
	{cstats(NaAr)},
	{init_gensym},
	compile_stree_gc(S, PF, RF, HF, WF), 
	compile_strees(Ss, PF, RF, HF, WF).
compile_strees([(:-D)|Ss], PF, RF, HF, WF) --> !,
	{handle_dir(D)},
	compile_strees(Ss, PF, RF, HF, WF).
:- dynamic(save_stree/1). 
compile_stree_gc(S, PF, RF, HF, WF, _, _) :-
	compile_stree(S, PF, RF, HF, WF, Code, Link),
	asserta(save_stree(compile_stree(S, PF, RF, HF, WF, Code, Link))),
	fail.
compile_stree_gc(S, PF, RF, HF, WF, Code, Link) :-
	retract(save_stree(compile_stree(S, PF, RF, HF, WF, Code, Link))).
compile_comment(NaAr) :- compile_option(compile), !,
	nl, comment(['Compiling ',NaAr,' ...']).
compile_comment(_).
 
compile_stree(Stree, PFlag, RFlag, HFlag, WFlag, Code, Link) :-
	compile_stree(Stree, PFlag, RFlag, HFlag, C),
	(WFlag = write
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
	trim_stree(Stree, TrimStree),
	select_stree(TrimStree, SelStree, BList),
	SelStree = stree(NaAr,(Head:-Disj),Mode,_,DList,_,_),
	segment_disj(Head, Disj, SegDisj, Mode, BodyList, BList),
	selection_disj(Head, SegDisj, Mode, SelDisj),
	proc_header(HFlag, NaAr, UnoptCode, C1),
	proc_code(Head, SelDisj, Mode, DList, RFlag, C1, C2),
	clause_code_list(BodyList, DList, C2, C3),
	end_label(RFlag, C3, []),
	peephole(NaAr, UnoptCode, Code, PFlag),
	!.
compile_stree(_, _, _, _, []).
calc_select_depth(stree(_,_,_,_,_,SD,_)) :-
	var(SD), !,
        select_limit(SD).
calc_select_depth(stree(_,_,_,_,_,SD,_)) :-
	nonvar(SD).
builtin_recompile_error(stree(N/A,_,_,_,_,_,_)) :-
	compile_option(protect_builtins),
	functor(G, N, A),
	builtin(G),
	!,
	warning(['The predicate ',N/A,' is a builtin.  It is not compiled.']),
	fail.
builtin_recompile_error(_).
trim_stree(stree(NA,HD,M,OH,DL,SD,AR),stree(NA,HD,TM,OH,DL,SD,AR)) :-
	trim_mode(M,TM).
proc_header(noheader,      _) --> !.
proc_header(header,    Na/Ar) --> [procedure(Na/Ar),entry(Na/Ar,Ar)].
end_label(return)    --> [return].
end_label(jump(Lbl)) --> [label(Lbl)].
select_stree(Stree, SelStree, BodyList) :-
        Stree = stree(Na/Ar, (H:-Disj), (H:-F), _OH, DL, SD, AR),
	SD>0,                      % Select only if depth limit not reached
        Ar>0,                      % Select only if arity>0
	length_disj(Disj, N), N>1, % Select only if >1 clauses
        segment_all_disj(Disj, H, F, TestDisj, BodyList, GoodVars),
	not_nonvar(GoodVars, F, NotNV, NV),
	select_limit(SL),
	( NV<SL
	; arg(1, H, A1), inv(A1, NotNV)
	),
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
select_stree(Stree, Stree, []).
not_nonvar(GoodVars, Form, NotNV, NV) :-
	not_nonvar(GoodVars, Form, NotNV, 0, NV).
not_nonvar([], _, [], N, N).
not_nonvar([X|Vars], Form, NotNV, I, N) :- implies(Form, nonvar(X)), !,
	I1 is I+1,
	not_nonvar(Vars, Form, NotNV, I1, N).
not_nonvar([X|Vars], Form, [X|NotNV], I, N) :-
	not_nonvar(Vars, Form, NotNV, I, N).
range_option(L, I, H) :- range(L, I, H).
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
add_mode_option(mode(true)) :- !.
add_mode_option(mode((H:-F))) :- check_non_builtin(H), !,
	my_retractall(mode_option(H,_,_,_,_)),
	make_req_bef(F, Req, Bef),
	keep_uninit(H, Req, KReq),
	asserta(mode_option(H,KReq,Bef,true,n)).
add_mode_option(mode(_)).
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
clr_mode :- my_retractall(mode_option(_,_,_,_,_)).
check_non_builtin(Head) :-
	nonvar(Head),
	functor(Head, N, A),
	check_nb(Head,
		 ['Attempt to give modes for builtin ',N/A,' is ignored.']).
check_nb(_, _) :- \+compile_option(protect_builtins), !.
check_nb(Head, L) :- builtin(Head), !, warning(L), fail.
check_nb(_, _).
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
ox(Option) :- ox(Option, _).
ox(Option, true) :-
	compile_option(Option), !.
ox(Option, false) :-
	\+compile_option(Option),
	asserta(compile_option(Option)).
nox(Option) :- nox(Option, _).
nox(Option, true) :-
	copy_term(Option, Op), % 24.9
	compile_option(Op), !,
	my_retractall(compile_option(Option)).
nox(Option, false) :-
	\+compile_option(Option).
nox_list([]) :- !.
nox_list([Opt|Opts]) :- !, nox_list(Opt), nox_list(Opts).
nox_list(Opt) :- \+list(Opt), !, nox(Opt).
my_retractall(C) :-
	retractall(C).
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
pox(Opts) :- setof(Opt, compile_option(Opt), Opts).
set_default_options :-
	my_retractall(compile_option(_)),
	my_retractall(mode_option(_,_,_,_,_)),
	my_retractall(modal_entry(_,_)),
	default_option(X),
	asserta(compile_option(X)),
	fail.
set_default_options.
add_macro_def(macro((H:-B))) :- check_macro_def(H), !,
	my_retractall(macro(H,_,_,_,_,_)),
	conjlist(B, BL, []),
	remove_double_indirect(H, NewH, NewBL, BL),
	varset(NewBL, Vars),
	difflist(NewBL, Code, Link),
	macro_varlist(NewBL, Varlist, Varlink),
	asserta(macro(NewH,Code,Link,Varlist,Varlink,Vars)).
add_macro_def(macro(_)).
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
diffbag([], _, []).
diffbag([X|B1], B2, B) :- memberv(X, B2), !, diffbag(B1, B2, B).
diffbag([X|B1], B2, [X|B]) :- diffbag(B1, B2, B).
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
handle_init(D) :- init_directives(D), !, translate(D, T), add_init(T).
handle_init(_).
init_directives(D) :- var(D), !.
init_directives((A,B)) :- !, init_directives(A), init_directives(B).
init_directives(D) :- init_directive(D).
add_init(C) :- assertz(init_clause(C)).
dynamic_ptrees([P|Ps], DPs) --> {dynamic_ptree(P, NA)}, !,
	[NA], dynamic_ptrees(Ps, DPs).
dynamic_ptrees([P|Ps], [P|DPs]) --> dynamic_ptrees(Ps, DPs).
dynamic_ptrees([], []) --> [].
dynamic_ptree(ptree(NA,Cls,_,_), NA) :-
	NA=N/A, functor(F, N, A), dyn_pred(F), !,
	add_pred(Cls).
add_pred([]).
add_pred([C|Cls]) :- add_init('$ assertz'(C)), add_pred(Cls).
dynamic_nodef(Ds) :-
	dyn_pred(D),
	functor(D, N, A),
	\+member(N/A, Ds),
	add_init('$ declare_dynamic'(N/A)),
	fail.
dynamic_nodef(_).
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
