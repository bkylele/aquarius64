copyright(1,'Aquarius Prolog compiler').
copyright(2,'Copyright (C) 1989-92 Peter Van Roy').
copyright(3,'All rights reserved.').
compiler_version('Wed Aug 12 19:31:38 PDT 1992').
default_option(write).
default_option(peep).
default_option(compile).
default_option(factor).
default_option(select_limit(1)).
default_option(include_limit(8)).
default_option(analyze_uninit_reg).
default_option(protect_builtins).
default_option(arithmetic_error_check).
default_option(float).
select_limit(A) :-
        compile_option(select_limit(B)),
        !,
        A=B.
select_limit(A) :-
        default_option(select_limit(B)),
        !,
        A=B.
arith_error_check :-
        compile_option(arithmetic_error_check),
        !.
float :-
        compile_option(float),
        !.
pipe :-
        prompt(A,''),
        print_version,
        read_expand(B),
        pipe_loop(B),
        cstats(done).
cstats(A).
pipe_loop(end_of_file) :-
        pop_incl_stack(A),
        !,
        seen,
        see(A),
        read_expand(B),
        pipe_loop(B).
pipe_loop(end_of_file) :- !.
pipe_loop(A) :-
        pipe_loop_one(A,B),
        asserta(save_clause(B)),
        fail.
pipe_loop(A) :-
        retract(save_clause(B)),
        pipe_loop(B).
pipe_loop_one(A,B) :-
        collect_clauses(A,B,C),
        internal_comp(C),
        !.
collect_clauses(end_of_file,A,B) :-
        pop_incl_stack(C),
        !,
        seen,
        see(C),
        read_expand(D),
        collect_clauses(D,A,B).
collect_clauses(end_of_file,end_of_file,[]) :- !.
collect_clauses(A,B,C) :-
        one_step(A,D,C,E),
        collect_clauses(D,B,E).
one_step((:-A),B,[(:-A)|C],C) :-
        nonvar(A),
        after_collect(A),
        !,
        handle_init(A),
        read_expand(B).
one_step((:-A),B,C,C) :- !,
        handle_dir(A),
        handle_init(A),
        read_expand(B).
one_step(A,B,[A|C],D) :-
        getname(A,E),
        read_clauses(E,B,C,D).
read_clauses(A,B,C,D) :-
        read_expand(E),
        getname(E,F),
        ((   F=A ->
            C=[E|G],
            read_clauses(A,B,G,D)
        ;   C=D,
            B=E
        )),
        !.
read_expand(A) :-
        read(B),
        expand_term(B,A).
getname(A,B/C) :-
        split(A,D,E),
        functor(D,B,C),
        !.
handle_dir(A) :-
        var(A),
        !,
        warning('Variable directive ignored').
handle_dir((A ',' B)) :- !,
        handle_dir(A),
        handle_dir(B).
handle_dir(A) :-
        add_mode_option(A),
        !.
handle_dir(A) :-
        add_entry_option(A),
        !.
handle_dir(A) :-
        add_modal_entry(A),
        !.
handle_dir(A) :-
        add_macro_def(A),
        !.
handle_dir(A) :-
        A=..[B|C],
        handle_dir(B,C),
        !.
handle_dir(A) :-
        \+ (init_directive A),
        !,
        warning(['Non-existent directive ''',A,''' ignored']).
handle_dir(A) :-
        (init_directive A),
        !.
handle_dir(version,[]) :-
        print_version.
handle_dir(help,[]) :-
        print_help.
handle_dir(helpoptions,[]) :-
        print_helpoptions.
handle_dir(options,[]) :-
        po.
handle_dir(option,A) :-
        cox_list(A).
handle_dir(notoption,A) :-
        nox_list(A).
handle_dir(include,[A]) :-
        atom(A),
        seeing(B),
        push_incl_stack(B),
        see(A).
handle_dir(consult,[A]) :-
        atom(A),
        seeing(B),
        push_incl_stack(B),
        see(A).
handle_dir(compile,[A]) :-
        atom(A),
        seeing(B),
        push_incl_stack(B),
        see(A).
handle_dir(op,[A,B,C]) :-
        op(A,B,C).
handle_dir(prolog_flag,[A,B,C]) :-
        (   A=character_escapes ->
            copy_term([B,C],[D,E]),
            prolog_flag(A,D,E)
        ;   true
        ).
handle_dir((dynamic),[A]) :-
        check_spec_list(A),
        dynamic_list(A).
handle_dir((init_directive),[A]) :-
        check_spec_list(A),
        init_dir_list(A).
handle_dir(o,A) :-
        cox_list(A).
handle_dir(no,A) :-
        nox_list(A).
handle_dir('$ module',[A]) :-
        asserta('$ module'(A)).
handle_dir('$ import',[A]) :-
        asserta('$ import'(A)).
handle_dir('$ dynamic',[A]) :-
        asserta('$ dynamic'(A)).
handle_dir('$ export',[A]) :-
        asserta('$ export'(A)).
check_spec_list((A ',' B)) :-
        check_spec_list(A),
        check_spec_list(B).
check_spec_list(A/B) :-
        atom(A),
        integer(B),
        B>=0.
dynamic_list((A ',' B)) :-
        dynamic_list(A),
        dynamic_list(B).
dynamic_list(A/B) :-
        functor(C,A,B),
        assert(dyn_pred(C)).
init_dir_list((A ',' B)) :-
        init_dir_list(A),
        init_dir_list(B).
init_dir_list(A/B) :-
        functor(C,A,B),
        assert((init_directive C)).
after_collect((A ',' B)) :- !,
        after_collect(A),
        after_collect(B).
after_collect(A) :-
        nonvar(A),
        A=..[B|C],
        after_collect(B,C).
after_collect(options,[]).
after_collect(option,A) :-
        \+do_it_now(A).
after_collect(notoption,A) :-
        \+do_it_now(A).
do_it_now(A) :-
        now_list(B),
        member(C,B),
        member(C,A).
do_it_now([A]) :-
        now_list(B),
        member(C,B),
        member(C,A).
now_list([arithmetic_error_check,stats(A),analyze,analyze_uninit_reg,compile,comment,uni,float,factor,test,test_unify,test_arith,test_typecheck,unravel(B),protect_builtins]).
print_version :-
        nl,
        print_copyright,
        print_date,
        nl.
print_copyright :-
        copyright(A,B),
        w('% '),
        wn(B),
        fail.
print_copyright.
print_date :-
        compiler_version(A),
        !,
        w('% Creation date '),
        wn(A).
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
push_incl_stack(A) :-
        include_stack(B),
        my_retractall(include_stack(C)),
        D=[A|B],
        asserta(include_stack(D)),
        ((   length(D,E),
            compile_option(include_limit(F)),
            E>F ->
            warning(['The inclusion stack ',D,nl,'has exceeded the limit of ',F,' nested includes.'])
        ;   true
        )).
pop_incl_stack(A) :-
        include_stack([A|B]),
        my_retractall(include_stack(C)),
        asserta(include_stack(B)).
include_stack([]).
internal_comp(A) :-
        internal_comp(write,A,B).
internal_comp(A,B) :-
        internal_comp(nowrite,A,B).
internal_comp(A,B,C) :-
        cont_cls(B,D),
        cls_to_ptrees(D,E),
        dynamic_ptrees(E,F,G,[]),
        dynamic_nodef(G),
        init_ptrees(E,F,H),
        comp_steps(A,H,C).
comp_steps(A,B,C) :-
        transform_cut_ptrees(B,D),
        factor_ptrees(D,E),
        ptrees_to_strees(E,F),
        flatten_strees(F,G),
        cstats('before analyze_strees'),
        analyze_strees(G,H),
        cstats('before compile_strees'),
        compile_strees(A,H,C),
        !.
compile_strees(A,B,C) :-
        compile_strees(B,peep,return,header,A,C,[]).
compile_strees([],A,B,C,D,E,F) :- !,
        F=E.
compile_strees([A|B],C,D,E,F,G,H) :-
        A=stree(I,J,K,L,M,N,O),
        !,
        compile_comment(I),
        cstats(I),
        init_gensym,
        compile_stree_gc(A,C,D,E,F,G,P),
        compile_strees(B,C,D,E,F,P,H).
compile_strees([(:-A)|B],C,D,E,F,G,H) :- !,
        handle_dir(A),
        compile_strees(B,C,D,E,F,G,H).
compile_stree_gc(A,B,C,D,E,F,G) :-
        compile_stree(A,B,C,D,E,H,I),
        asserta(save_stree(compile_stree(A,B,C,D,E,H,I))),
        fail.
compile_stree_gc(A,B,C,D,E,F,G) :-
        retract(save_stree(compile_stree(A,B,C,D,E,F,G))).
compile_comment(A) :-
        compile_option(compile),
        !,
        nl,
        comment(['Compiling ',A,' ...']).
compile_comment(A).
compile_stree(A,B,C,D,E,F,G) :-
        compile_stree(A,B,C,D,H),
        ((   E=write ->
            write_code(H),
            F=G
        ;   difflist(H,F,G)
        )).
compile_stree(A,B,C,D,E,F) :-
        compile_stree(A,B,C,D,G),
        difflist(G,E,F).
compile_stree(A,B,C,D,E) :-
        compile_option(compile),
        builtin_recompile_error(A),
        !,
        calc_select_depth(A),
        trim_stree(A,F),
        select_stree(F,G,H),
        G=stree(I,(J:-K),L,M,N,O,P),
        segment_disj(J,K,Q,L,R,H),
        selection_disj(J,Q,L,S),
        proc_header(D,I,T,U),
        proc_code(J,S,L,N,C,U,V),
        clause_code_list(R,N,V,W),
        end_label(C,W,[]),
        peephole(I,T,E,B),
        !.
compile_stree(A,B,C,D,[]).
calc_select_depth(stree(A,B,C,D,E,F,G)) :-
        var(F),
        !,
        select_limit(F).
calc_select_depth(stree(A,B,C,D,E,F,G)) :-
        nonvar(F).
builtin_recompile_error(stree(A/B,C,D,E,F,G,H)) :-
        compile_option(protect_builtins),
        functor(I,A,B),
        builtin(I),
        !,
        warning(['The predicate ',A/B,' is a builtin.  It is not compiled.']),
        fail.
builtin_recompile_error(A).
trim_stree(stree(A,B,C,D,E,F,G),stree(A,B,H,D,E,F,G)) :-
        trim_mode(C,H).
proc_header(noheader,A,B,C) :- !,
        C=B.
proc_header(header,A/B,C,D) :-
        'C'(C,procedure(A/B),E),
        'C'(E,entry(A/B,B),D).
end_label(return,A,B) :-
        'C'(A,return,B).
end_label(jump(A),B,C) :-
        'C'(B,label(A),C).
select_stree(A,B,C) :-
        A=stree(D/E,(F:-G),(F:-H),I,J,K,L),
        K>0,
        E>0,
        length_disj(G,M),
        M>1,
        segment_all_disj(G,F,H,N,C,O),
        not_nonvar(O,H,P,Q),
        select_limit(R),
        ((   Q<R
        ;   arg(1,F,S),
            inv(S,P)
        )),
        range_option(1,T,E),
        arg(T,F,U),
        memberv(U,P),
        !,
        comment(['Doing selection on argument ',T,' of ',D/E]),
        asserta(select_option(F,T)),
        subsume(var(U),N,V),
        standard_disj(V,W),
        subsume(nonvar(U),N,X),
        standard_disj(X,Y),
        new_head([36,118,95],F,[],Z),
        functor(Z,A1,B1),
        new_head([36,110,118,95],F,[],C1),
        functor(C1,D1,E1),
        F1 is K-1,
        after(var(U),G1),
        after(nonvar(U),H1),
        combine_formula(G1,H,I1),
        combine_formula(H1,H,J1),
        K1=stree(A1/B1,(Z:-W),(Z:-I1),[],J,F1,L),
        L1=stree(D1/E1,(C1:-Y),(C1:-J1),[],J,F1,L),
        add_mode_option(F,Z,true,G1,yes),
        add_mode_option(F,C1,true,H1,yes),
        standard_disj((var(U)',' Z;nonvar(U)',' C1),M1),
        B=stree(D/E,(F:-M1),(F:-H),[],[K1,L1|J],K,L),
        !.
select_stree(A,A,[]).
not_nonvar(A,B,C,D) :-
        not_nonvar(A,B,C,0,D).
not_nonvar([],A,[],B,B).
not_nonvar([A|B],C,D,E,F) :-
        implies(C,nonvar(A)),
        !,
        G is E+1,
        not_nonvar(B,C,D,G,F).
not_nonvar([A|B],C,[A|D],E,F) :-
        not_nonvar(B,C,D,E,F).
range_option(A,B,C) :-
        range(A,B,C).
add_modal_entry(modal_entry(A,B)) :-
        check_modal_entry(A,B),
        !,
        my_retractall(modal_entry(A,C)),
        asserta(modal_entry(A,B)).
add_modal_entry(modal_entry(A,B)).
clr_modal_entry :-
        my_retractall(modal_entry(A,B)).
check_modal_entry(A,B) :-
        nonvar(A),
        nonvar(B),
        check_tree_entry(B),
        !.
check_modal_entry(A,B) :-
        error(['Modal entry ',A,' has incorrect syntax.']),
        fail.
check_tree_entry(entry(A)) :-
        nonvar(A).
check_tree_entry(mode(A,B,C)) :-
        nonvar(A),
        nonvar(B),
        nonvar(C),
        check_tree_entry(B),
        check_tree_entry(C).
add_entry_option(entry(A,B,C,D,E)) :-
        add_mode_option(mode(A,B,C,D,E)),
        nox(entry(A,F)),
        translate((B ',' C),G),
        flat_conj(G,H),
        logical_simplify(H,I),
        asserta(compile_option(entry(A,I))).
add_entry_option(entry((A:-B))) :-
        add_mode_option((mode (A:-B))),
        nox(entry(A,C)),
        translate(B,D),
        flat_conj(D,E),
        logical_simplify(E,F),
        asserta(compile_option(entry(A,F))).
add_entry_option(entry(A/B)) :-
        atom(A),
        nonnegative(B),
        functor(C,A,B),
        add_mode_option((mode (C:-true))),
        nox(entry(C,D)),
        asserta(compile_option(entry(C,true))).
clr_entry :-
        my_retractall(compile_option(entry(A,B))).
add_mode_option((mode true)) :- !.
add_mode_option((mode (A:-B))) :-
        check_non_builtin(A),
        !,
        my_retractall(mode_option(A,C,D,E,F)),
        make_req_bef(B,G,H),
        keep_uninit(A,G,I),
        asserta(mode_option(A,I,H,true,n)).
add_mode_option((mode A)).
add_mode_option(analyze_mode(A,B,C,D)) :-
        check_non_builtin(A),
        !,
        survive(A,E),
        my_retractall(mode_option(A,F,G,H,I)),
        keep_uninit(A,B,J),
        keep_uninit(A,C,K),
        translate(J,L),
        flat_conj(L,M),
        logical_simplify(M,N),
        translate(K,O),
        flat_conj(O,P),
        logical_simplify(P,Q),
        translate(D,R),
        flat_conj(R,S),
        logical_simplify(S,T),
        asserta(mode_option(A,N,Q,T,E)).
add_mode_option(analyze_mode(A,B,C,D)).
add_mode_option(dummy_mode(A,B,C)) :-
        check_non_builtin(A),
        !,
        survive(A,D),
        after(A,E),
        my_retractall(mode_option(A,F,G,H,I)),
        keep_uninit(A,B,J),
        split_deref(J,K,L),
        keep_uninit(A,C,M),
        translate(L,N),
        flat_conj(N,O),
        logical_simplify(O,P),
        translate((K ',' M),Q),
        flat_conj(Q,R),
        logical_simplify(R,S),
        asserta(mode_option(A,P,S,E,D)).
add_mode_option(dummy_mode(A,B,C)).
add_mode_option(mode(A,B,C,D,E)) :-
        check_non_builtin(A),
        !,
        my_retractall(mode_option(A,F,G,H,I)),
        check_req_bef(B,C,J,K,A),
        keep_uninit(A,J,L),
        translate(L,M),
        logical_simplify(M,N),
        keep_uninit(A,K,O),
        translate(O,P),
        logical_simplify(P,Q),
        translate(D,R),
        logical_simplify(R,S),
        asserta(mode_option(A,N,Q,S,E)).
add_mode_option(mode(A,B,C,D,E)).
check_req_bef(A,B,C,D,E) :-
        split_uninit_deref(A,C,F),
        squeeze_conj(F,G),
        warning_req(G,E),
        squeeze_conj((G ',' B),D).
warning_req(true,A) :- !.
warning_req(A,B) :-
        functor(B,C,D),
        warning(['Illegal Require modes converted to Before in ',C/D,'.',nl,'Require modes can only be uninit(X), uninit_reg(X) or deref(X).']).
add_mode_option(A,B,C,D,E) :-
        mode_option(A,F,G,H,I),
        !,
        split_deref(F,J,K),
        split_deref(C,L,M),
        flat_conj((M ',' K),N),
        flat_conj((L ',' J ',' D ',' G),O),
        make_after(E,H,P),
        add_mode_option(mode(B,N,O,P,I)).
add_mode_option(A,B,C,D,E) :-
        split_deref(C,F,G),
        flat_conj((F ',' D),H),
        add_mode_option(mode(B,G,H,true,n)).
make_after(yes,A,A).
make_after(no,A,true).
make_req_bef(A,B,C) :-
        translate(A,D),
        flat_conj(D,E),
        split_uninit_deref(E,F,G),
        logical_simplify(F,B),
        logical_simplify(G,C).
clr_mode :-
        my_retractall(mode_option(A,B,C,D,E)).
check_non_builtin(A) :-
        nonvar(A),
        functor(A,B,C),
        check_nb(A,['Attempt to give modes for builtin ',B/C,' is ignored.']).
check_nb(A,B) :-
        \+compile_option(protect_builtins),
        !.
check_nb(A,B) :-
        builtin(A),
        !,
        warning(B),
        fail.
check_nb(A,B).
o(A) :-
        nonvar(A),
        cox(A,B),
        po,
        !.
no(A) :-
        nonvar(A),
        nox(A,B),
        po,
        !.
co(A) :-
        nonvar(A),
        cox(A,true),
        po,
        !.
po :-
        pox(A),
        write('% Options = '),
        write(A),
        nl,
        pmodes,
        !.
pmodes :-
        mode_option(A,B,C,D,E),
        w('% '),
        q_inst_writeq(mode(A,B,C,D,E)),
        nl,
        fail.
pmodes :-
        modal_entry(A,B),
        w('% '),
        q_inst_writeq(modal_entry(A,B)),
        nl,
        fail.
pmodes.
ox(A) :-
        ox(A,B).
ox(A,true) :-
        compile_option(A),
        !.
ox(A,false) :-
        \+compile_option(A),
        asserta(compile_option(A)).
nox(A) :-
        nox(A,B).
nox(A,true) :-
        copy_term(A,B),
        compile_option(B),
        !,
        my_retractall(compile_option(A)).
nox(A,false) :-
        \+compile_option(A).
nox_list([]) :- !.
nox_list([A|B]) :- !,
        nox_list(A),
        nox_list(B).
nox_list(A) :-
        \+list(A),
        !,
        nox(A).
my_retractall(A) :-
        retractall(A).
cox(A) :-
        cox(A,true).
cox(A,true) :-
        atomic(A),
        compile_option(A),
        !.
cox(A,B) :-
        functor(A,C,D),
        functor(E,C,D),
        nox(E,B),
        !,
        ox(A,F).
cox(A,B) :-
        ox(A).
cox_list([]) :- !.
cox_list([A|B]) :- !,
        cox_list(A),
        cox_list(B).
cox_list(A) :-
        \+list(A),
        !,
        cox(A).
pox(A) :-
        setof(B,compile_option(B),A).
set_default_options :-
        my_retractall(compile_option(A)),
        my_retractall(mode_option(B,C,D,E,F)),
        my_retractall(modal_entry(G,H)),
        default_option(I),
        asserta(compile_option(I)),
        fail.
set_default_options.
add_macro_def(macro((A:-B))) :-
        check_macro_def(A),
        !,
        my_retractall(macro(A,C,D,E,F,G)),
        conjlist(B,H,[]),
        remove_double_indirect(A,I,J,H),
        varset(J,K),
        difflist(J,L,M),
        macro_varlist(J,N,O),
        asserta(macro(I,L,M,N,O,K)).
add_macro_def(macro(A)).
remove_double_indirect(A,B,C,D) :-
        functor(A,E,F),
        functor(B,E,F),
        require(A,G),
        uninit_set_type(reg,G,H),
        match_heads(1,F,A,B,H,C,D).
match_heads(A,B,C,D,E,F,G) :-
        (A>B,
        !),
        G=F.
match_heads(A,B,C,D,E,F,G) :-
        A=<B,
        arg(A,C,H),
        inv(H,E),
        !,
        arg(A,D,H),
        I is A+1,
        match_heads(I,B,C,D,E,F,G).
match_heads(A,B,C,D,E,F,G) :-
        A=<B,
        arg(A,D,H),
        arg(A,C,I),
        'C'(F,move(H,I),J),
        K is A+1,
        match_heads(K,B,C,D,E,J,G).
check_macro_def(A) :-
        nonvar(A),
        functor(A,B,C),
        check_nb(A,['Attempt to give macro definition for builtin ',B/C,' is ignored.']).
macro_varlist([move(A,B)|C],D,E) :-
        (var(A),
        var(B)),
        !,
        ('C'(D,pref,F),
        'C'(F,A,G),
        'C'(G,B,H)),
        macro_varlist(C,H,E).
macro_varlist([label(A)|B],C,D) :- !,
        macro_varlist(B,C,D).
macro_varlist([A|B],C,D) :-
        branch(A,E),
        !,
        varbag(A,F),
        diffbag(F,E,G),
        difflist(G,C,H),
        macro_varlist(B,H,D).
macro_varlist([A|B],C,D) :-
        varbag(A,C,E),
        macro_varlist(B,E,D).
macro_varlist([],A,B) :-
        B=A.
diffbag([],A,[]).
diffbag([A|B],C,D) :-
        memberv(A,C),
        !,
        diffbag(B,C,D).
diffbag([A|B],C,[A|D]) :-
        diffbag(B,C,D).
lbl_sets(A,B) :-
        lbl_sets(A,B,C).
lbl_sets([procedure(A)|B],C,D) :- !,
        seal(D),
        get(C,A,E),
        get(E,A,dummy),
        lbl_sets(B,C,E).
lbl_sets([label(A)|B],C,D) :-
        A=E/F,
        !,
        get(D,A,dummy),
        lbl_sets(B,C,D).
lbl_sets([A|B],C,D) :-
        lbl_sets(B,C,D).
lbl_sets([],A,B) :-
        seal(A),
        seal(B).
handle_init(A) :-
        init_directives(A),
        !,
        translate(A,B),
        add_init(B).
handle_init(A).
init_directives(A) :-
        var(A),
        !.
init_directives((A ',' B)) :- !,
        init_directives(A),
        init_directives(B).
init_directives(A) :-
        init_directive A.
add_init(A) :-
        assertz(init_clause(A)).
dynamic_ptrees([A|B],C,D,E) :-
        dynamic_ptree(A,F),
        !,
        'C'(D,F,G),
        dynamic_ptrees(B,C,G,E).
dynamic_ptrees([A|B],[A|C],D,E) :-
        dynamic_ptrees(B,C,D,E).
dynamic_ptrees([],[],A,B) :-
        B=A.
dynamic_ptree(ptree(A,B,C,D),A) :-
        A=E/F,
        functor(G,E,F),
        dyn_pred(G),
        !,
        add_pred(B).
add_pred([]).
add_pred([A|B]) :-
        add_init('$ assertz'(A)),
        add_pred(B).
dynamic_nodef(A) :-
        dyn_pred(B),
        functor(B,C,D),
        \+member(C/D,A),
        add_init('$ declare_dynamic'(C/D)),
        fail.
dynamic_nodef(A).
init_ptrees(A,B,C) :-
        init_ptree(A,D),
        !,
        append(B,D,C).
init_ptree(A,B) :-
        ((   bagof(C,init_clause(C),D) ->
            true
        ;   D=[]
        )),
        ((   first_name(A,E) ->
            genatom([36,32,105,110,105,116,95],E,F)
        ;   F='$ init'
        )),
        list_to_conj(D,G),
        cls_to_ptrees([(F:-G)],B).
first_name([ptree(A,B,C,D)|E],A) :- !.
first_name([A|B],C) :-
        first_name(B,C).
max_int(32767).
min_int(-32768).
split(A,B,C) :-
        (   A= (B:-C) ->
            true
        ;   A=B,
            C=true
        ).
directive((:-A)).
pt_functor(ptree(A,B,C,D,E,F),A).
pt_head(ptree(A,B,C,D,E,F),B).
pt_clauses(ptree(A,B,C,D,E,F),C).
stree(stree(A,B,C,D,E,F,G,H)).
st_functor(stree(A,B,C,D,E,F,G,H),A).
st_head(stree(A,B,C,D,E,F,G,H),B).
st_disj(stree(A,B,C,D,E,F,G,H),C).
st_entry(stree(A,B,C,D,E,F,G,H),D).
st_exit(stree(A,B,C,D,E,F,G,H),E).
st_heads(stree(A,B,C,D,E,F,G,H),F).
st_dummy(stree(A,B,C,D,E,F,G,H),G).
st_sdepth(stree(A,B,C,D,E,F,G,H),H).
find_arg(A,B,C) :-
        functor(B,D,E),
        find_arg(1,E,A,B,C).
find_arg(A,B,C,D,E) :-
        A=<B,
        arg(A,D,F),
        F==E,
        !,
        C=A.
find_arg(A,B,C,D,E) :-
        A=<B,
        arg(A,D,F),
        F\==E,
        !,
        G is A+1,
        find_arg(G,B,C,D,E).
outfilename(A,B,C) :-
        name(A,D),
        ((   append(E,[46],F,D) ->
            append(E,[46],B,G)
        ;   append(D,[46],B,G)
        )),
        name(C,G).
newfilename(A,B,C) :-
        name(A,D),
        append(D,B,E),
        name(C,E).
set_command(sub(A),B,C) :-
        excludev(A,B,C).
set_command(add(A),B,C) :-
        includev(A,B,C).
set_command(sub_set(A),B,C) :-
        diffv(B,A,C).
set_command(add_set(A),B,C) :-
        unionv(A,B,C).
table_command(get(A,B),C,C) :-
        get(C,A,B).
table_command(fget(A,B),C,C) :-
        fget(C,A,B).
table_command(set(A,B),C,D) :-
        fset(C,A,B,D).
table_command(del(A),B,C) :-
        funset(B,A,C).
table_command(add(A,B),C,D) :-
        get(C,A,E),
        includev(B,E,F),
        fset(C,A,F,D),
        !.
table_command(add_set(A,B),C,D) :-
        get(C,A,E),
        unionv(B,E,F),
        fset(C,A,F,D),
        !.
grounds_in_form(A,B) :-
        ground_set(A,C),
        vars_in_unify(C,A,B).
vars_in_unify(A,B,C) :-
        make_graph((D=A ',' B),E,[]),
        warshall(E,F),
        member_w(D-C,F).
warshall(A,B) :-
        warshall(A,A,B).
warshall([],A,A) :- !.
warshall([A-B|C],D,E) :-
        member_w(A-F,D),
        warshall(D,A,F,G),
        warshall(C,G,E).
warshall([],A,B,[]) :- !.
warshall([A-B|C],D,E,[A-F|G]) :-
        inv(D,B),
        !,
        unionv(B,E,F),
        warshall(C,D,E,G).
warshall([A-B|C],D,E,[A-B|F]) :-
        warshall(C,D,E,F).
member_w(A-B,[C-B|D]) :-
        A==C,
        !.
member_w(A-B,[C|D]) :-
        member_w(A-B,D).
make_graph((A ',' B),C,D) :- !,
        make_graph(A,C,E),
        make_graph(B,E,D).
make_graph(A,B,C) :-
        graph_node(A,B,C).
graph_node(A=B,C,D) :- !,
        varset(B,E),
        'C'(C,A-E,D).
graph_node(A==B,C,D) :- !,
        varset(B,E),
        'C'(C,A-E,D).
graph_node(A,B,C) :-
        C=B.
intersectv([],A,[]).
intersectv([A|B],C,D) :-
        intersectv_2(C,A,B,D).
intersectv_2([],A,B,[]).
intersectv_2([A|B],C,D,E) :-
        compare(F,C,A),
        intersectv_3(F,C,D,A,B,E).
intersectv_3(<,A,B,C,D,E) :-
        intersectv_2(B,C,D,E).
intersectv_3(=,A,B,C,D,[A|E]) :-
        intersectv(B,D,E).
intersectv_3(>,A,B,C,D,E) :-
        intersectv_2(D,A,B,E).
intersectv_list([],[]).
intersectv_list([A|B],C) :-
        intersectv_list(B,A,C).
intersectv_list([],A,B) :-
        B=A.
intersectv_list([A|B],C,D) :-
        intersectv(A,C,E),
        intersectv_list(B,E,D).
disjointv([],A).
disjointv([A|B],C) :-
        disjointv_2(C,A,B).
disjointv_2([],A,B).
disjointv_2([A|B],C,D) :-
        compare(E,C,A),
        disjointv_3(E,C,D,A,B).
disjointv_3(<,A,B,C,D) :-
        disjointv_2(B,C,D).
disjointv_3(>,A,B,C,D) :-
        disjointv_2(D,A,B).
diffv([],A,[]).
diffv([A|B],C,D) :-
        diffv_2(C,A,B,D).
diffv_2([],A,B,[A|B]).
diffv_2([A|B],C,D,E) :-
        compare(F,C,A),
        diffv_3(F,C,D,A,B,E).
diffv_3(<,A,B,C,D,[A|E]) :-
        diffv(B,[C|D],E).
diffv_3(=,A,B,C,D,E) :-
        diffv(B,D,E).
diffv_3(>,A,B,C,D,E) :-
        diffv_2(D,A,B,E).
unionv([],A,A).
unionv([A|B],C,D) :-
        unionv_2(C,A,B,D).
unionv_2([],A,B,[A|B]).
unionv_2([A|B],C,D,E) :-
        compare(F,C,A),
        unionv_3(F,C,D,A,B,E).
unionv_3(<,A,B,C,D,[A|E]) :-
        unionv_2(B,C,D,E).
unionv_3(=,A,B,C,D,[A|E]) :-
        unionv(B,D,E).
unionv_3(>,A,B,C,D,[C|E]) :-
        unionv_2(D,A,B,E).
includev(A,B,C) :-
        includev_2(B,A,C).
includev_2([],A,[A]).
includev_2([A|B],C,D) :-
        compare(E,C,A),
        includev_3(E,C,A,B,D).
includev_3(<,A,B,C,[A,B|C]).
includev_3(=,A,B,C,[B|C]).
includev_3(>,A,B,C,[B|D]) :-
        includev_2(C,A,D).
excludev(A,B,C) :-
        excludev_2(B,A,C,B).
excludev_2([],A,[],B).
excludev_2([A|B],C,D,E) :-
        compare(F,C,A),
        excludev_3(F,C,A,B,D,E).
excludev_3(<,A,B,C,D,D).
excludev_3(=,A,B,C,C,D).
excludev_3(>,A,B,C,[B|D],E) :-
        excludev_2(C,A,D,C).
subsetv([],A).
subsetv([A|B],[C|D]) :-
        compare(E,A,C),
        subsetv_2(E,A,B,D).
subsetv_2(=,A,B,C) :-
        subsetv(B,C).
subsetv_2(>,A,B,C) :-
        subsetv([A|B],C).
small_subsetv([],A).
small_subsetv([A|B],C) :-
        inv(A,C),
        small_subsetv(B,C).
inv(A,[B|C]) :-
        compare(D,A,B),
        inv_2(D,A,C).
inv_2(=,A,B).
inv_2(>,A,B) :-
        inv(A,B).
uniqvar([],[]).
uniqvar([A|B],C) :-
        uniqvar(A,B,C,[]).
uniqvar(A,[],B,C) :- !,
        'C'(B,A,C).
uniqvar(A,[B|C],D,E) :-
        one_uniqvar(A,B,D,F),
        uniqvar(B,C,F,E).
one_uniqvar(A,B,C,D) :-
        (A==B,
        !),
        D=C.
one_uniqvar(A,B,C,D) :-
        A\==B,
        'C'(C,A,D),
        !.
filter_vars_set(A,B) :-
        filter_vars(A,C),
        sort(C,B).
filter_vars(A,B) :-
        filter_vars(A,B,[]).
filter_vars([],A,B) :-
        B=A.
filter_vars([A|B],C,D) :-
        var(A),
        !,
        'C'(C,A,E),
        filter_vars(B,E,D).
filter_vars([A|B],C,D) :-
        nonvar(A),
        !,
        filter_vars(B,C,D).
filter_vars([],[],[],[]).
filter_vars([A|B],[C|D],[A|E],[C|F]) :-
        var(A),
        !,
        filter_vars(B,D,E,F).
filter_vars([A|B],[C|D],E,F) :-
        nonvar(A),
        !,
        filter_vars(B,D,E,F).
varset(A,B) :-
        varbag(A,C),
        sort(C,B).
varbag(A,B) :-
        varbag(A,B,[]).
varbag(A,B,C) :-
        var(A),
        !,
        'C'(B,A,C).
varbag(A,B,C) :-
        (nonvar(A),
        !,
        functor(A,D,E)),
        varbag(A,1,E,B,C).
varbag(A,B,C,D,E) :-
        (B>C,
        !),
        E=D.
varbag(A,B,C,D,E) :-
        B=<C,
        !,
        arg(B,A,F),
        varbag(F,D,G),
        H is B+1,
        varbag(A,H,C,G,E).
var_args(A,B) :-
        A=..[C|D],
        filter_vars_set(D,B).
union([A|B],[C|D],[A|E]) :-
        A@<C,
        !,
        union(B,[C|D],E).
union([A|B],[C|D],[A|E]) :-
        A=C,
        !,
        union(B,D,E).
union([A|B],[C|D],[C|E]) :-
        C@<A,
        !,
        union([A|B],D,E).
union([],A,A) :- !.
union(A,[],A).
intersection([A|B],[C|D],E) :-
        A@<C,
        !,
        intersection(B,[C|D],E).
intersection([A|B],[C|D],[A|E]) :-
        A=C,
        !,
        intersection(B,D,E).
intersection([A|B],[C|D],E) :-
        C@<A,
        !,
        intersection([A|B],D,E).
intersection([],A,[]) :- !.
intersection(A,[],[]).
subtract([A|B],[C|D],[A|E]) :-
        A@<C,
        !,
        subtract(B,[C|D],E).
subtract([A|B],[C|D],E) :-
        A=C,
        !,
        subtract(B,D,E).
subtract([A|B],[C|D],E) :-
        C@<A,
        !,
        subtract([A|B],D,E).
subtract([],A,[]) :- !.
subtract(A,[],A).
in(A,[A|B]) :- !.
in(A,[B|C]) :-
        A@>B,
        in(A,C).
include(A,[B|C],[A,B|C]) :-
        A@<B,
        !.
include(A,[B|C],[B|C]) :-
        A==B,
        !.
include(A,[B|C],[B|D]) :-
        A@>B,
        !,
        include(A,C,D).
include(A,[],[A]).
exclude(A,[],B) :- !,
        fail.
exclude(A,[A|B],B) :- !.
exclude(A,[B|C],D) :-
        A@<B,
        !,
        fail.
exclude(A,[B|C],[B|D]) :-
        A@>B,
        !,
        exclude(A,C,D).
subset([A|B],[C|D]) :-
        A=C,
        !,
        subset(B,D).
subset([A|B],[C|D]) :-
        A@>C,
        !,
        subset([A|B],D).
subset([],A).
not_disjoint([A|B],[A|C]) :- !.
not_disjoint([A|B],[C|D]) :-
        A@>C,
        !,
        not_disjoint([A|B],D).
not_disjoint([A|B],[C|D]) :-
        A@<C,
        !,
        not_disjoint(B,[C|D]).
disjoint(A,B) :-
        \+not_disjoint(A,B).
filter_dups(A,B) :-
        list_to_key(A,C),
        keysort(C,D),
        filter_dups(D,f,f,E,B,[]).
filter_dups([],A,B,C,D,E) :-
        dups_state_last(A,B,C,D,E).
filter_dups([A-B|C],D,E,F,G,H) :-
        dups_state(D,E,I,J,F,A,G,K),
        filter_dups(C,I,J,A,K,H).
dups_state(f,f,f,t,A,B,C,D) :- !,
        D=C.
dups_state(A,t,t,t,B,C,D,E) :-
        (B==C,
        !),
        E=D.
dups_state(A,t,f,t,B,C,D,E) :-
        out_if_true(A,B,D,E).
dups_state_last(A,f,B,C,D) :- !,
        D=C.
dups_state_last(A,t,B,C,D) :-
        out_if_true(A,B,C,D).
out_if_true(t,A,B,C) :-
        'C'(B,A,C).
out_if_true(f,A,B,C) :-
        C=B.
filter_uniq(A,B) :-
        list_to_key(A,C),
        keysort(C,D),
        filter_uniq(D,f,f,E,F,[]),
        sort(F,B).
filter_uniq([],A,B,C,D,E) :-
        uniq_state_last(A,B,C,D,E).
filter_uniq([A-B|C],D,E,F,G,H) :-
        uniq_state(D,E,I,J,F,A,G,K),
        filter_uniq(C,I,J,A,K,H).
uniq_state(f,f,f,t,A,B,C,D) :- !,
        D=C.
uniq_state(A,t,t,t,B,C,D,E) :-
        (B==C,
        !),
        E=D.
uniq_state(A,t,f,t,B,C,D,E) :-
        out_if_false(A,B,D,E).
uniq_state_last(A,f,B,C,D) :- !,
        D=C.
uniq_state_last(A,t,B,C,D) :-
        out_if_false(A,B,C,D).
out_if_false(f,A,B,C) :-
        'C'(B,A,C).
out_if_false(t,A,B,C) :-
        C=B.
list_to_key([],[]).
list_to_key([A|B],[A-A|C]) :-
        list_to_key(B,C).
get(A,B,C) :-
        var(A),
        !,
        A=node(D,B,C,E).
get(node(A,B,C,D),E,F) :-
        compare(G,E,B),
        get(G,E,F,C,A,D).
get(<,A,B,C,D,E) :-
        get(D,A,B).
get(=,A,B,B,C,D).
get(>,A,B,C,D,E) :-
        get(E,A,B).
fget(A,B,C) :-
        var(A),
        !,
        fail.
fget(node(A,B,C,D),E,F) :-
        compare(G,E,B),
        fget_2(G,E,F,C,A,D).
fget_2(<,A,B,C,D,E) :-
        fget(D,A,B).
fget_2(=,A,B,C,D,E) :-
        B=C.
fget_2(>,A,B,C,D,E) :-
        fget(E,A,B).
set(A,B,C,D) :-
        var(A),
        !,
        D=node(E,B,C,F).
set(leaf,A,B,node(leaf,A,B,leaf)) :- !.
set(node(A,B,C,D),E,F,node(A,B,F,D)) :-
        E==B,
        !.
set(node(A,B,C,D),E,F,node(G,B,C,D)) :-
        E@<B,
        !,
        set(A,E,F,G).
set(node(A,B,C,D),E,F,node(A,B,C,G)) :-
        E@>B,
        !,
        set(D,E,F,G).
fset(leaf,A,B,node(leaf,A,B,leaf)).
fset(node(A,B,C,D),E,F,node(G,B,H,I)) :-
        compare(J,E,B),
        fset_2(J,E,F,C,A,D,H,G,I).
fset_2(<,A,B,C,D,E,C,F,E) :-
        fset(D,A,B,F).
fset_2(=,A,B,C,D,E,B,D,E).
fset_2(>,A,B,C,D,E,C,D,F) :-
        fset(E,A,B,F).
funset(node(A,B,C,D),E,F) :-
        compare(G,E,B),
        funset_2(G,E,B,C,A,D,F).
funset_2(<,A,B,C,D,E,node(F,B,C,E)) :-
        funset(D,A,F).
funset_2(=,A,B,C,leaf,D,D).
funset_2(=,A,B,C,D,leaf,D).
funset_2(=,A,B,C,D,node(E,F,G,H),node(I,F,G,H)) :-
        funset_3(E,D,I).
funset_2(>,A,B,C,D,E,node(D,B,C,F)) :-
        funset(E,A,F).
funset_3(leaf,A,A).
funset_3(node(A,B,C,D),E,node(F,B,C,D)) :-
        funset_3(A,E,F).
seal(leaf) :- !.
seal(node(A,B,C,D)) :-
        seal(A),
        seal(D).
copy_tree(A,B) :-
        var(A),
        !.
copy_tree(leaf,leaf) :- !.
copy_tree(node(A,B,C,D),node(E,B,C,F)) :-
        copy_tree(A,E),
        copy_tree(D,F).
create_array(A,B) :-
        ((   key_list(A) ->
            C=A
        ;   list_to_key(A,C)
        )),
        random_permute(C,D),
        list_to_tree(D,B).
list_to_tree([],A) :-
        seal(A).
list_to_tree([A-B|C],D) :-
        get(D,A,B),
        list_to_tree(C,D).
list_to_open_tree([],A) :- !.
list_to_open_tree([A-B|C],D) :-
        get(D,A,B),
        list_to_open_tree(C,D).
key_list([]).
key_list([A-B|C]).
tree_to_list(A,B) :-
        tree_to_list(A,B,[]).
tree_to_list(A,B,C) :-
        (var(A),
        !),
        C=B.
tree_to_list(leaf,A,B) :- !,
        B=A.
tree_to_list(node(A,B,C,D),E,F) :-
        'C'(E,B-C,G),
        tree_to_list(A,G,H),
        tree_to_list(D,H,F).
non_empty_array(node(A,B,C,D)).
leaf(A) :-
        var(A),
        !.
leaf(leaf).
left_tree(node(A,B,C,D),A).
right_tree(node(A,B,C,D),D).
tree_value(node(A,B,C,D),B,C).
check_table(A,B,C,C) :-
        var(A),
        !.
check_table(leaf,A,B,B) :- !.
check_table(node(A,B,C,D),E,F,G) :- !,
        check_table(A,E,F,H),
        check_node(E,B,C,H,I),
        check_table(D,E,I,G).
gensym_integer(1).
init_gensym :-
        abolish(gensym_integer,1),
        asserta(gensym_integer(1)).
gensym(A) :-
        gensym([36,105,110,116,101,114,110,97,108,95,115,121,109,95],A).
gensym(A,B) :-
        gennum(C),
        name(C,D),
        append(A,D,E),
        name(F,E),
        !,
        B=F.
gensym(A,B/C,D) :-
        atomic(B),
        atomic(C),
        !,
        name(B,E),
        name(C,F),
        append(A,E,[47],F,[95],G),
        gensym(G,D).
gensym(A,B,C) :-
        atomic(B),
        !,
        name(B,D),
        append(A,D,E),
        gensym(E,C).
gensym(A,B,C) :-
        warning(['Erroneous second argument to gensym/3: ',B]),
        gensym(A,C).
genatom(A,B/C,D) :-
        atomic(B),
        atomic(C),
        !,
        name(B,E),
        name(C,F),
        append(A,E,[47],F,G),
        name(D,G).
new_head(A,B,C,D) :-
        functor(B,E,F),
        B=..[E|G],
        append(G,C,H),
        gensym(A,E/F,I),
        D=..[I|H].
gennum(A) :-
        gensym_integer(A),
        abolish(gensym_integer,1),
        B is A+1,
        asserta(gensym_integer(B)).
inst_vars(A,B) :-
        copy_term(A,B),
        inst_vars(B).
inst_vars(A) :-
        varset(A,B),
        inst_vars_list(0,B).
inst_writeqs(A) :-
        cons(A),
        !,
        inst_writeq_list(A).
inst_writeqs(A) :-
        \+cons(A),
        !,
        inst_writeq(A),
        wn('.').
inst_writeq_list([]).
inst_writeq_list([A|B]) :-
        inst_writeq(A),
        wn('.'),
        inst_writeq_list(B).
inst_writeq(A) :-
        copy_term(A,B),
        varset(B,C),
        inst_vars_names_list(0,C,D),
        inst_writeq(B,C,D).
inst_writeq(A,B,C) :-
        var(A),
        !,
        memberv2(A,B,D,C),
        write(D).
inst_writeq(A,B,C) :-
        atomic(A),
        !,
        writeq(A).
inst_writeq(A,B,C) :-
        cons(A),
        !,
        write('['),
        inst_writeq_listterm(A,B,C).
inst_writeq(A,B,C) :-
        binary_op(A,D,E,F),
        paren_op(E),
        !,
        list_op(A,E,G,[]),
        length(G,H),
        ((   H>1 ->
            write('(')
        ;   true
        )),
        inst_writeq_oplist(G,E,B,C),
        ((   H>1 ->
            write(')')
        ;   true
        )).
inst_writeq(A,B,C) :-
        binary_op(A,D,E,F),
        !,
        inst_writeq(D,B,C),
        write(' '),
        write(E),
        write(' '),
        inst_writeq(F,B,C).
inst_writeq(A,B,C) :-
        structure(A),
        !,
        functor(A,D,E),
        writeq(D),
        write('('),
        inst_writeq(1,E,A,B,C),
        write(')').
inst_writeq_listterm(A,B,C) :-
        \+list(A),
        !,
        write('|'),
        inst_writeq(A,B,C),
        write(']').
inst_writeq_listterm([],A,B) :- !,
        write(']').
inst_writeq_listterm([A|B],C,D) :-
        cons(B),
        !,
        inst_writeq(A,C,D),
        write(','),
        inst_writeq_listterm(B,C,D).
inst_writeq_listterm([A|B],C,D) :-
        \+cons(B),
        !,
        inst_writeq(A,C,D),
        inst_writeq_listterm(B,C,D).
inst_writeq_oplist([],A,B,C).
inst_writeq_oplist([A|B],C,D,E) :-
        cons(B),
        !,
        inst_writeq(A,D,E),
        write(C),
        inst_writeq_oplist(B,C,D,E).
inst_writeq_oplist([A|B],C,D,E) :-
        nil(B),
        !,
        inst_writeq(A,D,E).
list_op(A,B,C,D) :-
        nonvar(A),
        binary_op(A,E,B,F),
        !,
        list_op(E,B,C,G),
        list_op(F,B,G,D).
list_op(A,B,C,D) :-
        'C'(C,A,D).
paren_op(',').
paren_op(;).
paren_op((:-)).
binary_op((A-->B),A,-->,B).
binary_op((A ',' B),A,',',B).
binary_op((A;B),A,;,B).
binary_op(A^B,A,^,B).
binary_op(A=B,A,=,B).
binary_op(A\=B,A,\=,B).
binary_op((A:-B),A,(:-),B).
binary_op((A->B),A,->,B).
binary_op(A=..B,A,=..,B).
binary_op(A@<B,A,@<,B).
binary_op(A@=<B,A,@=<,B).
binary_op(A@>B,A,@>,B).
binary_op(A@>=B,A,@>=,B).
binary_op(A<B,A,<,B).
binary_op(A=<B,A,=<,B).
binary_op(A>B,A,>,B).
binary_op(A>=B,A,>=,B).
binary_op(A=:=B,A,=:=,B).
binary_op(A=\=B,A,=\=,B).
binary_op(A\==B,A,\==,B).
binary_op(A==B,A,==,B).
binary_op(A+B,A,+,B).
binary_op(A-B,A,-,B).
binary_op(A/B,A,/,B).
binary_op(A*B,A,*,B).
binary_op(A//B,A,//,B).
binary_op(A/\B,A,/\,B).
binary_op(A\/B,A,\/,B).
binary_op(A mod B,A,' mod ',B).
binary_op(A is B,A,' is ',B).
inst_writeq(A,B,C,D,E) :-
        A>B,
        !.
inst_writeq(A,B,C,D,E) :-
        A=:=B,
        !,
        arg(A,C,F),
        inst_writeq(F,D,E).
inst_writeq(A,B,C,D,E) :-
        A<B,
        !,
        arg(A,C,F),
        inst_writeq(F,D,E),
        write(','),
        G is A+1,
        inst_writeq(G,B,C,D,E).
inst_vars_list(A,[]) :- !.
inst_vars_list(A,[B|C]) :- !,
        var_name(A,B),
        D is A+1,
        inst_vars_list(D,C).
inst_vars_names_list(A,[],[]) :- !.
inst_vars_names_list(A,[B|C],[D|E]) :- !,
        var_name(A,D),
        F is A+1,
        inst_vars_names_list(F,C,E).
var_name(A,B) :-
        0=<A,
        A<26,
        !,
        C is A+[65],
        name(B,[C]).
var_name(A,B) :-
        A>=26,
        !,
        C is A mod 26+[65],
        D is A//26,
        name(D,E),
        name(B,[C|E]).
copy(A,B) :-
        copy_term(A,B).
copyB(A,B) :-
        bagof(A,true,[B]).
copy1(A,B) :-
        assert(global_copy(A)),
        global_copy(C),
        abolish(global_copy,1),
        !,
        C=B.
copy2(A,B) :-
        varset(A,C),
        make_sym(C,D),
        copy2(A,B,D),
        !.
copy3(A,B) :-
        varbag(A,C),
        make_sym(C,D),
        copy2(A,B,D),
        !.
copy2(A,B,C) :-
        var(A),
        !,
        retrieve_sym(A,C,B).
copy2(A,B,C) :-
        nonvar(A),
        !,
        functor(A,D,E),
        functor(B,D,E),
        copy2(A,B,C,1,E).
copy2(A,B,C,D,E) :-
        D>E,
        !.
copy2(A,B,C,D,E) :-
        D=<E,
        !,
        arg(D,A,F),
        arg(D,B,G),
        copy2(F,G,C),
        H is D+1,
        copy2(A,B,C,H,E).
retrieve_sym(A,[p(B,C)|D],C) :-
        A==B,
        !.
retrieve_sym(A,[B|C],D) :-
        retrieve_sym(A,C,D).
make_sym([],[]).
make_sym([A|B],[p(A,C)|D]) :-
        make_sym(B,D).
map_vars(A,B,C,D) :-
        filter_vars(A,B,E,F),
        map_terms(E,F,C,D).
map_terms(A,B,C,D) :-
        memberv2(C,A,D,B),
        !.
map_terms(A,B,C,D) :-
        var(C),
        !,
        D=C.
map_terms(A,B,C,D) :-
        nonvar(C),
        !,
        functor(C,E,F),
        functor(D,E,F),
        map_terms_seq(1,F,A,B,C,D).
map_terms_seq(A,B,C,D,E,F) :-
        A>B,
        !.
map_terms_seq(A,B,C,D,E,F) :-
        A=<B,
        !,
        arg(A,E,G),
        arg(A,F,H),
        map_terms(C,D,G,H),
        I is A+1,
        map_terms_seq(I,B,C,D,E,F).
map_terms(A,B,C,D,E,F) :-
        memberv2(C,A,D,B),
        !,
        'C'(E,C,F).
map_terms(A,B,C,D,E,F) :-
        (var(C),
        !,
        D=C),
        F=E.
map_terms(A,B,C,D,E,F) :-
        nonvar(C),
        !,
        functor(C,G,H),
        functor(D,G,H),
        map_terms_seq(1,H,A,B,C,D,E,F).
map_terms_seq(A,B,C,D,E,F,G,H) :-
        (A>B,
        !),
        H=G.
map_terms_seq(A,B,C,D,E,F,G,H) :-
        A=<B,
        !,
        arg(A,E,I),
        arg(A,F,J),
        map_terms(C,D,I,J,G,K),
        L is A+1,
        map_terms_seq(L,B,C,D,E,F,K,H).
map_instr_list([],A,B,C,D) :-
        D=C.
map_instr_list([A|B],C,D,E,F) :-
        map_terms(C,D,A,G,H,[]),
        pragma_tag_list(H,E,I),
        'C'(I,G,J),
        map_instr_list(B,C,D,J,F).
pragma_tag_list([],A,B) :-
        B=A.
pragma_tag_list([A|B],C,D) :-
        pragma_tag(A,var,C,E),
        pragma_tag_list(B,E,D).
append([],A,B,C) :-
        append(A,B,C).
append([A|B],C,D,[A|E]) :-
        append(B,C,D,E).
append([],A,B,C,D) :-
        append(A,B,C,D).
append([A|B],C,D,E,[A|F]) :-
        append(B,C,D,E,F).
append([],A,B,C,D,E) :-
        append(A,B,C,D,E).
append([A|B],C,D,E,F,[A|G]) :-
        append(B,C,D,E,F,G).
c_append(true,A,A).
c_append((A ',' B),C,(A ',' D)) :-
        c_append(B,C,D).
d_append(fail,A,A).
d_append((A;B),C,(A;D)) :-
        d_append(B,C,D).
difflist([],A,B) :-
        B=A.
difflist([A|B],C,D) :-
        'C'(C,A,E),
        difflist(B,E,D).
conjlist((A ',' B),C,D) :- !,
        conjlist(A,C,E),
        conjlist(B,E,D).
conjlist(A,B,C) :-
        'C'(B,A,C).
insert(A,B,C) :-
        difflist(A,B,C).
insertlist(A,B,C) :-
        difflist(A,B,C).
insert(A,B,A,B).
add(A,B,C) :-
        C is B+A.
sub(A,B,C) :-
        C is B-A.
delete([],A,[]).
delete([A|B],A,C) :- !,
        delete(B,A,C).
delete([A|B],C,[A|D]) :-
        delete(B,C,D).
reverse(A,B) :-
        reverse(A,[],B).
reverse([A|B],C,D) :-
        reverse(B,[A|C],D).
reverse([],A,A).
last([A],A).
last([A|B],C) :-
        last(B,C).
same([]).
same([A|B]) :-
        same(B,A).
same([],A).
same([A|B],A) :-
        same(B,A).
member(A,[A|B]).
member(A,[B|C]) :-
        member(A,C).
memberv(A,[B|C]) :-
        (   A==B ->
            true
        ;   memberv(A,C)
        ).
memberv2(A,[B|C],D,[D|E]) :-
        A==B,
        !.
memberv2(A,[B|C],D,[E|F]) :-
        memberv2(A,C,D,F).
list_posv([A|B],C,D,D) :-
        A==C,
        !.
list_posv([A|B],C,D,E) :-
        F is D+1,
        list_posv(B,C,F,E).
deletev([],A,[]).
deletev([A|B],C,D) :-
        A==C,
        !,
        deletev(B,C,D).
deletev([A|B],C,[A|D]) :-
        deletev(B,C,D).
range_list(A,B,[]) :-
        A>B,
        !.
range_list(A,B,[B]) :-
        A=B,
        !.
range_list(A,B,[A|C]) :-
        A<B,
        !,
        D is A+1,
        range_list(D,B,C).
downrange_list(A,B,[]) :-
        A<B,
        !.
downrange_list(A,B,[B]) :-
        A=B,
        !.
downrange_list(A,B,[A|C]) :-
        A>B,
        !,
        D is A-1,
        downrange_list(D,B,C).
random_permute(A,B) :-
        ran_keys(A,23141,C),
        keysort(C,D),
        key_to_list(D,B).
ran_keys([],A,[]).
ran_keys([A|B],C,[C-A|D]) :-
        random_step(C,E),
        ran_keys(B,E,D).
random_step(A,B) :-
        B is(A*1237+2116)mod 44449.
key_to_list([],[]).
key_to_list([A-B|C],[B|D]) :-
        key_to_list(C,D).
member_conj(A,(B ',' C)) :-
        member_conj(A,B),
        !.
member_conj(A,(B ',' C)) :-
        member_conj(A,C),
        !.
member_conj(A,A).
memberv_conj(A,(B ',' C)) :-
        memberv_conj(A,B),
        !.
memberv_conj(A,(B ',' C)) :-
        memberv_conj(A,C),
        !.
memberv_conj(A,B) :-
        \+B= (C ',' D),
        A==B,
        !.
reverse_conj(A,B) :-
        reverse_conj(A,true,B).
reverse_conj((A ',' B),C,D) :-
        reverse_conj(B,(A ',' C),D).
reverse_conj(true,A,A).
append_conj(true,A,A).
append_conj((A ',' B),C,(A ',' D)) :-
        append_conj(B,C,D).
append_conj(true,A,B,C) :-
        append_conj(A,B,C).
append_conj((A ',' B),C,D,(A ',' E)) :-
        append_conj(B,C,D,E).
append_conj(true,A,B,C,D) :-
        append_conj(A,B,C,D).
append_conj((A ',' B),C,D,E,(A ',' F)) :-
        append_conj(B,C,D,E,F).
last_conj(true,true) :- !.
last_conj((A ',' B),A) :-
        all_true(B),
        !.
last_conj((A ',' B),C) :-
        last_conj(B,C).
intersectv_conj(A,B,C) :-
        intersectv_conj(A,B,C,true).
intersectv_conj((A ',' B),C,D,E) :- !,
        intersectv_conj(A,C,D,F),
        intersectv_conj(B,C,F,E).
intersectv_conj(A,B,C,D) :-
        (\+A= (E ',' F),
        memberv_conj(A,B)),
        !,
        co(A,C,D).
intersectv_conj(A,B,C,D) :-
        (\+A= (E ',' F),
        !),
        D=C.
unionv_conj(A,B,fail) :-
        memberv_conj(fail,A),
        !.
unionv_conj(A,B,fail) :-
        memberv_conj(fail,B),
        !.
unionv_conj(A,B,C) :-
        unionv_conj(A,B,C,B).
unionv_conj((A ',' B),C,D,E) :- !,
        unionv_conj(A,C,D,F),
        unionv_conj(B,C,F,E).
unionv_conj(true,A,B,C) :- !,
        C=B.
unionv_conj(A,B,C,D) :-
        (succeeds(A),
        !),
        D=C.
unionv_conj(A,B,C,D) :-
        (\+succeeds(A),
        \+A= (E ',' F),
        \+A=true),
        !,
        conj_if_nomember(A,B,C,D).
conj_if_nomember(A,B,C,D) :-
        (memberv_conj(A,B),
        !),
        D=C.
conj_if_nomember(A,B,C,D) :-
        \+memberv_conj(A,B),
        !,
        co(A,C,D).
flat_conj(A,B) :-
        flat_conj(A,B,true).
flat_conj(true,A,B) :- !,
        B=A.
flat_conj((A ',' B),C,D) :- !,
        flat_conj(A,C,E),
        flat_conj(B,E,D).
flat_conj(A,B,C) :-
        co(A,B,C).
list_to_conj([],true).
list_to_conj([A|B],C) :-
        flat_conj(A,C,D),
        list_to_conj(B,D).
squeeze_conj(A,B) :-
        conj_list(A,C,[]),
        sort(C,D),
        list_conj(D,B,true).
all_true(true).
all_true((A ',' B)) :-
        all_true(A),
        all_true(B).
conj_list((A ',' B),C,D) :- !,
        conj_list(A,C,E),
        conj_list(B,E,D).
conj_list(true,A,B) :- !,
        B=A.
conj_list(A,B,C) :-
        'C'(B,A,C).
list_conj([],A,B) :-
        B=A.
list_conj([A|B],C,D) :-
        co(A,C,E),
        list_conj(B,E,D).
replace_start_conj(true,A,A).
replace_start_conj((A ',' B),(C ',' D),(A ',' E)) :-
        replace_start_conj(B,D,E).
split_disj((A;B),A,B) :- !.
split_disj(A,A,fail).
positive(A) :-
        integer(A),
        A>0.
nonpositive(A) :-
        integer(A),
        A=<0.
full_list([]).
full_list([A|B]) :-
        full_list(B).
make_list(A,[A]) :-
        \+list(A),
        !.
make_list(A,A) :-
        list(A),
        !.
conj_p(A) :-
        nonvar(A),
        ((   A= (B ',' C)
        ;   A=true
        )),
        !.
disj_p(A) :-
        nonvar(A),
        ((   A= (B;C)
        ;   A=fail
        )),
        !.
strong_disj_p(A) :-
        nonvar(A),
        A= (B;C).
conj_p((A ',' B),A,B).
disj_p((A;B),A,B).
co(A,(A ',' B),B).
di(A,(A;B),B).
unify_p(A=B).
call_p(A) :-
        \+unify_p(A).
split_unify(A=B,A,B).
split_unify(A=B,B,A).
split_unify(A,B,A,B).
split_unify(A,B,B,A).
split_unify_v(A=B,A,B) :-
        var(A).
split_unify_v(A=B,B,A) :-
        var(B).
split_unify_v(A,B,A,B) :-
        var(A).
split_unify_v(A,B,B,A) :-
        var(B).
split_unify_v_nv(A=B,A,B) :-
        var(A),
        nonvar(B).
split_unify_v_nv(A=B,B,A) :-
        var(B),
        nonvar(A).
split_unify_v_nv(A,B,A,B) :-
        var(A),
        nonvar(B).
split_unify_v_nv(A,B,B,A) :-
        var(B),
        nonvar(A).
range(A,A,B).
range(A,B,C) :-
        A<C,
        D is A+1,
        range(D,B,C).
downrange(A,B,B).
downrange(A,B,C) :-
        A<C,
        D is C-1,
        downrange(A,B,D).
crange(A,A,A).
crange(A,B,C) :-
        A<C,
        D is(A+C)//2,
        crange(A,B,D).
crange(A,B,C) :-
        A<C,
        D is(A+C)//2+1,
        crange(D,B,C).
gen_integer(A) :-
        range(1,A,10000).
max(A,B,A) :-
        A@>=B,
        !.
max(A,B,B) :-
        B@>A.
maximum(A,B,C) :-
        max(A,B,C).
min(A,B,A) :-
        A@=<B,
        !.
min(A,B,B) :-
        B@<A.
minimum(A,B,C) :-
        min(A,B,C).
min_integer(A,B,A) :-
        A<B,
        !.
min_integer(A,B,B) :-
        A>=B,
        !.
maxlist([A|B],C) :-
        maxlist(B,A,C),
        !.
maxlist([],A,A).
maxlist([A|B],C,D) :-
        max(A,C,E),
        maxlist(B,E,D).
minlist([A|B],C) :-
        minlist(B,A,C),
        !.
minlist([],A,A).
minlist([A|B],C,D) :-
        min(A,C,E),
        minlist(B,E,D).
shorter_than([],A) :-
        A>0.
shorter_than([A|B],C) :-
        C>0,
        D is C-1,
        shorter_than(B,D).
longer_than([A|B],C) :-
        C=<0.
longer_than([A|B],C) :-
        C>0,
        D is C-1,
        longer_than(B,D).
length_disj(A,B) :-
        length_disj(A,0,B).
length_disj(fail,A,B) :- !,
        B=A.
length_disj((A;B),C,D) :- !,
        length_disj(A,C,E),
        length_disj(B,E,D).
length_disj(A,B,C) :-
        \+disj_p(A),
        !,
        add(1,B,C).
length_conj(A,B) :-
        length_conj(A,0,B).
length_conj(true,A,B) :- !,
        B=A.
length_conj((A ',' B),C,D) :- !,
        length_conj(A,C,E),
        length_conj(B,E,D).
length_conj(A,B,C) :-
        (cut_p(A),
        !),
        C=B.
length_conj(A,B,C) :-
        \+conj_p(A),
        !,
        add(1,B,C).
length_test_user(A,B,C) :-
        length_test(A,D,0,B),
        length_conj(D,C).
length_test(true,true,A,B) :- !,
        B=A.
length_test((A ',' B),C,D,E) :-
        test(A),
        !,
        add(1,D,F),
        length_test(B,C,F,E).
length_test(A,true,B,C) :-
        test(A),
        !,
        add(1,B,C).
length_test(A,A,B,C) :-
        C=B.
or(true,true,true).
or(true,false,true).
or(false,true,true).
or(false,false,false).
or(A,B,C,D) :-
        or(A,B,E),
        or(E,C,D).
and(true,true,true).
and(true,false,false).
and(false,true,false).
and(false,false,false).
and(A,B,C,D) :-
        and(A,B,E),
        and(E,C,D).
write_code([]) :- !.
write_code(A) :-
        \+compile_option(write),
        !.
write_code(A) :-
        compile_option(write),
        write_output(A).
write_output([]).
write_output([A|B]) :-
        nl_if_procedure(A),
        tab_if_nonlbl(A),
        wq(A),
        wn('.'),
        write_output(B).
tab_if_nonlbl(label(A)) :- !.
tab_if_nonlbl(procedure(A)) :- !.
tab_if_nonlbl(A) :-
        \+A=label(B),
        \+A=procedure(C),
        !,
        put(9).
nl_if_procedure(procedure(A)) :- !,
        nl.
nl_if_procedure(A).
w(A) :-
        write(A).
wq(A) :-
        writeq(A).
wn(A) :-
        write(A),
        nl.
wqn(A) :-
        writeq(A),
        nl.
comment(A) :-
        compile_option(comment),
        !,
        make_msg(A,B),
        cm,
        msg_list(B,cm).
comment(A) :-
        \+compile_option(comment),
        !.
warning(A) :-
        make_msg(A,B),
        w,
        msg_list(B,w).
error(A) :-
        make_msg(A,B),
        e,
        msg_list(B,e).
fatal(A) :-
        make_msg(A,B),
        f,
        msg_list(B,f),
        abort.
comment(A,B) :-
        compile_option(comment),
        !,
        make_msg(A,B,C),
        cm,
        msg_list(C,cm).
comment(A,B) :-
        \+compile_option(comment),
        !.
warning(A,B) :-
        make_msg(A,B,C),
        w,
        msg_list(C,w).
error(A,B) :-
        make_msg(A,B,C),
        e,
        msg_list(C,e).
make_msg(A,B,C) :-
        inst_vars(s(A,B),s(D,E)),
        make_list(E,C).
make_msg(A,B) :-
        inst_vars(A,C),
        make_list(C,B).
msg_list([],A) :- !,
        nl.
msg_list([A|B],C) :-
        msg_one(A,C),
        msg_list(B,C).
msg_one(tab,A) :- !,
        put(9).
msg_one(nl,cm) :- !,
        nl,
        cms.
msg_one(nl,ae) :- !,
        nl,
        aes.
msg_one(nl,w) :- !,
        nl,
        ws.
msg_one(nl,e) :- !,
        nl,
        es.
msg_one(nl,f) :- !,
        nl,
        fs.
msg_one(A,B) :- !,
        w(A).
cm :-
        w('% *** ').
cms :-
        w('% *** ').
ae :-
        w('% *** Aesthetic: ').
aes :-
        w('% ***            ').
w :-
        w('% *** Warning: ').
ws :-
        w('% ***          ').
e :-
        w('% *** Error: ').
es :-
        w('% ***        ').
f :-
        w('% *** Fatal: ').
fs :-
        w('% ***        ').
write_list([]).
write_list([A|B]) :-
        w(A),
        nl,
        write_list(B).
not_used(A) :-
        w(A),
        wn('- not used!').
not_used(A,B,C) :-
        not_used(A),
        C=B.
write_num(none) :- !.
write_num(A) :-
        w(-),
        w(A).
survive(A,y) :-
        survive(A),
        !.
survive(A,n) :-
        \+survive(A),
        !.
survive_form(A==B,C) :- !,
        implies(C,(simple(A);simple(B))).
survive_form(A\==B,C) :- !,
        implies(C,(simple(A);simple(B))).
survive_form(A,B) :-
        survive(A).
anyregs(A,y) :-
        anyregs(A),
        !.
anyregs(A,n) :-
        \+anyregs(A),
        !.
builtin(A,y) :-
        builtin(A),
        !.
builtin(A,n) :-
        \+builtin(A),
        !.
expanded(A,y) :-
        expanded(A),
        !.
expanded(A,n) :-
        \+expanded(A),
        !.
fixregs(A) :-
        \+anyregs(A).
fixregs(A) :-
        \+builtin(A).
survive(A) :-
        info(A,y,B,C,D),
        !.
survive(not(A)) :-
        info(A,y,B,C,D),
        !.
anyregs(A) :-
        info(A,B,y,C,D),
        !.
builtin(A) :-
        info(A,B,C,y,D).
expanded(A) :-
        info(A,B,C,D,y),
        !.
compmodes(A,B) :-
        info(A,C,D,E,F,G,H,B),
        !.
bindset(A,B) :-
        bindbag(A,C),
        sort(C,B).
bindbag(A,B) :-
        info(A,C,D,E,F,G,H,I),
        !,
        varbag(G,B).
bindbag(A,B) :-
        varbag(A,B),
        !.
binds(A) :-
        bindbag(A,B),
        cons(B).
require(A,B) :-
        info(A,C,D,E,F,G,H,I),
        !,
        logical_simplify(H,B).
require(A,true) :-
        \+info(A),
        !.
after(A,B) :-
        info(A,C,D,E,F,G,H,I),
        !,
        logical_simplify(I,B).
after(A,B) :-
        \+info(A),
        test(A),
        !,
        logical_simplify(A,B).
after(A,true) :-
        \+info(A),
        \+test(A),
        !.
before(A,B) :-
        mode_option(A,C,D,E,F),
        !,
        logical_simplify(D,B).
before(A,true) :-
        \+mode_option(A,B,C,D,E),
        !.
info(A) :-
        info(A,B,C,D,E).
info(A,B,C,D,E) :-
        info(A,B,C,D,E,F,G,H).
info(A,B,n,n,n,C,D,E) :-
        mode_option(A,D,F,E,B),
        !,
        A=..[G|C].
info('$cut_load'(A),y,y,y,y,[A],uninit_reg(A),true).
info('$cut_deep'(A),y,y,y,y,[],true,true).
info('$cut_shallow'(A),y,y,y,y,[],true,true).
info('$if2f'(A,B),y,y,y,y,[B],C,D) :-
        ar_mf(A,B,C,D).
info('$if2i'(A,B),y,y,y,y,[B],C,D) :-
        ar_mf(A,B,C,D).
info('$add'(A,B,C),y,y,y,y,[C],D,E) :-
        ar_mf(A,B,C,D,E).
info('$sub'(A,B,C),y,y,y,y,[C],D,E) :-
        ar_mf(A,B,C,D,E).
info('$mul'(A,B,C),y,y,y,y,[C],D,E) :-
        ar_mf(A,B,C,D,E).
info('$fdiv'(A,B,C),y,y,y,y,[C],D,E) :-
        ar_mf(A,B,C,D,E).
info('$idiv'(A,B,C),y,y,y,y,[C],D,E) :-
        ar_mf(A,B,C,D,E).
info('$mod'(A,B,C),y,y,y,y,[C],D,E) :-
        ar_mf(A,B,C,D,E).
info('$and'(A,B,C),y,y,y,y,[C],D,E) :-
        ar_m(A,B,C,D,E).
info('$or'(A,B,C),y,y,y,y,[C],D,E) :-
        ar_m(A,B,C,D,E).
info('$xor'(A,B,C),y,y,y,y,[C],D,E) :-
        ar_m(A,B,C,D,E).
info('$sll'(A,B,C),y,y,y,y,[C],D,E) :-
        ar_m(A,B,C,D,E).
info('$sra'(A,B,C),y,y,y,y,[C],D,E) :-
        ar_m(A,B,C,D,E).
info('$not'(A,B),y,y,y,y,[B],C,D) :-
        ar_m(A,B,C,D).
info(A@<B,n,n,y,n,[],C,A@<B) :-
        d_m([A,B],C).
info(A@>B,n,n,y,n,[],C,A@>B) :-
        d_m([A,B],C).
info(A@=<B,n,n,y,n,[],C,A@=<B) :-
        d_m([A,B],C).
info(A@>=B,n,n,y,n,[],C,A@>=B) :-
        d_m([A,B],C).
info(A==B,n,n,y,y,[],C,A==B) :-
        d_m([A,B],C).
info(A\==B,n,n,y,y,[],C,A\==B) :-
        d_m([A,B],C).
info(A<B,y,y,y,y,[],C,(D ',' A<B)) :-
        rel_mf(A,B,C,D).
info(A>B,y,y,y,y,[],C,(D ',' A>B)) :-
        rel_mf(A,B,C,D).
info(A=<B,y,y,y,y,[],C,(D ',' A=<B)) :-
        rel_mf(A,B,C,D).
info(A>=B,y,y,y,y,[],C,(D ',' A>=B)) :-
        rel_mf(A,B,C,D).
info(A=\=B,y,y,y,y,[],C,(D ',' A=\=B)) :-
        rel_mf(A,B,C,D).
info(A=:=B,y,y,y,y,[],C,(D ',' A=:=B)) :-
        rel_mf(A,B,C,D).
info(A=B,y,y,y,y,[A,B],C,(A==B ',' coupled([A,B]))) :-
        d_m([A,B],C).
info('$unify'(A,B),y,y,y,n,[A,B],C,(A==B ',' coupled([A,B]))) :-
        d_m([A,B],C).
info(A\=B,n,n,y,y,[],C,A\=B) :-
        d_m([A,B],C).
info('$test'(A,B),y,y,y,y,[],C,('$test'(A,B)',' C)) :-
        d_m([A],C).
info('$equal'(A,B),y,y,y,y,[],C,(A==B ',' D)) :-
        rd_m([A,B],C,D).
info(var(A),y,y,y,y,[],B,(var(A)',' C)) :-
        rd_m([A],B,C).
info(nonvar(A),y,y,y,y,[],B,(nonvar(A)',' B)) :-
        d_m([A],B).
info(atom(A),y,y,y,y,[],B,(atom(A)',' C)) :-
        rd_m([A],B,C).
info('$atom_nonnil'(A),y,y,y,y,[],B,('$atom_nonnil'(A)',' C)) :-
        rd_m([A],B,C).
info(atomic(A),y,y,y,y,[],B,(atomic(A)',' C)) :-
        rd_m([A],B,C).
info(denumerable(A),y,y,y,y,[],B,(denumerable(A)',' C)) :-
        rd_m([A],B,C).
info(nil(A),y,y,y,y,[],B,(nil(A)',' C)) :-
        rd_m([A],B,C).
info(cons(A),y,y,y,y,[],B,(cons(A)',' B)) :-
        d_m([A],B).
info(list(A),y,y,y,y,[],B,(list(A)',' B)) :-
        d_m([A],B).
info(structure(A),y,y,y,y,[],B,(structure(A)',' B)) :-
        d_m([A],B).
info(compound(A),y,y,y,y,[],B,(compound(A)',' B)) :-
        d_m([A],B).
info(simple(A),y,y,y,y,[],B,(simple(A)',' C)) :-
        rd_m([A],B,C).
info(ground(A),n,n,y,y,[],B,(ground(A)',' B)) :-
        d_m([A],B).
info(number(A),y,y,y,y,[],B,(number(A)',' C)) :-
        rd_m([A],B,C).
info(float(A),y,y,y,y,[],B,(float(A)',' C)) :-
        rd_m([A],B,C).
info(integer(A),y,y,y,y,[],B,(integer(A)',' C)) :-
        rd_m([A],B,C).
info(negative(A),y,y,y,y,[],B,(negative(A)',' C)) :-
        rd_m([A],B,C).
info(nonnegative(A),y,y,y,y,[],B,(nonnegative(A)',' C)) :-
        rd_m([A],B,C).
info(functor(A,B,C),n,n,y,y,[A,B,C],D,('$name_arity'(A,B,C)',' atomic(B)',' integer(C))) :-
        d_m([A,B,C],D).
info('$name_arity'(A,B,C),y,y,y,y,[],D,('$name_arity'(A,B,C)',' D)) :-
        d_m([A],D).
info(arg(A,B,C),n,n,y,y,[A,B,C],D,(integer(A)',' nonvar(B)',' coupled([B,C]))) :-
        d_m([A,B,C],D).
info(A is B,n,n,y,y,[A],(deref(A)',' deref(B)),integer(A)).
info(A=..B,n,n,y,n,[A,B],(deref(A)',' deref(B)),(nonvar(A)',' cons(B)',' coupled([A,B]))).
info(!,y,y,y,y,[],true,true).
info(true,y,y,y,y,[],true,true).
info(otherwise,y,y,y,y,[],true,true).
info(fail,y,y,y,y,[],true,fail).
info(false,y,y,y,y,[],true,fail).
info(copy_term(A,B),n,n,y,n,[B],(deref(A)',' deref(B)),true).
info(call(A),n,n,y,n,[A],deref(A),nonvar(A)).
info(length(A,B),n,n,y,n,[A,B],(deref(A)',' deref(B)),(list(A)',' integer(B))).
info(compare(A,B,C),n,n,y,n,[A],(deref(A)',' deref(B)',' deref(C)),atom(A)).
info(expand_term(A,B),n,n,y,n,[A,B],(deref(A)',' deref(B)),coupled([A,B])).
info(sort(A,B),n,n,y,n,[B],(deref(A)',' deref(B)),(list(A)',' list(B)',' coupled([A,B]))).
info(keysort(A,B),n,n,y,n,[B],(deref(A)',' deref(B)),(list(A)',' list(B)',' coupled([A,B]))).
info(msort(A,B),n,n,y,n,[B],(deref(A)',' deref(B)),(list(A)',' list(B)',' coupled([A,B]))).
info(name(A,B),n,n,y,n,[A,B],(deref(A)',' deref(B)),(atomic(A)',' list(B))).
info(atom_chars(A,B),n,n,y,n,[A,B],(deref(A)',' deref(B)),(atom(A)',' list(B))).
info(number_chars(A,B),n,n,y,n,[A,B],(deref(A)',' deref(B)),(number(A)',' list(B))).
info(numbervars(A,B,C),n,n,y,n,[A,C],(deref(A)',' deref(B)',' deref(C)),(integer(B)',' integer(C))).
info(repeat,n,n,y,n,[],true,true).
info(is_list(A),n,n,y,n,[],deref(A),(var(A);list(A))).
info(is_proper_list(A),n,n,y,n,[],deref(A),list(A)).
info(is_partial_list(A),n,n,y,n,[],deref(A),(var(A);cons(A))).
info(abolish(A),n,n,y,n,[],deref(A),ground(A)).
info(abolish(A,B),n,n,y,n,[],(deref(A)',' deref(B)),(atomic(A)',' integer(B))).
info(assert(A),n,n,y,n,[],deref(A),nonvar(A)).
info(assert(A,B),n,n,y,n,[B],(deref(A)',' deref(B)),(nonvar(A)',' ground(B))).
info(asserta(A),n,n,y,n,[],deref(A),nonvar(A)).
info(asserta(A,B),n,n,y,n,[B],(deref(A)',' deref(B)),(nonvar(A)',' ground(B))).
info(assertz(A),n,n,y,n,[],deref(A),nonvar(A)).
info('$ assertz'(A),n,n,y,n,[],true,nonvar(A)).
info(assertz(A,B),n,n,y,n,[B],(deref(A)',' deref(B)),(nonvar(A)',' ground(B))).
info(retract(A),n,n,y,n,[A],deref(A),nonvar(A)).
info(retractall(A),n,n,y,n,[],deref(A),nonvar(A)).
info(A^B,n,n,y,n,[A,B],(deref(A)',' deref(B)),true).
info(bagof(A,B,C),n,n,y,n,[C],(deref(A)',' deref(B)',' deref(C)),(nonvar(B)',' cons(C))).
info(setof(A,B,C),n,n,y,n,[C],(deref(A)',' deref(B)',' deref(C)),(nonvar(B)',' cons(C))).
info(findall(A,B,C),n,n,y,n,[C],(deref(A)',' deref(B)',' deref(C)),(nonvar(B)',' cons(C))).
info(clause(A,B),n,n,y,n,[A,B],(deref(A)',' deref(B)),(nonvar(A)',' nonvar(B)',' coupled([A,B]))).
info(clause(A,B,C),n,n,y,n,[A,B,C],(deref(A)',' deref(B)',' deref(C)),(nonvar(A)',' nonvar(B)',' ground(C)',' coupled([A,B]))).
info('$ declare_dynamic'(A),n,n,y,n,[],true,true).
info('$ call_dynamic'(A),n,n,y,n,[],(deref(A)',' nonvar(A)),true).
info(abort,n,n,y,n,[],true,true).
info(break,n,n,y,n,[],true,true).
info(halt,n,n,y,n,[],true,true).
info(trace,n,n,y,n,[],true,true).
info(error_data(A,B,C,D),n,n,y,n,[A,B,C,D],(deref(A)',' deref(B)',' deref(C)',' deref(D)),true).
info(file_error_condition(A),n,n,y,n,[A],deref(A),true).
info(type_failure_condition(A),n,n,y,n,[A],deref(A),true).
info(unknown_predicate_condition(A),n,n,y,n,[A],deref(A),true).
info(unknown(A,B),n,n,y,n,[A],(deref(A)',' deref(B)),(atom(A)',' atom(B))).
info(nodebug,n,n,y,n,[],true,true).
info(debug,n,n,y,n,[],true,true).
info(leash(A),n,n,y,n,[],deref(A),true).
info(debugging,n,n,y,n,[],true,true).
info(nofileerrors,n,n,y,n,[],true,true).
info(fileerrors,n,n,y,n,[],true,true).
info(nospy A,n,n,y,n,[],deref(A),nonvar(A)).
info(spy A,n,n,y,n,[],deref(A),nonvar(A)).
info(op(A,B,C),n,n,y,n,[],(deref(A)',' deref(B)',' deref(C)),true).
info(prompt(A,B),n,n,y,n,[A],(deref(A)',' deref(B)),(atom(A)',' atom(B))).
info(listing,n,n,y,n,[],true,true).
info(listing(A),n,n,y,n,[],deref(A),ground(A)).
info(current_atom(A),n,n,y,n,[A],deref(A),atom(A)).
info(current_functor(A,B),n,n,y,n,[A,B],(deref(A)',' deref(B)),(atomic(A)',' nonvar(B))).
info(current_predicate(A,B),n,n,y,n,[A,B],(deref(A)',' deref(B)),(atomic(A)',' nonvar(B))).
info(current_op(A,B,C),n,n,y,n,[A,B,C],(deref(A)',' deref(B)',' deref(C)),(integer(A)',' atom(B)',' atom(C))).
info(current_key(A,B),n,n,y,n,[A,B],(deref(A)',' deref(B)),(atomic(A)',' nonvar(B))).
info(predicate_property(A,B),n,n,y,n,[A,B],(deref(A)',' deref(B)),true).
info(prolog_flag(A,B,C),n,n,y,n,[B],(deref(A)',' deref(B)',' deref(C)),(atom(A)',' ground(B)',' ground(C))).
info(prolog_flag(A,B),n,n,y,n,[A,B],(deref(A)',' deref(B)),(atom(A)',' ground(B))).
info(unix(A),n,n,y,n,[A],deref(A),true).
info([A|B],n,n,y,y,[],(deref(A)',' deref(B)),(ground(A)',' ground(B))).
info(consult(A),n,n,y,n,[],deref(A),ground(A)).
info(ensure_loaded(A),n,n,y,n,[],deref(A),ground(A)).
info(close(A),n,n,y,n,[],deref(A),ground(A)).
info(exists(A),n,n,y,n,[],deref(A),ground(A)).
info(reconsult(A),n,n,y,n,[],deref(A),ground(A)).
info(rename(A,B),n,n,y,n,[],(deref(A)',' deref(B)),(ground(A)',' ground(B))).
info(save(A),n,n,y,n,[],deref(A),ground(A)).
info(see(A),n,n,y,n,[],deref(A),ground(A)).
info(seeing(A),n,n,y,n,[A],deref(A),ground(A)).
info(seen,n,n,y,n,[],true,true).
info(tell(A),n,n,y,n,[],deref(A),ground(A)).
info(telling(A),n,n,y,n,[A],deref(A),ground(A)).
info(told,n,n,y,n,[],true,true).
info(get(A),n,n,y,n,[A],deref(A),integer(A)).
info(get0(A),n,n,y,n,[A],deref(A),integer(A)).
info(skip(A),n,n,y,n,[],deref(A),integer(A)).
info(read(A),n,n,y,n,[A],deref(A),true).
info(nl,n,n,y,n,[],true,true).
info(tab(A),n,n,y,n,[],deref(A),integer(A)).
info(put(A),n,n,y,n,[],deref(A),integer(A)).
info(print(A),n,n,y,n,[],deref(A),true).
info(write(A),n,n,y,n,[],deref(A),true).
info(writeq(A),n,n,y,n,[],deref(A),true).
info(write_canonical(A),n,n,y,n,[],deref(A),true).
info(display(A),n,n,y,n,[],deref(A),true).
info(format(A,B),n,n,y,n,[],(deref(A)',' deref(B)),ground(A)).
info(portray_clause(A),n,n,y,n,[],deref(A),true).
info(current_output(A),n,n,y,n,[A],deref(A),ground(A)).
info(open(A,B,C),n,n,y,n,[C],(deref(A)',' deref(B)',' deref(C)),ground(C)).
info(set_input(A),n,n,y,n,[],deref(A),true).
info(set_output(A),n,n,y,n,[],deref(A),true).
info(recorda(A,B,C),n,n,y,n,[B,C],(deref(A)',' deref(B)',' deref(C)),ground(C)).
info(recordz(A,B,C),n,n,y,n,[B,C],(deref(A)',' deref(B)',' deref(C)),ground(C)).
info(recorded(A,B,C),n,n,y,n,[A,B,C],(deref(A)',' deref(B)',' deref(C)),ground(C)).
info(erase(A),n,n,y,n,[],deref(A),ground(A)).
info(current_key(A,B),n,n,y,n,[A,B],(deref(A)',' deref(B)),(atomic(A)',' nonvar(B))).
info(instance(A,B),n,n,y,n,[B],(deref(A)',' deref(B)),ground(A)).
ar_m(A,B,C,D,E) :-
        D= (deref(A)',' deref(B)',' uninit_reg(C)),
        E= (integer(A)',' integer(B)',' integer(C)',' rderef(A)',' rderef(B)',' rderef(C)).
ar_m(A,B,C,D) :-
        C= (deref(A)',' uninit_reg(B)),
        D= (integer(A)',' integer(B)',' rderef(A)',' rderef(B)).
ar_mf(A,B,C,D,E) :-
        D= (deref(A)',' deref(B)',' uninit_reg(C)),
        E= (number(A)',' number(B)',' number(C)',' rderef(A)',' rderef(B)',' rderef(C)).
ar_mf(A,B,C,D) :-
        C= (deref(A)',' uninit_reg(B)),
        D= (number(A)',' number(B)',' rderef(A)',' rderef(B)).
ar_ff(A,B,C,D,E) :-
        D= (deref(A)',' deref(B)',' uninit_reg(C)),
        E= (float(A)',' float(B)',' float(C)',' rderef(A)',' rderef(B)',' rderef(C)).
rel_m(A,B,C,D) :-
        C= (deref(A)',' deref(B)),
        D= (integer(A)',' integer(B)',' rderef(A)',' rderef(B)).
rel_mf(A,B,C,D) :-
        C= (deref(A)',' deref(B)),
        D= (number(A)',' number(B)',' rderef(A)',' rderef(B)).
d_m([A],deref(A)).
d_m([A|B],(deref(A)',' C)) :-
        d_m(B,C).
rd_m([A],deref(A),rderef(A)).
rd_m([A|B],(deref(A)',' C),(rderef(A)',' D)) :-
        rd_m(B,C,D).
control((A ',' B)).
control((A;B)).
control((A->B)).
control(\+A).
control(not(A)).
branch(A) :-
        branch(A,B,C).
branch(A,B) :-
        branch(A,B,[]).
branch(fail,A,B) :-
        B=A.
branch(return,A,B) :-
        B=A.
branch(jump(A),B,C) :-
        'C'(B,A,C).
branch(jump(A,B,C,D,E),F,G) :-
        'C'(F,E,G).
branch(call(A),B,C) :-
        'C'(B,A,C).
branch(test(A,B,C,D),E,F) :-
        'C'(E,D,F).
branch(equal(A,B,C),D,E) :-
        'C'(D,C,E).
branch(unify(A,B,C,D,E),F,G) :-
        'C'(F,E,G).
branch(unify_atomic(A,B,C),D,E) :-
        'C'(D,C,E).
branch(choice(A,B,C),D,E) :-
        'C'(D,C,E).
branch(hash(A,B,C),D,E) :-
        hash_switch_labels(C,D,E).
branch(switch(A,B,C,D,E),F,G) :-
        'C'(F,C,H),
        'C'(H,D,I),
        'C'(I,E,G).
hash_switch_labels([],A,B) :-
        B=A.
hash_switch_labels([A-B|C],D,E) :-
        'C'(D,B,F),
        hash_switch_labels(C,F,E).
map_branch(jump(A),A,jump(B),B).
map_branch(jump(A,B,C,D,E),E,jump(A,B,C,D,F),F).
map_branch(call(A),A,call(B),B).
map_branch(test(A,B,C,D),D,test(A,B,C,E),E).
map_branch(equal(A,B,C),C,equal(A,B,D),D).
map_branch(unify(A,B,C,D,E),E,unify(A,B,C,D,F),F).
map_branch(unify_atomic(A,B,C),C,unify_atomic(A,B,D),D).
map_branch(choice(A,B,C),C,choice(A,B,D),D).
map_branch(hash(A,B,C),D,hash(A,B,E),F) :-
        map_hash_switch_branch(C,D,E,F).
map_branch(switch(A,B,C,D,E),C,switch(A,B,F,D,E),F).
map_branch(switch(A,B,C,D,E),D,switch(A,B,C,F,E),F).
map_branch(switch(A,B,C,D,E),E,switch(A,B,C,D,F),F).
map_hash_switch_branch([],A,[],B).
map_hash_switch_branch([A-B|C],B,[A-D|E],D) :-
        map_hash_switch_branch(C,B,E,D).
map_hash_switch_branch([A|B],C,[A|D],E) :-
        map_hash_switch_branch(B,C,D,E).
map_branches(jump(A),[A],jump(B),[B]).
map_branches(jump(A,B,C,D,E),[E],jump(A,B,C,D,F),[F]).
map_branches(call(A),[A],call(B),[B]).
map_branches(test(A,B,C,D),[D],test(A,B,C,E),[E]).
map_branches(equal(A,B,C),[C],equal(A,B,D),[D]).
map_branches(unify(A,B,C,D,E),[E],unify(A,B,C,D,F),[F]).
map_branches(unify_atomic(A,B,C),[C],unify_atomic(A,B,D),[D]).
map_branches(choice(A,B,C),[C],choice(A,B,D),[D]).
map_branches(hash(A,B,C),D,hash(A,B,E),F) :-
        map_hash_branches(C,D,E,F).
map_branches(switch(A,B,C,D,E),[C,D,E],switch(A,B,F,G,H),[F,G,H]).
map_hash_branches([],[],[],[]).
map_hash_branches([A-B|C],[B|D],[A-E|F],[E|G]) :-
        map_hash_branches(C,D,F,G).
pure_branch(A) :-
        pure_branch(A,B,C).
pure_branch(A,B) :-
        pure_branch(A,B,[]).
pure_branch(jump(A),B,C) :-
        'C'(B,A,C).
pure_branch(jump(A,B,C,D,E),F,G) :-
        'C'(F,E,G).
pure_branch(equal(A,B,C),D,E) :-
        'C'(D,C,E).
pure_branch(unify(A,B,C,D,E),F,G) :-
        'C'(F,E,G).
pure_branch(test(A,B,C,D),E,F) :-
        'C'(E,D,F).
pure_branch(switch(A,B,C,D,E),F,G) :-
        'C'(F,C,H),
        'C'(H,D,I),
        'C'(I,E,G).
pure_branch(unify_atomic(A,B,C),D,E) :-
        'C'(D,C,E).
distant_branch(fail).
distant_branch(return).
distant_branch(jump(A)).
distant_branch(switch(A,B,C,D,E)).
local_instr(A) :-
        local_instr(A,B,C).
local_instr(pragma(A),B,C) :-
        C=B.
local_instr(deref(A),B,C) :-
        'C'(B,A,C).
local_instr(deref(A,B),C,D) :-
        'C'(C,A,D).
local_instr(trail(A),B,C) :-
        'C'(B,A,C).
local_instr(move(A,B),C,D) :-
        'C'(C,A,D).
local_instr(push(A,B,C),D,E) :-
        'C'(D,A,F),
        'C'(F,B,E).
local_instr(adda(A,B,C),D,E) :-
        'C'(D,A,F),
        'C'(F,B,E).
local_instr(pad(A),B,C) :-
        'C'(B,r(h),C).
local_instr(allocate(A),B,C) :-
        C=B.
local_instr(deallocate(A),B,C) :-
        C=B.
local_instr(f2i(A,B),C,D) :-
        'C'(C,A,D).
local_instr(i2f(A,B),C,D) :-
        'C'(C,A,D).
local_instr(add(A,B,C,D),E,F) :-
        'C'(E,B,G),
        'C'(G,C,F).
local_instr(sub(A,B,C,D),E,F) :-
        'C'(E,B,G),
        'C'(G,C,F).
local_instr(mul(A,B,C,D),E,F) :-
        'C'(E,B,G),
        'C'(G,C,F).
local_instr(div(A,B,C,D),E,F) :-
        'C'(E,B,G),
        'C'(G,C,F).
local_instr(and(A,B,C,D),E,F) :-
        'C'(E,B,G),
        'C'(G,C,F).
local_instr(or(A,B,C,D),E,F) :-
        'C'(E,B,G),
        'C'(G,C,F).
local_instr(xor(A,B,C,D),E,F) :-
        'C'(E,B,G),
        'C'(G,C,F).
local_instr(sll(A,B,C,D),E,F) :-
        'C'(E,B,G),
        'C'(G,C,F).
local_instr(sra(A,B,C,D),E,F) :-
        'C'(E,B,G),
        'C'(G,C,F).
local_instr(not(A,B,C),D,E) :-
        'C'(D,B,E).
local_instr(ord(A,B),C,D) :-
        'C'(C,A,D).
local_instr(val(A,B,C),D,E) :-
        'C'(D,B,E).
local_instr(trail_bda(A),B,C) :-
        'C'(B,A,C).
local_instr(queue_sda(A,B),C,D) :-
        'C'(C,A,E),
        'C'(E,B,D).
local_instr(step,A,B) :-
        B=A.
tag_type_test(tflt,float,A,float(A)) :-
        float.
tag_type_test(tint,integer,A,integer(A)).
tag_type_test(tatm,atom,A,atom(A)).
tag_type_test(tstr,structure,A,structure(A)).
tag_type_test(tlst,cons,A,cons(A)).
tag_type_test(tvar,var,A,var(A)).
term_tag(A,tflt) :-
        float(A).
term_tag(A,tint) :-
        integer(A).
term_tag(A,tatm) :-
        atom(A).
term_tag(A,tstr) :-
        structure(A).
term_tag(A,tlst) :-
        cons(A).
pointer_tag(tstr).
pointer_tag(tlst).
pointer_tag(tvar).
tag_always(integer,tint).
tag_always(nonnegative,tpos).
tag_always(negative,tneg).
tag_always(float,tflt).
tag_always(integer(A),tint).
tag_always(nonnegative(A),tpos).
tag_always(negative(A),tneg).
tag_always(float(A),tflt).
tag(A,B,C) :-
        tag(A),
        C=B.
tag(A) :-
        tag_type_test(A,B,C,D),
        !.
tag(A,B,C,D) :-
        tag_type_test(B,A,E,F),
        D=C.
tag(A,B,C,D) :-
        tag_type_test(B,E,F,A),
        D=C.
tag(A,B) :-
        tag_type_test(B,A,C,D).
tag(A,B) :-
        tag_type_test(B,C,D,A).
test_tag(A,B) :-
        tag_type_test(B,C,D,A).
test_tag(A,B,C) :-
        tag_type_test(C,D,B,A).
term_tag(A,B,C,D) :-
        term_tag(A,B),
        D=C.
atomic_type(A) :-
        tag_type_test(B,A,C,D),
        \+pointer_tag(B),
        !.
atomic_type(number).
atomic_type(atomic).
denumerable_type(A) :-
        tag_type_test(B,A,C,D),
        \+pointer_tag(B),
        B\==float,
        !.
tag_type(A) :-
        tag_type_test(B,A,C,D).
type(A) :-
        type_test(A,B,C).
type_test(A,B,C) :-
        tag_type_test(D,A,B,C),
        !.
type_test(denumerable,A,denumerable(A)).
type_test(number,A,number(A)).
type_test(float,A,float(A)).
type_test(atomic,A,atomic(A)).
type_test(simple,A,simple(A)).
type_test(compound,A,compound(A)).
term_type(A,B) :-
        term_tag(A,C),
        tag_type_test(C,B,D,E).
term_test(A,B,C,D,E) :-
        term_test(A,B,C),
        E=D.
term_test(A,B,C) :-
        term_tag(A,D),
        tag_type_test(D,E,B,C).
arith_test(A) :-
        arith_test(A,B).
arith_test(A,B) :-
        arith_test(A,C,D,B).
arith_test(A,B,C) :-
        arith_test(A,B,C,D).
arith_test(A=:=B,A,B,eq).
arith_test(A=\=B,A,B,ne).
arith_test(A<B,A,B,lts).
arith_test(A=<B,A,B,les).
arith_test(A>=B,A,B,ges).
arith_test(A>B,A,B,gts).
special_cond(eq).
special_cond(lts).
special_cond(gts).
cond(A) :-
        cond(A,B).
cond(lts,ges).
cond(les,gts).
cond(gts,les).
cond(ges,lts).
cond(eq,ne).
cond(ne,eq).
implies(A,B) :-
        logical_simplify(not(B),C),
        mutex(A,C,left),
        !.
implies(A,B,C) :-
        logical_simplify(not(B),D),
        mutex(A,D,C),
        !.
prolog_implies(A,B) :-
        simplify(not(B),C),
        prolog_mutex(A,C,left),
        !.
prolog_implies(A,B,C) :-
        simplify(not(B),D),
        prolog_mutex(A,D,C),
        !.
mutex(A,B,C) :-
        mutex(A,B,C,logical).
prolog_mutex(A,B,C) :-
        mutex(A,B,C,prolog).
mutex(A,B,C,D) :-
        mutex2(A,B,C,D),
        !.
mutex2(fail,A,B,C).
mutex2(A,fail,B,C).
mutex2('$test'(A,0),B,C,D).
mutex2(A,'$test'(B,0),C,D).
mutex2((A->B;C),D,E,F) :-
        mutex2((A ',' B),D,E,F),
        mutex2((\+A ',' C),D,E,F).
mutex2(A,(B->C;D),E,F) :-
        mutex2(A,(B ',' C),E,F),
        mutex2(A,(\+B ',' D),E,F).
mutex2((A->B),C,D,E) :-
        mutex2(A,C,D,E).
mutex2((A->B),C,D,E) :-
        mutex2(B,C,D,E).
mutex2(A,(B->C),D,E) :-
        mutex2(A,B,D,E).
mutex2(A,(B->C),D,E) :-
        mutex2(A,C,D,E).
mutex2((A ',' B),C,D,E) :-
        mutex2(A,C,D,E).
mutex2((A ',' B),C,D,E) :-
        mutex2(B,C,D,E).
mutex2(A,(B ',' C),D,E) :-
        mutex2(A,B,D,E).
mutex2(A,(B ',' C),D,E) :-
        mutex2(A,C,D,E).
mutex2((A;B),C,D,E) :-
        mutex2(A,C,D,E),
        mutex2(B,C,D,E).
mutex2(A,(B;C),D,E) :-
        mutex2(A,B,D,E),
        mutex2(A,C,D,E).
mutex2(A,B,C,logical) :-
        logical_simplify(A,D),
        logical_simplify(B,E),
        ((   D==not(E)
        ;   E==not(D)
        )).
mutex2(A,B,C,prolog) :-
        simplify(A,D),
        simplify(B,E),
        ((   D==not(E)
        ;   E==not(D)
        )).
mutex2(not((A;B)),C,D,E) :-
        mutex2(not(A),C,D,E).
mutex2(not((A;B)),C,D,E) :-
        mutex2(not(B),C,D,E).
mutex2(A,not((B;C)),D,E) :-
        mutex2(A,not(B),D,E).
mutex2(A,not((B;C)),D,E) :-
        mutex2(A,not(C),D,E).
mutex2(not((A ',' B)),C,D,E) :-
        mutex2(not(A),C,D,E),
        mutex2(not(B),C,D,E).
mutex2(A,not((B ',' C)),D,E) :-
        mutex2(A,not(B),D,E),
        mutex2(A,not(C),D,E).
mutex2(\+ (A;B),C,D,E) :-
        mutex2(\+A,C,D,E).
mutex2(\+ (A;B),C,D,E) :-
        mutex2(\+B,C,D,E).
mutex2(A,\+ (B;C),D,E) :-
        mutex2(A,\+B,D,E).
mutex2(A,\+ (B;C),D,E) :-
        mutex2(A,\+C,D,E).
mutex2(\+ (A ',' B),C,D,E) :-
        mutex2(\+A,C,D,E),
        mutex2(\+B,C,D,E).
mutex2(A,\+ (B ',' C),D,E) :-
        mutex2(A,\+B,D,E),
        mutex2(A,\+C,D,E).
mutex2(A,not(B),C,D) :-
        u_match(A,B).
mutex2(A,not(B),C,D) :-
        u_match(B,A).
mutex2(A,not(B),C,D) :-
        u_implies(A,B).
mutex2(not(A),B,C,D) :-
        u_match(A,B).
mutex2(not(A),B,C,D) :-
        u_match(B,A).
mutex2(not(A),B,C,D) :-
        u_implies(B,A).
mutex2(A,B,C,D) :-
        encode_relop(A,E,F,G),
        encode_relop(B,H,I,J),
        check_relops(E,F,G,H,I,J).
mutex2(A,B,C,D) :-
        encode_test(A,E,F,G,H),
        encode_test(B,I,J,K,L),
        G==K,
        \+can_overlap(C,E,F,I,J,H,L).
mutex2(A,B,C,D) :-
        encode_name_arity(A,E,F,G,H),
        encode_name_arity(B,I,J,K,L),
        E==I,
        check_name_arity(H,L,F,G,J,K).
u_match(trail(A),trail_if_var(B)) :-
        A==B.
u_match(uninit(A),uninit(mem,B)) :-
        A==B.
u_match(uninit(A),uninit(mem,B,C)) :-
        A==B.
u_match(uninit(mem,A),uninit(mem,B,C)) :-
        A==B.
u_match(uninit(reg,A),uninit_reg(B)) :-
        A==B.
u_implies(var(A),unbound(B)) :-
        A==B.
u_implies(rderef(A),deref(B)) :-
        A==B.
u_implies(uninit(either,A),B) :-
        an_uninit_mode(B,C,D),
        A==D.
u_implies(A,B) :-
        an_uninit_mode(A,C,D),
        u_implies_goal(B,E),
        D==E.
u_implies_goal(unbound(A),A).
u_implies_goal(uninit(any,A),A).
u_implies_goal(deref(A),A).
u_implies_goal(rderef(A),A).
u_implies_goal(trail(A),A).
u_implies_goal(trail_if_var(A),A).
test(A) :-
        encode_relop(A,B,C,D),
        !.
test(A) :-
        encode_test(A,B,C,D),
        !.
test(A) :-
        encode_name_arity(A,B,C,D,E),
        !.
test_nobind(A) :-
        test(A),
        \+bind_test(A).
bind_test(A=B).
bind_test(A is B).
bind_test(functor(A,B,C)).
bind_test(A=..B).
test_varset(A,B) :-
        test_varbag(A,C),
        sort(C,B).
test_varbag(A,B) :-
        test_varbag(A,B,[]).
test_varbag(A,B,C) :-
        encode_relop(A,D,E,F,G),
        filter_vars([D,F],B,C),
        !.
test_varbag(A,B,C) :-
        encode_test(A,D,E,F,G),
        filter_vars([F],B,C),
        !.
test_varbag(A,B,C) :-
        encode_name_arity(A,D,E,F,G),
        filter_vars([D],B,C),
        !.
relational_test(A,B,C) :-
        encode_relop(A,B,D,C,arith),
        !.
atomic_value((A ',' B),C,D) :-
        atomic_value(A,C,D).
atomic_value((A ',' B),C,D) :-
        atomic_value(B,C,D).
atomic_value(A,B,C) :-
        encode_name_arity(A,D,E,F,true),
        B==D,
        F=0,
        atomic(E),
        C=E.
standard_order(A) :-
        encode_relop(A,B,C,D,stand).
encode_relop(A,B,C,D) :-
        encode_relop(A,B,C,D,E).
encode_relop('$name_arity'(A,B,C),A,2,B,unify) :-
        atomic(B),
        C==0.
encode_relop(functor(A,B,C),A,2,B,unify) :-
        number(B),
        C==0.
encode_relop(functor(A,B,C),A,2,B,unify) :-
        atom(B),
        C==0.
encode_relop(functor(A,B,C),A,2,B,unify) :-
        var(B),
        C==0.
encode_relop(functor(A,B,C),C,2,D,unify) :-
        nonvar(A),
        functor(A,E,D).
encode_relop(functor(A,B,C),B,2,D,unify) :-
        nonvar(A),
        functor(A,D,E).
encode_relop(A>B,A,1,B,arith).
encode_relop(A@>B,A,1,B,stand).
encode_relop(A=:=B,A,2,B,arith).
encode_relop(A==B,A,2,B,stand).
encode_relop(A=B,A,2,B,unify).
encode_relop(A is B,A,2,B,arith).
encode_relop(A>=B,A,3,B,arith).
encode_relop(A@>=B,A,3,B,stand).
encode_relop(A<B,A,4,B,arith).
encode_relop(A@<B,A,4,B,stand).
encode_relop(A=\=B,A,5,B,arith).
encode_relop(A\==B,A,5,B,stand).
encode_relop(A\=B,A,5,B,unify).
encode_relop(A=<B,A,6,B,arith).
encode_relop(A@=<B,A,6,B,stand).
encode_relop(not(A),B,C,D,E) :-
        nonvar(A),
        encode_relop(A,B,F,D,E),
        negate_relop(F,C).
encode_relop(\+A,B,C,D,E) :-
        nonvar(A),
        encode_relop(A,B,F,D,E),
        negate_relop(F,C).
check_relops(A,B,C,D,E,F) :-
        A==F,
        flip(E,G),
        get_relop(B,G,H),
        test_relop(C,H,D).
check_relops(A,B,C,D,E,F) :-
        A==D,
        get_relop(B,E,G),
        test_relop(C,G,F).
check_relops(A,B,C,D,E,F) :-
        C==F,
        flip(B,G),
        flip(E,H),
        get_relop(G,H,I),
        test_relop(A,I,D).
check_relops(A,B,C,D,E,F) :-
        C==D,
        flip(B,G),
        get_relop(G,E,H),
        test_relop(A,H,F).
flip(A,B) :-
        B is(A/\1)<<2\/ (A/\2)\/(A/\4)>>2.
negate_relop(A,B) :-
        B is\(A)/\7.
get_relop(1,1,0).
get_relop(1,2,3).
get_relop(1,3,0).
get_relop(1,4,3).
get_relop(1,5,0).
get_relop(1,6,3).
get_relop(2,1,6).
get_relop(2,2,5).
get_relop(2,3,4).
get_relop(2,4,3).
get_relop(2,5,2).
get_relop(2,6,1).
get_relop(3,1,0).
get_relop(3,2,1).
get_relop(3,3,0).
get_relop(3,4,3).
get_relop(3,5,0).
get_relop(3,6,1).
get_relop(4,1,6).
get_relop(4,2,6).
get_relop(4,3,6).
get_relop(4,4,0).
get_relop(4,5,0).
get_relop(4,6,0).
get_relop(5,1,0).
get_relop(5,2,2).
get_relop(5,3,0).
get_relop(5,4,0).
get_relop(5,5,0).
get_relop(5,6,0).
get_relop(6,1,6).
get_relop(6,2,4).
get_relop(6,3,4).
get_relop(6,4,0).
get_relop(6,5,0).
get_relop(6,6,0).
op_table(A,B,0) :-
        lt(A),
        lt(B).
op_table(A,B,6) :-
        lt(A),
        eq(B).
op_table(A,B,6) :-
        lt(A),
        gt(B).
op_table(A,B,3) :-
        eq(A),
        lt(B).
op_table(A,B,5) :-
        eq(A),
        eq(B).
op_table(A,B,6) :-
        eq(A),
        gt(B).
op_table(A,B,3) :-
        gt(A),
        lt(B).
op_table(A,B,3) :-
        gt(A),
        eq(B).
op_table(A,B,0) :-
        gt(A),
        gt(B).
lt(A) :-
        4 is 4/\A.
eq(A) :-
        2 is 2/\A.
gt(A) :-
        1 is 1/\A.
test_relop(A,B,C) :-
        strong_compare(A,D,C),
        0 is\(B)/\7/\D.
strong_compare(A,2,B) :-
        A==B,
        !.
strong_compare(A,7,B) :-
        A\==B,
        var(A),
        !.
strong_compare(A,7,B) :-
        A\==B,
        var(B),
        !.
strong_compare(A,B,C) :-
        A\==C,
        nonvar(A),
        nonvar(C),
        !,
        functor(A,D,E),
        functor(C,F,G),
        weak_compare(E/D,H,G/F),
        ((   H=2 ->
            strong_compare_args(1,E,A,B,C)
        ;   B=H
        )).
strong_compare_args(A,B,C,2,D) :-
        A>B,
        !.
strong_compare_args(A,B,C,D,E) :-
        A=<B,
        !,
        arg(A,C,F),
        arg(A,E,G),
        strong_compare(F,H,G),
        ((   H=7 ->
            D=H
        ;   H=2 ->
            I is A+1,
            strong_compare_args(I,B,C,D,E)
        ;   D=H
        )).
weak_compare(A,4,B) :-
        A@<B.
weak_compare(A,2,B) :-
        A==B.
weak_compare(A,1,B) :-
        A@>B.
get_type_test(A,B,'$test'(B,C)) :-
        get_type(A,B,511,C).
get_tag(A,B,C) :-
        get_type(A,B,511,D),
        bitmap_type(D,E),
        tag(E,C).
get_type((A ',' B),C,D,E) :- !,
        get_type(A,C,D,F),
        get_type(B,C,F,E).
get_type(A,B,C,D) :-
        (encode_test(A,E,F,G,H),
        B==G),
        !,
        and_bits(E,C,D).
get_type(A,B,C,D) :-
        D=C.
and_bits(A,B,C) :-
        C is A/\B.
conj_test(A,B,'$test'(C,D)) :-
        encode_test(A,E,F,C,G),
        encode_test(B,H,I,J,K),
        C==J,
        !,
        D is E/\H.
disj_test(A,B,'$test'(C,D)) :-
        encode_test(A,E,F,C,G),
        encode_test(B,H,I,J,K),
        C==J,
        !,
        D is E\/H.
not_test(A,'$test'(B,C)) :-
        encode_test(A,D,C,B,E),
        !.
bitmap_test(A,'$test'(B,C)) :-
        encode_test(A,C,D,B,E),
        !.
merge_test(A,'$test'(B,C)) :-
        exact_bitmap(A,B,C),
        !.
merge_test((A ',' B),C) :-
        merge_test(A,D),
        merge_test(B,E),
        !,
        conj_test(D,E,C).
merge_test((A;B),C) :-
        merge_test(A,D),
        merge_test(B,E),
        !,
        disj_test(D,E,C).
merge_test(\+A,B) :-
        merge_test(A,C),
        !,
        not_test(C,B).
bitmap_simplify('$test'(A,0),fail).
bitmap_simplify('$test'(A,511),true).
bitmap_combine('$test'(A,B),C,D) :-
        bitmap_combine(C,A,B,D).
bitmap_combine('$test'(A,B),C,D,'$test'(A,E)) :-
        C==A,
        !,
        E is B/\D.
bitmap_combine((A ',' B),C,D,(E ',' B)) :-
        bitmap_combine(A,C,D,E),
        !.
bitmap_combine((A ',' B),C,D,(A ',' E)) :-
        bitmap_combine(B,C,D,E),
        !.
bitmap_name_arity(2,A,'.',2) :- !.
bitmap_name_arity(64,A,[],0) :- !.
bitmap_name_arity(A,B,B,0) :-
        A=\=0,
        A/\259=:=0.
i2f_formula((A ',' B),C,(D ',' E)) :- !,
        i2f_formula(A,C,D),
        i2f_formula(B,C,E).
i2f_formula((A;B),C,(D;E)) :- !,
        i2f_formula(A,C,D),
        i2f_formula(B,C,E).
i2f_formula(not(A),B,not(C)) :- !,
        f2i_formula(A,B,C).
i2f_formula('$test'(A,B),C,'$test'(A,D)) :-
        C==A,
        !,
        ((   B/\48=\=0 ->
            E is B/\463,
            D is E\/12
        ;   D=B
        )).
i2f_formula(integer(A),B,float(A)) :-
        B==A,
        !.
i2f_formula(nonnegative(A),B,float(A)) :-
        B==A,
        !.
i2f_formula(negative(A),B,float(A)) :-
        B==A,
        !.
i2f_formula(denumerable(A),B,atomic(A)) :-
        B==A,
        !.
i2f_formula(A=B,C,A=D) :-
        C==A,
        integer(B),
        !,
        D is float(B).
i2f_formula(A=B,C,B=D) :-
        C==B,
        integer(A),
        !,
        D is float(A).
i2f_formula(A==B,C,A==D) :-
        C==A,
        integer(B),
        !,
        D is float(B).
i2f_formula(A==B,C,B==D) :-
        C==B,
        integer(A),
        !,
        D is float(A).
i2f_formula(A=:=B,C,A==D) :-
        C==A,
        integer(B),
        !,
        D is float(B).
i2f_formula(A=:=B,C,B==D) :-
        C==B,
        integer(A),
        !,
        D is float(A).
i2f_formula(A,B,A).
f2i_formula((A ',' B),C,(D ',' E)) :- !,
        f2i_formula(A,C,D),
        f2i_formula(B,C,E).
f2i_formula((A;B),C,(D;E)) :- !,
        f2i_formula(A,C,D),
        f2i_formula(B,C,E).
f2i_formula(not(A),B,not(C)) :- !,
        i2f_formula(A,B,C).
f2i_formula('$test'(A,B),C,'$test'(A,D)) :-
        C==A,
        !,
        ((   B/\12=\=0 ->
            E is B/\499,
            D is E\/48
        ;   D=B
        )).
f2i_formula(float(A),B,integer(A)) :-
        B==A,
        !.
f2i_formula(atomic(A),B,denumerable(A)) :-
        B==A,
        !.
f2i_formula(A=B,C,A=D) :-
        C==A,
        !,
        D is integer(B).
f2i_formula(A=B,C,B=D) :-
        C==B,
        !,
        D is integer(A).
f2i_formula(A==B,C,A==D) :-
        C==A,
        !,
        D is integer(B).
f2i_formula(A==B,C,B==D) :-
        C==B,
        !,
        D is integer(A).
f2i_formula(A=:=B,C,A==D) :-
        C==A,
        !,
        D is integer(B).
f2i_formula(A=:=B,C,B==D) :-
        C==B,
        !,
        D is integer(A).
f2i_formula(A,B,A).
test_to_disj('$test'(A,B),A,C) :- !,
        bitmap_to_disj(A,B,C).
test_to_disj(A,B,C) :-
        exact_bitmap(A,B,D),
        E=D,
        bitmap_to_disj(B,E,C).
bitmap_to_disj(A,B,C) :-
        bitmap_to_disj(B,B,A,C,fail).
bitmap_to_disj(0,A,B,C,D) :- !,
        D=C.
bitmap_to_disj(A,B,C,D,E) :-
        A=\=0,
        exact_bitmap(F,C,G),
        \+complex_bitmap(F),
        0=:=G/\ \(B),
        H is A/\ \(G),
        H=\=A,
        !,
        di(F,D,I),
        bitmap_to_disj(H,B,C,I,E).
bitmap_to_disj(A,B,C,D,E) :-
        error(['Could not convert bitmap ''',A,''' to a disjunction.',nl,'Replacing by fail.']),
        E=D.
exact_bitmap(A) :-
        exact_bitmap(A,B,C).
exact_bitmap(A,B) :-
        exact_bitmap(A,C,B).
exact_bitmap(nonvar(A),A,255).
exact_bitmap(atom(A),A,192).
exact_bitmap(var(A),A,256).
exact_bitmap(cons(A),A,2).
exact_bitmap(structure(A),A,1).
exact_bitmap(nil(A),A,64).
exact_bitmap(A==B,A,64) :-
        B==[].
exact_bitmap(A==B,B,64) :-
        A==[].
exact_bitmap(negative(A),A,16).
exact_bitmap(nonnegative(A),A,32).
exact_bitmap(denumerable(A),A,240).
exact_bitmap(float(A),A,12).
exact_bitmap(simple(A),A,508).
exact_bitmap(compound(A),A,3).
exact_bitmap(list(A),A,66).
exact_bitmap(atomic(A),A,252).
exact_bitmap(number(A),A,60).
exact_bitmap(integer(A),A,48).
exact_bitmap('$atom_nonnil'(A),A,128).
complex_bitmap(simple(A)).
complex_bitmap(compound(A)).
complex_bitmap(list(A)).
complex_bitmap(atomic(A)).
complex_bitmap(number(A)).
complex_bitmap(denumerable(A)).
complex_bitmap(negative(A)).
complex_bitmap(nonnegative(A)).
bitmap_type(256,var).
bitmap_type(2,cons).
bitmap_type(1,structure).
bitmap_type(192,atom).
bitmap_type(64,atom).
bitmap_type(128,atom).
bitmap_type(48,integer).
bitmap_type(16,integer).
bitmap_type(32,integer).
bitmap_type(12,float).
ground_set(A,B) :-
        ground_bag(A,C,[]),
        filter_vars_set(C,B).
ground_bag((A;B),C,D) :- !,
        ground_set(A,E),
        ground_set(B,F),
        intersectv(E,F,G),
        difflist(G,C,D).
ground_bag((A ',' B),C,D) :- !,
        ground_bag(A,C,E),
        ground_bag(B,E,D).
ground_bag(A,B,C) :-
        encode_relop(A,D,E,F,arith),
        !,
        'C'(B,D,G),
        'C'(G,F,C).
ground_bag(A,B,C) :-
        (encode_test(A,D,E,F,G),
        0=:=D/\259),
        !,
        'C'(B,F,C).
ground_bag(ground(A),B,C) :- !,
        'C'(B,A,C).
ground_bag(A,B,C) :-
        C=B.
nonvar_set(A,B) :-
        nonvar_bag(A,C,[]),
        filter_vars_set(C,B).
nonvar_bag((A;B),C,D) :- !,
        nonvar_set(A,E),
        nonvar_set(B,F),
        intersectv(E,F,G),
        difflist(G,C,D).
nonvar_bag((A ',' B),C,D) :- !,
        nonvar_bag(A,C,E),
        nonvar_bag(B,E,D).
nonvar_bag(A,B,C) :-
        (encode_test(A,D,E,F,G),
        0=:=D/\256),
        !,
        'C'(B,F,C).
nonvar_bag(A,B,C) :-
        C=B.
deref_set(A,B) :-
        deref_bag(A,C,[]),
        filter_vars_set(C,B).
deref_bag((A;B),C,D) :- !,
        deref_set(A,E),
        deref_set(B,F),
        intersectv(E,F,G),
        difflist(G,C,D).
deref_bag((A ',' B),C,D) :- !,
        deref_bag(A,C,E),
        deref_bag(B,E,D).
deref_bag(rderef(A),B,C) :- !,
        'C'(B,A,C).
deref_bag(deref(A),B,C) :- !,
        'C'(B,A,C).
deref_bag(A,B,C) :-
        C=B.
rderef_set(A,B) :-
        rderef_bag(A,C,[]),
        filter_vars_set(C,D),
        simple_set(A,E),
        deref_set(A,F),
        intersectv(E,F,G),
        unionv(G,D,B).
rderef_bag((A;B),C,D) :- !,
        rderef_set(A,E),
        rderef_set(B,F),
        intersectv(E,F,G),
        difflist(G,C,D).
rderef_bag((A ',' B),C,D) :- !,
        rderef_bag(A,C,E),
        rderef_bag(B,E,D).
rderef_bag(rderef(A),B,C) :- !,
        'C'(B,A,C).
rderef_bag(A,B,C) :-
        C=B.
atomic_set(A,B) :-
        atomic_bag(A,C,[]),
        filter_vars_set(C,B).
atomic_bag((A;B),C,D) :- !,
        atomic_set(A,E),
        atomic_set(B,F),
        intersectv(E,F,G),
        difflist(G,C,D).
atomic_bag((A ',' B),C,D) :- !,
        atomic_bag(A,C,E),
        atomic_bag(B,E,D).
atomic_bag(A,B,C) :-
        encode_relop(A,D,E,F,arith),
        !,
        'C'(B,D,G),
        'C'(G,F,C).
atomic_bag(A,B,C) :-
        (encode_test(A,D,E,F,G),
        0=:=D/\259),
        !,
        'C'(B,F,C).
atomic_bag(A,B,C) :-
        C=B.
simple_set(A,B) :-
        simple_bag(A,C,[]),
        filter_vars_set(C,B).
simple_bag((A;B),C,D) :- !,
        simple_set(A,E),
        simple_set(B,F),
        intersectv(E,F,G),
        difflist(G,C,D).
simple_bag((A ',' B),C,D) :- !,
        simple_bag(A,C,E),
        simple_bag(B,E,D).
simple_bag(A,B,C) :-
        encode_relop(A,D,E,F,arith),
        !,
        'C'(B,D,G),
        'C'(G,F,C).
simple_bag(A,B,C) :-
        (encode_test(A,D,E,F,G),
        0=:=D/\3),
        !,
        'C'(B,F,C).
simple_bag(A,B,C) :-
        C=B.
encode_test(A,B,C,D) :-
        encode_test(A,B,C,D,E).
subsuming_test(A,B,C,true) :-
        encode_test(A,D,E,F,n),
        type_test(C,F,B),
        encode_test(B,G,H,F,n),
        0=:= \(G)/\D.
subsuming_test(A,not(B),C,false) :-
        encode_test(A,D,E,F,n),
        type_test(C,F,B),
        encode_test(B,G,H,F,n),
        0=:= \(H)/\D.
encode_test('$test'(A,B),B,C,A,n) :-
        nonvar(B),
        C is\(B)/\511.
encode_test('$name_arity'(A,B,C),128,511,A,n) :-
        atom(B),
        B\==[],
        C==0.
encode_test('$name_arity'(A,B,C),64,447,A,n) :-
        B==[],
        C==0.
encode_test('$name_arity'(A,B,C),32,511,A,n) :-
        nonnegative(B),
        C==0.
encode_test('$name_arity'(A,B,C),16,511,A,n) :-
        negative(B),
        C==0.
encode_test('$name_arity'(A,B,C),8,511,A,n) :-
        number(B),
        \+integer(B),
        C==0,
        B>=0.
encode_test('$name_arity'(A,B,C),4,511,A,n) :-
        number(B),
        \+integer(B),
        C==0,
        B<0.
encode_test('$name_arity'(A,B,C),2,509,A,n) :-
        atom(B),
        integer(C),
        B='.',
        C=:=2.
encode_test('$name_arity'(A,B,C),1,511,A,n) :-
        atom(B),
        integer(C),
        C>0,
        ((   B\=='.'
        ;   C=\=2
        )).
encode_test(functor(A,B,C),128,511,A,y) :-
        atom(B),
        B\==[],
        C==0.
encode_test(functor(A,B,C),64,447,A,y) :-
        B==[],
        C==0.
encode_test(functor(A,B,C),32,511,A,y) :-
        nonnegative(B),
        C==0.
encode_test(functor(A,B,C),16,511,A,y) :-
        negative(B),
        C==0.
encode_test(functor(A,B,C),8,511,A,y) :-
        number(B),
        \+integer(B),
        C==0,
        B>=0.
encode_test(functor(A,B,C),4,511,A,y) :-
        number(B),
        \+integer(B),
        C==0,
        B<0.
encode_test(functor(A,B,C),2,509,A,y) :-
        atom(B),
        integer(C),
        B='.',
        C=:=2.
encode_test(functor(A,B,C),1,511,A,y) :-
        atom(B),
        integer(C),
        C>0,
        ((   B\=='.'
        ;   C=\=2
        )).
encode_test(functor(A,B,C),32,511,C,y) :-
        atomic(A).
encode_test(functor(A,B,C),32,511,C,y) :-
        compound(A).
encode_test(functor(A,B,C),128,511,B,y) :-
        atom(A),
        A\==[].
encode_test(functor(A,B,C),64,447,B,y) :-
        A==[].
encode_test(functor(A,B,C),32,511,B,y) :-
        nonnegative(A).
encode_test(functor(A,B,C),16,511,B,y) :-
        negative(A).
encode_test(functor(A,B,C),192,511,B,y) :-
        compound(A).
encode_test(functor(A,B,C),252,511,B,y).
encode_test(functor(A,B,C),32,511,C,y).
encode_test(A=..B,255,511,A,y).
encode_test(A=..B,2,511,B,y).
encode_test(var(A),256,255,A,n).
encode_test(nonvar(A),255,256,A,n).
encode_test(ground(A),255,259,A,n).
encode_test(atom(A),192,319,A,n).
encode_test('$atom_nonnil'(A),128,383,A,n).
encode_test(nil(A),64,447,A,n).
encode_test(integer(A),48,463,A,n).
encode_test(negative(A),16,495,A,n).
encode_test(nonnegative(A),32,479,A,n).
encode_test(number(A),60,451,A,n).
encode_test(denumerable(A),240,271,A,n).
encode_test(float(A),12,499,A,n).
encode_test(atomic(A),252,259,A,n).
encode_test(list(A),66,445,A,n).
encode_test(cons(A),2,509,A,n).
encode_test(structure(A),1,510,A,n).
encode_test(compound(A),3,508,A,n).
encode_test(simple(A),508,3,A,n).
encode_test(A is B,60,255,A,y).
encode_test(A,B,C,D,n) :-
        sign_flags(A,B,C,D).
encode_test(A,60,60,B,n) :-
        \+sign_flags(A,C,D,E),
        arith_test(A,B,F).
encode_test(A,60,60,B,n) :-
        \+sign_flags(A,C,D,E),
        arith_test(A,F,B).
encode_test(A=B,C,D,A,y) :-
        type_flags(B,E,D),
        C is 0\/E.
encode_test(A=B,C,D,B,y) :-
        type_flags(A,E,D),
        C is 0\/E.
encode_test(A\=B,C,D,A,n) :-
        type_flags(B,E,C),
        D is 256\/E.
encode_test(A\=B,C,D,B,n) :-
        type_flags(A,E,C),
        D is 256\/E.
encode_test(A==B,C,D,A,n) :-
        type_flags(B,C,E),
        D is 256\/E.
encode_test(A==B,C,D,B,n) :-
        type_flags(A,C,E),
        D is 256\/E.
encode_test(A\==B,C,D,A,n) :-
        type_flags(B,D,E),
        C is 256\/E.
encode_test(A\==B,C,D,B,n) :-
        type_flags(A,D,E),
        C is 256\/E.
encode_test(not(A),B,C,D,E) :-
        nonvar(A),
        encode_test(A,C,B,D,E).
encode_test(\+A,B,C,D,n) :-
        nonvar(A),
        encode_test(A,C,B,D,E).
type_flags(A,128,255) :-
        atom(A),
        A\==[].
type_flags(A,64,191) :-
        nil(A).
type_flags(A,32,255) :-
        nonnegative(A).
type_flags(A,16,255) :-
        negative(A).
type_flags(A,8,255) :-
        float(A),
        A>=0.
type_flags(A,4,255) :-
        float(A),
        A<0.
type_flags(A,2,255) :-
        cons(A).
type_flags(A,1,255) :-
        structure(A).
sign_flags(A>B,C,D,A) :-
        number(B),
        B>=0,
        sign_bits(C,D).
sign_flags(A>=B,C,D,A) :-
        number(B),
        B>=0,
        sign_bits(C,D).
sign_flags(A<B,C,D,B) :-
        number(A),
        A>=0,
        sign_bits(C,D).
sign_flags(A=<B,C,D,B) :-
        number(A),
        A>=0,
        sign_bits(C,D).
sign_flags(A>B,C,D,B) :-
        number(A),
        A=<0,
        sign_bits(D,C).
sign_flags(A>=B,C,D,B) :-
        number(A),
        A<0,
        sign_bits(D,C).
sign_flags(A<B,C,D,A) :-
        number(B),
        B=<0,
        sign_bits(D,C).
sign_flags(A=<B,C,D,A) :-
        number(B),
        B<0,
        sign_bits(D,C).
sign_flags(A=:=B,C,D,B) :-
        number(A),
        A>=0,
        sign_bits(C,D).
sign_flags(A=:=B,C,D,A) :-
        number(B),
        B>=0,
        sign_bits(C,D).
sign_flags(A=:=B,C,D,B) :-
        number(A),
        A<0,
        sign_bits(D,C).
sign_flags(A=:=B,C,D,A) :-
        number(B),
        B<0,
        sign_bits(D,C).
sign_bits(40,20).
can_overlap(A,B,C,D,E,F,G) :-
        0=\=B/\D.
can_overlap(left,A,B,C,D,E,y) :-
        0=\=256/\A.
can_overlap(right,A,B,C,D,y,E) :-
        0=\=256/\C.
can_overlap(before,A,B,C,D,E,y) :-
        0=\=256/\A.
can_overlap(before,A,B,C,D,y,E) :-
        0=\=256/\C.
left_overlap(A,B,C,D) :-
        0=\=A/\ (C\/ \(C\/D)).
right_overlap(A,B,C,D) :-
        0=\=C/\ (A\/ \(A\/B)).
encode_name_arity('$test'(A,B),C,D,E,true) :-
        bitmap_name_arity(B,C,D,E).
encode_name_arity(A=..B,B,'.',2,true).
encode_name_arity(A=B,A,C,D,true) :-
        nonvar(B),
        functor(B,C,D).
encode_name_arity(A=B,B,C,D,true) :-
        nonvar(A),
        functor(A,C,D).
encode_name_arity(A==B,A,C,D,true) :-
        nonvar(B),
        functor(B,C,D).
encode_name_arity(A==B,B,C,D,true) :-
        nonvar(A),
        functor(A,C,D).
encode_name_arity(A=:=B,A,C,D,true) :-
        number(B),
        functor(B,C,D).
encode_name_arity(A=:=B,B,C,D,true) :-
        number(A),
        functor(A,C,D).
encode_name_arity(A=\=B,A,not(C),not(D),false) :-
        number(B),
        functor(B,C,D).
encode_name_arity(A=\=B,B,not(C),not(D),false) :-
        number(A),
        functor(A,C,D).
encode_name_arity(A\==B,A,not(C),not(D),false) :-
        atomic(B),
        functor(B,C,D).
encode_name_arity(A\==B,B,not(C),not(D),false) :-
        atomic(A),
        functor(A,C,D).
encode_name_arity(functor(A,B,C),A,B,C,true).
encode_name_arity(functor(A,B,C),B,B,0,true) :-
        var(A).
encode_name_arity(functor(A,B,C),B,D,0,true) :-
        nonvar(A),
        functor(A,D,E).
encode_name_arity(functor(A,B,C),C,C,0,true) :-
        var(A).
encode_name_arity(functor(A,B,C),C,D,0,true) :-
        nonvar(A),
        functor(A,E,D).
encode_name_arity('$name_arity'(A,B,C),A,B,C,true).
encode_name_arity(atom(A),A,A,0,true).
encode_name_arity('$atom_nonnil'(A),A,A,0,true).
encode_name_arity(nil(A),A,[],0,true).
encode_name_arity(integer(A),A,A,0,true).
encode_name_arity(negative(A),A,A,0,true).
encode_name_arity(nonnegative(A),A,A,0,true).
encode_name_arity(float(A),A,A,0,true).
encode_name_arity(number(A),A,A,0,true).
encode_name_arity(atomic(A),A,A,0,true).
encode_name_arity(cons(A),A,'.',2,true).
encode_name_arity(not(A),B,C,D,E) :-
        nonvar(A),
        \+invalid_negation(A),
        encode_name_arity(A,B,F,G,H),
        negate(F,C),
        negate(G,D),
        negate_boolean(H,E).
invalid_negation(A=..B).
invalid_negation(A=B).
invalid_negation(A\=B).
invalid_negation(A==B) :-
        \+one_atomic(A,B).
invalid_negation(A\==B) :-
        \+one_atomic(A,B).
one_atomic(A,B) :-
        atomic(A).
one_atomic(A,B) :-
        atomic(B).
negate(A,B) :-
        nonvar(A),
        A=not(B),
        !.
negate(A,not(A)) :-
        var(A),
        !.
negate(A,not(A)) :-
        \+A=not(B),
        !.
check_name_arity(true,true,A,B,C,D) :-
        ((   check_different(A,C)
        ;   check_different(B,D)
        )),
        !.
check_name_arity(true,false,A,B,C,D) :-
        check_different(A,C),
        check_different(B,D).
check_name_arity(false,true,A,B,C,D) :-
        check_different(A,C),
        check_different(B,D).
check_different(A,B) :-
        atomic(A),
        atomic(B),
        A\==B.
check_different(A,B) :-
        nonvar(A),
        A=not(C),
        atomic(C),
        C==B.
check_different(A,B) :-
        nonvar(B),
        B=not(C),
        atomic(C),
        A==C.
negate_boolean(true,false).
negate_boolean(false,true).
ctest(A,B,C,D) :-
        ctest(A,B),
        D=C.
ctest(A,B,B) :-
        ctest(A,B).
ctest(A,B) :-
        prolog_implies(B,A).
nonvartest(A,B) :-
        ctest(nonvar(A),B).
vartest(A,B) :-
        ctest(var(A),B).
rtest_in(A,B,C,D,E,F) :-
        rtest_in(A,B,C,G,D,E,F).
rtest_in(A,B,C,C,D,E,F) :-
        core_rtest(A,B,D,C,G,no_update,E,F).
rtests_in(A,B,C,C,D,E,F) :-
        \+A= (G ',' H),
        !,
        rtest_in(A,B,C,D,E,F).
rtests_in((A ',' B),C,D,D,E,F,G) :- !,
        rtest_in(A,C,D,E,F,H),
        rtests_in(B,C,D,I,E,H,G).
rtest(A,B,C,D,E,F,G) :-
        core_rtest(A,B,E,C,D,update,F,G).
rtest_in_deref(A,B,[pref,A,B|C],C,D,D,E,F) :-
        (var(A),
        \+prolog_implies(D,deref(A))),
        !,
        'C'(E,deref(A,B),F).
rtest_in_deref(A,A,B,B,C,C,D,E) :-
        E=D.
rtest_deref(A,B,[pref,A,B|C],C,D,E,F,G) :-
        (var(A),
        \+prolog_implies(D,deref(A))),
        !,
        'C'(F,deref(A,B),G),
        update_formula(deref(B),D,E).
rtest_deref(A,A,B,B,C,C,D,E) :-
        E=D.
rtests(A,B,C,D,E,F,G) :-
        \+A= (H ',' I),
        !,
        rtest(A,B,C,D,E,F,G).
rtests((A ',' B),C,D,E,F,G,H) :- !,
        rtest(A,C,D,I,F,G,J),
        rtests(B,C,I,E,F,J,H).
rtest_1(true,A,B,B,C,D) :- !,
        D=C.
rtest_1(A,B,C,D,E,F) :-
        arg(1,A,G),
        rtest(A,G,C,D,B,E,F).
rtests_1(A,B,C,D,E,F) :-
        \+A= (G ',' H),
        !,
        rtest_1(A,B,C,D,E,F).
rtests_1((A ',' B),C,D,E,F,G) :- !,
        rtest_1(A,C,D,H,F,I),
        rtests_1(B,C,H,E,I,G).
core_rtest(A,B,C,D,E,F,G,H) :-
        \+prolog_implies(D,A),
        expand_test(A,I,B,D,C,G,H),
        var(I),
        !,
        update_choice(F,A,D,E).
core_rtest(A,B,C,D,D,E,F,G) :-
        G=F.
rtest_m(A,B,C,D,E,F) :-
        rtest_m_nf(A,B,C,E,F),
        update_formula(A,C,D).
rtests_m(A,B,C,D,E,F) :-
        rtests_m_nf(A,B,C,E,F),
        update_formula(A,C,D).
rtest_m_nf(A,'$varlist'([]),fail,B,C) :- !,
        'C'(B,fail,C).
rtest_m_nf(A,B,C,D,E) :-
        expand(A,A,B,C,F,D,E).
rtests_m_nf((A ',' B),(C ',' D),E,F,G) :- !,
        rtest_m_nf(A,C,E,F,H),
        rtests_m_nf(B,D,E,H,G).
rtests_m_nf(A,B,C,D,E) :-
        rtest_m_nf(A,B,C,D,E).
update_choice(no_update,A,B,B) :- !.
update_choice(update,A,B,C) :-
        update_formula(A,B,C).
expand_test(A,B,C,D,E) :-
        expand_test(A,B,C,fail,D,E).
expand_test(A,B,C,D,E,F) :-
        (prolog_implies(C,A),
        !),
        F=E.
expand_test(A,B,C,D,E,F) :-
        prolog_implies(C,not(A)),
        !,
        'C'(E,jump(D),F).
expand_test(A,B,C,D,E,F) :-
        expand_test(A,G,B,C,D,E,F).
expand_test(deref(A),A,B,C,D,E,F) :- !,
        'C'(E,deref(B,B),F).
expand_test(trail(A),A,B,C,D,E,F) :- !,
        'C'(E,trail(B),F).
expand_test(trail_if_var(A),A,B,C,D,E,F) :- !,
        tag(var,G),
        'C'(E,test(ne,G,B,H),I),
        'C'(I,trail(B),J),
        'C'(J,label(H),F).
expand_test(nil(A),A,B,C,D,E,F) :- !,
        'C'(E,equal(B,G^[],D),F),
        tag(atom,G).
expand_test(A==B,A,C,D,E,F,G) :-
        atomic(B),
        !,
        atomic_word(B,H),
        'C'(F,equal(C,H,E),G).
expand_test(A==B,B,C,D,E,F,G) :-
        atomic(A),
        !,
        atomic_word(A,H),
        'C'(F,equal(C,H,E),G).
expand_test(negative(A),A,B,C,D,E,F) :- !,
        expand_test(integer(A),A,B,G,D,E,H),
        arith_test(I>=J,K),
        'C'(H,jump(ti,K,B,tint^0,D),F).
expand_test(nonnegative(A),A,B,C,D,E,F) :- !,
        expand_test(integer(A),A,B,G,D,E,H),
        arith_test(I<J,K),
        'C'(H,jump(ti,K,B,tint^0,D),F).
expand_test(number(A),A,B,C,D,E,F) :-
        \+float,
        !,
        'C'(E,test(ne,G,B,D),F),
        tag(integer,G).
expand_test(A,B,C,D,E,F,G) :-
        test_tag(A,B,H),
        !,
        'C'(F,test(ne,H,C,E),G).
expand_test('$atom_nonnil'(A),A,B,C,D,E,F) :- !,
        tag(atom,G),
        'C'(E,test(ne,G,B,D),H),
        'C'(H,equal(B,G^[],I),J),
        'C'(J,jump(D),K),
        'C'(K,label(I),F).
expand_test(float(A),A,B,C,D,E,F) :-
        \+float,
        !,
        'C'(E,jump(D),F).
expand_test(nonvar(A),A,B,C,D,E,F) :- !,
        'C'(E,test(eq,G,B,D),F),
        tag(var,G).
expand_test(functor(A,B,C),A,D,E,F,G,H) :-
        (atom(B),
        integer(C),
        B=='.',
        C==2),
        ctest(nonvar(A),E,G,I),
        !,
        'C'(I,test(ne,J,D,F),H),
        tag(cons,J).
expand_test(functor(A,B,C),A,D,E,F,G,H) :-
        (atom(B),
        integer(C),
        C>0,
        ((   B\=='.'
        ;   C\==2
        ))),
        ctest(nonvar(A),E,G,I),
        !,
        tag(atom,J,I,K),
        test_one_tag(structure(A),D,E,F,K,L),
        tag(structure,M),
        'C'(L,pragma(tag(D,M)),N),
        'C'(N,equal([D],J^ (B/C),F),H).
expand_test(functor(A,B,C),A,D,E,F,G,H) :-
        (atomic(B),
        integer(C),
        C==0),
        ctest(nonvar(A),E,G,I),
        !,
        term_tag(A,J,I,K),
        'C'(K,equal(D,J^B,F),H).
expand_test('$name_arity'(A,B,C),A,D,E,F,G,H) :-
        (atom(B),
        integer(C),
        B=='.',
        C==2),
        !,
        'C'(G,test(ne,I,D,F),H),
        tag(cons,I).
expand_test('$name_arity'(A,B,C),A,D,E,F,G,H) :-
        (atom(B),
        integer(C),
        C>0,
        ((   B\=='.'
        ;   C\==2
        ))),
        !,
        tag(atom,I,G,J),
        test_one_tag(structure(A),D,E,F,J,K),
        tag(structure,L),
        'C'(K,pragma(tag(D,L)),M),
        'C'(M,equal([D],I^ (B/C),F),H).
expand_test('$name_arity'(A,B,C),A,D,E,F,G,H) :-
        (atomic(B),
        integer(C),
        C==0),
        !,
        term_tag(B,I,G,J),
        'C'(J,equal(D,I^B,F),H).
expand_test(A,B,C,D,E,F,G) :-
        test_to_disj(A,B,H),
        expand_test_disj(H,C,D,E,F,G).
expand_test_disj(A,B,C,D,E,F) :-
        expand_test_disj(A,B,C,G,D,E,F).
expand_test_disj(fail,A,B,C,D,E,F) :-
        'C'(E,jump(D),G),
        'C'(G,label(C),F).
expand_test_disj((A;B),C,D,E,F,G,H) :-
        expand_test(A,C,D,I,G,J),
        'C'(J,jump(E),K),
        'C'(K,label(I),L),
        expand_test_disj(B,C,D,E,F,L,H).
test_one_tag(A,B,C,D,E,F) :-
        test_one_tag(ne,A,B,C,D,E,F).
test_one_tag(A,B,C,D,E,F,G) :-
        tag(B,H,F,I),
        \+ctest(B,D),
        !,
        'C'(I,test(A,H,C,E),G).
test_one_tag(A,B,C,D,E,F,G) :-
        G=F.
expand(true,true,true,A,A,B,B) :- !.
expand(A,'$equal'(B,C),'$equal'(B,C),D,D,E,F) :- !,
        E=[equal(B,C,fail)|F],
        true.
expand(A,B,'$varlist'([C]),D,D,E,F) :-
        arg(1,B,C),
        true,
        expand_test(A,C,D,E,F),
        !.
expand(repeat,repeat,'$varlist'([]),A,A,B,C) :- !,
        B=[choice(1/2,[],D)|E],
        E=[label(D)|C],
        true.
expand(A,fail,fail,B,B,C,D) :- !,
        C=[fail|D],
        true.
expand(A==B,C==D,'$varlist'([C,D]),E,E,F,G) :-
        true,
        implies(E,(simple(A);simple(B))),
        !,
        F=[equal(C,D,fail)|G],
        true.
expand(A\==B,C\==D,'$varlist'([C,D]),E,E,F,G) :-
        true,
        implies(E,(simple(A);simple(B))),
        !,
        F=[equal(C,D,H)|I],
        I=[fail|J],
        J=[label(H)|G],
        true.
expand(A,'$cut_load'(B),'$varlist'([B]),C,C,D,E) :- !,
        D=[move(r(b),B)|E],
        true.
expand(A,'$cut_deep'(B),'$varlist'([B]),C,C,D,E) :- !,
        D=[cut(B)|E],
        true.
expand(A,'$cut_shallow'(B),'$varlist'([B]),C,C,D,E) :- !,
        D=[cut(B)|E],
        true.
expand('$and'(A,B,C),'$and'(D,E,F),'$varlist'(G),H,I,J,K) :- !,
        expand_integer(and,A,B,C,D,E,F,G,[],H,I,J,K).
expand('$or'(A,B,C),'$or'(D,E,F),'$varlist'(G),H,I,J,K) :- !,
        expand_integer(or,A,B,C,D,E,F,G,[],H,I,J,K).
expand('$xor'(A,B,C),'$xor'(D,E,F),'$varlist'(G),H,I,J,K) :- !,
        expand_integer(xor,A,B,C,D,E,F,G,[],H,I,J,K).
expand('$sll'(A,B,C),'$sll'(D,E,F),'$varlist'(G),H,I,J,K) :- !,
        expand_integer(sll,A,B,C,D,E,F,G,[],H,I,J,K).
expand('$sra'(A,B,C),'$sra'(D,E,F),'$varlist'(G),H,I,J,K) :- !,
        expand_integer(sra,A,B,C,D,E,F,G,[],H,I,J,K).
expand('$not'(A,B),'$not'(C,D),'$varlist'(E),F,G,H,I) :- !,
        expand_integer(not,A,B,C,D,E,[],F,G,H,I).
expand('$idiv'(A,B,C),'$idiv'(D,E,F),'$varlist'(G),H,I,J,K) :-
        expand_integer(div,A,B,C,D,E,F,G,[],H,I,J,K).
expand('$mod'(A,B,C),'$mod'(D,E,F),'$varlist'(G),H,I,J,K) :-
        expand_integer(mod,A,B,C,D,E,F,G,[],H,I,J,K).
expand(A,B,'$varlist'(C),D,E,F,G) :-
        arith_test(A,H,I,J),
        !,
        arith_test(B,K,L,M),
        expand_cmp(J,H,I,K,L,false,fail,C,[],D,E,F,G).
expand('$add'(A,B,C),'$add'(D,E,F),'$varlist'(G),H,I,J,K) :- !,
        expand_arith(add,A,B,C,D,E,F,G,[],H,I,J,K).
expand('$sub'(A,B,C),'$sub'(D,E,F),'$varlist'(G),H,I,J,K) :- !,
        expand_arith(sub,A,B,C,D,E,F,G,[],H,I,J,K).
expand('$mul'(A,B,C),'$mul'(D,E,F),'$varlist'(G),H,I,J,K) :- !,
        expand_arith(mul,A,B,C,D,E,F,G,[],H,I,J,K).
expand('$fdiv'(A,B,C),'$fdiv'(D,E,F),'$varlist'(G),H,I,J,K) :- !,
        expand_force(div,float,A,B,C,D,E,F,G,[],H,I,J,K).
expand('$if2f'(A,B),'$if2f'(C,D),'$varlist'([pref,C,D]),E,F,G,H) :-
        float,
        true,
        implies(E,integer(A)),
        !,
        (G=[i2f(C,D)|H],
        true),
        update_formula(float(B),E,F),
        true.
expand('$if2f'(A,B),'$if2f'(C,D),'$varlist'([pref,C,D]),E,F,G,H) :-
        float,
        true,
        implies(E,float(A)),
        !,
        (G=[move(C,D)|H],
        true),
        update_formula(float(B),E,F),
        true.
expand('$if2f'(A,B),'$if2f'(C,D),'$varlist'([pref,C,D]),E,F,G,H) :-
        float,
        !,
        jump_if(ne,integer(I),C,J,G,K),
        (K=[i2f(C,D)|L],
        L=[jump(M)|N],
        N=[label(J)|O],
        true),
        arith_error(not([float(A),C]),yes,i2f(C,D),E,P,O,Q),
        (Q=[move(C,D)|R],
        R=[label(M)|H],
        true),
        update_formula(float(B),P,F),
        true.
expand('$if2f'(A,B),'$if2f'(C,D),'$varlist'([pref,C,D]),E,F,G,H) :-
        \+float,
        !,
        warning(['Illegal use of function float(X): float option is disabled.']),
        arith_error(true,no,i2f(C,D),E,I,G,H),
        update_formula(fail,I,F),
        true.
expand('$if2i'(A,B),'$if2i'(C,D),'$varlist'([pref,C,D]),E,F,G,H) :-
        float,
        true,
        implies(E,float(A)),
        !,
        (G=[f2i(C,D)|H],
        true),
        update_formula(integer(B),E,F),
        true.
expand('$if2i'(A,B),'$if2i'(C,D),'$varlist'([pref,C,D]),E,F,G,H) :-
        float,
        true,
        implies(E,integer(A)),
        !,
        (G=[move(C,D)|H],
        true),
        update_formula(integer(B),E,F),
        true.
expand('$if2i'(A,B),'$if2i'(C,D),'$varlist'([pref,C,D]),E,F,G,H) :-
        float,
        !,
        tag(float,I),
        (G=[test(ne,I,C,J)|K],
        K=[f2i(C,D)|L],
        L=[jump(M)|N],
        N=[label(J)|O],
        true),
        arith_error(not([integer(A),C]),yes,f2i(C,D),E,P,O,Q),
        (Q=[move(C,D)|R],
        R=[label(M)|H],
        true),
        update_formula(integer(B),P,F),
        true.
expand('$if2i'(A,B),'$if2i'(C,D),'$varlist'([pref,C,D]),E,F,G,H) :-
        \+float,
        !,
        arith_error(not([integer(A),C]),no,f2i(C,D),E,F,G,I),
        I=[move(C,D)|H],
        true.
expand_cmp_det(A,B,C,D,E,F,G,H,I,J,K) :-
        expand_cmp(A,B,C,D,E,F,G,L,[],H,I,J,K),
        local_allocate(L).
expand_cmp(A,B,C,D,E,F,G,H,I,J,K,L,M) :-
        \+float,
        !,
        arith_cmp(ti,A,D,E,F,G,N),
        arith_error(not([integer(B),D])or not([integer(C),E]),no,N,J,O,L,P),
        (P=[N|M],
        true),
        (H=[D|Q],
        Q=[E|I],
        true),
        update_formula(integer(B),O,R),
        update_formula(integer(C),R,K),
        true.
expand_cmp(A,B,C,D,E,F,G,H,I,J,J,K,L) :-
        float,
        true,
        implies(J,(integer(B)',' integer(C))),
        !,
        arith_cmp(ti,A,D,E,F,G,M),
        (K=[M|L],
        true),
        H=[D|N],
        N=[E|I],
        true.
expand_cmp(A,B,C,D,E,F,G,H,I,J,K,L,M) :-
        float,
        true,
        implies(J,(float(B);float(C))),
        !,
        arith_cmp(tf,A,N,O,F,G,P),
        convert2float(B,D,N,P,H,Q,J,R,L,S),
        convert2float(C,E,O,P,Q,T,R,U,S,V),
        arith_error(not([float(B),N])or not([float(C),O]),yes,P,U,W,V,X),
        (X=[P|M],
        true),
        (T=[N|Y],
        Y=[O|I],
        true),
        make_float_types([],Z),
        update_formula(Z,W,K),
        true.
expand_cmp(A,B,C,D,E,F,G,H,I,J,K,L,M) :-
        float,
        !,
        arith_cmp(ti,A,D,E,F,G,N),
        arith_cmp(tf,A,O,P,F,G,Q),
        jump_if(ne,integer(R),D,S,L,T),
        jump_if(ne,integer(U),E,V,T,W),
        (W=[N|X],
        true),
        (X=[jump(Y)|Z],
        true),
        (Z=[label(V)|A1],
        true),
        (A1=[move(E,P)|B1],
        true),
        (H=[pref|C1],
        C1=[E|D1],
        D1=[P|E1],
        true),
        convert2float(B,D,O,Q,E1,F1,J,G1,B1,H1),
        (H1=[jump(I1)|J1],
        true),
        (J1=[label(S)|K1],
        true),
        (K1=[move(D,O)|L1],
        true),
        (F1=[pref|M1],
        M1=[D|N1],
        N1=[O|O1],
        true),
        convert2float(C,E,P,Q,O1,P1,G1,Q1,L1,R1),
        (R1=[label(I1)|S1],
        true),
        arith_error(not([float(B),O])or not([float(C),P]),yes,Q,Q1,K,S1,T1),
        (T1=[Q|U1],
        true),
        (P1=[O|V1],
        V1=[P|I],
        true),
        U1=[label(Y)|M],
        true.
arith_cmp(A,B,C,D,E,F,G) :-
        arith_comparison(A,B,C,D,E,F,[G],[]).
expand_integer(A,B,C,D,E,F,G,H,I,J,K,L,M) :-
        arith_instr(A,E,F,G,integer,N),
        (H=[E|O],
        O=[F|P],
        P=[G|I],
        true),
        ((   float ->
            Q=yes
        ;   Q=no
        )),
        arith_error(not([integer(B),E])or not([integer(C),F]),Q,N,J,R,L,S),
        (S=[N|M],
        true),
        update_formula(integer(B),R,T),
        update_formula(integer(C),T,U),
        update_formula(integer(D),U,K),
        true.
expand_integer(A,B,C,D,E,F,G,H,I,J,K) :-
        arith_instr(A,D,L,E,integer,M),
        (F=[D|N],
        N=[E|G],
        true),
        ((   float ->
            O=yes
        ;   O=no
        )),
        arith_error(not([integer(B),D]),O,M,H,P,J,Q),
        (Q=[M|K],
        true),
        update_formula(integer(B),P,R),
        update_formula(integer(C),R,I),
        true.
expand_arith(A,B,C,D,E,F,G,H,I,J,K,L,M) :-
        \+float,
        !,
        arith_instr(A,E,F,G,integer,N),
        arith_error(not([integer(B),E])or not([integer(C),F]),no,N,J,O,L,P),
        (P=[N|M],
        true),
        (H=[E|Q],
        Q=[F|R],
        R=[G|I],
        true),
        update_formula(integer(B),O,S),
        update_formula(integer(C),S,T),
        update_formula(integer(D),T,K),
        true.
expand_arith(A,B,C,D,E,F,G,H,I,J,K,L,M) :-
        float,
        true,
        implies(J,(integer(B)',' integer(C))),
        !,
        arith_instr(A,E,F,G,integer,N),
        (L=[N|M],
        true),
        (H=[E|O],
        O=[F|P],
        P=[G|I],
        true),
        update_formula(integer(D),J,K),
        true.
expand_arith(A,B,C,D,E,F,G,H,I,J,K,L,M) :-
        float,
        true,
        implies(J,(float(B);float(C))),
        !,
        arith_instr(A,N,O,G,float,P),
        convert2float(B,E,N,P,H,Q,J,R,L,S),
        convert2float(C,F,O,P,Q,T,R,U,S,V),
        arith_error(not([float(B),N])or not([float(C),O]),yes,P,U,W,V,X),
        (X=[P|M],
        true),
        (T=[N|Y],
        Y=[O|Z],
        Z=[G|I],
        true),
        make_float_types([D],A1),
        update_formula(A1,W,K),
        true.
expand_arith(A,B,C,D,E,F,G,H,I,J,K,L,M) :-
        float,
        !,
        arith_instr(A,E,F,G,integer,N),
        arith_instr(A,O,P,G,float,Q),
        jump_if(ne,integer(R),E,S,L,T),
        jump_if(ne,integer(U),F,V,T,W),
        (W=[N|X],
        true),
        (X=[jump(Y)|Z],
        true),
        (Z=[label(V)|A1],
        true),
        (A1=[move(F,P)|B1],
        true),
        (H=[pref|C1],
        C1=[F|D1],
        D1=[P|E1],
        true),
        convert2float(B,E,O,Q,E1,F1,J,G1,B1,H1),
        (H1=[jump(I1)|J1],
        true),
        (J1=[label(S)|K1],
        true),
        (K1=[move(E,O)|L1],
        true),
        (F1=[pref|M1],
        M1=[E|N1],
        N1=[O|O1],
        true),
        convert2float(C,F,P,Q,O1,P1,G1,Q1,L1,R1),
        (R1=[label(I1)|S1],
        true),
        arith_error(not([float(B),O])or not([float(C),P]),yes,Q,Q1,K,S1,T1),
        (T1=[Q|U1],
        true),
        (P1=[O|V1],
        V1=[P|W1],
        W1=[G|I],
        true),
        U1=[label(Y)|M],
        true.
expand_force(div,float,A,B,C,D,E,F,G,H,I,J,K,L) :-
        float,
        !,
        arith_instr(div,M,N,F,float,O),
        convert2float(A,D,M,O,G,P,I,Q,K,R),
        convert2float(B,E,N,O,P,S,Q,T,R,U),
        arith_error(not([float(A),M])or not([float(B),N]),yes,O,T,V,U,W),
        (W=[O|L],
        true),
        (S=[M|X],
        X=[N|Y],
        Y=[F|H],
        true),
        make_float_types([C],Z),
        update_formula(Z,V,J),
        true.
expand_force(div,float,A,B,C,D,E,F,G,H,I,J,K,L) :-
        \+float,
        !,
        warning(['Illegal use of X/Y: float option is disabled.']),
        arith_instr(div,D,E,F,float,M),
        arith_error(true,no,M,I,N,K,L),
        (G=[D|O],
        O=[E|P],
        P=[F|H],
        true),
        update_formula(fail,N,J),
        true.
smart_jump(A,B,C,D,D,E,E) :-
        true,
        implies(D,A),
        !.
smart_jump(A,B,C,D,D,E,F) :-
        true,
        implies(D,not(A)),
        !,
        E=[jump(C)|F],
        true.
smart_jump(A,B,C,D,D,E,F) :-
        tag_always(A,G),
        E=[test(ne,G,B,C)|F],
        true.
convert2float(A,B,B,C,D,D,E,E,F,F) :-
        true,
        implies(E,float(A)),
        !.
convert2float(A,B,C^D,E,F,F,G,G,H,H) :-
        integer(A),
        !,
        tag(float,C),
        D is float(A).
convert2float(A,B,C,D,E,F,G,G,H,I) :-
        true,
        implies(G,integer(A)),
        !,
        (H=[i2f(B,C)|I],
        true),
        E=[pref|J],
        J=[B|K],
        K=[C|F],
        true.
convert2float(A,B,C,D,E,F,G,G,H,I) :-
        jump_if(ne,integer(J),B,K,H,L),
        (L=[i2f(B,C)|M],
        M=[jump(N)|O],
        O=[label(K)|P],
        P=[move(B,C)|Q],
        Q=[label(N)|I],
        true),
        E=[pref|R],
        R=[B|S],
        S=[C|F],
        true.
make_integer_types([],true).
make_integer_types([A|B],C) :-
        nonvar(A),
        !,
        make_integer_types(B,C).
make_integer_types([A|B],(integer(A)',' C)) :-
        var(A),
        !,
        make_integer_types(B,C).
make_float_types([],true).
make_float_types([A|B],C) :-
        nonvar(A),
        !,
        make_float_types(B,C).
make_float_types([A|B],(float(A)',' C)) :-
        var(A),
        !,
        make_float_types(B,C).
arith_instr(and,A,B,C,integer,and(ti,A,B,C)).
arith_instr(or,A,B,C,integer,or(ti,A,B,C)).
arith_instr(xor,A,B,C,integer,xor(ti,A,B,C)).
arith_instr(sll,A,B,C,integer,sll(ti,A,B,C)).
arith_instr(sra,A,B,C,integer,sra(ti,A,B,C)).
arith_instr(not,A,B,C,integer,not(ti,A,C)).
arith_instr(add,A,B,C,integer,add(ti,A,B,C)).
arith_instr(sub,A,B,C,integer,sub(ti,A,B,C)).
arith_instr(mul,A,B,C,integer,mul(ti,A,B,C)).
arith_instr(div,A,B,C,integer,div(ti,A,B,C)).
arith_instr(mod,A,B,C,integer,mod(ti,A,B,C)).
arith_instr(add,A,B,C,float,add(tf,A,B,C)).
arith_instr(sub,A,B,C,float,sub(tf,A,B,C)).
arith_instr(mul,A,B,C,float,mul(tf,A,B,C)).
arith_instr(div,A,B,C,float,div(tf,A,B,C)).
arith_comparison(A,B,C,D,E,F) :-
        arith_comparison(A,B,C,D,false,fail,E,F).
arith_comparison(A,B,C,D,E,F,G) :-
        arith_comparison(A,B,C,D,true,E,F,G).
arith_comparison(A,B,C,D,true,E,F,G) :- !,
        'C'(F,jump(A,B,C,D,E),G).
arith_comparison(A,B,C,D,false,E,F,G) :- !,
        cond(B,H),
        'C'(F,jump(A,H,C,D,E),G).
arith_error(A,B,C,D,D,E,E) :-
        \+arith_error_check,
        !.
arith_error(A,B,nop,C,C,D,D) :- !.
arith_error(true,A,B,C,C,D,E) :- !,
        error_routine(B,F,G),
        D=[error_jump(F,G)|E],
        true.
arith_error(not(A)or not(B),C,D,E,F,G,H) :-
        single_check(A,C,I,J,D,E,K,G,L),
        single_check(B,C,I,J,D,K,F,L,M),
        J==yes,
        !,
        (M=[jump(N)|O],
        true),
        (O=[label(I)|P],
        true),
        error_routine(D,Q,R),
        (P=[error_jump(Q,R)|S],
        true),
        S=[label(N)|H],
        true.
arith_error(not(A),B,C,D,E,F,G) :-
        single_check(A,B,H,I,C,D,E,F,J),
        I==yes,
        !,
        (J=[jump(K)|L],
        true),
        (L=[label(H)|M],
        true),
        error_routine(C,N,O),
        (M=[error_jump(N,O)|P],
        true),
        P=[label(K)|G],
        true.
arith_error(A,B,C,D,D,E,E).
single_check([integer(A),B],C,D,E,div(ti,F,G,H),I,J,K,L) :-
        B==G,
        !,
        divmod_check(integer(A),B,D,E,I,J,K,L).
single_check([integer(A),B],C,D,E,mod(ti,F,G,H),I,J,K,L) :-
        B==G,
        !,
        divmod_check(integer(A),B,D,E,I,J,K,L).
single_check([float(A),B],C,D,E,div(tf,F,G,H),I,J,K,L) :-
        B==G,
        !,
        divmod_check(float(A),B,D,E,I,J,K,L).
single_check([A,B],C,D,E,F,G,G,H,H) :-
        true,
        arg(1,A,I),
        do_nothing_check(C,G,I),
        !.
single_check([A,B],C,D,yes,E,F,F,G,H) :-
        jump_if(ne,A,B,D,G,H).
divmod_check(A,B,C,D,E,F,G,H) :-
        divmod_typecheck(A,B,C,D,E,I,G,J),
        get_typed_zero(A,K,L),
        divmod_zerocheck(A,B,C,D,K,L,I,F,J,H).
divmod_typecheck(A,B,C,D,E,E,F,F) :-
        true,
        implies(E,A),
        !.
divmod_typecheck(A,B,C,yes,D,D,E,F) :-
        jump_if(ne,A,B,C,E,F).
divmod_zerocheck(A,B,C,D,E,F,G,G,H,H) :-
        true,
        arg(1,A,I),
        implies(G,I\==E),
        !.
divmod_zerocheck(A,B,C,yes,D,E,F,F,G,H) :-
        G=[jump(E,eq,B,D,C)|H],
        true.
get_typed_zero(float(A),tflt^0.0,tf).
get_typed_zero(integer(A),tint^0,ti).
do_nothing_check(yes,A,B) :-
        implies(A,number(B)),
        !.
do_nothing_check(no,A,B) :-
        implies(A,integer(B)),
        !.
jump_if(A,float(B),C,D,E,F) :-
        float,
        !,
        tag(float,G),
        'C'(E,test(A,G,C,D),F).
jump_if(A,integer(B),C,D,E,F) :- !,
        tag(integer,G),
        'C'(E,test(A,G,C,D),F).
error_routine(jump(ti,eq,A,B,C),'$ eq_error'/2,[A,B]).
error_routine(jump(ti,ne,A,B,C),'$ ne_error'/2,[A,B]).
error_routine(jump(ti,lts,A,B,C),'$ lt_error'/2,[A,B]).
error_routine(jump(ti,ges,A,B,C),'$ ge_error'/2,[A,B]).
error_routine(jump(ti,gts,A,B,C),'$ gt_error'/2,[A,B]).
error_routine(jump(ti,les,A,B,C),'$ le_error'/2,[A,B]).
error_routine(jump(tf,eq,A,B,C),'$ feq_error'/2,[A,B]).
error_routine(jump(tf,ne,A,B,C),'$ fne_error'/2,[A,B]).
error_routine(jump(tf,lts,A,B,C),'$ flt_error'/2,[A,B]).
error_routine(jump(tf,ges,A,B,C),'$ fge_error'/2,[A,B]).
error_routine(jump(tf,gts,A,B,C),'$ fgt_error'/2,[A,B]).
error_routine(jump(tf,les,A,B,C),'$ fle_error'/2,[A,B]).
error_routine(add(ti,A,B,C),'$ add_error'/2,[A,B]).
error_routine(sub(ti,A,B,C),'$ sub_error'/2,[A,B]).
error_routine(mul(ti,A,B,C),'$ mul_error'/2,[A,B]).
error_routine(div(ti,A,B,C),'$ div_error'/2,[A,B]).
error_routine(mod(ti,A,B,C),'$ mod_error'/2,[A,B]).
error_routine(add(tf,A,B,C),'$ fadd_error'/2,[A,B]).
error_routine(sub(tf,A,B,C),'$ fsub_error'/2,[A,B]).
error_routine(mul(tf,A,B,C),'$ fmul_error'/2,[A,B]).
error_routine(div(tf,A,B,C),'$ fdiv_error'/2,[A,B]).
error_routine(f2i(A,B),'$ int_error'/1,[A]).
error_routine(i2f(A,B),'$ flt_error'/1,[A]).
error_routine(not(ti,A,B),'$ not_error'/1,[A]).
error_routine(and(ti,A,B,C),'$ and_error'/2,[A,B]).
error_routine(or(ti,A,B,C),'$ or_error'/2,[A,B]).
error_routine(xor(ti,A,B,C),'$ xor_error'/2,[A,B]).
error_routine(sll(ti,A,B,C),'$ sll_error'/2,[A,B]).
error_routine(sra(ti,A,B,C),'$ sra_error'/2,[A,B]).
subsume(true,A,B) :- !,
        simplify(A,B).
subsume(A,B,C) :-
        sub(A,B,D,prolog,E),
        simplify(D,C).
logical_subsume(true,A,B) :- !,
        logical_simplify(A,B).
logical_subsume(A,B,C) :-
        sub(A,B,D,logical,E),
        logical_simplify(D,C).
subsume_list(A,[],[]).
subsume_list(A,[B|C],[(D:-E)|F]) :-
        split(B,D,G),
        subsume(A,G,E),
        subsume_list(A,C,F).
subdisj(A,B,C) :-
        sub(A,B,D,prolog,E),
        simplify(D,F),
        ((   disj_p(F) ->
            C=F
        ;   C= (F;fail)
        )).
stopflag(A,B,C) :-
        binding_affected(A),
        \+test_nobind(B),
        !,
        C=true.
stopflag(A,B,false).
binding_affected((A ',' B)) :-
        binding_affected(A),
        !.
binding_affected((A ',' B)) :-
        binding_affected(B),
        !.
binding_affected((A;B)) :-
        binding_affected(A),
        !.
binding_affected((A;B)) :-
        binding_affected(B),
        !.
binding_affected(var(A)) :- !.
binding_affected(deref(A)) :- !.
binding_affected(rderef(A)) :- !.
binding_affected(A) :-
        an_uninit_mode(A).
sub(A,'$case'(B,C,D),'$case'(B,C,E),F,G) :- !,
        sub(A,D,E,F,G).
sub(A,'$test'(B,C,D,E,F),'$test'(B,C,D,E,fail),prolog,G) :-
        mutex(A,D,left,prolog),
        !,
        stopflag(A,D,G).
sub(A,'$test'(B,C,D,E,F),'$test'(B,C,D,E,fail),logical,G) :-
        mutex(A,D,after,logical),
        !,
        stopflag(A,D,G).
sub(A,'$test'(B,C,D,E,F),'$test'(B,C,D,E,G),H,I) :- !,
        sub(A,F,G,H,I).
sub(A,'$else'(B,C,D),'$else'(B,C,E),F,G) :- !,
        sub(A,D,E,F,G).
sub(A,(B;C),(D;E),F,G) :- !,
        sub(A,B,D,F,H),
        sub(A,C,E,F,I),
        or(H,I,G).
sub(A,(B ',' C),(D ',' E),F,G) :- !,
        sub(A,B,D,F,H),
        end_sub(H,A,C,E,F,G).
sub(A,(B->C),(D->E),F,G) :- !,
        sub(A,B,D,F,H),
        end_sub(H,A,C,E,F,G).
sub(A,\+B,\+C,D,false) :- !,
        sub(A,B,C,D,E).
sub(A,not(B),not(C),D,E) :- !,
        sub(A,B,C,D,E).
sub(A,B,C,D,E) :-
        sub_goal(A,B,C,D,E).
end_sub(true,A,B,B,C,true).
end_sub(false,A,B,C,D,E) :-
        sub(A,B,C,D,E).
sub_goal(A,B,fail,prolog,C) :-
        mutex(A,B,left,prolog),
        !,
        stopflag(A,B,C).
sub_goal(A,B,fail,logical,C) :-
        mutex(A,B,after,logical),
        !,
        stopflag(A,B,C).
sub_goal(A,B,true,prolog,C) :-
        subsume_work(A,B,left),
        bindbag(B,A,[]),
        !,
        stopflag(A,B,C).
sub_goal(A,B,true,logical,C) :-
        logical_subsume_work(A,B,after),
        !,
        stopflag(A,B,C).
sub_goal(A,B,B,C,D) :-
        stopflag(A,B,D).
logical_subsume_work(A,B,C) :-
        memberv_conj(B,A),
        !.
logical_subsume_work(A,B,C) :-
        implies(A,B,C).
subsume_work(A,B,C) :-
        memberv_conj(B,A),
        !.
subsume_work(A,B,C) :-
        prolog_implies(A,B,C).
else(A,B,C) :-
        simplify(not(A),D),
        subsume(D,B,C).
simplify(A,B) :-
        simp_upv(A,B,prolog),
        !.
logical_simplify(A,B) :-
        simp_upv(A,B,logical),
        !.
simpdisj(A,B) :-
        simplify(A,C),
        ((   disj_p(C) ->
            B=C
        ;   B= (C;fail)
        )).
simp_upv(A,B,C) :-
        nonvar(A),
        !,
        simp_up(A,B,C).
simp_upv(A,call(A),B) :-
        var(A),
        !.
simp_up('$case'(A,B,C),D,E) :- !,
        simp_upv(C,F,E),
        simp_one('$case'(A,B,F),D,E).
simp_up('$test'(A,B,C,D,E),F,G) :- !,
        simp_upv(E,H,G),
        simp_one('$test'(A,B,C,D,H),F,G).
simp_up('$else'(A,B,C),D,E) :- !,
        simp_upv(C,F,E),
        simp_one('$else'(A,B,F),D,E).
simp_up((A ',' B),C,D) :- !,
        simp_upv(A,E,D),
        simp_upv(B,F,D),
        simp_one((E ',' F),C,D).
simp_up((A;B),C,D) :- !,
        simp_upv(A,E,D),
        simp_upv(B,F,D),
        simp_one((E;F),C,D).
simp_up((A->B),C,D) :- !,
        simp_upv(A,E,D),
        simp_upv(B,F,D),
        simp_one((E->F),C,D).
simp_up(\+A,B,C) :- !,
        simp_upv(A,D,C),
        simp_one(\+D,B,C).
simp_up(not(A),B,C) :- !,
        simp_upv(A,D,C),
        simp_one(not(D),B,C).
simp_up(A,B,C) :-
        simp_one(A,B,C).
det_control('$case'(A,B,C)).
det_control('$test'(A,B,C,D,E)).
det_control('$else'(A,B,C)).
diff_sol :-
        fail.
simp_one(not(not(A)),A,B).
simp_one(not(A=B),A\=B,logical).
simp_one(\+A=B,A\=B,logical).
simp_one(not(A),B,C) :-
        opposite(A,B).
simp_one(\+A,B,C) :-
        opposite(A,B).
simp_one((A;B),A,prolog) :-
        A==B,
        diff_sol,
        no_side_effects(A).
simp_one((A;B),A,logical) :-
        A==B.
simp_one((A ',' B),A,prolog) :-
        A==B,
        deterministic(A),
        no_side_effects(A).
simp_one((A ',' B),A,prolog) :-
        A==B,
        diff_sol,
        no_side_effects(A).
simp_one((A ',' B),A,logical) :-
        A==B.
simp_one((true ',' A),A,B).
simp_one((A ',' true),A,B).
simp_one((true;A),true,prolog) :-
        diff_sol,
        no_side_effects(A),
        no_bind(A).
simp_one((true;A),true,logical).
simp_one((A;true),true,prolog) :-
        diff_sol,
        no_side_effects(A),
        no_bind(A).
simp_one((A;true),true,logical).
simp_one((A ',' fail),fail,prolog) :-
        no_side_effects(A).
simp_one((A ',' fail),fail,logical).
simp_one((fail ',' A),fail,B).
simp_one((fail;A),A,B).
simp_one((A;fail),A,B).
simp_one(('$cut_shallow'(A)',' B;C),('$cut_shallow'(A)',' B),prolog).
simp_one(('$cut_deep'(A)',' B;C),('$cut_deep'(A)',' B),prolog).
simp_one(('$cut_shallow'(A);B),'$cut_shallow'(A),prolog).
simp_one(('$cut_deep'(A);B),'$cut_deep'(A),prolog).
simp_one('$cut_shallow'(A),true,logical).
simp_one('$cut_deep'(A),true,logical).
simp_one((true->A;B),A,C).
simp_one((fail->A;B),B,C).
simp_one((A->true;B),A,prolog) :-
        deterministic(A),
        succeeds(A).
simp_one((A->true;B),A,logical) :-
        succeeds(A).
simp_one((A->fail;B),fail,prolog) :-
        no_side_effects(A),
        succeeds(A).
simp_one((A->fail;B),fail,logical) :-
        succeeds(A).
simp_one((A->B;C),C,prolog) :-
        no_side_effects(A),
        fails(A).
simp_one((A->B;C),C,logical) :-
        fails(A).
simp_one(not((A;B)),(not(A)',' not(B)),C).
simp_one(A,fail,prolog) :-
        fails(A),
        no_side_effects(A).
simp_one(A,fail,logical) :-
        fails(A).
simp_one(A,true,prolog) :-
        diff_sol,
        succeeds(A),
        no_side_effects(A),
        no_bind(A).
simp_one(A,true,logical) :-
        succeeds(A).
simp_one(A,true,prolog) :-
        deterministic(A),
        succeeds(A),
        no_bind(A).
simp_one(A,true,logical) :-
        succeeds(A).
simp_one(deref(A),true,B) :-
        nonvar(A).
simp_one('$case'(A,B,true),true,C).
simp_one('$case'(A,B,fail),fail,C).
simp_one('$test'(A,B,C,D,fail),fail,E).
simp_one(A==B,'$name_arity'(A,B,0),prolog) :-
        var(A),
        atomic(B).
simp_one(A==B,'$name_arity'(B,A,0),prolog) :-
        var(B),
        atomic(A).
simp_one(functor(A,B,C),A=B,prolog) :-
        atomic(B),
        integer(C),
        C=:=0.
simp_one(functor(A,B,C),A=D,prolog) :-
        atom(B),
        integer(C),
        C>=0,
        C=<5,
        !,
        functor(D,B,C).
simp_one(A,B,C) :-
        bitmap_simplify(A,B).
simp_one(A=B,true,C) :-
        A==B.
simp_one(A,A,B).
fails(fail).
fails((A ',' B)) :-
        fails(A).
fails((A ',' B)) :-
        no_side_effects(A),
        fails(B).
fails((A;B)) :-
        fails(A),
        fails(B).
fails(A) :-
        encode_test(A,B,C,D),
        type_flags(D,E,F),
        0 is B/\E,
        \+errs(A).
fails(A) :-
        encode_relop(A,B,C,D),
        negate_relop(C,E),
        test_relop(B,E,D),
        \+errs(A).
succeeds(true).
succeeds((A ',' B)) :-
        succeeds(A),
        succeeds(B).
succeeds((A;B)) :-
        succeeds(A).
succeeds((A;B)) :-
        succeeds(B).
succeeds(functor(A,B,C)) :-
        nonvar(A),
        nonvar(B),
        nonvar(C),
        \+errs(functor(A,B,C)),
        functor(A,B,C).
succeeds('$name_arity'(A,B,C)) :-
        nonvar(A),
        nonvar(B),
        nonvar(C),
        \+errs(functor(A,B,C)),
        functor(A,B,C).
succeeds(nonvar(A)) :-
        nonvar(A).
succeeds(ground(A)) :-
        ground(A).
succeeds(atom(A)) :-
        atom(A).
succeeds(nil(A)) :-
        nil(A).
succeeds(integer(A)) :-
        integer(A).
succeeds(negative(A)) :-
        negative(A).
succeeds(nonnegative(A)) :-
        nonnegative(A).
succeeds(float(A)) :-
        float(A).
succeeds(number(A)) :-
        number(A).
succeeds(atomic(A)) :-
        atomic(A).
succeeds(list(A)) :-
        list(A).
succeeds(cons(A)) :-
        cons(A).
succeeds(structure(A)) :-
        structure(A).
succeeds(compound(A)) :-
        compound(A).
succeeds(simple(A)) :-
        nonvar(A),
        simple(A).
succeeds(A) :-
        encode_relop(A,B,C,D),
        test_relop(B,C,D),
        \+errs(A).
errs(A) :-
        encode_relop(A,B,C,D,arith),
        ((   atom(B)
        ;   atom(D)
        ;   compound(B)
        ;   compound(D)
        )).
errs(functor(A,B,C)) :-
        (   atom(C)
        ;   compound(C)
        ).
errs(arg(A,B,C)) :-
        (   atom(A)
        ;   compound(A)
        ).
opposite(A,B) :-
        opp(A,B),
        !.
opposite(A,B) :-
        opp(B,A),
        !.
opposite(A,B) :-
        exact_bitmap(A),
        not_test(A,B).
opp(true,fail).
opp(A<B,A>=B).
opp(A>B,A=<B).
opp(A=:=B,A=\=B).
opp(A@<B,A@>=B).
opp(A@>B,A@=<B).
opp(A==B,A\==B).
opp(var(A),nonvar(A)).
no_side_effects(true) :- !.
no_side_effects(fail) :- !.
no_side_effects((A ',' B)) :- !,
        no_side_effects(A),
        no_side_effects(B).
no_side_effects((A;B)) :- !,
        no_side_effects(A),
        no_side_effects(B).
no_side_effects(A) :-
        test(A).
deterministic(true) :- !.
deterministic(fail) :- !.
deterministic((A ',' B)) :- !,
        deterministic(A),
        deterministic(B).
deterministic(A) :-
        test(A).
no_bind(true) :- !.
no_bind(fail) :- !.
no_bind((A ',' B)) :- !,
        no_bind(A),
        no_bind(B).
no_bind((A;B)) :- !,
        no_bind(A),
        no_bind(B).
no_bind(A) :-
        \+binds(A).
update_formula(A,B,C,D,E) :-
        update_formula(A,B,C),
        E=D.
update_formula(A,B,C) :-
        xupdate_formula(A,prolog,B,yes,D,C).
logical_update_formula(A,B,C) :-
        xupdate_formula(A,logical,B,yes,D,C).
update_formula(A,B,C,D) :-
        xupdate_formula(A,prolog,C,E,B,D).
xupdate_formula(fail,A,B,C,D,fail) :- !.
xupdate_formula(A,B,fail,C,D,fail) :- !.
xupdate_formula(A,B,true,C,D,A) :- !.
xupdate_formula(true,A,B,C,D,B) :- !.
xupdate_formula(var(A),B,C,D,E,fail) :-
        implies(C,nonvar(A)),
        !.
xupdate_formula(var(A),B,C,D,E,(var(A)',' C)) :- !.
xupdate_formula(A,B,C,D,E,C) :-
        memberv_conj(A,C),
        !.
xupdate_formula(deref(A),B,C,D,E,C) :-
        memberv_conj(rderef(A),C),
        !.
xupdate_formula(deref(A),B,C,D,E,(deref(A)',' C)) :- !.
xupdate_formula(rderef(A),B,C,D,E,(rderef(A)',' F)) :- !,
        remove_formula(deref(A),C,F).
xupdate_formula((A ',' B),C,D,E,F,G) :-
        nonvar(E),
        !,
        xupdate_formula(A,C,D,E,H,I),
        xupdate_formula(B,C,I,E,J,G).
xupdate_formula((A ',' B),C,D,E,F,G) :-
        var(E),
        !,
        xupdate_formula(A,C,D,H,F,I),
        xupdate_formula(B,C,I,J,F,G).
xupdate_formula(float(A),B,C,D,E,F) :- !,
        i2f_formula(C,A,G),
        ((   implies(G,float(A)) ->
            F=G
        ;   F= (float(A)',' G)
        )).
xupdate_formula(A,B,C,D,E,F) :-
        (   B=logical ->
            (   mutex(A,C,after) ->
                F=fail
            ;   bitmap_combine(A,C,F) ->
                true
            ;   F= (A ',' C)
            )
        ;   B=prolog ->
            ((   var(D) ->
                extended_bindset(A,C,E,G)
            ;   nonvar(D) ->
                extended_bindset(A,C,G)
            )),
            (   G=[] ->
                (   mutex(A,C,left,prolog) ->
                    F=fail
                ;   bitmap_combine(A,C,F) ->
                    true
                ;   F= (A ',' C)
                )
            ;   cons(G) ->
                split_formula(D,E,G,C,H,I),
                remove_vars(H,J),
                ((   mutex(A,J,left,prolog) ->
                    F=fail
                ;   combine_formula((A ',' J),I,F)
                ))
            ;   G=all ->
                remove_vars(C,J),
                ((   mutex(A,J,left,prolog) ->
                    F=fail
                ;   F= (A ',' J)
                ))
            )
        ).
step_formula(A,B,C,D) :-
        extended_bindset(A,C,B,E),
        ((   E=[] ->
            D=C
        ;   cons(E) ->
            split_formula(F,B,E,C,G,H),
            remove_vars(G,I),
            combine_formula(I,H,D)
        ;   E=all ->
            remove_vars(C,D)
        )).
remove_vars(A,B) :-
        remove_all_vars(A,C),
        notnonvar_ground_formula(A,D,E),
        remove_all_derefs(C,F,D,E),
        squeeze_conj(F,B),
        !.
remove_all_vars((A ',' B),(C ',' D)) :- !,
        remove_all_vars(A,C),
        remove_all_vars(B,D).
remove_all_vars(A,true) :-
        var_in_disj(A),
        !.
remove_all_vars(A,A).
var_in_disj(var(A)) :-
        var(A),
        !.
var_in_disj(simple(A)) :-
        var(A),
        !.
var_in_disj((var(A);B)) :-
        var(A),
        !.
var_in_disj((simple(A);B)) :-
        var(A),
        !.
var_in_disj((A;B)) :-
        var_in_disj(B),
        !.
remove_all_derefs((A ',' B),(C ',' D),E,F) :- !,
        remove_all_derefs(A,C,E,F),
        remove_all_derefs(B,D,E,F).
remove_all_derefs(deref(A),true,B,C) :-
        var(A),
        inv(A,B),
        !.
remove_all_derefs(rderef(A),B,C,D) :-
        var(A),
        inv(A,D),
        !,
        ((   inv(A,C) ->
            B=true
        ;   B=deref(A)
        )).
remove_all_derefs(A,A,B,C).
remove_formula(A,B,C) :-
        an_uninit_mode(A,D,E),
        !,
        remove_uninit(D,[E],B,C).
remove_formula(A,B,C) :-
        pred_exists(A,B),
        !,
        remove_form(A,B,D),
        flat_conj(D,C).
remove_formula(A,B,B).
remove_form(A,(B ',' C),(D ',' E)) :- !,
        remove_form(A,B,D),
        remove_form(A,C,E).
remove_form(A,B,true) :-
        A==B,
        !.
remove_form(A,B,B) :- !.
split_from_formula(A,(B ',' C),(D ',' E),(F ',' G)) :- !,
        split_from_formula(A,B,D,F),
        split_from_formula(A,C,E,G).
split_from_formula(A,B,true,B) :-
        varbag(B,C),
        memberv(A,C),
        !.
split_from_formula(A,B,B,true) :- !.
pred_exists(A,(B ',' C)) :-
        pred_exists(A,B),
        !.
pred_exists(A,(B ',' C)) :-
        pred_exists(A,C),
        !.
pred_exists(A,B) :-
        A==B,
        !.
combine_formula(A,B,C) :-
        unionv_conj(A,B,C).
intersect_formula(A,B,C) :-
        intersect_formula(A,B,C,true).
intersect_formula((A ',' B),C,D,E) :- !,
        intersect_formula(A,C,D,F),
        intersect_formula(B,C,F,E).
intersect_formula(A,B,C,D) :-
        memberv_conj(A,B),
        !,
        co(A,C,D).
intersect_formula(A,B,C,D) :-
        D=C.
intersect_formula_list([A],A) :- !.
intersect_formula_list([A|B],C) :-
        cons(B),
        !,
        intersect_formula_list(B,D),
        intersect_formula(A,D,C).
union_formula(A,B,C) :-
        unionv_conj(A,B,C).
split_deref((A ',' B),(C ',' D)) :- !,
        split_deref(A,C),
        split_deref(B,D).
split_deref(deref(A),deref(A)) :- !.
split_deref(rderef(A),rderef(A)) :- !.
split_deref(A,true).
split_deref((A ',' B),(C ',' D),(E ',' F)) :- !,
        split_deref(A,C,E),
        split_deref(B,D,F).
split_deref(deref(A),deref(A),true) :- !.
split_deref(rderef(A),rderef(A),true) :- !.
split_deref(A,true,A).
trim_mode((A:-B),(A:-C)) :-
        keep_uninit(A,B,C).
split_formula(A,B,C,D,E) :-
        split_formula(F,A,B,C,D,E).
split_formula(A,B,C,D,E,F) :-
        vars_in_unify(C,D,G),
        ((   var(A) ->
            uninit_set(D,H),
            diffv(B,H,I),
            aliasing_flag(I,G,A)
        ;   true
        )),
        notnonvar_ground_formula(D,J,K),
        split_form_vars(A,J,K,G,D,L,M),
        logical_simplify(L,N),
        flat_conj(N,O),
        squeeze_conj(O,E),
        flat_conj(M,F),
        !.
split_form_vars(A,B,C,D,(E ',' F),(G ',' H),(I ',' J)) :- !,
        split_form_vars(A,B,C,D,E,G,I),
        split_form_vars(A,B,C,D,F,H,J).
split_form_vars(A,B,C,D,E,F,G) :-
        split_one(A,B,C,D,E,F,G).
split_one(A,B,C,D,true,true,true) :- !.
split_one(A,B,C,D,fail,fail,true) :- !.
split_one(yes,A,B,C,var(D),var(D),true) :- !.
split_one(yes,A,B,C,deref(D),deref(D),true) :-
        inv(D,A),
        !.
split_one(yes,A,B,C,deref(D),deref(D),deref(D)) :- !.
split_one(yes,A,B,C,rderef(D),rderef(D),true) :-
        inv(D,B),
        !.
split_one(yes,A,B,C,rderef(D),rderef(D),rderef(D)) :- !.
split_one(A,B,C,D,E,true,E) :-
        varset(E,F),
        disjointv(F,D),
        !.
split_one(A,B,C,D,E,E,true).
notnonvar_formula(A,B) :-
        varset(A,C),
        nonvar_set(A,D),
        diffv(C,D,B).
notnonvar_ground_formula(A,B,C) :-
        varset(A,D),
        nonvar_set(A,E),
        ground_set(A,F),
        diffv(D,E,B),
        diffv(D,F,C).
aliasing_flag(A,B,C) :-
        disjointv(A,B),
        !,
        C=no.
aliasing_flag(A,B,yes).
an_uninit_mode(A) :-
        an_uninit_mode(A,B,C).
an_uninit_mode(uninit(A),mem,A).
an_uninit_mode(uninit_reg(A),reg,A).
an_uninit_mode(uninit(A,B),A,B) :-
        mem_reg(A).
an_uninit_mode(uninit(A,B,C),A,B) :-
        mem_reg(A).
mem_reg(mem).
mem_reg(reg).
mem_reg(either).
split_uninit((A ',' B),(C ',' D),(E ',' F)) :- !,
        split_uninit(A,C,E),
        split_uninit(B,D,F).
split_uninit(A,A,true) :-
        an_uninit_mode(A),
        !.
split_uninit(A,true,A).
split_uninit_deref((A ',' B),(C ',' D),(E ',' F)) :- !,
        split_uninit_deref(A,C,E),
        split_uninit_deref(B,D,F).
split_uninit_deref(deref(A),deref(A),true) :- !.
split_uninit_deref(A,A,true) :-
        an_uninit_mode(A),
        !.
split_uninit_deref(A,true,A).
split_unbound((A ',' B),(C ',' D),(E ',' F)) :- !,
        split_unbound(A,C,E),
        split_unbound(B,D,F).
split_unbound(var(A),var(A),true) :- !.
split_unbound(A,A,true) :-
        an_uninit_mode(A),
        !.
split_unbound(A,true,A).
uninit_set(A,B) :-
        uninit_bag(A,C),
        sort(C,B).
uninit_bag(A,B) :-
        uninit_bag(A,B,[]).
uninit_set_type(A,B,C) :-
        uninit_bag_type(A,B,D),
        sort(D,C).
uninit_bag_type(A,B,C) :-
        uninit_bag_type(A,B,C,[]).
uninit_bag((A ',' B),C,D) :- !,
        uninit_bag(A,C,E),
        uninit_bag(B,E,D).
uninit_bag(A,B,C) :-
        an_uninit_mode(A,D,E),
        !,
        'C'(B,E,C).
uninit_bag(A,B,C) :-
        C=B.
uninit_bag_type(A,(B ',' C),D,E) :- !,
        uninit_bag_type(A,B,D,F),
        uninit_bag_type(A,C,F,E).
uninit_bag_type(A,B,C,D) :-
        an_uninit_mode(B,A,E),
        !,
        'C'(C,E,D).
uninit_bag_type(A,B,C,D) :-
        D=C.
unbound_set(A,B) :-
        unbound_bag(A,C),
        sort(C,B).
unbound_bag(A,B) :-
        unbound_bag(A,B,[]).
unbound_bag((A ',' B),C,D) :- !,
        unbound_bag(A,C,E),
        unbound_bag(B,E,D).
unbound_bag(var(A),B,C) :- !,
        'C'(B,A,C).
unbound_bag(A,B,C) :-
        an_uninit_mode(A,D,E),
        !,
        'C'(B,E,C).
unbound_bag(A,B,C) :-
        C=B.
remove_uninit(A,B,C) :-
        remove_uninit(A,B,D,true),
        flat_conj(D,C).
remove_uninit(A,(B ',' C),D,E) :- !,
        remove_uninit(A,B,D,F),
        remove_uninit(A,C,F,E).
remove_uninit(A,B,C,D) :-
        (an_uninit_mode(B,E,F),
        (var(F),
        memberv(F,A)),
        !),
        D=C.
remove_uninit(A,B,C,D) :-
        co(B,C,D).
remove_uninit(A,B,C,D) :-
        remove_uninit(A,B,C,E,true),
        flat_conj(E,D).
remove_uninit(A,B,(C ',' D),E,F) :- !,
        remove_uninit(A,B,C,E,G),
        remove_uninit(A,B,D,G,F).
remove_uninit(A,B,C,D,E) :-
        ((an_uninit_mode(C,A,F),
        memberv(F,B)),
        !),
        E=D.
remove_uninit(A,B,C,D,E) :-
        co(C,D,E).
keep_uninit(A,B,C) :-
        varbag(A,D),
        keep_uninit(D,B,E,true),
        squeeze_conj(E,C).
keep_uninit(A,(B ',' C),D,E) :- !,
        keep_uninit(A,B,D,F),
        keep_uninit(A,C,F,E).
keep_uninit(A,B,C,D) :-
        (an_uninit_mode(B,E,F),
        (var(F),
        \+memberv(F,A)),
        !),
        D=C.
keep_uninit(A,B,C,D) :-
        co(B,C,D).
remove_all_uninit(A,B) :-
        uninit_set(A,C),
        remove_uninit(C,A,B).
extended_bindset(A=B,C,D,E) :-
        uninit_set(C,F),
        e_bindset(A,B,F,D,E),
        !.
extended_bindset(A,B,C,D) :-
        bindset(A,E),
        grounds_in_form(B,F),
        diffv(E,F,D),
        disjointv(D,C),
        !.
extended_bindset(A,B,C,all).
extended_bindset(A=B,C,D) :-
        uninit_set(C,E),
        e_bindset(A,B,E,D),
        !.
extended_bindset(A,B,C) :-
        bindset(A,D),
        grounds_in_form(B,E),
        diffv(D,E,C),
        C=[],
        !.
extended_bindset(A,B,all).
e_bindset(A,B,C,D,E) :-
        is_new(A,C,D),
        is_new(B,C,D),
        !,
        E=[].
e_bindset(A,B,C,D,E) :-
        is_new(A,C,D),
        !,
        E=[A].
e_bindset(A,B,C,D,E) :-
        is_new(B,C,D),
        !,
        E=[B].
e_bindset(A,B,C,D) :-
        inv(A,C),
        inv(B,C),
        !,
        D=[].
e_bindset(A,B,C,D) :-
        inv(A,C),
        !,
        D=[A].
e_bindset(A,B,C,D) :-
        inv(B,C),
        !,
        D=[B].
is_new(A,B,C) :-
        var(A),
        \+inv(A,C),
        !.
is_new(A,B,C) :-
        inv(A,B),
        !.
bindset(A=B,C,D) :-
        uninit_set(C,E),
        ((   inv(A,E),
            !,
            D=[A]
        ;   inv(B,E),
            !,
            D=[B]
        )).
bindset(A,B,C) :-
        bindset(A,D),
        nonvar_set(B,E),
        diffv(D,E,C).
bindbag(A,B,C) :-
        bindset(A,B,C).
create_mode_strees(A,B,C,D,E) :-
        create_mode_strees(A,B,C,D,E,top).
create_mode_strees([],[],A,B,C,D) :- !.
create_mode_strees([A|B],[C|D],E,F,G,H) :-
        create_mode_stree(A,C,E,F,G,H),
        create_mode_strees(B,D,E,F,G,H).
create_mode_stree(stree(A,B,(C:-D),E,F,G,H),stree(A,B,(C:-I),E,J,G,H),K,L,M,N) :- !,
        lattice_modes_table(A,K,C,O),
        lattice_modes_table(A,L,C,P),
        new_formula(C,O,P,B,M,Q,R,S),
        add_mode_option(analyze_mode(C,Q,R,S)),
        flat_conj((Q ',' R),I),
        write_mode(N,C),
        create_mode_strees(F,J,K,L,M,nontop).
create_mode_stree(A,A,B,C,D,E) :-
        directive(A).
new_formula(A,B,C,D,E,F,G,H) :-
        require(A,I),
        before(A,J),
        split_unbound(I,K,L),
        combine_formula(K,J,M),
        update_mode(B,M,A,N),
        squeeze_conj(N,O),
        convert_uninit(D,E,O,P),
        split_uninit(P,Q,G),
        logical_subsume(B,L,R),
        combine_formula(Q,R,F),
        after(A,S),
        update_mode(C,S,A,T),
        squeeze_conj(T,H).
update_mode(A,fail,B,fail) :- !.
update_mode(fail,A,B,fail) :- !.
update_mode(A,true,B,A) :- !.
update_mode(true,A,B,A) :- !.
update_mode((A ',' B),C,D,E) :- !,
        update_one(A,C,D,F),
        update_mode(B,F,D,E).
update_one(fail,A,B,fail) :- !.
update_one(ground(A),B,C,D) :-
        implies(B,unbound(A)),
        !,
        incorrect_mode(A,C,ground(A),B,D).
update_one(nonvar(A),B,C,D) :-
        implies(B,unbound(A)),
        !,
        incorrect_mode(A,C,nonvar(A),B,D).
update_one(uninit(A),B,C,D) :-
        implies(B,nonvar(A)),
        !,
        incorrect_mode(A,C,uninit(A),B,D).
update_one(uninit_reg(A),B,C,D) :-
        implies(B,nonvar(A)),
        !,
        incorrect_mode(A,C,uninit_reg(A),B,D).
update_one(ground(A),B,C,B) :-
        pred_exists(ground(A),B),
        !.
update_one(nonvar(A),B,C,B) :-
        pred_exists(nonvar(A),B),
        !.
update_one(uninit(A),B,C,B) :-
        pred_exists(uninit(A),B),
        !.
update_one(uninit_reg(A),B,C,B) :-
        pred_exists(uninit_reg(A),B),
        !.
update_one(rderef(A),B,C,B) :-
        pred_exists(rderef(A),B),
        !.
update_one(uninit(A),B,C,D) :-
        pred_exists(var(A),B),
        !,
        D= (uninit(A)',' E),
        split_from_formula(A,B,E,F),
        squeeze_conj(F,G),
        warning(C,['Mode ',G,' of ',C,' replaced by ',uninit(A)]).
update_one(uninit_reg(A),B,C,D) :-
        pred_exists(var(A),B),
        !,
        D= (uninit_reg(A)',' E),
        split_from_formula(A,B,E,F),
        squeeze_conj(F,G),
        warning(C,['Mode ',G,' of ',C,' replaced by ',uninit_reg(A)]).
update_one(ground(A),B,C,(ground(A)',' B)) :- !.
update_one(nonvar(A),B,C,(nonvar(A)',' B)) :- !.
update_one(uninit(A),B,C,(uninit(A)',' B)) :- !.
update_one(uninit_reg(A),B,C,(uninit_reg(A)',' B)) :- !.
update_one(rderef(A),B,C,(rderef(A)',' B)) :- !.
incorrect_mode(A,B,C,D,(C ',' E)) :-
        split_from_formula(A,D,E,F),
        squeeze_conj(F,G),
        warning(B,['Mode ',G,' of ',B,' is incorrect.',nl,'Compilation continued with corrected mode ',C]).
write_mode(top,A) :-
        \+compile_option(compile),
        !,
        require(A,B),
        before(A,C),
        after(A,D),
        survive(A,E),
        w(':- '),
        q_inst_writeq(mode(A,B,C,D,E)),
        wn('.').
write_mode(A,B) :-
        \+compile_option(compile),
        !,
        require(B,C),
        before(B,D),
        after(B,E),
        survive(B,F),
        w('%  '),
        q_inst_writeq(mode(B,C,D,E,F)),
        nl.
write_mode(A,B) :-
        compile_option(compile),
        !,
        require(B,C),
        before(B,D),
        after(B,E),
        survive(B,F),
        w('% '),
        q_inst_writeq(mode(B,C,D,E,F)),
        nl.
convert_uninit((A:-B),C,D,E) :-
        compile_option(analyze_uninit_reg),
        !,
        functor(A,F,G),
        get(C,F/G,H),
        convert_form(D,E,H).
convert_uninit(A,B,C,C).
convert_form((A ',' B),(C ',' D),E) :- !,
        convert_form(A,C,E),
        convert_form(B,D,E).
convert_form(uninit(A),uninit_reg(A),B) :-
        inv(A,B),
        !.
convert_form(uninit_mem(A),uninit_reg(A),B) :-
        inv(A,B),
        !.
convert_form(A,A,B).
convert_uninit_strees(A,B,C,D,E) :-
        compile_option(analyze_uninit_reg),
        !,
        init_convert(A,B,F,G,H),
        convert_closure(F,C,I,D,J,G,K,H,E).
convert_uninit_strees(A,B,C,D,E) :-
        seal(E).
convert_closure([],A,A,B,B,C,C,D,D).
convert_closure(A,B,C,D,E,F,G,H,I) :-
        cons(A),
        !,
        conv_preds(A,B,J,F,K,H,L,[],M),
        length(M,N),
        comment(['Uninit(reg) conversion pass--changed ',N,' predicates.']),
        new_preds(M,D,O,[],P),
        convert_closure(P,J,C,O,E,K,G,L,I).
conv_preds([],A,A,B,B,C,C,D,D).
conv_preds([A|B],C,D,E,F,G,H,I,J) :-
        (table_command(fget(A,K),G,L),
        true),
        (table_command(fget(A,(M:-N)),C,O),
        true),
        calc_convert_set(N,M,A,O,P,E,Q,L,R,I,S,K,T),
        update_ureg(A,K,T,R,U,S,V),
        conv_preds(B,P,D,Q,F,U,H,V,J).
calc_convert_set(fail,A,B,C,C,D,D,E,E,F,F,G,G) :- !.
calc_convert_set((A;B),C,D,E,F,G,H,I,J,K,L,M,N) :-
        true,
        cons(M),
        split_conj_begin_end(A,O,P),
        last_conj(P,Q),
        !,
        varset(O,R),
        (set_command(sub_set(R),M,S),
        true),
        term_dupset(P,T),
        (set_command(sub_set(T),S,U),
        true),
        last_goal_ureg(Q,C,D,E,V,G,W,I,X,K,Y,U,Z),
        update_fast_goal(Q,C,D,V,A1,W,B1,X,C1,Y,D1),
        calc_convert_set(B,C,D,A1,F,B1,H,C1,J,D1,L,Z,N).
calc_convert_set((A;B),C,D,E,E,F,F,G,G,H,H,I,I).
last_goal_ureg(A,B,C,D,D,E,E,F,F,G,G,H,H) :-
        survive(A),
        !.
last_goal_ureg(A,B,C/D,E,F,G,G,H,I,J,J,K,L) :-
        true,
        cons(K),
        functor(A,M,N),
        (table_command(fget(M/N,O),H,I),
        true),
        (table_command(fget(M/N,(P:-Q)),E,F),
        true),
        !,
        map_args(P,O,A,R),
        intersectv(R,K,S),
        min_integer(N,D,T),
        match_corresponding_args(1,T,B,A,S,L),
        true.
last_goal_ureg(A,B,C,D,D,E,E,F,F,G,G,H,[]) :-
        H=I.
update_fast_goal(A,B,C/D,E,F,G,H,I,J,K,L) :-
        \+survive(A),
        functor(A,M,N),
        (table_command(fget(M/N,O),G,H),
        true),
        (table_command(fget(M/N,P),I,Q),
        true),
        (table_command(fget(M/N,(R:-S)),E,F),
        true),
        !,
        map_args(R,P,A,T),
        min_integer(N,D,U),
        match_corresponding_args(1,U,B,A,T,V),
        map_args(A,V,R,W),
        update_ureg(M/N,P,W,Q,J,K,L).
update_fast_goal(A,B,C,D,D,E,E,F,F,G,G).
match_corresponding_args(A,B,C,D,E,F) :-
        match_corresponding_args_loop(A,B,C,D,E,G),
        sort(G,F).
match_corresponding_args_loop(A,B,C,D,E,[]) :-
        A>B,
        !.
match_corresponding_args_loop(A,B,C,D,E,F) :-
        A=<B,
        arg(A,C,G),
        inv(G,E),
        arg(A,D,H),
        G==H,
        !,
        F=[G|I],
        J is A+1,
        match_corresponding_args_loop(J,B,C,D,E,I).
match_corresponding_args_loop(A,B,C,D,E,F) :-
        A=<B,
        G is A+1,
        match_corresponding_args_loop(G,B,C,D,E,F).
split_conj_begin_end(true,true,true).
split_conj_begin_end((A ',' B),true,(A ',' B)) :-
        all_survive(B),
        !.
split_conj_begin_end((A ',' B),(A ',' C),D) :-
        split_conj_begin_end(B,C,D).
all_survive(true).
all_survive((A ',' B)) :-
        survive(A),
        all_survive(B).
update_ureg(A,B,C,D,E,F,G) :-
        B\==C,
        !,
        (table_command(set(A,C),D,E),
        true),
        set_command(add(exit(A)),F,G),
        true.
update_ureg(A,B,C,D,D,E,E).
init_convert(A,B,C,D,E) :-
        init_convert_strees(A,B,F,C,[],G,D,H,E),
        seal(D),
        seal(E).
init_convert_strees([],A,A,B,B,C,C,D,D).
init_convert_strees([A|B],C,D,E,F,G,H,I,J) :-
        A=stree(K,(L:-M),N,O,P,Q,R),
        !,
        (E=[K|S],
        true),
        enter_fast(K,M,G,T),
        (table_command(fget(K,U),C,V),
        true),
        get_argvars(uninit,L,U,W),
        (table_command(get(K,X),I,Y),
        true),
        enter_ureg(X,W),
        init_convert_strees(P,V,Z,S,A1,T,B1,Y,C1),
        init_convert_strees(B,Z,D,A1,F,B1,H,C1,J).
init_convert_strees([A|B],C,D,E,F,G,H,I,J) :-
        directive(A),
        !,
        init_convert_strees(B,C,D,E,F,G,H,I,J).
enter_fast(A,B,C,D) :-
        fast_routine(B),
        !,
        table_command(get(A,dummy),C,D),
        true.
enter_fast(A,B,C,C).
enter_ureg(A,B) :-
        var(A),
        !,
        A=B.
enter_ureg(A,B) :-
        nonvar(A).
fast_routine((A;B)) :- !,
        fast_routine(A),
        fast_routine(B).
fast_routine((A ',' B)) :- !,
        fast_routine(A),
        fast_routine(B).
fast_routine(A) :-
        survive(A),
        !.
fast_routine(A) :-
        builtin(A),
        !.
init_tables(A,B,C,D,E) :-
        init_strees(A,F,B,G,C,H,D,I,E),
        seal(B),
        seal(C),
        seal(D),
        seal(E),
        !.
init_strees([],A,A,B,B,C,C,D,D).
init_strees([A|B],C,D,E,F,G,H,I,J) :-
        A=stree(K,(L:-M),N,O,P,Q,R),
        !,
        bottom_call(K,S),
        (table_command(get(K,S),C,T),
        true),
        (table_command(get(K,S),E,U),
        true),
        (table_command(get(K,V),G,W),
        true),
        enter_def(V,(L:-M),K),
        init_disj(M,T,X,U,Y,W,Z,I,A1,K),
        init_strees(P,X,B1,Y,C1,Z,D1,A1,E1),
        init_strees(B,B1,D,C1,F,D1,H,E1,J).
init_strees([A|B],C,D,E,F,G,H,I,J) :-
        directive(A),
        !,
        init_strees(B,C,D,E,F,G,H,I,J).
init_disj(fail,A,A,B,B,C,C,D,D,E).
init_disj((A;B),C,D,E,F,G,H,I,J,K) :-
        init_conj(A,C,L,E,M,G,N,I,O,K),
        init_disj(B,L,D,M,F,N,H,O,J,K).
init_conj(true,A,A,B,B,C,C,D,D,E).
init_conj((A ',' B),C,D,E,F,G,H,I,J,K) :-
        init_goal(A,C,L,E,M,G,N,I,O,K),
        init_conj(B,L,D,M,F,N,H,O,J,K).
init_goal(A,B,C,D,E,F,F,G,H,I) :-
        call_p(A),
        !,
        functor(A,J,K),
        bottom_call(J/K,L),
        (table_command(get(J/K,L),B,C),
        true),
        (table_command(get(J/K,L),D,E),
        true),
        true,
        table_command(add(J/K,I),G,H),
        true.
init_goal(A,B,B,C,C,D,D,E,E,F) :-
        unify_p(A),
        !.
enter_def(A,B,C) :-
        var(A),
        !,
        B=A.
enter_def(A,B,C) :-
        nonvar(A),
        !,
        warning(['The predicate ',C,' has multiple definitions.',nl,'Only the first definition will be used.']).
entry_data(A,B,C,D) :-
        ((   bagof(E,entry_data(E),F) ->
            true
        ;   F=[]
        )),
        filter_defs(F,C,G,B),
        entry_zero(A,H,G),
        sort(H,D).
entry_zero([],A,B) :-
        B=A.
entry_zero([stree(A/0,B,C,D,E,F,G)|H],I,J) :- !,
        'C'(I,A/0,K),
        entry_zero(H,K,L),
        entry_zero(E,L,J).
entry_zero([stree(A/B,C,D,E,F,G,H)|I],J,K) :-
        B>0,
        !,
        entry_zero(I,J,L),
        entry_zero(F,L,K).
entry_zero([A|B],C,D) :-
        entry_zero(B,C,D).
entry_data(entry(A,B,C,D,E,F)) :-
        compile_option(entry(A,G)),
        varset(A,B),
        ground_set(G,C),
        nonvar_set(G,D),
        uninit_set(G,E),
        rderef_set(G,F).
filter_defs([],[],[],A).
filter_defs([A|B],[A|C],[D/E|F],G) :-
        A=entry(H,I,J,K,L,M),
        functor(H,D,E),
        get(G,D/E,N),
        !,
        filter_defs(B,C,F,G).
filter_defs([A|B],C,D,E) :-
        filter_defs(B,C,D,E).
entry_init([],A,A).
entry_init([A|B],C,D) :-
        entry_init_one(A,C,E),
        entry_init(B,E,D).
entry_init_one(entry(A,B,C,D,E,F),G,H) :-
        update_entry(A,I,J,G,H,[],K,C,L,D,M,E,N,F,O,B,P).
analyze_strees(A,B) :-
        compile_option(analyze),
        !,
        comment(['Starting dataflow analysis']),
        analyze(A,B).
analyze_strees(A,A).
analyze(A,B) :-
        cstats('before init_tables'),
        init_tables(A,C,D,E,F),
        entry_data(A,E,G,H),
        cons(H),
        !,
        entry_init(G,C,I),
        cstats('before analyze_closure'),
        analyze_closure(H,I,J,D,K,E,L,M,N,F,O),
        cstats('before spec_strees'),
        seal(N),
        spec_strees(A,P,N),
        cstats('before convert_uninit_strees'),
        convert_uninit_strees(P,J,E,F,Q),
        cstats('before create_mode_strees'),
        wn('% Modes generated:'),
        create_mode_strees(P,R,J,K,Q),
        cstats('before re_unr_strees'),
        re_unr_strees(R,B),
        cstats('done in analyze_strees'),
        true.
analyze(A,A) :-
        warning(['There are no usable entry points, so no flow analysis was done.']).
analyze_closure([],A,A,B,B,C,C,D,D,E,E) :- !.
analyze_closure(A,B,C,D,E,F,G,H,I,J,K) :-
        cons(A),
        !,
        trav_preds(A,B,L,D,M,F,N,H,O,[],P),
        cstats('finished analysis pass'),
        length(P,Q),
        comment(['Analysis pass--changed ',Q,' entry and exit modes.']),
        new_preds(P,J,R,[],S),
        analyze_closure(S,L,C,M,E,N,G,O,I,R,K).
new_preds([],A,A,B,B) :- !.
new_preds([entry(A)|B],C,D,E,F) :- !,
        (set_command(add(A),E,G),
        true),
        new_preds(B,C,D,G,F).
new_preds([exit(A)|B],C,D,E,F) :-
        (table_command(fget(A,G),C,H),
        true),
        !,
        (set_command(add_set(G),E,I),
        true),
        new_preds(B,H,D,I,F).
new_preds([A|B],C,D,E,F) :-
        new_preds(B,C,D,E,F).
trav_preds([],A,A,B,B,C,C,D,D,E,E) :- !.
trav_preds([A|B],C,D,E,F,G,H,I,J,K,L) :-
        (table_command(fget(A,M),C,N),
        true),
        no_bottom(A,M),
        (table_command(fget(A,O),G,P),
        true),
        !,
        copy_term(O,(Q:-R)),
        trav_pred(R,Q,M,A,N,S,E,T,P,U,I,V,K,W,[],X,[],Y,[],Z,[],A1,[],B1),
        trav_preds(B,S,D,T,F,U,H,V,J,W,L).
trav_preds([A|B],C,D,E,F,G,H,I,J,K,L) :-
        trav_preds(B,C,D,E,F,G,H,I,J,K,L).
no_bottom(A/B,C) :-
        bottom(D),
        no_bottom(B,C,D).
no_bottom(0,A,B) :- !.
no_bottom(A,B,C) :-
        A>0,
        arg(A,B,D),
        D\==C,
        E is A-1,
        no_bottom(E,B,C).
trav_pred(A,B,C,D,E,F,G,H,I,J,K,L,M,N,O,P,Q,R,S,T,U,V,W,X) :-
        new_sets(B,C,O,Y,Q,Z,S,A1,U,B1,W,C1),
        true,
        true,
        true,
        true,
        trav_disj(A,B,D,1,[],D1,E1,F1,E,F,G,G1,I,J,K,L,M,H1,Y,I1,Z,J1,A1,T,B1,K1,C1,L1),
        new_drf_set(Y,A1,B1,C1,F1,[],K1,M1),
        (set_command(add_set(D1),I1,N1),
        true),
        (set_command(add_set(E1),J1,O1),
        true),
        update_exit(B,G1,H,H1,N,N1,P,O1,R,M1,V,L1,X).
trav_disj(fail,A,B,C,D,E,E,E,F,F,G,G,H,H,I,I,J,J,K,K,L,L,M,M,N,N,O,O) :- !,
        varset(A,E).
trav_disj((A;B),C,D,E,F,G,H,I,J,K,L,M,N,O,P,Q,R,S,T,U,V,W,X,Y,Z,A1,B1,C1) :-
        member(caller(D,E),F),
        !,
        D1 is E+1,
        trav_disj(B,C,D,D1,F,G,H,I,J,K,L,M,N,O,P,Q,R,S,T,U,V,W,X,Y,Z,A1,B1,C1).
trav_disj((A;B),C,D,E,F,G,H,I,J,K,L,M,N,O,P,Q,R,S,T,U,V,W,X,Y,Z,A1,B1,C1) :-
        save_sets(D1,T,E1,V,F1,X,G1,Z,H1,B1,I1),
        term_dupset(A,J1),
        trav_conj(A,D,E,1,[caller(D,E)|F],J,K1,L,L1,N,M1,P,N1,R,O1,E1,P1,F1,Q1,G1,R1,H1,S1,I1,T1,U1,[],J1),
        back_propagate(U1,P1,V1,Q1,W1,S1,X1),
        true,
        true,
        true,
        restore_sets(D1,V1,Y1,W1,Z1,R1,A2,X1,B2,T1,C2),
        D2 is E+1,
        trav_disj(B,C,D,D2,F,E2,F2,G2,K1,K,L1,M,M1,O,N1,Q,O1,S,Y1,U,Z1,W,A2,Y,B2,A1,C2,C1),
        intersectv(V1,E2,G),
        intersectv(W1,F2,H),
        intersectv(X1,G2,I).
back_propagate(A,B,C,D,E,F,G) :-
        back_prop_d_cl(A,F,G),
        back_prop_g_cl(A,B,C),
        true,
        (set_command(add_set(C),D,H),
        true),
        back_prop_n_cl(A,H,E).
back_prop_d_cl(A,B,C) :-
        back_prop_d(A,D,B,E,0,F),
        back_prop_d_cl(F,D,E,C).
back_prop_d_cl(0,A,B,B) :- !.
back_prop_d_cl(A,B,C,D) :-
        A>0,
        !,
        back_prop_d_cl(B,C,D).
back_prop_d([],[],A,A,B,B) :- !.
back_prop_d([unify(yes,A,B,C)|D],E,F,G,H,I) :-
        true,
        subsetv(C,F),
        !,
        (set_command(add(A),F,J),
        true),
        (K is H+1,
        true),
        back_prop_d(D,E,J,G,K,I).
back_prop_d([unify(no,A,B,C)|D],E,F,G,H,I) :- !,
        back_prop_d(D,E,F,G,H,I).
back_prop_d([A|B],[A|C],D,E,F,G) :-
        back_prop_d(B,C,D,E,F,G).
back_prop_g_cl(A,B,C) :-
        back_prop_g(A,D,B,E,0,F),
        back_prop_g_cl(F,D,E,C).
back_prop_g_cl(0,A,B,B) :- !.
back_prop_g_cl(A,B,C,D) :-
        A>0,
        !,
        back_prop_g_cl(B,C,D).
back_prop_g([],[],A,A,B,B) :- !.
back_prop_g([unify(A,B,C,D)|E],F,G,H,I,J) :-
        nonvar(C),
        true,
        subsetv(D,G),
        !,
        (set_command(add(B),G,K),
        true),
        (L is I+1,
        true),
        back_prop_g(E,F,K,H,L,J).
back_prop_g([unify(A,B,C,D)|E],F,G,H,I,J) :-
        true,
        inv(B,G),
        !,
        (set_command(add_set(D),G,K),
        true),
        (L is I+1,
        true),
        back_prop_g(E,F,K,H,L,J).
back_prop_g([A|B],[A|C],D,E,F,G) :-
        back_prop_g(B,C,D,E,F,G).
back_prop_n_cl(A,B,C) :-
        back_prop_n(A,D,B,E,0,F),
        back_prop_n_cl(F,D,E,C).
back_prop_n_cl(0,A,B,B) :- !.
back_prop_n_cl(A,B,C,D) :-
        A>0,
        !,
        back_prop_n_cl(B,C,D).
back_prop_n([],[],A,A,B,B) :- !.
back_prop_n([unify(A,B,C,D)|E],F,G,H,I,J) :-
        (var(B),
        var(C)),
        true,
        inv(C,G),
        !,
        (set_command(add(B),G,K),
        true),
        (L is I+1,
        true),
        back_prop_n(E,F,K,H,L,J).
back_prop_n([A|B],[A|C],D,E,F,G) :-
        back_prop_n(B,C,D,E,F,G).
trav_conj(true,A,B,C,D,E,E,F,F,G,G,H,H,I,I,J,J,K,K,L,L,M,N,O,O,P,P,Q) :- !,
        true,
        set_command(add_set(L),M,N),
        true.
trav_conj((A ',' B),C,D,E,F,G,H,I,J,K,L,M,N,O,P,Q,R,S,T,U,V,W,X,Y,Z,A1,B1,C1) :-
        varset(A,D1),
        trav_goal(A,C,D,E,F,D1,G,E1,I,F1,K,G1,M,H1,O,I1,Q,J1,S,K1,U,L1,W,M1,Y,N1,A1,O1,C1),
        P1 is E+1,
        trav_conj(B,C,D,P1,F,E1,H,F1,J,G1,L,H1,N,I1,P,J1,R,K1,T,L1,V,M1,X,N1,Z,O1,B1,C1).
trav_goal(A,B,C,D,E,F,G,H,I,J,K,L,M,N,O,P,Q,R,S,T,U,V,W,X,Y,Z,A1,A1,B1) :-
        call_p(A),
        !,
        trav_call(A,B,C,D,E,F,G,H,I,J,K,L,M,N,O,P,Q,R,S,T,U,C1,W,X,Y,D1),
        (set_command(sub_set(F),C1,V),
        true),
        unionv(F,D1,Z),
        true.
trav_goal(A=B,C,D,E,F,G,H,H,I,I,J,J,K,K,L,L,M,N,O,P,Q,R,S,T,U,V,W,X,Y) :-
        make_uni(A,B,Z,Q,A1,U,B1,W,C1,Y),
        make_uni(B,A,D1,A1,E1,B1,F1,C1,X,Y),
        term_dupset(A=B,G1),
        trav_goal_d(A,B,G,G1,M,H1,O,I1,E1,J1,S,K1,F1,L1),
        trav_goal_u(A,B,G,H1,N,J1,M1,K1,T,L1,N1,Y),
        true,
        (set_command(add_set(N),I1,O1),
        true),
        trav_goal_n(A,B,O1,P),
        (set_command(sub_set(G1),M1,R),
        true),
        unionv(G,N1,V),
        true.
make_uni(A,B,C,D,E,F,G,H,I,J) :-
        var(A),
        !,
        dref_prop_flag(A,K,D,E,F,G,H,L,J),
        varset(B,C),
        L=[unify(K,A,B,C)|I],
        true.
make_uni(A,B,C,D,D,E,E,F,F,G).
dref_prop_flag(A,no,B,B,C,C,D,D,E) :-
        true,
        inv(A,E),
        !.
dref_prop_flag(A,yes,B,B,C,C,D,D,E) :-
        true,
        \+inv(A,C),
        !.
dref_prop_flag(A,yes,B,B,C,C,D,D,E) :-
        true,
        inv(A,B),
        !.
dref_prop_flag(A,no,B,B,C,C,D,D,E).
trav_goal_n(A,B,C,D) :-
        split_unify_v(A,B,E,F),
        trav_non(E,F,C,D),
        !.
trav_goal_n(A,B,C,C).
trav_non(A,B,C,D) :-
        nonvar(B),
        !,
        set_command(add(A),C,D),
        true.
trav_non(A,B,C,D) :-
        var(B),
        true,
        inv(B,C),
        !,
        set_command(add(A),C,D),
        true.
trav_goal_d(A,B,C,D,E,F,G,H,I,J,K,L,M,N) :-
        split_unify_v(A,B,O,P),
        varset(P,Q),
        trav_drf1(O,P,Q,C,E,F,G,H,I,J,K,L,M,N),
        !.
trav_goal_d(A,B,C,D,E,F,G,G,H,I,J,K,L,M) :-
        split_unify_v(A,B,N,O),
        varset(O,P),
        trav_drf2(N,O,P,C,D,E,F,H,I,J,K,L,M),
        !.
trav_goal_d(A,B,C,D,E,E,F,F,G,G,H,I,J,J) :- !,
        true,
        intersectv(E,H,I).
trav_drf1(A,B,C,D,E,F,G,H,I,J,K,L,M,N) :-
        true,
        \+inv(A,M),
        !,
        new_dref(A,B,C,E,F,G,H,I,O,K,P,M,Q),
        add_dref(C,O,J,P,L,Q,N).
trav_drf1(A,B,C,D,E,F,G,H,I,J,K,L,M,N) :-
        true,
        inv(A,I),
        !,
        new_dref(A,B,C,E,F,G,H,I,O,K,P,M,Q),
        add_dref(C,O,J,P,L,Q,N).
trav_drf2(A,B,C,D,E,F,F,G,H,I,J,K,L) :-
        true,
        inv(A,I),
        true,
        inv(A,F),
        !,
        add_dref(C,G,H,I,J,K,L).
trav_drf2(A,B,C,D,E,F,F,G,H,I,J,K,L) :-
        E=[],
        true,
        inv(A,I),
        true,
        intersectv(K,C,M),
        true,
        subsetv(M,G),
        !,
        true,
        intersectv(F,I,N),
        add_dref(C,G,H,N,J,K,L).
new_dref(A,B,C,D,D,E,E,F,F,G,H,I,I) :-
        var(B),
        true,
        intersectv(C,I,J),
        true,
        true,
        unionv(G,F,K),
        subsetv(J,K),
        !,
        set_command(add(A),G,H),
        true.
new_dref(A,B,C,D,D,E,E,F,F,G,H,I,I) :-
        nonvar(B),
        true,
        intersectv(C,I,J),
        true,
        true,
        unionv(E,D,K),
        true,
        intersectv(G,K,L),
        subsetv(J,L),
        !,
        set_command(add(A),G,H),
        true.
new_dref(A,B,C,D,D,E,E,F,F,G,G,H,H).
add_dref(A,B,B,C,D,E,E) :-
        true,
        true,
        diffv(E,B,F),
        diffv(A,F,G),
        set_command(add_set(G),C,D),
        true.
trav_goal_u(A,B,C,D,E,F,G,H,I,J,K,L) :-
        split_unify_v(A,B,M,N),
        varset(N,O),
        trav_unif(M,N,O,C,D,E,F,G,H,I,J,K,L),
        !.
trav_goal_u(A,B,C,D,D,E,F,G,G,H,H,I) :-
        set_command(sub_set(C),E,F),
        true.
trav_unif(A,B,C,D,E,F,G,H,I,I,J,J,K) :-
        true,
        subsetv(C,E),
        !,
        (set_command(add(A),E,F),
        true),
        set_command(sub(A),G,H),
        true.
trav_unif(A,B,C,D,E,E,F,G,H,H,I,I,J) :-
        true,
        inv(A,F),
        true,
        \+inv(A,J),
        !,
        true,
        diffv(D,I,K),
        (set_command(add_set(K),F,L),
        true),
        (set_command(sub(A),L,M),
        true),
        intersectv(D,I,N),
        set_command(sub_set(N),M,G),
        true.
trav_unif(A,B,C,D,E,E,F,G,H,H,I,I,J) :-
        true,
        \+inv(A,I),
        true,
        \+inv(A,J),
        !,
        diffv(D,I,K),
        (set_command(add_set(K),F,L),
        true),
        (set_command(sub(A),L,M),
        true),
        intersectv(D,I,N),
        set_command(sub_set(N),M,G),
        true.
trav_unif(A,B,C,D,E,F,G,H,I,I,J,J,K) :-
        true,
        inv(A,E),
        !,
        (set_command(add_set(D),E,F),
        true),
        set_command(sub_set(D),G,H),
        true.
trav_call(A,B,C,D,E,F,G,H,I,J,K,L,M,N,O,P,Q,R,S,T,U,V,W,X,Y,Z) :-
        functor(A,A1,B1),
        (table_command(fget(A1/B1,C1),K,D1),
        true),
        !,
        update_entry(A,E1,F1,G,G1,O,H1,Q,I1,S,J1,U,K1,W,L1,Y,M1),
        trav_def(A,A1/B1,C1,E,E1,F1,F,G1,H,I,J,D1,L,M,N,H1,P,I1,R,J1,T,K1,V,L1,X,M1,Z).
trav_call(A,B,C,D,E,F,G,G,H,I,J,J,K,L,M,N,O,P,Q,R,S,T,U,V,W,X) :-
        spec_goal(B,C,D,A,Y,O,Z,Q,A1,S,B1,U,C1,W,D1,K,L),
        after(Y,E1),
        rderef_set(E1,F1),
        varset(Y,G1),
        new_drf_set(F1,G1,Z,H1,B1,T,C1,I1,D1,J1),
        (set_command(add_set(F1),I1,K1),
        true),
        ground_set(E1,L1),
        (set_command(add_set(L1),H1,M1),
        true),
        nonvar_set(E1,N1),
        (set_command(add_set(N1),A1,O1),
        true),
        update_exit(Y,H,I,M,N,M1,P,O1,R,K1,V,J1,X).
trav_def(A,B/C,D,E,F,no,G,H,H,I,J,K,K,L,L,M,M,N,O,P,Q,R,S,T,U,V,W) :- !,
        (table_command(fget(B/C,X),I,J),
        true),
        get_argvars(rderef,A,X,Y),
        get_argvars(ground,A,X,Z),
        get_args(nonvar,A,X,A1),
        new_drf_gnd(Y,Z,A1,G,N,O,P,Q,R,S,T,U,V,W).
trav_def(A,B/C,D,E,F,G,H,I,J,K,L,M,N,O,P,Q,R,S,T,U,V,W,X,Y,Z,A1,B1) :-
        copy_term(D,(C1:-D1)),
        save_sets(E1,S,F1,U,G1,W,H1,Y,I1,A1,J1),
        new_sets(C1,F,F1,K1,G1,L1,H1,M1,I1,N1,J1,O1),
        trav_disj(D1,C1,B/C,1,E,P1,Q1,R1,I,J,K,S1,M,N,O,P,Q,T1,K1,U1,L1,V1,M1,W1,N1,X1,O1,Y1),
        restore_sets(E1,U1,Z1,V1,A2,W1,B2,X1,C2,Y1,D2),
        map_argvars(C1,R1,A,E2),
        map_argvars(C1,P1,A,F2),
        map_args(C1,Q1,A,G2),
        new_drf_gnd(E2,F2,G2,H,Z1,H2,A2,I2,B2,X,C2,J2,D2,K2),
        update_exit(A,S1,L,T1,R,H2,T,I2,V,J2,Z,K2,B1).
new_drf_gnd(A,B,C,D,E,F,G,H,I,J,K,L,M,N) :-
        new_drf_set(A,D,E,O,I,J,K,L,M,N),
        (set_command(add_set(B),O,F),
        true),
        set_command(add_set(C),G,H),
        true.
new_drf_set(A,B,C,C,D,D,E,F,G,G) :-
        true,
        true,
        true,
        true,
        new_drf_set(C,D,E,G,A,B,E,F).
new_drf_set(A,B,C,D,[],E,F,G) :- !,
        intersectv(A,F,G).
new_drf_set(A,B,C,D,E,F,G,H) :-
        intersectv(A,G,I),
        B=J,
        diffv(F,D,K),
        unionv(K,J,L),
        intersectv(E,L,M),
        unionv(M,I,H).
spec_goal(A,B,C,D,E,F,G,H,I,J,K,L,M,N,O,P,Q) :-
        modal_entry(D,R),
        !,
        S=index(A,B,C),
        (table_command(get(S,T),P,U),
        true),
        functor(D,V,W),
        calc_entry(D,X,F,Y,H,Z,J,A1,L,B1,N,C1),
        spec_goal2(D,V/W,S,T,X,E,Y,G,Z,I,A1,K,B1,M,C1,O,U,Q).
spec_goal(A,B,C,D,D,E,E,F,F,G,G,H,H,I,I,J,J).
spec_goal2(A,B,C,D,E,F,G,G,H,H,I,I,J,J,K,K,L,L) :-
        var(D),
        !,
        lattice_modes_entry(B,E,A,M),
        efficient_entry(A,F,M),
        D=value(A,E,F).
spec_goal2(A,B,C,D,E,F,G,H,I,J,K,L,M,N,O,P,Q,R) :-
        nonvar(D),
        !,
        copy_term(D,value(A,S,T)),
        spec_update(A,B,C,S,T,E,F,G,H,I,J,K,L,M,N,O,P,Q,R).
spec_update(A,B,C,D,E,F,G,H,H,I,I,J,J,K,K,L,L,M,N) :-
        D\==F,
        !,
        lattice_modes_entry(B,F,A,O),
        efficient_entry(A,G,O),
        table_command(set(C,value(A,F,G)),M,N),
        true.
spec_update(A,B,C,D,E,D,E,F,F,G,G,H,H,I,I,J,J,K,K).
spec_strees([],[],A).
spec_strees([A|B],[C|D],E) :-
        spec_stree(A,C,E),
        spec_strees(B,D,E).
spec_stree(stree(A,(B:-C),D,E,F,G,H),stree(A,(B:-I),D,E,J,G,H),K) :- !,
        spec_disj(C,I,A,1,K),
        spec_strees(F,J,K).
spec_stree(A,A,B) :-
        directive(A).
spec_disj(fail,fail,A,B,C).
spec_disj((A;B),(C;D),E,F,G) :-
        spec_conj(A,C,E,F,1,G),
        H is F+1,
        spec_disj(B,D,E,H,G).
spec_conj(true,true,A,B,C,D).
spec_conj((A ',' B),(C ',' D),E,F,G,H) :-
        spec_goal(A,C,E,F,G,H),
        I is G+1,
        spec_conj(B,D,E,F,I,H).
spec_goal(A,B,C,D,E,F) :-
        get(F,index(C,D,E),G),
        !,
        copy_term(G,value(A,H,B)).
spec_goal(A,A,B,C,D,E).
save_sets(state(A,B,C,D,E),A,A,B,B,C,C,D,D,E,E) :-
        true,
        true,
        true,
        true,
        true.
restore_sets(state(A,B,C,D,E),F,A,G,B,H,C,I,D,J,E) :-
        F=K,
        G=L,
        H=M,
        I=N,
        J=O.
new_sets(A,B,C,D,E,F,G,H,I,J,K,L) :-
        C=M,
        E=N,
        G=O,
        I=P,
        K=Q,
        get_argvars(ground,A,B,D),
        get_args(nonvar,A,B,F),
        get_argvars(uninit,A,B,H),
        get_argvars(rderef,A,B,J),
        varset(A,L).
map_argvars(A,B,C,D) :-
        functor(A,E,F),
        map_argvars(1,F,A,B,C,G,[]),
        sort(G,D).
map_argvars(A,B,C,D,E,F,G) :-
        A=<B,
        (arg(A,C,H),
        inv(H,D)),
        !,
        arg(A,E,I),
        varbag(I,F,J),
        K is A+1,
        map_argvars(K,B,C,D,E,J,G).
map_argvars(A,B,C,D,E,F,G) :-
        A=<B,
        !,
        H is A+1,
        map_argvars(H,B,C,D,E,F,G).
map_argvars(A,B,C,D,E,F,G) :-
        (A>B,
        !),
        G=F.
map_args(A,B,C,D) :-
        functor(A,E,F),
        map_args(1,F,A,B,C,G,[]),
        sort(G,D).
map_args(A,B,C,D,E,F,G) :-
        A=<B,
        (arg(A,C,H),
        inv(H,D)),
        (arg(A,E,I),
        var(I)),
        !,
        'C'(F,I,J),
        K is A+1,
        map_args(K,B,C,D,E,J,G).
map_args(A,B,C,D,E,F,G) :-
        A=<B,
        !,
        H is A+1,
        map_args(H,B,C,D,E,F,G).
map_args(A,B,C,D,E,F,G) :-
        (A>B,
        !),
        G=F.
get_argvars(A,B,C,D) :-
        functor(B,E,F),
        get_argvars(1,F,A,B,C,G,[]),
        sort(G,D).
get_argvars(A,B,C,D,E,F,G) :-
        A=<B,
        (arg(A,E,H),
        greater_eq(C,H)),
        !,
        arg(A,D,I),
        varbag(I,F,J),
        K is A+1,
        get_argvars(K,B,C,D,E,J,G).
get_argvars(A,B,C,D,E,F,G) :-
        A=<B,
        !,
        H is A+1,
        get_argvars(H,B,C,D,E,F,G).
get_argvars(A,B,C,D,E,F,G) :-
        (A>B,
        !),
        G=F.
get_args(A,B,C,D) :-
        functor(B,E,F),
        get_args(1,F,A,B,C,G,[]),
        sort(G,D).
get_args(A,B,C,D,E,F,G) :-
        A=<B,
        (arg(A,E,H),
        greater_eq(C,H)),
        (arg(A,D,I),
        var(I)),
        !,
        'C'(F,I,J),
        K is A+1,
        get_args(K,B,C,D,E,J,G).
get_args(A,B,C,D,E,F,G) :-
        A=<B,
        !,
        H is A+1,
        get_args(H,B,C,D,E,F,G).
get_args(A,B,C,D,E,F,G) :-
        (A>B,
        !),
        G=F.
update_entry(A,B,C,D,E,F,G,H,I,J,K,L,M,N,O,P,Q) :-
        calc_entry(A,R,H,I,J,K,L,M,N,O,P,Q),
        functor(A,S,T),
        (table_command(fget(S/T,U),D,V),
        true),
        lub_call(U,R,B),
        update_entry(S/T,U,B,C,V,E,F,G).
update_entry(A,B,C,yes,D,E,F,G) :-
        B\==C,
        !,
        (table_command(set(A,C),D,E),
        true),
        set_command(add(entry(A)),F,G),
        true.
update_entry(A,B,C,no,D,D,E,E).
update_exit(A,B,C,D,E,F,G,H,I,J,K,L,L) :-
        functor(A,M,N),
        (table_command(fget(M/N,O),B,P),
        true),
        !,
        calc_exit(A,Q,F,G,H,I,J,K),
        lub_call(O,Q,R),
        update_exit(M/N,O,R,P,C,D,E).
update_exit(A,B,B,C,C,D,D,E,E,F,F,G,G).
update_exit(A,B,C,D,E,F,G) :-
        B\==C,
        !,
        (table_command(set(A,C),D,E),
        true),
        set_command(add(exit(A)),F,G),
        true.
update_exit(A,B,C,D,D,E,E).
calc_exit(A,B,C,C,D,D,E,E) :-
        functor(A,F,G),
        functor(B,F,G),
        true,
        true,
        true,
        calc_exit_2(1,G,C,D,E,A,B).
calc_exit_2(A,B,C,D,E,F,G) :-
        A>B,
        !.
calc_exit_2(A,B,C,D,E,F,G) :-
        A=<B,
        !,
        arg(A,F,H),
        arg(A,G,I),
        varset(H,J),
        subset_flag(J,C,K),
        subset_flag(J,E,L),
        calc_exit_arg(K,L,M),
        fix_nonvar(H,D,M,I),
        N is A+1,
        calc_exit_2(N,B,C,D,E,F,G).
calc_exit_arg(yes,yes,gnddrf) :- !.
calc_exit_arg(yes,no,ground) :- !.
calc_exit_arg(no,yes,rderef) :- !.
calc_exit_arg(no,no,any) :- !.
calc_entry(A,B,C,C,D,D,E,E,F,F,G,G) :-
        term_dupset(A,H),
        true,
        true,
        true,
        true,
        true,
        functor(A,I,J),
        functor(B,I,J),
        calc_entry_2(1,J,C,D,H,E,F,G,A,B).
calc_entry_2(A,B,C,D,E,F,G,H,I,J) :-
        A>B,
        !.
calc_entry_2(A,B,C,D,E,F,G,H,I,J) :-
        A=<B,
        !,
        arg(A,I,K),
        arg(A,J,L),
        varset(K,M),
        subset_flag(M,C,N),
        var_flag(K,O),
        diffv(H,F,P),
        unionv(P,E,Q),
        membership_flag(K,Q,R),
        intersectv(M,H,S),
        subset_flag(S,G,T),
        unionv(C,D,U),
        intersectv(G,U,V),
        subset_flag(S,V,W),
        calc_entry_arg(N,O,R,T,W,X),
        fix_nonvar(K,D,X,L),
        Y is A+1,
        calc_entry_2(Y,B,C,D,E,F,G,H,I,J).
calc_entry_arg(yes,A,B,yes,C,gnddrf) :- !.
calc_entry_arg(yes,A,B,no,C,ground) :- !.
calc_entry_arg(no,no,A,B,yes,rderef) :- !.
calc_entry_arg(no,no,A,B,no,any) :- !.
calc_entry_arg(no,yes,no,A,B,uninit) :- !.
calc_entry_arg(no,yes,yes,yes,A,rderef) :- !.
calc_entry_arg(no,yes,yes,no,A,any) :- !.
fix_nonvar(A,B,C,D) :-
        nonvar(A),
        !,
        add_nonvar_info(yes,C,D).
fix_nonvar(A,B,C,D) :-
        var(A),
        !,
        membership_flag(A,B,E),
        add_nonvar_info(E,C,D).
add_nonvar_info(no,A,A) :- !.
add_nonvar_info(yes,rderef,nondrf) :- !.
add_nonvar_info(yes,any,nonvar) :- !.
add_nonvar_info(yes,A,A) :- !.
lub(unknown,A,A) :- !.
lub(A,unknown,A) :- !.
lub(any,A,any) :- !.
lub(A,any,any) :- !.
lub(A,A,A) :- !.
lub(nonvar,ground,nonvar) :- !.
lub(ground,nonvar,nonvar) :- !.
lub(nonvar,nondrf,nonvar) :- !.
lub(nondrf,nonvar,nonvar) :- !.
lub(nonvar,gnddrf,nonvar) :- !.
lub(gnddrf,nonvar,nonvar) :- !.
lub(ground,nondrf,nonvar) :- !.
lub(nondrf,ground,nonvar) :- !.
lub(ground,gnddrf,ground) :- !.
lub(gnddrf,ground,ground) :- !.
lub(nondrf,gnddrf,nondrf) :- !.
lub(gnddrf,nondrf,nondrf) :- !.
lub(rderef,nondrf,rderef) :- !.
lub(nondrf,rderef,rderef) :- !.
lub(rderef,gnddrf,rderef) :- !.
lub(gnddrf,rderef,rderef) :- !.
lub(rderef,uninit,rderef) :- !.
lub(uninit,rderef,rderef) :- !.
lub(uninit,gnddrf,rderef) :- !.
lub(gnddrf,uninit,rderef) :- !.
lub(uninit,nondrf,rderef) :- !.
lub(nondrf,uninit,rderef) :- !.
lub(nonvar,rderef,any) :- !.
lub(rderef,nonvar,any) :- !.
lub(nonvar,uninit,any) :- !.
lub(uninit,nonvar,any) :- !.
lub(ground,rderef,any) :- !.
lub(rderef,ground,any) :- !.
lub(ground,uninit,any) :- !.
lub(uninit,ground,any) :- !.
lub(A,B,any) :-
        error(['Bug in lub with ',lub(A,B,C)]).
greater_eq(ground,gnddrf) :- !.
greater_eq(rderef,gnddrf) :- !.
greater_eq(rderef,nondrf) :- !.
greater_eq(nonvar,gnddrf) :- !.
greater_eq(nonvar,nondrf) :- !.
greater_eq(nonvar,ground) :- !.
greater_eq(A,A) :- !.
greater_eq(A,unknown) :- !.
greater_eq(any,A) :- !.
bottom(unknown).
lub_call(A,B,C) :-
        functor(A,D,E),
        functor(B,D,E),
        functor(C,D,E),
        lub_call(1,E,A,B,C).
lub_call(A,B,C,D,E) :-
        A>B,
        !.
lub_call(A,B,C,D,E) :-
        A=<B,
        !,
        arg(A,C,F),
        arg(A,D,G),
        arg(A,E,H),
        lub(F,G,H),
        I is A+1,
        lub_call(I,B,C,D,E).
bottom_call(A/B,C) :-
        functor(C,A,B),
        bottom_call(1,B,C).
bottom_call(A,B,C) :-
        A>B,
        !.
bottom_call(A,B,C) :-
        A=<B,
        !,
        bottom(D),
        arg(A,C,D),
        E is A+1,
        bottom_call(E,B,C).
lattice_modes_table(A/B,C,D,E) :-
        functor(D,A,B),
        get(C,A/B,F),
        lattice_modes_call(1,B,F,D,mem,E,true).
lattice_modes_entry(A/B,C,D,E) :-
        lattice_modes_call(1,B,C,D,either,E,true).
lattice_modes_call(A,B,C,D,E,F,G) :-
        (A>B,
        !),
        G=F.
lattice_modes_call(A,B,C,D,E,F,G) :-
        A=<B,
        !,
        arg(A,C,H),
        arg(A,D,I),
        lattice_modes_arg(H,E,I,F,J),
        K is A+1,
        lattice_modes_call(K,B,C,D,E,J,G).
lattice_modes_arg(uninit,mem,A,B,C) :- !,
        co(uninit(A),B,C).
lattice_modes_arg(uninit,A,B,C,D) :- !,
        co(uninit(A,B),C,D).
lattice_modes_arg(ground,A,B,C,D) :- !,
        co(ground(B),C,D).
lattice_modes_arg(rderef,A,B,C,D) :- !,
        co(rderef(B),C,D).
lattice_modes_arg(gnddrf,A,B,C,D) :- !,
        co(ground(B),C,E),
        co(rderef(B),E,D).
lattice_modes_arg(nonvar,A,B,C,D) :- !,
        co(nonvar(B),C,D).
lattice_modes_arg(nondrf,A,B,C,D) :- !,
        co(nonvar(B),C,E),
        co(rderef(B),E,D).
lattice_modes_arg(unknown,A,B,C,D) :- !,
        co(fail,C,D).
lattice_modes_arg(any,A,B,C,D) :-
        D=C.
membership_flag(A,B,yes) :-
        inv(A,B),
        !.
membership_flag(A,B,no).
subset_flag(A,B,yes) :-
        subsetv(A,B),
        !.
subset_flag(A,B,no).
disjoint_flag(A,B,yes) :-
        disjointv(A,B),
        !.
disjoint_flag(A,B,no).
var_flag(A,yes) :-
        var(A),
        !.
var_flag(A,no) :-
        nonvar(A),
        !.
term_dupset(A,B) :-
        term_dupset_varbag(A,B,C).
term_dupset_varset(A,B,C) :-
        term_dupset_varbag(A,B,D),
        sort(D,C).
term_dupset_varbag(A,B,C) :-
        varbag(A,C),
        filter_dups(C,D),
        sort(D,B).
cont_cls(A,A) :-
        compile_option(contiguous),
        !.
cont_cls(A,B) :-
        keylist_cls(A,C),
        keysort(C,D),
        merge_cls(D,B),
        true.
keylist_cls(A,B) :-
        extract_directives(A,C,D,E),
        first_namearity(C,F),
        keylist_cls(C,B,D,E,F).
first_namearity([A|B],C/D) :- !,
        split(A,E,F),
        functor(E,C,D).
first_namearity(A,B).
keylist_cls([],A,B,C,D) :-
        (   B==C ->
            A=[]
        ;   A=[key(3,E,end)-pair(B,C,F,F)]
        ).
keylist_cls([A|B],[C-pair(D,E,[A|F],F)|G],D,E,H) :-
        split(A,I,J),
        functor(I,K,L),
        hash_name(K,L,M),
        ((   K/L=H ->
            N=1
        ;   N=2
        )),
        C=key(N,M,K/L),
        extract_directives(B,O,P,Q),
        keylist_cls(O,G,P,Q,H).
hash_name(A,B,0).
diff_sum([],A,B) :-
        B=A.
diff_sum([A],B,C) :-
        add(A,B,C).
diff_sum([A,B|C],D,E) :-
        add(A,D,F),
        sub(B,F,G),
        diff_sum(C,G,E).
merge_cls([],[]).
merge_cls(A,B) :-
        extract_merge(A,C,D,B,E,E,F),
        merge_cls(D,F).
extract_merge([],A,[],B,B,C,C) :- !.
extract_merge([key(A,B,C)-pair(D,E,F,G)|H],C,I,J,K,L,M) :- !,
        J=D,
        L=F,
        extract_merge(H,C,I,E,K,G,M).
extract_merge([A-B|C],D,[A-B|C],E,E,F,F) :- !.
extract_directives([],[],A,B) :-
        B=A.
extract_directives([A|B],C,D,E) :-
        directive(A),
        !,
        'C'(D,A,F),
        extract_directives(B,C,F,E).
extract_directives([A|B],[A|B],C,D) :-
        D=C.
cls_to_ptrees(A,B) :-
        expand_clauses(A,C),
        translate_clauses(C,D),
        cls_to_ptrees_loop(D,B),
        add_modes(B),
        !.
cls_to_ptrees_loop(A,B) :-
        (   next_name(A,C,D,B,E),
            cls_to_proc(C,F,D,G) ->
            E=[ptree(D,G,H,[])|I],
            cls_to_ptrees_loop(F,I)
        ;   B=A
        ).
next_name([A|B],C,D,E,F) :-
        directive(A),
        !,
        'C'(E,A,G),
        next_name(B,C,D,G,F).
next_name([A|B],[A|B],C/D,E,F) :-
        (split(A,G,H),
        functor(G,C,D)),
        F=E.
expand_clauses([],[]).
expand_clauses([A|B],[C|D]) :-
        expand_term(A,C),
        expand_clauses(B,D).
add_modes([]).
add_modes([A|B]) :-
        directive(A),
        !,
        add_modes(B).
add_modes([ptree(A/B,C,(D:-E),F)|G]) :-
        functor(D,A,B),
        ((   require(D,H),
            before(D,I),
            combine_formula(H,I,E)
        ;   E=true
        )),
        !,
        add_modes(G).
cls_to_proc([],[],A,[]).
cls_to_proc([A|B],C,D,E) :-
        split(A,F,G),
        functor(F,H,I),
        D=H/I,
        !,
        E=[A|J],
        cls_to_proc(B,C,D,J).
cls_to_proc([A|B],[A|B],C,[]).
translate_clauses([],[]).
translate_clauses([A|B],[A|C]) :-
        directive(A),
        !,
        translate_clauses(B,C).
translate_clauses([A|B],[(C:-D)|E]) :-
        split(A,C,F),
        translate(F,G),
        simplify(G,D),
        translate_clauses(B,E).
translate(A,call(A)) :-
        var(A),
        !.
translate(A^B,C) :- !,
        translate(B,C).
translate('C'(A,B,C),A=[B|C]) :- !.
translate(A is B,C) :-
        number(A),
        !,
        top_expr(B,D,C,D=:=A).
translate(A is B,C) :-
        var(A),
        !,
        top_expr(B,D,C,D=A).
translate(\+A is B,C) :-
        number(A),
        !,
        top_expr(B,D,C,D=\=A).
translate(put(A),B) :- !,
        expr(A,C,B,put(C)).
translate(A,B) :-
        arith_test(A,C,D,E),
        !,
        expr(C,F,B,G),
        expr(D,H,G,I),
        arith_test(I,F,H,E).
translate(A=B,C) :- !,
        translate_unify(A,B,C).
translate((A ',' B),(C ',' D)) :- !,
        translate(A,C),
        translate(B,D).
translate((A;B),(C;D)) :- !,
        translate(A,C),
        translate(B,D).
translate((A->B),(C->D)) :- !,
        translate(A,C),
        translate(B,D).
translate(not(A),not(B)) :- !,
        translate(A,B).
translate(\+A,\+B) :- !,
        translate(A,B).
translate(false,fail) :- !.
translate(otherwise,true) :- !.
translate(A,'$ call_dynamic'(A)) :-
        dyn_pred(A),
        !.
translate(A,(B ',' C)) :-
        unravel(calls),
        !,
        unravel_atom(A,B,C).
translate(A,A).
unravel(A) :-
        compile_option(unravel(B)),
        ((   A=B
        ;   member(A,B)
        )).
unravel_atom(A,B,C) :-
        functor(A,D,E),
        functor(C,D,E),
        unravel_args(0,E,B,A,C).
unravel_args(A,A,true,B,C) :- !.
unravel_args(A,B,C,D,E) :-
        F is A+1,
        arg(F,D,G),
        ((   nonvar(G),
            !,
            translate_unify(H,G,I),
            C= (I ',' J),
            arg(F,E,H)
        ;   duparg(A,D,G),
            !,
            C= (H=G ',' J),
            arg(F,E,H)
        ;   C=J,
            arg(F,E,G)
        )),
        unravel_args(F,B,J,D,E).
duparg(0,A,B) :- !,
        fail.
duparg(A,B,C) :-
        arg(A,B,D),
        C==D,
        !.
duparg(A,B,C) :-
        D is A-1,
        duparg(D,B,C).
translate_unify(A,B,A=B) :-
        \+unravel(unify(C)).
translate_unify(A,B,C) :-
        nonvar(A),
        nonvar(B),
        functor(A,D,E),
        functor(B,D,E),
        !,
        translate_unify(A,B,1,E,C).
translate_unify(A,B,fail) :-
        nonvar(A),
        nonvar(B),
        !.
translate_unify(A,B,C) :-
        var(A),
        !,
        ((   unravel(unify(full)) ->
            unravel_atom(B,D,E),
            C= (D ',' A=E)
        ;   C= (A=B)
        )).
translate_unify(A,B,C) :-
        var(B),
        !,
        ((   unravel(unify(full)) ->
            unravel_atom(A,D,E),
            C= (D ',' B=E)
        ;   C= (B=A)
        )).
translate_unify(A,B,C,D,true) :-
        C>D,
        !.
translate_unify(A,B,C,D,(E ',' F)) :-
        C=<D,
        !,
        arg(C,A,G),
        arg(C,B,H),
        translate_unify(G,H,E),
        I is C+1,
        translate_unify(A,B,I,D,F).
top_expr(A,B,C,D) :-
        arith_eval(A,E),
        xtop_expr(E,B,C,D).
expr(A,B,C,D) :-
        arith_eval(A,E),
        xexpr(E,B,C,D).
xtop_expr(A,B,C,D) :-
        number(A),
        !,
        co(B=A,C,D).
xtop_expr(A,B,C,D) :-
        var(A),
        !,
        co(B is A,C,D).
xtop_expr(A,B,C,D) :-
        atom(A),
        !,
        co(B is A,C,D).
xtop_expr(A,B,C,D) :-
        compound(A),
        !,
        xexpr(A,B,C,D).
xexpr(A,A,B,C) :-
        (var(A),
        !),
        C=B.
xexpr(A,A,B,C) :-
        (number(A),
        !),
        C=B.
xexpr([A],B,C,D) :- !,
        xexpr(A,B,C,D).
xexpr(A,B,C,D) :-
        arith_operation(A,E,F,B,G,H),
        !,
        xexpr_list(E,F,C,I),
        insert(G,H,I,D).
xexpr(A,B,C,D) :-
        co(B is A,C,D).
xexpr_list([],[],A,B) :-
        B=A.
xexpr_list([A|B],[C|D],E,F) :-
        xexpr(A,C,E,G),
        xexpr_list(B,D,G,F).
arith_operation(A+B,[A,B],[C,D],E,F,G) :-
        co('$add'(C,D,E),F,G).
arith_operation(A-B,[A,B],[C,D],E,F,G) :-
        co('$sub'(C,D,E),F,G).
arith_operation(A*B,[A,B],[C,D],E,F,G) :-
        co('$mul'(C,D,E),F,G).
arith_operation(A/B,[A,B],[C,D],E,F,G) :-
        co('$fdiv'(C,D,E),F,G).
arith_operation(A//B,[A,B],[C,D],E,F,G) :-
        co('$idiv'(C,D,E),F,G).
arith_operation(A mod B,[A,B],[C,D],E,F,G) :-
        co('$mod'(C,D,E),F,G).
arith_operation(A/\B,[A,B],[C,D],E,F,G) :-
        co('$and'(C,D,E),F,G).
arith_operation(A and B,[A,B],[C,D],E,F,G) :-
        co('$and'(C,D,E),F,G).
arith_operation(A\/B,[A,B],[C,D],E,F,G) :-
        co('$or'(C,D,E),F,G).
arith_operation(A or B,[A,B],[C,D],E,F,G) :-
        co('$or'(C,D,E),F,G).
arith_operation(A xor B,[A,B],[C,D],E,F,G) :-
        co('$xor'(C,D,E),F,G).
arith_operation(-A,[A],[B],C,D,E) :-
        co('$sub'(0,B,C),D,E).
arith_operation(\(A),[A],[B],C,D,E) :-
        co('$not'(B,C),D,E).
arith_operation(float(A),[A],[B],C,D,E) :-
        co('$if2f'(B,C),D,E).
arith_operation(integer(A),[A],[B],C,D,E) :-
        co('$if2i'(B,C),D,E).
arith_operation(A<<B,[A,B],[C,D],E,F,G) :- !,
        co('$sll'(C,D,E),F,G).
arith_operation(A>>B,[A,B],[C,D],E,F,G) :- !,
        co('$sra'(C,D,E),F,G).
arith_eval(A,A) :-
        var(A),
        !.
arith_eval(A,B) :-
        nonvar(A),
        !,
        functor(A,C,D),
        functor(E,C,D),
        eval_args(1,D,A,E),
        arith_one(E,B).
eval_args(A,B,C,D) :-
        A>B,
        !.
eval_args(A,B,C,D) :-
        A=<B,
        !,
        arg(A,C,E),
        arg(A,D,F),
        arith_eval(E,F),
        G is A+1,
        eval_args(G,B,C,D).
arith_one(A,B) :-
        arith_one_tab(A,B),
        !.
arith_one(A,A).
arith_one_tab([A],A).
arith_one_tab(float(A),A) :-
        float(A).
arith_one_tab(float(A),B) :-
        integer(A),
        B is float(A).
arith_one_tab(integer(A),B) :-
        float(A),
        B is integer(A).
arith_one_tab(integer(A),A) :-
        integer(A).
arith_one_tab(A+B,C) :-
        number(A),
        number(B),
        C is A+B.
arith_one_tab(A-B,C) :-
        number(A),
        number(B),
        C is A-B.
arith_one_tab(A*B,C) :-
        number(A),
        number(B),
        C is A*B.
arith_one_tab(A/B,C) :-
        number(A),
        number(B),
        C is A/B.
arith_one_tab(A//B,C) :-
        integer(A),
        integer(B),
        C is A//B.
arith_one_tab(A mod B,C) :-
        integer(A),
        integer(B),
        C is A mod B.
arith_one_tab(A/\B,C) :-
        integer(A),
        integer(B),
        C is A/\B.
arith_one_tab(A and B,C) :-
        integer(A),
        integer(B),
        C is A/\B.
arith_one_tab(A\/B,C) :-
        integer(A),
        integer(B),
        C is A\/B.
arith_one_tab(A or B,C) :-
        integer(A),
        integer(B),
        C is A\/B.
arith_one_tab(A xor B,C) :-
        integer(A),
        integer(B),
        xor(A,B,C).
arith_one_tab(-A,B) :-
        integer(A),
        B is-A.
arith_one_tab(\(A),B) :-
        integer(A),
        B is\(A).
arith_one_tab(A<<B,C) :-
        integer(A),
        integer(B),
        C is A<<B.
arith_one_tab(A>>B,C) :-
        integer(A),
        integer(B),
        C is A>>B.
xor(A,B,C) :-
        C is A/\ \(B)\/ (B/\ \(A)).
cut_p('$cut_deep'(A)).
cut_p('$cut_shallow'(A)).
transform_cut_ptrees([],[]).
transform_cut_ptrees([A|B],[C|D]) :-
        transform_cut_ptree(A,C),
        transform_cut_ptrees(B,D).
transform_cut_ptree(A,B) :-
        A=ptree(C,D,E,F),
        !,
        transform_cut_cls(D,G,H,I,J),
        K=ptree(C,G,E,L),
        transform_cut_ptrees(F,L),
        transform_2(J,H,K,B).
transform_cut_ptree(A,A) :-
        directive(A),
        !.
transform_2(false,A,B,B) :- !.
transform_2(true,A,B,C) :-
        B=ptree(D/E,F,(G:-H),I),
        gensym([36,99,117,116,95],D/E,J),
        K is E+1,
        dup_head(G,J,K,L,M),
        C=ptree(D/E,[(G:-'$cut_load'(L)',' M)],(G:-H),[N]),
        dup_head(G,J,K,A,O),
        replace_heads(F,P,J,K,A),
        N=ptree(J/K,P,(O:-H),I),
        ((   mode_option(G,Q,R,S,T) ->
            add_mode_option(G,O,true,true,yes)
        ;   true
        )).
replace_heads([],[],A,B,C).
replace_heads([A|B],[(C:-D)|E],F,G,H) :-
        split(A,I,D),
        dup_head(I,F,G,H,C),
        replace_heads(B,E,F,G,H).
dup_head(A,B,C,D,E) :-
        functor(A,F,G),
        functor(E,B,C),
        match_all(1,G,A,E),
        arg(C,E,D).
transform_cut_cls([],[],A,false,false).
transform_cut_cls([A|B],[(C:-D)|E],F,G,H) :-
        split(A,C,I),
        standard_conj(I,J),
        transform_cut_conj(J,D,true,F,K,L,true,M),
        transform_cut_cls(B,E,F,N,O),
        or(K,N,G),
        or(L,O,H).
transform_cut_disj(A,('$cut_load'(B)',' C),D,E,F,G) :-
        contains_if(A),
        !,
        transform_cut_disj(A,C,D,B,E,F,G).
transform_cut_disj(A,B,C,D,E,F) :-
        transform_cut_disj(A,B,C,G,D,E,F).
transform_cut_disj(fail,fail,A,B,false,false,C).
transform_cut_disj((A->B;C),(D;E),F,G,H,I,J) :-
        transform_cut_conj(A,D,K,F,L,M,J,N),
        insert_cut(N,G,K,O),
        transform_cut_conj(B,O,true,F,P,Q,N,R),
        transform_cut_disj(C,E,F,G,S,T,J),
        or(L,P,S,H),
        or(M,Q,T,I).
transform_cut_disj((A;B),(C;D),E,F,G,H,I) :-
        transform_cut_conj(A,C,true,E,J,K,I,L),
        transform_cut_disj(B,D,E,F,M,N,I),
        or(J,M,G),
        or(K,N,H).
transform_cut_conj(true,A,A,B,false,false,C,C).
transform_cut_conj((A ',' B),(A ',' C),D,E,F,G,H,I) :-
        test(A),
        !,
        transform_cut_conj(B,C,D,E,F,G,H,I).
transform_cut_conj((A ',' B),(C ',' D),E,F,G,H,I,J) :-
        disj_p(A),
        !,
        transform_cut_disj(A,C,F,K,L,false),
        transform_cut_conj(B,D,E,F,M,N,false,J),
        or(K,M,G),
        or(L,N,H).
transform_cut_conj((!',' A),B,C,D,true,true,E,F) :-
        insert_cut(E,D,B,G),
        transform_cut_conj(A,G,C,D,H,I,E,F).
transform_cut_conj((A ',' B),(A ',' C),D,E,F,G,H,I) :-
        \+disj_p(A),
        \+test(A),
        \+A=!,
        transform_cut_conj(B,C,D,E,F,G,false,I).
insert_cut(true,A,('$cut_shallow'(A)',' B),B).
insert_cut(false,A,('$cut_deep'(A)',' B),B).
contains_if((A->B;C)) :- !.
contains_if((A;B)) :-
        contains_if(B).
factor_ptrees(A,A) :-
        \+compile_option(factor),
        !.
factor_ptrees([],[]) :-
        compile_option(factor),
        !.
factor_ptrees([A|B],[A|C]) :-
        compile_option(factor),
        directive(A),
        !,
        factor_ptrees(B,C).
factor_ptrees([A|B],[C|D]) :-
        compile_option(factor),
        !,
        factor_dlist(A,E),
        get_factor_args(A,F),
        factor_args_ptree(F,E,C),
        factor_ptrees(B,D).
factor_dlist(ptree(A,B,C,D),ptree(A,B,C,E)) :-
        factor_ptrees(D,E).
factor_args_ptree([],A,A).
factor_args_ptree([A|B],ptree(C,D,E,F),ptree(C,G,E,H)) :-
        factor_arg_cls(C,A,D,G,E,I,[]),
        factor_args_ptrees(B,I,H,F).
factor_args_ptrees(A,[],B,B).
factor_args_ptrees(A,[B|C],[D|E],F) :-
        factor_args_ptree(A,B,D),
        factor_args_ptrees(A,C,E,F).
factor_arg_cls(A,B,C,D,E,F,G) :-
        check_arity(C,B),
        get_arg(C,B,H),
        solution_order(H,I),
        collect_info(A,I,J,K),
        cons(J),
        check_heuristic(K),
        !,
        transform(C,1,B,J,D,L),
        keysort(L,M),
        collect_ptrees(M,B,E,F,G).
factor_arg_cls(A,B,C,C,D,E,E).
solution_order(A,A).
check_heuristic(A) :-
        keysort(A,B),
        \+adjacent_nontrivial(B).
adjacent_nontrivial([A-B,C-D|E]) :-
        msg(A,C,F),
        compound(F).
adjacent_nontrivial([A|B]) :-
        adjacent_nontrivial(B).
get_factor_args(ptree(A/B,C,(D:-E),F),G) :-
        bagof(H,(range(1,H,B)',' test_arg(H,C)),G),
        !.
get_factor_args(A,[]).
test_arg(A,B) :-
        bagof(C-nop,D^ (a_head(B,D)',' arg(A,D,C)',' compound(C)),E),
        keysort(E,F),
        similar_args(F),
        !.
a_head(A,B) :-
        member(C,A),
        split(C,B,D).
similar_args([A-nop,B-nop|C]) :-
        similar(A,B),
        !.
similar_args([A|B]) :-
        similar_args(B).
similar(A,B) :-
        functor(A,C,D),
        functor(B,C,D).
check_arity([A|B],C) :-
        split(A,D,E),
        functor(D,F,G),
        C=<G.
get_arg(A,B,C) :-
        get_arg(A,B,C,1).
get_arg([],A,[],B).
get_arg([A|B],C,[D-E|F],E) :-
        head_arg(C,A,D),
        G is E+1,
        get_arg(B,C,F,G).
head_arg(A,B,C) :-
        (   B= (D:-E) ->
            arg(A,D,C)
        ;   arg(A,B,C)
        ).
collect_info(A,B,C,D) :-
        collect_msg(B,D),
        remove_single(D,E),
        list_clauses(E,A,F,[]),
        keysort(F,C).
collect_msg([],[]).
collect_msg([A-B|C],D) :-
        collect_msg(C,A,[B],D).
collect_msg([],A,B,[A-B]) :-
        compound(A),
        !.
collect_msg([],A,B,[]) :-
        \+compound(A),
        !.
collect_msg(A,B,C,D) :-
        \+compound(B),
        !,
        collect_msg(A,D).
collect_msg([A-B|C],D,E,F) :-
        compound(D),
        msg(A,D,G),
        ((   nonvar(G) ->
            collect_msg(C,G,[B|E],F)
        ;   F=[D-E|H],
            collect_msg(C,A,[B],H)
        )).
remove_single([],[]).
remove_single([A|B],C) :-
        A=D-[E],
        !,
        remove_single(B,C).
remove_single([A|B],[A|C]) :-
        \+A=D-[E],
        !,
        remove_single(B,C).
list_clauses([],A,B,C) :-
        C=B.
list_clauses([A-B|C],D,E,F) :-
        gensym([36,102,97,99,95],D,G),
        (varset(A,H),
        length(H,I)),
        expand_clauses(B,A,G,I,first,E,J),
        list_clauses(C,D,J,F).
expand_clauses([],A,B,C,D,E,F) :-
        F=E.
expand_clauses([A|B],C,D,E,F,G,H) :-
        copy_term(C,I),
        'C'(G,A-info(I,D,E,F),J),
        expand_clauses(B,C,D,E,notfirst,J,H).
transform(A,B,C,[],A,[]) :- !.
transform([A|B],C,D,[E-F|G],H,[I|J]) :-
        C=:=E,
        !,
        split(A,K,L),
        F=info(M,N,O,P),
        functor(K,Q,R),
        functor(S,Q,R),
        calc_darity(K,O,T),
        functor(U,N,T),
        functor(V,N,T),
        minimum(R,T,W),
        match_most(1,D,W,K,V),
        match_most(1,D,W,S,U),
        match_rest(D,R,K,S,U,V,M),
        I=N/T-info2(M,O,(V:-L)),
        ((   P=first ->
            H=[(S:-U)|X]
        ;   H=X
        )),
        Y is C+1,
        transform(B,Y,D,G,X,J).
transform([A|B],C,D,[E-F|G],[A|H],I) :-
        C<E,
        !,
        J is C+1,
        transform(B,J,D,[E-F|G],H,I).
transform([A|B],C,D,[E-F|G],[A|H],I) :-
        C>E,
        !,
        J is C+1,
        transform(B,J,D,G,H,I).
calc_darity(A,B,C) :-
        functor(A,D,E),
        F is E+B-1,
        maximum(F,E,C).
match_most(A,B,C,D,E) :-
        A>C,
        !.
match_most(A,B,C,D,E) :-
        A=\=B,
        A=<C,
        !,
        arg(A,D,F),
        arg(A,E,F),
        G is A+1,
        match_most(G,B,C,D,E).
match_most(A,B,C,D,E) :-
        A=:=B,
        A=<C,
        !,
        F is A+1,
        match_most(F,B,C,D,E).
match_all(A,B,C,D) :-
        A>B,
        !.
match_all(A,B,C,D) :-
        A=<B,
        !,
        arg(A,C,E),
        arg(A,D,E),
        F is A+1,
        match_all(F,B,C,D).
match_offset(A,B,C,D,E) :-
        A>B,
        !.
match_offset(A,B,C,D,E) :-
        A=<B,
        !,
        arg(A,C,F),
        arg(D,E,F),
        G is A+1,
        H is D+1,
        match_offset(G,B,C,H,E).
match_rest(A,B,C,D,E,F,G) :-
        A>B,
        !.
match_rest(A,B,C,D,E,F,G) :-
        A=<B,
        !,
        arg(A,D,G),
        arg(A,C,H),
        corresponding_vars(G,H,I,J),
        ((   cons(I) ->
            K is B+1,
            arg(A,F,L),
            J=[L|M],
            end_fill_args(M,F,K),
            arg(A,E,N),
            I=[N|O],
            end_fill_args(O,E,K)
        ;   true
        )).
end_fill_args([],A,B) :- !.
end_fill_args([A|B],C,D) :-
        arg(D,C,A),
        E is D+1,
        end_fill_args(B,C,E).
corresponding_vars(A,B,C,D) :-
        corr_vars(A,B,[],C,[],D).
corr_vars(A,B,C,D,E,F) :-
        nonvar(A),
        !,
        functor(A,G,H),
        functor(B,G,H),
        corr_args(1,H,A,B,C,D,E,F).
corr_vars(A,B,C,[A|C],D,[B|D]) :-
        var(A).
corr_args(A,B,C,D,E,E,F,F) :-
        A>B,
        !.
corr_args(A,B,C,D,E,F,G,H) :-
        A=<B,
        !,
        arg(A,C,I),
        arg(A,D,J),
        corr_vars(I,J,E,K,G,L),
        M is A+1,
        corr_args(M,B,C,D,K,F,L,H).
msg_vars(A,B) :-
        msg_vars(A,[],B).
msg_vars(A,B,C) :-
        nonvar(A),
        !,
        functor(A,D,E),
        msg_args(1,E,A,B,C).
msg_vars(A,B,[A|B]) :-
        var(A).
msg_args(A,B,C,D,D) :-
        A>B,
        !.
msg_args(A,B,C,D,E) :-
        A=<B,
        !,
        arg(A,C,F),
        msg_vars(F,D,G),
        H is A+1,
        msg_args(H,B,C,G,E).
collect_ptrees([],A,B,C,D) :-
        D=C.
collect_ptrees([A-B|C],D,E,F,G) :-
        B=info2(H,I,J),
        E= (K:-L),
        require(K,M),
        before(K,N),
        make_dformula((K:-M),A,H,D,I,(O:-P)),
        make_dformula((K:-N),A,H,D,I,(O:-Q)),
        flat_conj((P ',' Q),R),
        'C'(F,ptree(A,[J|S],(O:-R),[]),T),
        ((   mode_option(K,U,V,W,X) ->
            add_mode_option(dummy_mode(O,P,Q))
        ;   true
        )),
        collect_proc(C,A,Y,S),
        collect_ptrees(Y,D,E,T,G).
collect_proc([],A,[],[]).
collect_proc([A|B],C,[A|B],[]) :-
        A=D-info2(E,F,G),
        C\==D,
        !.
collect_proc([A|B],C,D,[E|F]) :-
        A=C-info2(G,H,E),
        collect_proc(B,C,D,F).
make_dformula((A:-B),C/D,E,F,G,(H:-I)) :-
        functor(A,J,K),
        functor(H,C,D),
        minimum(K,D,L),
        match_most(1,F,L,A,H),
        arg(F,A,M),
        msg_vars(E,N),
        ((   cons(N) ->
            N=[O|P],
            arg(F,H,O),
            Q is K+1,
            end_fill_args(P,H,Q)
        ;   true
        )),
        (   type_propagate(B,M,R) ->
            mode_propagate(N,R,I,B)
        ;   I=B
        ).
type_propagate(A,B,uninit) :-
        implies(A,uninit(B)),
        !.
type_propagate(A,B,var) :-
        implies(A,var(B)),
        !.
type_propagate(A,B,ground) :-
        implies(A,ground(B)),
        !.
type_propagate(A,B,rderef) :-
        implies(A,rderef(B)),
        !.
mode_propagate([],A,B,C) :- !,
        C=B.
mode_propagate([A|B],C,D,E) :-
        one_propagate(C,A,D,F),
        mode_propagate(B,C,F,E).
one_propagate(uninit,A,B,C) :-
        co(uninit(A),B,C),
        !.
one_propagate(var,A,B,C) :-
        co(var(A),B,C),
        !.
one_propagate(ground,A,B,C) :-
        co(ground(A),B,C),
        !.
one_propagate(rderef,A,B,C) :-
        co(rderef(A),B,C),
        !.
msg(A,B,C) :-
        nonvar(A),
        nonvar(B),
        !,
        ((   functor(A,D,E),
            functor(B,D,E) ->
            A=..[D|F],
            B=..[D|G],
            msg_args(F,G,H),
            C=..[D|H]
        ;   true
        )).
msg(A,B,A) :-
        A==B,
        !.
msg(A,B,C) :-
        \+A==B,
        !.
msg_args([],[],[]).
msg_args([A|B],[C|D],[E|F]) :-
        msg(A,C,E),
        msg_args(B,D,F).
ptrees_to_strees([],[]).
ptrees_to_strees([A|B],[C|D]) :-
        ptree_to_stree(A,C),
        ptrees_to_strees(B,D).
ptree_to_stree(ptree(A,B,C,D),stree(A,(E:-F),(E:-G),H,I,J,K)) :- !,
        standard_cls(B,C,E,H,F),
        copy_term(C,(E:-G)),
        ptrees_to_strees(D,I).
ptree_to_stree(A,A) :-
        directive(A),
        !.
standard_cls([],A,B,[],fail).
standard_cls([A|B],C,D,[E|F],(G;H)) :-
        expand_term(A,I),
        copy_term(I,J),
        standard_form(J,C,E,D,G),
        standard_cls(B,C,D,F,H).
standard_form(A,B,C) :-
        split(A,B,D),
        simplify(D,E),
        standard_conj(E,C).
standard_form(A,B,C,D,E) :-
        split(A,C,F),
        simplify(F,G),
        unr_head(C,B,D,E,H),
        standard_conj(G,H).
standard_conj(A,B) :-
        conj(A,B,true).
standard_disj(A,B) :-
        disj(A,B,fail).
conj((A ',' B),C,D) :- !,
        conj(A,C,E),
        conj(B,E,D).
conj(true,A,B) :- !,
        B=A.
conj(A,B,C) :-
        \+conj_p(A),
        inside_conj(A,B,C).
disj((A;B),C,D) :- !,
        disj(A,C,E),
        disj(B,E,D).
disj(fail,A,B) :- !,
        B=A.
disj(A,B,C) :-
        \+disj_p(A),
        inside_disj(A,B,C).
inside_disj(\+A,B,C) :-
        (!,
        simplify(\+A,D)),
        negation_as_failure_disj(D,B,C).
inside_disj((A->B),C,D) :-
        (!,
        conj(A,E,true),
        conj(B,F,true)),
        di((E->F),C,D).
inside_disj(A,B,C) :-
        (conj_p(A),
        !,
        conj(A,D,true)),
        di(D,B,C).
inside_disj(A,B,C) :-
        (\+conj_p(A),
        !,
        co(A,D,true)),
        di(D,B,C).
inside_conj(\+A,B,C) :-
        (!,
        simplify(\+A,D)),
        negation_as_failure_conj(D,B,C).
inside_conj((A->B),C,D) :-
        (!,
        conj(A,E,true),
        conj(B,F,true)),
        co((E->F;fail),C,D).
inside_conj(A,B,C) :-
        (disj_p(A),
        !,
        disj(A,D,fail)),
        co(D,B,C).
inside_conj(A,B,C) :-
        (\+disj_p(A),
        \+anyregs(A)),
        !,
        co(A,B,C).
inside_conj(A,B,C) :-
        (\+disj_p(A),
        anyregs(A)),
        !,
        unr_goal(A,B,C).
negation_as_failure_conj(\+A,B,C) :- !,
        conj(A,D,true),
        co((D->fail ',' true;true;fail),B,C).
negation_as_failure_conj(A,B,C) :-
        conj(A,B,C).
negation_as_failure_disj(\+A,B,C) :- !,
        conj(A,D,true),
        di(((D->fail ',' true;true;fail)',' true),B,C).
negation_as_failure_disj(A,B,C) :-
        disj(A,B,C).
unr_head(A,(B:-true),C,D,E) :- !,
        functor(A,F,G),
        downrange_list(G,1,H),
        match_unr(H,[],[],A,C,D,E).
unr_head(A,(B:-C),D,E,F) :-
        functor(A,G,H),
        split_nonvars(1,C,B,A,H,I,[],J,[],K,[]),
        reverse(J,L),
        reverse(K,M),
        append(I,L,M,N),
        match_unr(N,K,I,A,D,E,F).
match_unr(A,B,C,D,E,F,G) :-
        functor(D,H,I),
        functor(E,H,I),
        match_unr(A,B,C,D,E,J,true,K,true,L,G),
        reverse_conj(J,M),
        reverse_conj(K,N),
        append_conj(M,N,L,F).
split_nonvars(A,B,C,D,E,F,F,G,G,H,H) :-
        A>E,
        !.
split_nonvars(A,B,C,D,E,F,G,H,I,J,K) :-
        A=<E,
        (arg(A,C,L),
        implies(B,nonvar(L))),
        !,
        (J=[A|M],
        true),
        N is A+1,
        split_nonvars(N,B,C,D,E,F,G,H,I,M,K).
split_nonvars(A,B,C,D,E,F,G,H,I,J,K) :-
        A=<E,
        (arg(A,C,L),
        implies(B,unbound(L))),
        !,
        (F=[A|M],
        true),
        N is A+1,
        split_nonvars(N,B,C,D,E,M,G,H,I,J,K).
split_nonvars(A,B,C,D,E,F,G,H,I,J,K) :-
        A=<E,
        !,
        (H=[A|L],
        true),
        M is A+1,
        split_nonvars(M,B,C,D,E,F,G,L,I,J,K).
match_unr([],A,B,C,D,E,E,F,F,G,G) :- !.
match_unr([A|B],C,D,E,F,G,H,I,J,K,L) :-
        (arg(A,E,M),
        var(M)),
        (member(N,B),
        arg(N,E,O),
        M==O),
        !,
        arg(A,F,P),
        conj_unr(P=M,A,C,D,G,Q,I,R,K,S),
        match_unr(B,C,D,E,F,Q,H,R,J,S,L).
match_unr([A|B],C,D,E,F,G,H,I,J,K,L) :-
        (arg(A,E,M),
        var(M)),
        !,
        arg(A,F,M),
        match_unr(B,C,D,E,F,G,H,I,J,K,L).
match_unr([A|B],C,D,E,F,G,H,I,J,K,L) :-
        (arg(A,E,M),
        nonvar(M)),
        !,
        arg(A,F,N),
        conj_unr(N=M,A,C,D,G,O,I,P,K,Q),
        match_unr(B,C,D,E,F,O,H,P,J,Q,L).
conj_unr(A,B,C,D,E,F,G,G,H,H) :-
        member(B,C),
        !,
        E= (A ',' F),
        true.
conj_unr(A,B,C,D,E,E,F,F,G,H) :-
        member(B,D),
        !,
        G= (A ',' H),
        true.
conj_unr(A,B,C,D,E,E,F,G,H,H) :-
        F= (A ',' G),
        true.
unr_goal(A,B,C) :-
        unr_goal(A,D,B,E),
        co(D,E,C).
unr_goal(A=B,fail,C,D) :-
        (\+A=B,
        !),
        D=C.
unr_goal(A=B,A=B,C,D) :-
        (var(A),
        \+ \+A=B,
        !),
        D=C.
unr_goal(A=B,B=A,C,D) :-
        (var(B),
        \+ \+A=B,
        !),
        D=C.
unr_goal(A=B,A=B,C,D) :-
        ((nonvar(A),
        nonvar(B)),
        !),
        D=C.
unr_goal(A,B,C,D) :-
        \+unify_p(A),
        !,
        unr_str(A,B,C,D).
unr_sng(A,A,B,C) :-
        (single_word(A),
        !),
        C=B.
unr_sng(A,B,C,D) :-
        \+single_word(A),
        !,
        co(B=A,C,D).
single_word(A) :-
        var(A),
        !.
single_word(A) :-
        atomic(A),
        !.
unr_str(A,B,C,D) :-
        A=..[E|F],
        unr_args(F,G,C,D),
        B=..[E|G].
unr_args([],[],A,B) :-
        B=A.
unr_args([A|B],[C|D],E,F) :-
        unr_sng(A,C,E,G),
        unr_args(B,D,G,F).
re_unr_strees(A,B) :-
        compile_option(compile),
        !,
        re_unr_strees_2(A,B).
re_unr_strees(A,A) :-
        \+compile_option(compile),
        !.
re_unr_strees_2([],[]).
re_unr_strees_2([A|B],[C|D]) :-
        re_unr_stree(A,C),
        re_unr_strees_2(B,D).
re_unr_stree(stree(A,(B:-C),D,E,F,G,H),stree(A,(B:-I),D,E,J,G,H)) :-
        cons(E),
        non_trivial(D),
        !,
        re_unr_disj(E,B,C,I,D),
        re_unr_strees(F,J).
re_unr_stree(stree(A,B,C,D,E,F,G),stree(A,B,C,D,H,F,G)) :- !,
        re_unr_strees(E,H).
re_unr_stree(A,A) :-
        directive(A),
        !.
re_unr_disj([],A,fail,fail,B).
re_unr_disj([A|B],C,(D;E),(F;G),H) :-
        copy_term((A:-D),(I:-J)),
        unr_head(I,H,C,K,true),
        replace_start_conj(K,J,F),
        re_unr_disj(B,C,E,G,H).
non_trivial((A:-B)) :-
        \+B=true.
flatten_stree(stree(A,(B:-C),D,E,F,G,H),stree(A,(B:-I),(B:-J),E,K,G,H)) :- !,
        copy_term(D,(B:-J)),
        varset(B,L),
        require(B,M),
        before(B,N),
        ((   mode_option(B,O,P,Q,R) ->
            S=true
        ;   S=fail
        )),
        flatten_disj(A,C,I,M,N,L,[],G,S,K,T),
        flatten_strees(F,T).
flatten_stree(A,A) :-
        directive(A),
        !.
flatten_strees([],[]).
flatten_strees([A|B],[C|D]) :-
        flatten_stree(A,C),
        flatten_strees(B,D).
flatten_disj(A,(B;C),(D;E),F,G,H,I,J,K,L,M) :-
        disj_inside(B),
        !,
        flatten(A,B,D,F,G,H,N,I,J,K,L,O),
        flatten_disj(A,C,E,F,G,H,I,J,K,O,M).
flatten_disj(A,(B;C),(B;D),E,F,G,H,I,J,K,L) :-
        \+disj_inside(B),
        !,
        flatten_disj(A,C,D,E,F,G,H,I,J,K,L).
flatten_disj(A,fail,fail,B,C,D,E,F,G,H,I) :-
        I=H.
disj_inside((A ',' B)) :-
        disj_inside(A),
        !.
disj_inside((A ',' B)) :-
        disj_inside(B),
        !.
disj_inside((A;B)).
flatten(A,(B ',' C),(D ',' E),F,G,H,I,J,K,L,M,N) :-
        strong_disj_p(B),
        !,
        varset(B,O),
        unionv(O,H,P),
        split_formula2(H,B,F,G,Q),
        remove_vars(G,R),
        flatten(A,C,E,Q,R,P,S,J,K,L,M,T),
        unionv(O,S,I),
        dummy_proc(A,B,O,F,G,H,S,D,K,L,T,N).
flatten(A,(B ',' C),(B ',' D),E,F,G,H,I,J,K,L,M) :-
        \+strong_disj_p(B),
        !,
        varset(B,N),
        unionv(N,G,O),
        after(B,P),
        split_formula2(G,B,E,F,Q),
        step_formula(B,G,F,R),
        update_formula(P,G,R,S),
        flatten(A,C,D,Q,S,O,T,I,J,K,L,M),
        unionv(N,T,H).
flatten(A,true,true,B,C,D,E,E,F,G,H,I) :-
        I=H.
dummy_proc(A,B,C,D,E,F,G,H,I,J,[K|L],L) :-
        flatten_disj(A,B,M,D,E,F,G,I,J,N,[]),
        unionv(F,G,O),
        intersectv(C,O,P),
        gensym([36,102,108,97,95],A,Q),
        H=..[Q|P],
        functor(H,Q,R),
        flat_conj((D ',' E),S),
        trim_mode((H:-S),T),
        copy_term(stree(Q/R,(H:-M),T,[],N,U,V),K),
        ((   J=true ->
            add_mode_option(dummy_mode(H,D,E))
        ;   true
        )).
split_formula2(A,B,C,D,E) :-
        unionv_conj(C,D,F),
        split_formula(yes,A,B,F,G,H),
        intersectv_conj(H,C,E).
disj_exists((A ',' B)) :-
        (   disj_p(A) ->
            true
        ;   disj_exists(B)
        ).
segment_disj(A,B,C,D,E,F) :-
        D= (A:-G),
        varset(A,H),
        create_bodies(B,I,J,K,L,H,G,E,F),
        create_heads(J,A,H,K,L),
        standard_disj(I,C).
create_heads([],A,B,[],[]).
create_heads([A|B],C,D,[E|F],[G|H]) :-
        intersectv(E,G,I),
        diffv(I,D,J),
        unionv(E,D,K),
        intersectv(K,G,L),
        new_head(L,[36,98,95],C,J,A),
        create_heads(B,C,D,F,H).
new_head(A,B,C,D,E) :-
        cons(A),
        !,
        new_head(B,C,D,E).
new_head(A,B,C,D,E) :-
        nil(A),
        !,
        functor(C,F,G),
        gensym(B,F/G,E).
create_bodies(fail,fail,[],[],[],A,B,C,C) :- !.
create_bodies((A;B),(C;D),E,F,G,H,I,J,K) :-
        segment_test(A,L,M,H,I),
        ((   length_test_user(L,N,O),
            P=1,
            Q=2,
            O=<P,
            N=<Q ->
            flat_conj((M ',' L),C),
            J=R,
            E=S,
            F=T,
            G=U
        ;   flat_conj(L,V),
            varset(M,W),
            varset(V,X),
            C= (M ',' '$body'((Y:-V),X,Z)),
            J=[body((Y:-V),Z)|R],
            E=[Y|S],
            F=[W|T],
            G=[X|U]
        )),
        create_bodies(B,D,S,T,U,H,I,R,K).
st(A,B,C) :-
        varset(B,D),
        segment_test(A,E,F,D,C),
        wn(F),
        wn(E).
segment_test(A,B,C,D,E) :-
        F=true,
        B=G,
        H=I,
        J=K,
        segment_1(A,K,C,F,G,H,I,J,[],L,D,M,E,N).
segment_1(true,true,A,A,B,B,C,C,D,D,E,E,F,F) :- !.
segment_1(A,B,C,D,E,F,G,H,I,J,K,L,M,N) :-
        (next_goal(A,O,P),
        split_unify(O,Q,R)),
        (var(Q),
        atomic(R)),
        true,
        implies(M,nonvar(Q)),
        !,
        (C= ('$name_arity'(Q,R,0)',' S),
        true),
        (update_formula('$name_arity'(Q,R,0),M,T),
        true),
        segment_1(P,B,S,D,E,F,G,H,I,J,K,L,T,N).
segment_1(A,B,C,D,E,F,G,H,I,J,K,L,M,N) :-
        (next_goal(A,O,P),
        test(O)),
        \+standard_order(O),
        varset(O,Q),
        true,
        intersectv(Q,I,[]),
        true,
        subsetv(Q,K),
        true,
        bindset(O,M,[]),
        !,
        add_name_arity(O,C,R,M,S),
        (R= (O ',' T),
        true),
        (update_formula(O,S,U),
        true),
        segment_1(P,B,T,D,E,F,G,H,I,J,K,L,U,N).
segment_1(A,B,C,D,E,F,G,H,I,J,K,L,M,N) :-
        (next_goal(A,O,P),
        split_unify(O,Q,R)),
        (var(Q),
        compound(R)),
        true,
        implies(M,nonvar(Q)),
        true,
        varset(R,S),
        intersectv(S,K,[]),
        !,
        functor(R,T,U),
        (C= ('$name_arity'(Q,T,U)',' V),
        true),
        (V= (O ',' W),
        true),
        M=X,
        update_formula(O,K,X,Y),
        (unionv([Q],K,Z),
        unionv(S,Z,A1),
        true),
        segment_1(P,B,W,D,E,F,G,H,I,J,A1,L,Y,N).
segment_1(A,A,B,C,D,D,E,E,F,F,G,G,H,I) :-
        (next_goal(A,J,K),
        split_unify(J,L,M)),
        (var(L),
        compound(M)),
        true,
        implies(H,nonvar(L)),
        !,
        functor(M,N,O),
        (B= ('$name_arity'(L,N,O)',' C),
        true),
        update_formula('$name_arity'(L,N,O),H,I),
        true.
segment_1(A,B,C,D,E,F,G,H,I,J,K,L,M,N) :-
        (next_goal(A,O,P),
        split_unify(O,Q,R)),
        var(Q),
        true,
        implies(M,var(Q)),
        !,
        (E= (O ',' S),
        true),
        (includev(Q,I,T),
        true),
        segment_1(P,B,C,D,S,F,G,H,T,J,K,L,M,N).
segment_1(A,B,C,D,E,F,G,H,I,J,K,L,M,N) :-
        (next_goal(A,O,P),
        split_unify(O,Q,R)),
        var(Q),
        true,
        implies(M,uninit(any,Q)),
        !,
        (G= (O ',' S),
        true),
        (includev(Q,I,T),
        true),
        segment_1(P,B,C,D,E,F,S,H,T,J,K,L,M,N).
segment_1(A,A,B,B,C,C,D,D,E,E,F,F,G,G) :- !.
next_goal((A ',' B),A,B) :- !.
next_goal(A,A,true).
add_name_arity(A,B,C,D,E) :-
        split_unify(A,F,G),
        (var(F),
        nonvar(G)),
        true,
        implies(D,nonvar(F)),
        !,
        functor(G,H,I),
        (B= ('$name_arity'(F,H,I)',' C),
        true),
        update_formula('$name_arity'(F,H,I),D,E),
        true.
add_name_arity(A,B,B,C,C).
segment_all_disj(A,B,C,D,E,F) :-
        varset(B,G),
        unbound_set(C,H),
        segment_all_disj(A,B,G,H,D,I,[],E),
        sort(I,J),
        intersectv(J,G,F).
segment_all_disj(fail,A,B,C,fail,D,D,[]).
segment_all_disj((A;B),C,D,E,(F;G),H,I,J) :-
        segment_all_conj(A,K,L,E,H,M),
        varset(K,N),
        ((   length_test_user(L,O,P),
            P=<1,
            O=<2 ->
            F= (K ',' L),
            J=Q
        ;   varset(L,R),
            intersectv(N,R,S),
            diffv(S,D,T),
            new_head([36,115,95],C,T,U),
            F= (K ',' '$body'((U:-L),R,V)),
            J=[body((U:-L),V)|Q]
        )),
        segment_all_disj(B,C,D,E,G,M,I,Q).
segment_all_conj(true,true,true,A,B,C) :- !,
        C=B.
segment_all_conj((A ',' B),(A ',' C),D,E,F,G) :-
        A= (H=I),
        filter_vars([H,I],J),
        sort(J,K),
        disjointv(K,E),
        !,
        insert(K,F,L),
        segment_all_conj(B,C,D,E,L,G).
segment_all_conj((A ',' B),(A ',' C),D,E,F,G) :-
        test(A),
        !,
        segment_all_conj(B,C,D,E,F,G).
segment_all_conj((A ',' B),true,(A ',' B),C,D,E) :-
        (\+test(A),
        !),
        E=D.
selection_disj(A,B,C,D) :-
        copy_term(C,(A:-E)),
        varset(A,F),
        subsume(E,B,G),
        selection_3(G,A,[],F,E,D),
        !.
selection(A,B,C,D,E,F) :-
        simplify(A,G),
        selection_3(G,B,C,D,E,F),
        !.
selection_3(A,B,C,D,E,F) :-
        length_disj(A,G),
        G>1,
        find_testset(A,B,C,D,E,H,I),
        pick_testset(I,H,J),
        !,
        thin_testset(J,K),
        code_testset(K,B,C,D,E,A,F),
        !.
selection_3(A,B,C,D,E,A).
find_testset(A,B,C,D,E,F,G) :-
        unbound_set(E,H),
        pred_gather(A,B,C,D,H,E,1,F,[]),
        keysort(F,I),
        part_testset(I,G).
pred_gather((A;B),C,D,E,F,G,H,I,J) :- !,
        flat_conj(A,K),
        clause_gather(K,C,A,D,E,F,G,H,1,L,I,M),
        N is H+1,
        pred_gather(B,C,D,E,F,G,N,M,J).
pred_gather(A,B,C,D,E,F,G,H,I) :-
        flat_conj(A,J),
        clause_gather(J,B,A,C,D,E,F,G,1,K,H,I).
clause_gather(true,A,B,C,D,E,F,G,H,H,I,J) :-
        J=I.
clause_gather((A ',' B),C,D,E,F,G,H,I,J,K,L,M) :-
        (cut_p(A),
        !,
        J=K),
        M=L.
clause_gather((A ',' B),C,D,E,F,G,H,I,J,K,L,M) :-
        one_clause_gather(A,C,D,E,F,G,H,I,J,N,L,O),
        !,
        clause_gather(B,C,D,E,F,G,H,I,N,K,O,M).
clause_gather((A ',' B),C,D,E,F,G,H,I,J,K,L,M) :-
        N is J+1,
        clause_gather(B,C,D,E,F,G,H,I,N,K,L,M).
one_clause_gather(A,B,C,D,E,F,G,H,I,J,K,L) :-
        J is I+1,
        bagof(key(M,N)-val(A,O,H,I,P,Q),valid_testset(A,B,G,M,N,P,O,D,E,F),R),
        !,
        make_correct(A,C,R),
        difflist(R,K,L).
valid_testset(A,B,C,D,E,F,G,H,I,J) :-
        internal_testset(A,C,D,E,F,K),
        logical_simplify(K,G),
        relational_check(A,C,D),
        \+memberv(key(D,E),H),
        \+implies(C,G),
        survive_form(G,C),
        varset(A,L),
        subsetv(L,I),
        varset(E,M),
        disjointv(M,J).
internal_testset(A,B,C,D,E,F) :-
        bindbag(A,B,[]),
        testset(A,F,B,C,D,E).
internal_testset(A=B,C,equal,v(A,B),true,'$equal'(A,B)) :-
        implies(C,(atomic(A)',' atomic(B))),
        !.
internal_testset(A,B,C,D,E,F) :-
        \+unify_p(A),
        bindbag(A,B,[]),
        testset(A,F,B,C,D,E).
relational_check(A,B,C) :-
        \+relational_test(A,D,E),
        !.
relational_check(A,B,C) :-
        relational_test(A,D,E),
        relational_testset(C),
        !.
relational_check(A,B,C) :-
        relational_test(A,D,E),
        \+relational_testset(C),
        logical_simplify((integer(D)',' integer(E)),F),
        implies(B,F),
        !.
make_correct(A,B,[C-val(A,D,E,F,G,B)|H]) :- !,
        make_correct(A,B,H).
make_correct(A,B,[]).
part_testset(A,[B-[C|D]|E]) :-
        A=[B-C|F],
        !,
        one_testset(B,C,F,D,G),
        part_testset(G,E).
part_testset([],[]).
one_testset(A,B,[C-D|E],F,G) :-
        A==C,
        B==D,
        !,
        one_testset(A,D,E,F,G).
one_testset(A,B,[C-D|E],[D|F],G) :-
        A==C,
        B\==D,
        !,
        one_testset(A,D,E,F,G).
one_testset(A,B,[C-D|E],[],[C-D|E]) :-
        A\==C,
        !.
one_testset(A,B,[],[],[]).
pick_testset(A,B,C) :-
        first_test(B,D-E),
        rel_flag(D,F),
        pick_eq(none-[],0,A,C,G,F),
        G>0,
        !.
pick_eq(A,B,[C-D|E],F,G,H) :- !,
        (   rel_flag(C,I),
            I=H,
            goodness_testset(C,D,J),
            J>B ->
            pick_eq(C-D,J,E,F,G,H)
        ;   pick_eq(A,B,E,F,G,H)
        ).
pick_eq(A,B,[],A,B,C).
first_test(A,B) :-
        A=[C|D],
        C=E-val(F,G,H,I,J,K),
        first_test(D,H,I,C,B).
first_test([],A,B,C,C).
first_test([A|B],C,D,E,F) :-
        A=G-val(H,I,J,K,L,M),
        ((   J<C
        ;   J=:=C,
            K<D
        )),
        !,
        first_test(B,J,K,A,F).
first_test([A|B],C,D,E,F) :-
        first_test(B,C,D,E,F).
rel_flag(key(A,B),yes) :-
        relational_testset(A),
        !.
rel_flag(key(A,B),no) :-
        \+relational_testset(A),
        !.
thin_testset(A-B,A-C) :-
        show_tests(B,D),
        keysort(D,E),
        make_thin(E,C),
        !.
show_clnum([],[]).
show_clnum([val(A,B,C,D,E,F)|G],[C-val(A,B,C,D,E,F)|H]) :-
        show_clnum(G,H).
show_tests([],[]).
show_tests([val(A,B,C,D,E,F)|G],[[E|B]-val(A,B,C,D,E,F)|H]) :-
        show_tests(G,H).
make_thin([A|B],C) :-
        make_thin(A,B,C).
make_thin(A-B,[],[B]).
make_thin(A-B,[C-D|E],F) :-
        A==C,
        !,
        make_thin(C-D,E,F).
make_thin(A-B,[C-D|E],[B|F]) :-
        A\==C,
        !,
        make_thin(C-D,E,F).
code_testset(A-B,C,D,E,F,G,'$case'(H,I,J)) :-
        A=key(H,I),
        get_clause_nums(B,K,[]),
        sort(K,L),
        extract_else_disj(L,1,G,M,N),
        full_testset(H,I,B,O),
        ((   H=var ->
            P=G
        ;   P=M
        )),
        code_testset(O,C,[A|D],E,F,[],N,M,P,J).
code_testset([val(A,B,C,D,E,F)|G],H,I,J,K,L,M,N,O,('$test'(E,P,B,Q,R);S)) :-
        needset(B,J,T),
        bindset(B,K,Q),
        restore_block(T,L,P,U),
        save_block(Q,U,true),
        unionv(L,Q,V),
        merge_disj_list(M,C,N,F,W),
        subsume(B,W,X),
        else(B,O,Y),
        ((   fail ->
            R=X
        ;   unionv(T,J,Z),
            logical_subsume(B,K,A1),
            logical_simplify((B ',' A1),B1),
            selection(X,H,I,Z,B1,R)
        )),
        code_testset(G,H,I,J,K,V,M,N,Y,S),
        !.
code_testset([],A,B,C,D,E,F,G,H,'$else'(I,E,J)) :-
        restore_block(E,E,I,true),
        selection(H,A,B,C,D,J).
get_clause_nums([],A,B) :-
        B=A.
get_clause_nums([val(A,B,C,D,E,F)|G],H,I) :-
        'C'(H,C,J),
        get_clause_nums(G,J,I).
extract_else_disj([A|B],C,(D;E),(D;F),[C|G]) :-
        C<A,
        !,
        H is C+1,
        extract_else_disj([A|B],H,E,F,G).
extract_else_disj([A|B],A,(C;D),E,F) :- !,
        G is A+1,
        extract_else_disj(B,G,D,E,F).
extract_else_disj([A],A,B,fail,[]).
extract_else_disj([],A,B,B,C) :-
        number_disj(B,A,C).
number_disj(fail,A,[]) :- !.
number_disj((A;B),C,[C|D]) :- !,
        E is C+1,
        number_disj(B,E,D).
number_disj(A,B,[B]).
merge_disj_list(A,none,B,C,B) :- !.
merge_disj_list([A|B],C,(D;E),F,(D;G)) :-
        A<C,
        !,
        merge_disj_list(B,C,E,F,G).
merge_disj_list(A,B,C,D,(D;C)).
needset(A,B,C) :-
        varset(A,D),
        intersectv(B,D,C).
save_block([A|B],C,D) :-
        co(save(A),C,E),
        save_block(B,E,D).
save_block([],A,B) :-
        B=A.
restore_block([A|B],[C|D],E,F) :-
        A@<C,
        restore_block(B,[C|D],E,F).
restore_block([A|B],[C|D],E,F) :-
        A==C,
        co(restore(A),E,G),
        restore_block(B,D,G,F).
restore_block([A|B],[C|D],E,F) :-
        A@>C,
        restore_block([A|B],D,E,F).
restore_block(A,[],B,C) :-
        C=B.
restore_block([],A,B,C) :-
        C=B.
peephole(A,B,B,nopeep) :- !.
peephole(A,B,C,peep) :-
        \+compile_option(peep),
        !,
        D=B,
        inst_labl(A,D,C).
peephole(A,B,C,peep) :-
        compile_option(peep),
        !,
        xpeephole(A,B,C),
        true.
xpeephole(A,B,C) :-
        inst_labl(A,B,D),
        insert_error_jump(D,E),
        peep_simp(E,F),
        peep_closure(A,F,C),
        !.
peep_closure(A,B,C) :-
        peep_seq(A,D,B,E),
        peep_end_closure(A,D,E,C).
peep_end_closure(A,B,C,C) :-
        var(B),
        !.
peep_end_closure(A,B,C,D) :-
        peep_closure(A,C,D).
peep_seq(A,B,C,D) :-
        peep_uniq(B,C,E),
        peep_dead(B,E,F),
        peep_jump_closure(A,B,F,G),
        peep_inst(call,B,G,H),
        peep_jump_closure(A,B,H,I),
        peep_labl(B,I,J),
        synonym(B,J,K),
        peep_inst(call,B,K,D),
        !.
wc(A,A) :-
        write_code(A).
inst_labl(A,B,B) :-
        varset(B,C),
        inst_labl_list(C,A).
inst_labl_list([],A).
inst_labl_list([l(A,B)|C],A) :-
        gennum(B),
        inst_labl_list(C,A).
insert_error_jump(A,B) :-
        insert_error_jump(A,B,[]).
insert_error_jump([],A,B) :-
        B=A.
insert_error_jump([error_jump(A,B)|C],D,E) :- !,
        error_jump_moves(B,F,G,D,H),
        G=[],
        local_allocate(F),
        'C'(H,jump(A),I),
        insert_error_jump(C,I,E).
insert_error_jump([A|B],C,D) :-
        'C'(C,A,E),
        insert_error_jump(B,E,D).
error_jump_moves(A,B,C,D,E) :-
        error_jump_1(A,F,B,G,D,H),
        I=0,
        error_jump_2(F,I,G,C,H,E).
error_jump_1([],[],A,A,B,C) :-
        C=B.
error_jump_1([A|B],[C|D],[pref,A,C|E],F,G,H) :-
        'C'(G,move(A,C),I),
        error_jump_1(B,D,E,F,I,H).
error_jump_2([],A,B,B,C,D) :-
        D=C.
error_jump_2([A|B],C,[pref,A,r(C)|D],E,F,G) :-
        'C'(F,move(A,r(C)),H),
        I is C+1,
        error_jump_2(B,I,D,E,H,G).
peep_uniq(A,B,C) :-
        make_large_blocks(B,D),
        reverse(D,E),
        make_unique_array(E,F,0,G),
        ((   G>0 ->
            map_blocks(B,F,C),
            A=yes
        ;   B=C
        )).
make_unique_array([],A,B,B) :-
        seal(A).
make_unique_array([A-B|C],D,E,F) :-
        get(D,B,G),
        !,
        ((   var(G) ->
            G=A,
            H=E
        ;   H is E+1
        )),
        make_unique_array(C,D,H,F).
make_unique_array([A|B],C,D,E) :-
        make_unique_array(B,C,D,E).
map_blocks([],A,[]).
map_blocks([label(A)|B],C,D) :-
        first_block(B,E,F),
        fget(C,E,G),
        A\==G,
        !,
        D=[label(A),jump(G)|H],
        map_blocks(F,C,H).
map_blocks([A|B],C,D) :-
        branch(A),
        \+distant_branch(A),
        \+B=[label(E)|F],
        first_block(B,G,H),
        fget(C,G,I),
        !,
        D=[A,jump(I)|J],
        map_blocks(H,C,J).
map_blocks([A|B],C,[A|D]) :-
        map_blocks(B,C,D).
make_large_blocks([],[]).
make_large_blocks([label(A)|B],[A-C|D]) :-
        first_block(B,C),
        \+has_label(C),
        \+small_block(C),
        !,
        make_large_blocks(B,D).
make_large_blocks([A|B],C) :-
        make_large_blocks(B,C).
small_block([jump(A)]).
small_block([return]).
small_block([fail]).
has_label([label(A)|B]).
has_label([A|B]) :-
        has_label(B).
peep_jump_closure(A,B,C,D) :-
        peep_jump(A,E,C,F),
        peep_jump_end_closure(A,B,E,F,D).
peep_jump_end_closure(A,B,C,D,D) :-
        var(C),
        !.
peep_jump_end_closure(A,yes,B,C,D) :-
        peep_jump_closure(A,E,C,D).
peep_jump(A,B,C,D) :-
        make_block_array(C,E),
        non_empty_array(E),
        !,
        get_uniq_labels(C,F),
        rearr_jump(C,B,A,F,E,G),
        peep_choice(G,B,A,F,E,H),
        peep_dead(B,H,D).
peep_jump(A,B,B).
get_uniq_labels(A,B) :-
        get_label_bag(A,C,[]),
        filter_uniq(C,D),
        create_array(D,B).
get_label_bag([],A,B) :- !,
        B=A.
get_label_bag([A|B],C,D) :-
        branch(A,C,E),
        !,
        get_label_bag(B,E,D).
get_label_bag([A|B],C,D) :-
        get_label_bag(B,C,D).
get_label_set(A,B) :-
        get_label_bag(A,C,[]),
        sort(C,B).
peep_choice(A,B,C,D,E,F) :-
        rearr_choice(A,B,D,E,G,H),
        ((   G\==[] ->
            repl_choice(H,G,F,0,I),
            B=yes
        ;   H=F
        )).
rearr_choice([],A,B,C,[],[]).
rearr_choice([choice(1/A,B,C),fail|D],yes,E,F,G,[jump(C)|H]) :-
        fget(E,C,I),
        fget(F,C,J),
        J=[choice(K/L,M,N)|O],
        1<K,
        K=<L,
        !,
        ((   K=:=L ->
            G=[rep(C,P,P)|Q]
        ;   G=[rep(C,[choice(1/L,B,N)|P],P)|Q]
        )),
        rearr_choice(D,R,E,F,Q,H).
rearr_choice([A|B],C,D,E,F,[A|G]) :-
        rearr_choice(B,C,D,E,F,G).
repl_choice([],A,[],B,B).
repl_choice([label(A),B|C],D,[label(A)|E],F,G) :-
        member(rep(A,E,H),D),
        !,
        I is F+1,
        repl_choice(C,D,H,I,G).
repl_choice([A|B],C,[A|D],E,F) :-
        repl_choice(B,C,D,E,F).
rearr_jump([],A,B,C,D,[]).
rearr_jump([label(A),jump(B)|C],D,E,F,G,H) :- !,
        H=[label(A),jump(B)|I],
        rearr_jump(C,D,E,F,G,I).
rearr_jump([jump(A)|B],yes,C,D,E,F) :-
        \+B=[label(A)|G],
        fget(E,A,H),
        \+no_opt_block(H),
        first_block(H,I),
        ((   fget(D,A,J),
            \+last(I,jump(A))
        ;   short_block(I),
            \+last(I,jump(K))
        )),
        !,
        insert_block(I,C,F,L),
        rearr_jump(B,M,C,D,E,L).
rearr_jump([call(A)|B],yes,C,D,E,F) :-
        \+B=[return,label(A)|G],
        fget(E,A,H),
        first_block(H,I),
        ((   fget(D,A,J)
        ;   short_block(I)
        )),
        \+has_recursion(I,A),
        returns_or_fails(I,K),
        !,
        insert_block(K,C,F,L),
        rearr_jump(B,M,C,D,E,L).
rearr_jump([A|B],yes,C,D,E,F) :-
        branch(A,[G]),
        fget(E,G,H),
        merge_branch(A,H,I,F,J),
        !,
        inst_labl_list(I,C),
        rearr_jump(B,K,C,D,E,J).
rearr_jump([A|B],yes,C,D,E,F) :-
        map_branches(A,G,H,I),
        find_real_dests(G,I,yes,E),
        F=[H|J],
        rearr_jump(B,K,C,D,E,J).
rearr_jump([A|B],C,D,E,F,[A|G]) :-
        rearr_jump(B,C,D,E,F,G).
find_real_dests([],[],no,A).
find_real_dests([A|B],[C|D],E,F) :-
        fget(F,A,G),
        G=[H|I],
        ((   find_real_dest(H,I,F,C) ->
            find_real_dests(B,D,J,F)
        ;   C=A,
            find_real_dests(B,D,E,F)
        )).
find_real_dest(fail,A,B,fail).
find_real_dest(label(A),B,C,D) :-
        ((   B=[E|F],
            find_real_dest(E,F,C,D)
        ;   D=A
        )),
        !.
find_real_dest(jump(A),B,C,D) :-
        fget(C,A,E),
        E=[F|G],
        ((   find_real_dest(F,G,C,D)
        ;   D=A,
            H=F
        )),
        !.
merge_branch(test(A,B,C,D),[test(A,B,C,E)|F],[],G,H) :-
        'C'(G,test(A,B,C,E),H).
merge_branch(test(ne,A,B,C),[switch(D,B,fail,E,F)|G],[H],I,J) :-
        ('C'(I,switch(D,B,H,E,F),K),
        'C'(K,label(H),J)),
        tag(var,A).
merge_branch(choice(A/B,C,D),[jump(E)|F],[],G,H) :-
        'C'(G,choice(A/B,C,E),H).
merge_branch(jump(A),[test(B,C,D,E),label(F)|G],[],H,I) :-
        'C'(H,test(B,C,D,E),J),
        'C'(J,jump(F),I).
merge_branch(jump(A),[switch(B,C,D,E,F)|G],[],H,I) :-
        'C'(H,switch(B,C,D,E,F),I).
merge_branch(jump(A),[deref(B,C),test(D,E,C,F),label(G)|H],[],I,J) :-
        'C'(I,deref(B,C),K),
        'C'(K,test(D,E,C,F),L),
        'C'(L,jump(G),J).
merge_branch(jump(A),[deref(B,C),switch(D,C,E,F,G)|H],[],I,J) :-
        'C'(I,deref(B,C),K),
        'C'(K,switch(D,C,E,F,G),J).
merge_branch(jump(A),[jump(B,C,D,E,F),label(G)|H],[],I,J) :-
        'C'(I,jump(B,C,D,E,F),K),
        'C'(K,jump(G),J).
has_recursion([call(A)|B],A) :- !.
has_recursion([A|B],C) :-
        has_recursion(B,C).
no_opt_block([pragma(push(cons))|A]).
no_opt_block([pragma(push(structure(A)))|B]).
no_opt_block([unify_atomic(A,B,fail)|C]).
make_block_array(A,B) :-
        make_blocks(A,C),
        create_array(C,B).
make_blocks([],[]).
make_blocks([label(A)|B],[A-B|C]) :- !,
        make_blocks(B,C).
make_blocks([procedure(A)|B],[A-B|C]) :- !,
        make_blocks(B,C).
make_blocks([A|B],C) :-
        make_blocks(B,C).
basic_block(A,A) :-
        A=[label(B)|C].
basic_block([A|B],C) :-
        basic_block(B,C).
first_block(A,B) :-
        first_block(A,B,C).
first_block([A],[A],[]) :- !.
first_block([A|B],[A|C],D) :-
        \+end_block(A),
        !,
        first_block(B,C,D).
first_block([A|B],[A],B) :-
        end_block(A),
        !.
end_block(A) :-
        distant_branch(A).
split_block([A],[],A) :- !.
split_block([A|B],[A|C],D) :-
        split_block(B,C,D).
insert_block(A,B,C,D) :-
        get_labels(A,E,[]),
        assoc_labels(E,F),
        inst_labl_list(F,B),
        replace_labels(A,E,F,C,D).
get_labels([],A,B) :- !,
        B=A.
get_labels([label(A)|B],C,D) :- !,
        'C'(C,A,E),
        get_labels(B,E,D).
get_labels([A|B],C,D) :-
        get_labels(B,C,D).
assoc_labels([],[]) :- !.
assoc_labels([A|B],[C|D]) :-
        assoc_labels(B,D).
replace_labels([],A,B,C,D) :- !,
        D=C.
replace_labels([A|B],C,D,E,F) :-
        replace_labels_one(A,C,D,E,G),
        replace_labels(B,C,D,G,F).
replace_labels_one(label(A),B,C,[label(D)|E],E) :-
        memberv2(A,B,D,C),
        !.
replace_labels_one(A,B,C,[D|E],E) :-
        map_branches(A,F,D,G),
        !,
        map_terms(B,C,F,G).
replace_labels_one(A,B,C,[A|D],D).
returns_or_fails(A,B) :-
        returns_or_fails(A,B,[]).
returns_or_fails([fail],A,B) :- !,
        'C'(A,fail,B).
returns_or_fails([return],A,B) :- !,
        B=A.
returns_or_fails([call(A)|B],C,D) :- !,
        'C'(C,call(A),E),
        returns_or_fails(B,E,D).
returns_or_fails([A|B],C,D) :-
        \+branch(A),
        !,
        'C'(C,A,E),
        returns_or_fails(B,E,D).
returns_or_fails([A|B],C,D) :-
        (pure_branch(A,E),
        all_fails(E)),
        !,
        'C'(C,A,F),
        returns_or_fails(B,F,D).
short_block(A) :-
        B=6,
        shorter_than(A,B).
peep_dead(A,B,C) :-
        gather_closure(B,D),
        peep_dead(B,A,D,C).
peep_dead([],A,B,[]).
peep_dead([A|B],C,D,[A|E]) :-
        distant_branch(A),
        !,
        to_next_label(B,C,D,F),
        peep_dead(F,C,D,E).
peep_dead([A|B],C,D,[A|E]) :-
        peep_dead(B,C,D,E).
gather_closure(A,B) :-
        gather_closure(A,[],B).
gather_closure(A,B,C) :-
        gather_labels(A,B,D),
        sort(D,E),
        gather_end_closure(A,B,E,C).
gather_end_closure(A,B,C,D) :-
        B=C,
        !,
        D=C.
gather_end_closure(A,B,C,D) :-
        gather_closure(A,C,D).
gather_labels([],A,A).
gather_labels([A|B],C,D) :-
        branch(A,E,C),
        !,
        next_code(A,B,F,E),
        gather_labels(F,E,D).
gather_labels([label(A)|B],C,D) :-
        member(A,C),
        !,
        gather_labels(B,C,D).
gather_labels([A|B],C,D) :-
        gather_labels(B,C,D).
next_code(A,B,C,D) :-
        distant_branch(A),
        !,
        to_next_label(B,E,D,C).
next_code(A,B,B,C).
to_next_label([],A,B,[]).
to_next_label([A|B],C,D,E) :-
        (   A=label(F),
            member(F,D) ->
            E=[A|B]
        ;   C=yes,
            to_next_label(B,G,D,E)
        ).
peep_labl(A,B,C) :-
        branch_dest_set(B,D),
        list_to_key(D,E),
        create_array(E,F),
        remove_label_inst(B,A,F,C).
remove_label_inst([],A,B,[]).
remove_label_inst([A|B],C,D,E) :-
        ((   A=label(F),
            \+fget(D,F,G) ->
            E=H,
            C=yes
        ;   E=[A|H]
        )),
        remove_label_inst(B,C,D,H).
branch_dest_set(A,B) :-
        branch_dest_bag(A,C),
        sort(C,B).
branch_dest_bag([],[]).
branch_dest_bag([A|B],C) :-
        (   branch(A,C,D) ->
            branch_dest_bag(B,D)
        ;   branch_dest_bag(B,C)
        ).
peep_inst(A,B,C,D) :-
        make_block_array(C,E),
        peep_inst(C,B,E,A,D,[]).
peep_simp([],[]).
peep_simp([A|B],C) :-
        peep_simp(A,B,C).
peep_simp(move(A,A),B,C) :- !,
        peep_simp(B,C).
peep_simp(nop,A,B) :- !,
        peep_simp(A,B).
peep_simp(A,B,[A|C]) :-
        peep_simp(B,C).
peep_inst([],A,B,C,D,E) :-
        E=D.
peep_inst([choice(1/A,B,C)|D],yes,E,F,G,H) :-
        success_to_cut(D,E),
        !,
        peep_inst(D,I,E,F,G,H).
peep_inst([choice(A/B,C,D)|E],yes,F,G,H,I) :-
        (1<A,
        A<B),
        success_to_cut(E,F),
        !,
        peep_inst([choice(B/B,C,fail)|E],J,F,G,H,I).
peep_inst([call(A)|B],yes,C,call,D,E) :-
        rearr_dealloc(B,A,F),
        !,
        peep_inst(F,G,C,call,D,E).
peep_inst([jump(A)|B],yes,C,D,E,F) :-
        (lbl(A),
        contains_label(B,A)),
        !,
        peep_inst(B,G,C,D,E,F).
peep_inst([A,B,C|D],yes,E,call,F,G) :-
        cpeep3(A,B,C,H,D),
        !,
        peep_inst(H,I,E,call,F,G).
peep_inst([A,B,C,D|E],yes,F,G,H,I) :-
        peep3r(B,C,D,J,E),
        !,
        peep_inst([A|J],K,F,G,H,I).
peep_inst([A,B,C|D],yes,E,F,G,H) :-
        peep3r(A,B,C,I,D),
        !,
        peep_inst(I,J,E,F,G,H).
peep_inst([A,B,C|D],yes,E,F,G,H) :-
        peep3(A,B,C,I,D),
        !,
        peep_inst(I,J,E,F,G,H).
peep_inst([A,B,C|D],yes,E,F,G,H) :-
        peep2r(B,C,I,D),
        !,
        peep_inst([A|I],J,E,F,G,H).
peep_inst([A,B|C],yes,D,E,F,G) :-
        peep2r(A,B,H,C),
        !,
        peep_inst(H,I,D,E,F,G).
peep_inst([A,B|C],yes,D,E,F,G) :-
        peep2(A,B,H,C),
        !,
        peep_inst(H,I,D,E,F,G).
peep_inst([A,B|C],yes,D,E,F,G) :-
        peep1r(B,F,H),
        !,
        peep_inst([A|C],I,D,E,H,G).
peep_inst([A|B],yes,C,D,E,F) :-
        peep1r(A,E,G),
        !,
        peep_inst(B,H,C,D,G,F).
peep_inst([A|B],yes,C,D,E,F) :-
        peep1(A,E,G),
        !,
        peep_inst(B,H,C,D,G,F).
peep_inst([A|B],C,D,E,F,G) :-
        'C'(F,A,H),
        peep_inst(B,C,D,E,H,G).
contains_label([label(A)|B],A) :- !.
contains_label([label(A)|B],C) :-
        contains_label(B,C).
contains_label([pragma(A)|B],C) :-
        contains_label(B,C).
rearr_dealloc([deallocate(A)|B],C,[deallocate(A)|D]) :- !,
        rearr_dealloc(B,C,D).
rearr_dealloc([return|A],B,[jump(B)|A]).
cpeep3(call(A),label(B),return,C,D) :-
        'C'(C,jump(A),E),
        'C'(E,label(B),F),
        'C'(F,return,D).
peep1r(test(A,B,C,D),E,F) :-
        (get_tag(C,G),
        eq_ne(A,H),
        tmatch(H,B,G)),
        F=E.
peep1r(nop,A,B) :-
        B=A.
peep1r(cut(r(b)),A,B) :-
        B=A.
peep1r(move(A,A),B,C) :-
        C=B.
peep1r(unify(A,A,B,C,D),E,F) :-
        F=E.
peep1r(equal(A,A,B),C,D) :-
        D=C.
peep1r(pad(0),A,B) :-
        B=A.
peep1r(jump(A,ne,B,B,C),D,E) :-
        E=D.
peep1r(move(A,r(void)),B,C) :-
        C=B.
peep1r(deref(A,r(void)),B,C) :-
        C=B.
peep1(test(A,B,C,D),E,F) :-
        (get_tag(C,G),
        tmatch(A,B,G)),
        'C'(E,jump(D),F).
peep1(move(A,B),C,D) :-
        A\==B,
        (s_oper(A,E,F),
        s_oper(B,G,F),
        nonvar(F)),
        'C'(C,move(E,G),D).
peep1(equal(A,B,C),D,E) :-
        (s_oper(A,F,G),
        s_oper(B,H,G),
        nonvar(G)),
        'C'(D,equal(F,H,C),E).
peep1(unify(A,B,C,D,E),F,G) :-
        (s_oper(A,H,I),
        s_oper(B,J,I),
        nonvar(I)),
        'C'(F,unify(H,J,C,D,E),G).
peep1(jump(fail),A,B) :-
        'C'(A,fail,B).
peep1(switch(A,B,fail,fail,fail),C,D) :-
        'C'(C,fail,D).
peep1(switch(A,B,C,C,C),D,E) :-
        C\==fail,
        'C'(D,jump(C),E).
peep1(switch(A,B,fail,C,C),D,E) :-
        ('C'(D,test(ne,F,B,C),G),
        'C'(G,fail,E)),
        tag(var,F).
peep1(switch(A,B,C,fail,fail),D,E) :-
        ('C'(D,test(eq,F,B,C),G),
        'C'(G,fail,E)),
        tag(var,F).
peep1(switch(A,B,fail,C,fail),D,E) :-
        'C'(D,test(eq,A,B,C),F),
        'C'(F,fail,E).
peep1(switch(A,B,C,fail,C),D,E) :-
        'C'(D,test(ne,A,B,C),F),
        'C'(F,fail,E).
peep1(jump(A,eq,B,B,fail),C,D) :-
        'C'(C,fail,D).
peep1(add(ti,tint^A,tint^B,C),D,E) :-
        F is A+B,
        'C'(D,move(tint^F,C),E).
peep1(sub(ti,tint^A,tint^B,C),D,E) :-
        F is A-B,
        'C'(D,move(tint^F,C),E).
peep1(mul(ti,tint^A,tint^B,C),D,E) :-
        F is A*B,
        'C'(D,move(tint^F,C),E).
peep1(div(ti,tint^A,tint^B,C),D,E) :-
        F is A//B,
        'C'(D,move(tint^F,C),E).
peep1(and(ti,tint^A,tint^B,C),D,E) :-
        F is A/\B,
        'C'(D,move(tint^F,C),E).
peep1(or(ti,tint^A,tint^B,C),D,E) :-
        F is A\/B,
        'C'(D,move(tint^F,C),E).
peep1(xor(ti,tint^A,tint^B,C),D,E) :-
        xor(A,B,F),
        'C'(D,move(tint^F,C),E).
peep1(not(ti,tint^A,B),C,D) :-
        E is\(A),
        'C'(C,move(tint^E,B),D).
peep1(sll(ti,tint^A,tint^B,C),D,E) :-
        F is A<<B,
        'C'(D,move(tint^F,C),E).
peep1(sra(ti,tint^A,tint^B,C),D,E) :-
        F is A>>B,
        'C'(D,move(tint^F,C),E).
peep1(add(nt,A,B,C),D,E) :-
        (integer(A),
        integer(B),
        F is A+B),
        'C'(D,move(F,C),E).
peep1(sub(nt,A,B,C),D,E) :-
        (integer(A),
        integer(B),
        F is A-B),
        'C'(D,move(F,C),E).
peep1(and(nt,A,B,C),D,E) :-
        (integer(A),
        integer(B),
        F is A/\B),
        'C'(D,move(F,C),E).
peep1(or(nt,A,B,C),D,E) :-
        (integer(A),
        integer(B),
        F is A\/B),
        'C'(D,move(F,C),E).
peep1(xor(nt,A,B,C),D,E) :-
        (integer(A),
        integer(B),
        xor(A,B,F)),
        'C'(D,move(F,C),E).
peep1(sll(nt,A,B,C),D,E) :-
        (integer(A),
        integer(B),
        F is A<<B),
        'C'(D,move(F,C),E).
peep1(sra(nt,A,B,C),D,E) :-
        (integer(A),
        integer(B),
        F is A>>B),
        'C'(D,move(F,C),E).
peep2r(add(ti,A,B,C),test(ne,D,C,E),F,G) :-
        'C'(F,add(ti,A,B,C),G),
        tag(integer,D).
peep2r(sub(ti,A,B,C),test(ne,D,C,E),F,G) :-
        'C'(F,sub(ti,A,B,C),G),
        tag(integer,D).
peep2r(div(ti,A,B,C),test(ne,D,C,E),F,G) :-
        'C'(F,div(ti,A,B,C),G),
        tag(integer,D).
peep2r(mul(ti,A,B,C),test(ne,D,C,E),F,G) :-
        'C'(F,mul(ti,A,B,C),G),
        tag(integer,D).
peep2r(pragma(A),pragma(A),B,C) :-
        'C'(B,pragma(A),C).
peep2r(pragma(tag(A,B)),deref(C,D),E,F) :-
        (\+ind(C),
        \+ind(D)),
        'C'(E,deref(C,D),F).
peep2r(allocate(A),deallocate(A),B,C) :-
        C=B.
peep2r(jump(nt,A,B,C,D),label(D),E,F) :-
        'C'(E,label(D),F).
peep2r(A,B,C,D) :-
        (distant_branch(A),
        \+B=label(E)),
        'C'(C,A,D).
peep2r(label(A),label(A),B,C) :-
        'C'(B,label(A),C).
peep2r(move(A,B),move(B,A),C,D) :-
        \+is_in(B,A),
        'C'(C,move(A,B),D).
peep2r(move(A,B),move(C,B),D,E) :-
        \+is_in(B,C),
        'C'(D,move(C,B),E).
peep2r(move(A,B),move(A,B),C,D) :-
        \+is_in(B,A),
        'C'(C,move(A,B),D).
peep2r(return,return,A,B) :-
        'C'(A,return,B).
peep2r(move(A,B),jump(C/D),E,F) :-
        (reg(B,G),
        G>=D+0),
        (functor(H,C,D),
        \+survive(H)),
        'C'(E,jump(C/D),F).
peep2r(move(A,B),call(C/D),E,F) :-
        (reg(B,G),
        G>=D+0),
        (functor(H,C,D),
        \+survive(H)),
        'C'(E,call(C/D),F).
peep2r(A,fail,B,C) :-
        (local_instr(A),
        \+A=cut(D)),
        'C'(B,fail,C).
peep2r(A,fail,B,C) :-
        (pure_branch(A,D),
        all_fails(D)),
        'C'(B,fail,C).
peep2r(pragma(A),fail,B,C) :-
        'C'(B,fail,C).
peep2r(fail,fail,A,B) :-
        'C'(A,fail,B).
peep2r(fail,A,B,C) :-
        \+A=label(D),
        'C'(B,fail,C).
peep2r(pair(A,B),C,D,E) :-
        (\+C=pair(F,G),
        \+C=label(H)),
        'C'(D,pair(A,B),E).
peep2r(choice(1/A,B,C),cut(D),E,F) :-
        'C'(E,cut(D),F).
peep2r(choice(A/B,C,D),fail,E,F) :-
        'C'(E,jump(D),F),
        A>1,
        A<B.
peep2r(test(ne,A,B,C),equal(B,A^D,C),E,F) :-
        tag(atom,A),
        'C'(E,equal(B,A^D,C),F).
peep2r(test(A,B,C,D),label(D),E,F) :-
        'C'(E,label(D),F).
peep2r(equal(A,B,C),label(C),D,E) :-
        'C'(D,label(C),E).
peep2r(pad(A),pad(B),C,D) :-
        'C'(C,pad(E),D),
        E is A+B.
peep2r(test(eq,A,B,C),switch(D,B,E,F,G),H,I) :-
        tag(var,A),
        'C'(H,switch(D,B,C,F,G),I).
peep2r(test(eq,A,B,C),switch(A,B,D,E,F),G,H) :-
        'C'(G,switch(A,B,D,C,F),H).
peep2r(test(eq,A,B,C),switch(D,B,E,F,C),G,H) :-
        (tag(var,I),
        A\==I,
        A\==D),
        'C'(G,switch(D,B,E,F,C),H).
peep2r(test(A,B,C,D),label(D),E,F) :-
        'C'(E,label(D),F),
        D\==fail.
peep2r(test(A,B,C,D),test(A,B,C,E),F,G) :-
        'C'(F,test(A,B,C,D),G).
peep2r(pragma(tag(A,B)),move(C,r(void)),D,E) :-
        is_in(A,C),
        E=D.
peep2r(pragma(tag(A,B)),deref(C,r(void)),D,E) :-
        is_in(A,C),
        E=D.
peep2r(move(A,B),deref(B,B),C,D) :-
        (reg(B),
        ((   integer(A)
        ;   A=E^F,
            tag(var,G),
            E\==G
        ))),
        'C'(C,move(A,B),D).
integer_jump(A,B,C,D,E) :-
        get_labels(B,C,F,G),
        ((   F==G ->
            'C'(D,jump(F),E)
        ;   always_tag(positive,H),
            'C'(D,switch(A,[H-F],G),E)
        )).
get_labels([],A,A,A).
get_labels([A-B|C],D,B,B) :-
        tag_always(integer,A).
get_labels([A-B|C],D,B,E) :-
        tag_always(positive,A),
        tag_always(negative,F),
        get_int_label(C,D,E,F).
get_labels([A-B|C],D,E,B) :-
        tag_always(negative,A),
        tag_always(positive,F),
        get_int_label(C,D,E,F).
get_int_label([],A,A,B).
get_int_label([A-B|C],D,B,A).
get_int_label([A|B],C,D,E) :-
        get_int_label(B,C,D,E).
peep2(add(tf,A,B,C),test(ne,D,C,E),F,G) :-
        ('C'(F,add(tf,A,B,C),H),
        'C'(H,jump(E),G)),
        tag(integer,D).
peep2(sub(tf,A,B,C),test(ne,D,C,E),F,G) :-
        ('C'(F,sub(tf,A,B,C),H),
        'C'(H,jump(E),G)),
        tag(integer,D).
peep2(div(tf,A,B,C),test(ne,D,C,E),F,G) :-
        ('C'(F,div(tf,A,B,C),H),
        'C'(H,jump(E),G)),
        tag(integer,D).
peep2(mul(tf,A,B,C),test(ne,D,C,E),F,G) :-
        ('C'(F,mul(tf,A,B,C),H),
        'C'(H,jump(E),G)),
        tag(integer,D).
peep2(test(A,B,C,fail),jump(D),E,F) :-
        lbl(D),
        ('C'(E,test(G,B,C,D),H),
        'C'(H,fail,F)),
        eq_ne(A,G).
peep2(move(A,B),move(B,C),D,E) :-
        (perm(B),
        reg(C)),
        'C'(D,move(A,C),F),
        'C'(F,move(C,B),E).
peep2(deref(A,B),move(B,C),D,E) :-
        (perm(B),
        reg(C)),
        'C'(D,deref(A,C),F),
        'C'(F,move(C,B),E).
peep2(deref(A,B),deref(B,C),D,E) :-
        'C'(D,deref(A,B),F),
        'C'(F,move(B,C),E).
peep2(move(A,B),move(A,C),D,E) :-
        (reg(C),
        perm(B),
        \+reg(A),
        \+is_in(B,A)),
        'C'(D,move(A,C),F),
        'C'(F,move(C,B),E).
peep2(move(A,B),move(A,C),D,E) :-
        (reg(C),
        ind(B),
        \+reg(A),
        \+is_in(C,B)),
        'C'(D,move(A,C),F),
        'C'(F,move(C,B),E).
peep2(move(A,B),move(B,C),D,E) :-
        (reg(A),
        \+reg(C),
        ind(B)),
        'C'(D,move(A,B),F),
        'C'(F,move(A,C),E).
peep2(jump(A,B,C,D,fail),jump(E),F,G) :-
        (cond(B,H),
        lbl(E)),
        'C'(F,jump(A,H,C,D,E),I),
        'C'(I,fail,G).
peep2(switch(A,B,fail,C,C),label(C),D,E) :-
        ('C'(D,test(eq,F,B,fail),G),
        'C'(G,label(C),E)),
        tag(var,F).
peep2(switch(A,B,C,fail,fail),label(C),D,E) :-
        ('C'(D,test(ne,F,B,fail),G),
        'C'(G,label(C),E)),
        tag(var,F).
peep2(switch(A,B,fail,C,fail),label(C),D,E) :-
        'C'(D,test(ne,A,B,fail),F),
        'C'(F,label(C),E).
peep2(switch(A,B,C,fail,C),label(C),D,E) :-
        'C'(D,test(eq,A,B,fail),F),
        'C'(F,label(C),E).
peep2(switch(A,B,C,D,C),label(C),E,F) :-
        'C'(E,test(eq,A,B,D),G),
        'C'(G,label(C),F).
peep2(switch(A,B,C,D,C),label(D),E,F) :-
        'C'(E,test(ne,A,B,C),G),
        'C'(G,label(D),F).
peep2(switch(A,B,C,D,D),label(C),E,F) :-
        ('C'(E,test(ne,G,B,D),H),
        'C'(H,label(C),F)),
        tag(var,G).
peep2(switch(A,B,C,D,D),label(D),E,F) :-
        ('C'(E,test(eq,G,B,C),H),
        'C'(H,label(D),F)),
        tag(var,G).
peep2(A,pad(B),C,D) :-
        ('C'(C,pad(B),E),
        'C'(E,F,D)),
        inc_reg(A,r(h),B,F).
peep2(jump(A,B,C,D,E),test(F,G,H,I),J,K) :-
        ((   H=C
        ;   H=D
        )),
        (tag_ftest(G,L),
        ftest(F,A,L,I,M)),
        'C'(J,jump(A,B,C,D,E),N),
        'C'(N,M,K).
peep3r(A,label(B),A,C,D) :-
        distant_branch(A),
        'C'(C,label(B),E),
        'C'(E,A,D).
peep3r(jump(A,B,C,D,E),jump(F),label(E),G,H) :-
        (cond(B,I),
        lbl(F)),
        'C'(G,jump(A,I,C,D,F),J),
        'C'(J,label(E),H).
peep3r(jump(A,B,C,D,E),fail,label(E),F,G) :-
        cond(B,H),
        'C'(F,jump(A,H,C,D,fail),I),
        'C'(I,label(E),G).
peep3r(test(A,B,C,D),E,test(A,B,C,F),G,H) :-
        (no_mod(E,C),
        \+E=label(I)),
        'C'(G,test(A,B,C,D),J),
        'C'(J,E,H).
peep3r(test(A,B,C,D),fail,label(D),E,F) :-
        eq_ne(A,G),
        'C'(E,test(G,B,C,fail),H),
        'C'(H,label(D),F).
peep3r(test(A,B,C,D),jump(E),label(D),F,G) :-
        (eq_ne(A,H),
        lbl(E)),
        'C'(F,test(H,B,C,E),I),
        'C'(I,label(D),G).
peep3r(move(A^B,C),adda(B,D,B),move(C,[C]),E,F) :-
        ('C'(E,move(A^B,C),G),
        'C'(G,push(C,B,D),F)),
        tag(A),
        integer(D),
        reg(C),
        reg(B),
        C\==B.
peep3r(move(A,B),move(B,C),move(D,B),E,F) :-
        (reg(B),
        \+is_in(B,C),
        \+is_in(B,D)),
        'C'(E,move(A,C),G),
        'C'(G,move(D,B),F).
peep3r(pragma(tag(A,B)),pragma(align(A,C)),move(D,r(void)),E,F) :-
        is_in(A,D),
        F=E.
peep3r(pragma(tag(A,B)),pragma(align(A,C)),deref(D,r(void)),E,F) :-
        is_in(A,D),
        F=E.
peep3(A,label(B),fail,C,D) :-
        (local_instr(A),
        \+A=cut(E),
        \+A=fail),
        'C'(C,fail,F),
        'C'(F,label(B),G),
        'C'(G,fail,D).
peep3(pragma(tag(A,B)),move(C,D),move(C,E),F,G) :-
        (reg(E),
        ind(D,A),
        a_var(A),
        \+reg(C),
        \+is_in(E,D)),
        'C'(F,move(C,E),H),
        'C'(H,pragma(tag(A,B)),I),
        'C'(I,move(E,D),G).
peep3(move(A,B),pragma(tag(A,C)),move(B,[B]),D,E) :-
        (perm(A),
        reg(B)),
        'C'(D,move(A,B),F),
        'C'(F,pragma(tag(B,C)),G),
        'C'(G,move(B,[B]),E).
peep3(move(A^r(h),B),push(B,r(h),C),deref(B,D),E,F) :-
        (reg(B),
        a_var(D),
        tag(A)),
        'C'(E,move(A^r(h),B),G),
        'C'(G,push(B,r(h),C),H),
        'C'(H,move(B,D),F).
success_to_cut([cut(A)|B],C) :- !.
success_to_cut([move(A,r(b))|B],C) :- !,
        fail.
success_to_cut([jump(A)|B],C) :-
        fget(C,A,D),
        !,
        success_to_cut(D,C).
success_to_cut([call(A)|B],C) :-
        fget(C,A,D),
        !,
        success_to_cut(D,C).
success_to_cut([A|B],C) :-
        local_instr(A),
        !,
        success_to_cut(B,C).
all_fails([]).
all_fails([A|B]) :-
        nonvar(A),
        A=fail,
        all_fails(B).
tf_ft(true,false).
tf_ft(false,true).
inc_reg(move(A,B),C,D,move(E,F)) :-
        add_ea(A,C,D,E),
        add_ea(B,C,D,F).
inc_reg(pragma(A),B,C,pragma(A)).
add_ea(A^B,C,D,A^E) :-
        pointer_tag(A),
        add_reg(B,C,D,E).
add_ea([A],B,C,[D]) :-
        add_reg(A,B,C,D).
add_ea(A,B,C,D) :-
        add_reg(A,B,C,D).
add_ea(A,B,C,A).
add_reg(A+B,A,C,D) :-
        reg(A),
        integer(B),
        E is B-C,
        make_reg(A,E,D).
add_reg(A-B,A,C,D) :-
        reg(A),
        integer(B),
        E is-B-C,
        make_reg(A,E,D).
add_reg(A,A,B,C) :-
        reg(A),
        D is-B,
        make_reg(A,D,C).
make_reg(A,B,A+B) :-
        B>0,
        !.
make_reg(A,B,A) :-
        B=:=0,
        !.
make_reg(A,B,A-C) :-
        B<0,
        !,
        C is-B.
lbl(fail).
lbl(A/B) :-
        atom(A),
        integer(B),
        B>=0.
lbl(l(A/B,C)) :-
        atom(A),
        integer(B),
        B>=0,
        integer(C).
reg(r(A)) :-
        atomic(A).
reg(r(A),A) :-
        integer(A).
perm(p(A)) :-
        integer(A).
a_var(A) :-
        reg(A).
a_var(A) :-
        perm(A).
an_atom(A) :-
        integer(A).
an_atom(A^B) :-
        integer(B),
        tag(integer,A).
an_atom(A^B) :-
        float(B),
        tag(float,A).
an_atom(A^B) :-
        atom(B),
        tag(atom,A).
an_atom(A^ (B/C)) :-
        atom(B),
        positive(C),
        tag(atom,A).
ind([A]).
ind([A],A).
s_oper(A,B,yes) :-
        s_o(A,B),
        !.
s_oper(A,A,B).
s_o(A+0,A) :- !.
s_o(A-0,A) :- !.
s_o([A+0],[A]) :- !.
s_o([A-0],[A]) :- !.
s_o(A+B,A-C) :-
        neg_abs(B,C),
        !.
s_o(A-B,A+C) :-
        neg_abs(B,C),
        !.
s_o([A+B],[A-C]) :-
        neg_abs(B,C),
        !.
s_o([A-B],[A+C]) :-
        neg_abs(B,C),
        !.
s_o(A^ (r(h)+0),A^r(h)) :- !.
s_o(A^ (r(h)-0),A^r(h)) :- !.
s_o(A^ (r(h)+B),A^ (r(h)-C)) :-
        neg_abs(B,C),
        !.
s_o(A^ (r(h)-B),A^ (r(h)+C)) :-
        neg_abs(B,C),
        !.
neg_abs(A,B) :-
        integer(A),
        A<0,
        B is-A.
is_in(A,A).
is_in(A,A+B).
is_in(A,A-B).
is_in(A,[A]).
is_in(A,[A+B]).
is_in(A,[A-B]).
is_in(A,B^A) :-
        pointer_tag(B).
is_in(A,B^ (A+C)) :-
        pointer_tag(B).
is_in(A,B^ (A-C)) :-
        pointer_tag(B).
get_tag(A^B,A).
eq_ne(eq,ne).
eq_ne(ne,eq).
tmatch(eq,A,A).
tmatch(eq,A,B) :-
        tag(integer,A),
        tag_always(nonnegative,B).
tmatch(eq,A,B) :-
        tag(integer,A),
        tag_always(negative,B).
tmatch(eq,A,B) :-
        tag(integer,B),
        tag_always(nonnegative,A).
tmatch(eq,A,B) :-
        tag(integer,B),
        tag_always(negative,A).
tmatch(ne,A,B) :-
        \+tmatch(eq,A,B).
arith_ftest(add(A,B,C,D),A,B,C,D).
arith_ftest(sub(A,B,C,D),A,B,C,D).
arith_ftest(mul(A,B,C,D),A,B,C,D).
arith_ftest(div(A,B,C,D),A,B,C,D).
arith_ftest(mod(A,B,C,D),A,B,C,D).
arith_ftest(and(A,B,C,D),A,B,C,D).
arith_ftest(or(A,B,C,D),A,B,C,D).
arith_ftest(xor(A,B,C,D),A,B,C,D).
arith_ftest(not(A,B,C),A,B,C,dummy).
arith_ftest(sll(A,B,C,D),A,B,C,D).
arith_ftest(sra(A,B,C,D),A,B,C,D).
tag_ftest(A,tf) :-
        tag(float,A).
tag_ftest(A,ti) :-
        tag(integer,A).
tag_ftest(A,ti) :-
        tag(negative,A).
tag_ftest(A,ti) :-
        tag(nonnegative,A).
ftest(eq,tf,ti,A,nop).
ftest(eq,ti,tf,A,nop).
ftest(ne,tf,tf,A,nop).
ftest(ne,ti,ti,A,nop).
ftest(eq,tf,tf,A,jump(A)).
ftest(eq,ti,ti,A,jump(A)).
ftest(ne,ti,tf,A,jump(A)).
ftest(ne,tf,ti,A,jump(A)).
no_mod(move(A,B),C) :-
        C\==B.
no_mod(f2i(A,B),C) :-
        C\==B.
no_mod(i2f(A,B),C) :-
        C\==B.
no_mod(add(A,B,C,D),E) :-
        E\==D.
no_mod(sub(A,B,C,D),E) :-
        E\==D.
no_mod(mul(A,B,C,D),E) :-
        E\==D.
no_mod(div(A,B,C,D),E) :-
        E\==D.
no_mod(mod(A,B,C,D),E) :-
        E\==D.
no_mod(and(A,B,C,D),E) :-
        E\==D.
no_mod(or(A,B,C,D),E) :-
        E\==D.
no_mod(xor(A,B,C,D),E) :-
        E\==D.
no_mod(sll(A,B,C,D),E) :-
        E\==D.
no_mod(sra(A,B,C,D),E) :-
        E\==D.
no_mod(not(A,B,C),D) :-
        D\==C.
no_mod(jump(A,B,C,D,E),F).
no_mod(test(A,B,C,D),E).
no_mod(switch(A,B,C,D,E),F).
no_mod(nop,A).
synonym(A,B,C) :-
        synonym(B,A,C,[]),
        !.
synonym([],A,[],B).
synonym([A|B],C,D,E) :-
        synonym(A,B,C,D,E).
synonym(A,B,C,D,E) :-
        equal_maker(A,F,G),
        !,
        make_set(F,G,H),
        equal_synonym(A,C,F,G,H,E,I,D,J),
        synonym(B,C,J,I).
synonym(label(A),B,C,[label(A)|D],E) :- !,
        synonym(B,C,D,[]).
synonym(A,B,C,D,E) :-
        synonym_step(A,C,E,F,D,G),
        synonym(B,C,G,F).
synonym_step(A,B,C,D,E,F) :-
        synonym_step1(A,B,C,E,F),
        synonym_step2(A,C,D).
synonym_step1(A,B,C,[D|E],E) :-
        map_instruction(A,F,D,G),
        !,
        cheapest_list(F,B,C,G).
synonym_step1(A,B,C,[A|D],D).
synonym_step2(A,B,C) :-
        destr_instruction(A,D),
        !,
        remove_all(B,D,C).
synonym_step2(A,B,B).
equal_synonym(A,B,C,D,E,F,G,[H|I],I) :-
        not_independent(A),
        !,
        map_equal_maker(A,J,H,K),
        cheapest_list(J,B,F,K),
        remove_if_move(A,F,D,G).
equal_synonym(A,B,C,D,E,F,G,[H|I],I) :-
        \+is_syn(E,F),
        !,
        map_equal_maker(A,J,H,K),
        cheapest_list(J,B,F,K),
        remove_if_move(A,F,D,L),
        add_set(L,E,G).
equal_synonym(A,B,C,D,E,F,F,G,G).
equal_maker(move(A,B),A,B).
equal_maker(equal(A,B,C),A,B).
equal_maker(unify(A,B,C,D,E),A,B).
not_independent(move(A,B)) :-
        ind(A),
        is_in(B,A).
map_equal_maker(move(A,[B]),[A,B],move(C,[D]),[C,D]) :- !.
map_equal_maker(move(A,B),[A],move(C,B),[C]) :-
        \+B=[D],
        !.
map_equal_maker(equal(A,B,C),[A,B],equal(D,E,C),[D,E]) :- !.
map_equal_maker(unify(A,B,C,D,E),[A,B],unify(F,G,C,D,E),[F,G]) :- !.
map_instruction(pragma(tag(A,B)),[A],pragma(tag(C,B)),[C]).
map_instruction(cut(A),[A],cut(B),[B]).
map_instruction(trail(A),[A],trail(B),[B]).
map_instruction(trail_if_var(A),[A],trail_if_var(B),[B]).
map_instruction(unify_atomic(A,B,C),[A],unify_atomic(D,B,C),[D]).
map_instruction(jump(A,B,C,D,E),[C,D],jump(A,B,F,G,E),[F,G]).
map_instruction(hash(A,B,C),[B],hash(A,D,C),[D]).
map_instruction(test(A,B,C,D),[C],test(A,B,E,D),[E]).
map_instruction(switch(A,B,C,D,E),[B],switch(A,F,C,D,E),[F]).
map_instruction(f2i(A,B),[A],f2i(C,B),[C]).
map_instruction(i2f(A,B),[A],i2f(C,B),[C]).
map_instruction(add(A,B,C,D),[B,C],add(A,E,F,D),[E,F]).
map_instruction(sub(A,B,C,D),[B,C],sub(A,E,F,D),[E,F]).
map_instruction(mul(A,B,C,D),[B,C],mul(A,E,F,D),[E,F]).
map_instruction(div(A,B,C,D),[B,C],div(A,E,F,D),[E,F]).
map_instruction(mod(A,B,C,D),[B,C],mod(A,E,F,D),[E,F]).
map_instruction(and(A,B,C,D),[B,C],and(A,E,F,D),[E,F]).
map_instruction(or(A,B,C,D),[B,C],or(A,E,F,D),[E,F]).
map_instruction(xor(A,B,C,D),[B,C],xor(A,E,F,D),[E,F]).
map_instruction(not(A,B,C),[B],not(A,D,C),[D]).
map_instruction(sll(A,B,C,D),[B,C],sll(A,E,F,D),[E,F]).
map_instruction(sra(A,B,C,D),[B,C],sra(A,E,F,D),[E,F]).
map_instruction(push(A,B,C),[A,B],push(D,E,C),[D,E]).
map_instruction(trail_bda(A),[A],trail_bda(B),[B]).
map_instruction(queue_sda(A,B),[A,B],queue_sda(C,D),[C,D]).
destr_instruction(simple_call(A/B),C) :-
        functor(D,A,B),
        require(D,E),
        uninit_set_type(reg,E,F),
        head_regs(D,F,C),
        cons(C).
destr_instruction(cut(A),[r(b)]) :-
        \+A=r(b).
destr_instruction(deref(A),[A]).
destr_instruction(deref(A,B),[B]).
destr_instruction(f2i(A,B),[B]).
destr_instruction(i2f(A,B),[B]).
destr_instruction(adda(A,B,C),[C]).
destr_instruction(add(A,B,C,D),[D]).
destr_instruction(sub(A,B,C,D),[D]).
destr_instruction(mul(A,B,C,D),[D]).
destr_instruction(div(A,B,C,D),[D]).
destr_instruction(mod(A,B,C,D),[D]).
destr_instruction(and(A,B,C,D),[D]).
destr_instruction(or(A,B,C,D),[D]).
destr_instruction(xor(A,B,C,D),[D]).
destr_instruction(not(A,B,C),[C]).
destr_instruction(sll(A,B,C,D),[D]).
destr_instruction(sra(A,B,C,D),[D]).
destr_instruction(push(A,B,C),[B]) :-
        C=\=0.
destr_instruction(pad(A),[r(h)]) :-
        A=\=0.
destr_instruction(choice(1/A,B,C),[r(b)]).
destr_instruction(choice(A/B,C,D),E) :-
        1<A,
        A<B,
        regset_to_regs(C,E),
        cons(E).
destr_instruction(choice(A/A,B,C),[r(b)|D]) :-
        regset_to_regs(B,D).
destr_instruction(call(A),[r(b),r(h),r(B)]).
destr_instruction(allocate(A),[r(e),p(B)]).
destr_instruction(deallocate(A),[r(e),p(B)]).
destr_instruction(ord(A,B,C),[C]).
destr_instruction(val(A,B,C),[C]).
destr_instruction(val(A,B,C,D),[D]).
regset_to_regs([],[]).
regset_to_regs([A|B],[r(A)|C]) :-
        integer(A),
        !,
        regset_to_regs(B,C).
regset_to_regs([no|A],B) :-
        regset_to_regs(A,B).
make_set(A,B,C) :-
        A@<B,
        !,
        C=[A,B].
make_set(A,B,C) :-
        A@>=B,
        !,
        C=[B,A].
add_set(A,[],A) :- !.
add_set(A,[B],A) :- !.
add_set([A|B],C,[A|D]) :-
        disjoint(C,A),
        !,
        add_set(B,C,D).
add_set([A|B],C,[D|B]) :- !,
        union(C,A,D).
add_set([],A,[A]).
intersect_syn([A|B],C,[D|E]) :-
        member(F,C),
        intersection(A,F,D),
        \+D=[],
        !,
        subtract(C,[F],G),
        intersect_syn(B,C,E).
intersect_syn([A|B],C,D) :-
        intersect_syn(B,C,D).
intersect_syn([],A,[]).
is_syn(A,[B|C]) :-
        subset(A,B),
        !.
is_syn(A,[B|C]) :-
        is_syn(A,C).
remove_if_move(move(A,B),C,D,E) :- !,
        remove_all(C,[D],E).
remove_if_move(A,B,C,B) :-
        \+A=move(D,E).
remove_all([],A,[]).
remove_all([A|B],C,D) :-
        remove_one(A,C,E),
        ((   E=[F] ->
            D=G
        ;   D=[E|G]
        )),
        remove_all(B,C,G).
remove_one([],A,[]).
remove_one([A|B],C,D) :-
        uses_el(A,C),
        !,
        remove_one(B,C,D).
remove_one([A|B],C,[A|D]) :-
        remove_one(B,C,D).
uses_el([A],B) :-
        uses_el(A,B).
uses_el(A+B,C) :-
        uses_el(A,C).
uses_el(A^B,C) :-
        pointer_tag(A),
        uses_el(B,C).
uses_el(p(A),B) :-
        member(p(C),B),
        var(C),
        !.
uses_el(r(A),B) :-
        member(r(C),B),
        var(C),
        !.
uses_el([A],B) :- !,
        member([C],B).
uses_el(A,B) :-
        memberv(A,B).
less_p(A,B) :-
        cost_syn(A,C),
        cost_syn(B,D),
        C@<D.
cheapest_list([],A,B,[]).
cheapest_list([A|B],C,D,[E|F]) :-
        cheapest(A,C,D,E),
        cheapest_list(B,C,D,F).
cheapest(A,B,C,D) :-
        map_ea(A,E,D,F),
        member(G,C),
        member(E,G),
        !,
        minimum_el(G,F),
        ((   E==F
        ;   B=yes
        )),
        !.
cheapest(A,B,C,A).
map_ea(A,A,B,B).
map_ea([A],A,[B],B).
map_ea([A+B],A,[C+B],C).
map_ea(A^B,B,A^C,C) :-
        pointer_tag(A).
map_ea(A^ (B+C),B,A^ (D+C),D) :-
        pointer_tag(A).
minimum_el([A|B],C) :-
        minimum_el(B,A,C).
minimum_el([],A,A).
minimum_el([A|B],C,D) :-
        less_p(A,C),
        !,
        minimum_el(B,A,D).
minimum_el([A|B],C,D) :-
        minimum_el(B,C,D).
cost_syn(r(b),a(0)) :- !.
cost_syn(r(h),b(0)) :- !.
cost_syn(r(A),b(A)) :-
        integer(A),
        !.
cost_syn(A,c(0)) :-
        an_atom(A),
        !.
cost_syn(A^B,c(0)) :-
        pointer_tag(A),
        !.
cost_syn(r(A),d(0)) :-
        atom(A),
        !.
cost_syn(p(A),d(A)) :-
        integer(A),
        !.
cost_syn([r(A)],d(A)) :-
        integer(A),
        !.
cost_syn([r(A)+B],d(A)) :-
        integer(A),
        !.
cost_syn([r(A)],e(0)) :-
        atom(A),
        !.
cost_syn([r(A)+B],e(0)) :-
        atom(A),
        !.
cost_syn([p(A)],e(A)) :- !.
cost_syn([p(A)+B],e(A)) :- !.
cost_syn(r(void),f(0)) :- !.
proc_code(A,B,C,D,E,F,G) :-
        copy_term(C,(A:-H)),
        code(A,H,D,E,B,F,G),
        !.
code(A,B,C,D,'$case'(E,F,G),H,I) :- !,
        det_code(A,B,C,D,E,F,G,H,I).
code(A,B,C,D,E,F,G) :-
        disj_p(E),
        !,
        choice_block(A,B,C,D,E,F,G).
code(A,B,C,D,E,F,G) :-
        \+disj_p(E),
        \+E='$case'(H,I,J),
        !,
        flat_conj(E,K),
        clause_code((A:-K),C,D,B,F,G).
choice_block(A,B,C,D,E,F,G) :-
        require_derefs(E,B,H),
        insert_derefs(A,H,B,I,F,J),
        split_disj(E,K,L),
        varset_disj(L,M),
        uninit_set_type(mem,B,N),
        uninit_set_type(reg,B,O),
        unionv(N,M,P),
        diffv(P,O,Q),
        varset_numset(A,Q,R),
        choice_block(A,I,R,N,O,C,D,E,S,0,T,J,G).
choice_block(A,B,C,D,E,F,G,fail,H,I,I,J,K) :-
        I=0,
        !,
        'C'(J,fail,K).
choice_block(A,B,C,D,E,F,G,fail,fail,H,H,I,J) :-
        (H>0,
        !),
        J=I.
choice_block(A,B,C,D,E,F,G,(H;I),J,K,L,M,N) :- !,
        O is K+1,
        'C'(M,label(J),P),
        functor(A,Q,R),
        cp_instr(C,D,E,H,A,O,L,I,S,P,T),
        code(A,B,F,G,H,T,U),
        choice_block(A,B,C,D,E,F,G,I,S,O,L,U,N).
choice_block(A,B,C,D,E,F,G,H,I,J,K,L,M) :-
        \+disj_p(H),
        !,
        choice_block(A,B,C,D,E,F,G,(H;fail),I,J,K,L,M).
cp_instr(A,B,C,D,E,1,F,fail,G,H,I) :- !,
        I=H.
cp_instr(A,B,C,D,E,F,G,H,I,J,K) :-
        F=:=1,
        !,
        'C'(J,choice(F/G,A,I),K).
cp_instr(A,B,C,D,E,F,G,H,I,J,K) :-
        F>1,
        !,
        varset_conj(D,L),
        unionv(B,L,M),
        diffv(M,C,N),
        varset_numset(E,N,O),
        format_numset(A,O,P),
        'C'(J,choice(F/G,P,I),K).
varset_numset(A,B,C) :-
        functor(A,D,E),
        F=0,
        varset_numset(1,E,A,B,F,C).
varset_numset(A,B,C,D,E,[]) :-
        A>B,
        !.
varset_numset(A,B,C,D,E,F) :-
        A=<B,
        !,
        arg(A,C,G),
        H is E+ (A-1),
        incl_if_inv(G,D,H,F,I),
        J is A+1,
        varset_numset(J,B,C,D,E,I).
incl_if_inv(A,B,C,D,E) :-
        inv(A,B),
        !,
        'C'(D,C,E).
incl_if_inv(A,B,C,D,E) :-
        (\+inv(A,B),
        !),
        E=D.
varset_disj(A,B) :-
        varbag_disj(A,C,[]),
        sort(C,B).
varbag_disj((A;B),C,D) :- !,
        varbag_disj(A,C,E),
        varbag_disj(B,E,D).
varbag_disj(A,B,C) :-
        varbag_conj(A,B,C).
varset_conj(A,B) :-
        varbag_conj(A,C,[]),
        sort(C,B).
varbag_conj((A ',' B),C,D) :- !,
        varbag_conj(A,C,E),
        varbag_conj(B,E,D).
varbag_conj('$body'(A,B,C),D,E) :- !,
        difflist(B,D,E).
varbag_conj(A,B,C) :-
        varbag(A,B,C).
format_numset([A|B],[A|C],[A|D]) :- !,
        format_numset(B,C,D).
format_numset([A|B],[C|D],[no|E]) :-
        A<C,
        !,
        format_numset(B,[C|D],E).
format_numset([A|B],[],[no|C]) :- !,
        format_numset(B,[],C).
format_numset([],[],[]).
require_derefs(A,B,C) :-
        get_kind_d(A,B,deref,D,[]),
        sort(D,C).
get_kind_d((A;B),C,D,E,F) :- !,
        get_kind_c(A,C,D,E,G),
        get_kind_d_stop(A,B,C,D,G,F).
get_kind_d(A,B,C,D,E) :-
        get_kind_c(A,B,C,D,E).
get_kind_d_stop(A,B,C,D,E,F) :-
        (success_to_cut(A),
        !),
        F=E.
get_kind_d_stop(A,B,C,D,E,F) :-
        get_kind_d(B,C,D,E,F).
success_to_cut('$cut_shallow'(A)).
success_to_cut('$cut_deep'(A)).
success_to_cut(('$cut_shallow'(A)',' B)).
success_to_cut(('$cut_deep'(A)',' B)).
success_to_cut((A ',' B)) :-
        succeeds(A),
        success_to_cut(B).
get_kind_c((A ',' B),C,D,E,F) :- !,
        get_kind_g(A,D,E,G),
        get_kind_c_stop(A,B,C,D,G,F).
get_kind_c(A,B,C,D,E) :-
        get_kind_g(A,C,D,E).
get_kind_c_stop(A=B,C,D,E,F,G) :-
        (\+implies(D,(uninit(any,A);uninit(any,B))),
        !),
        G=F.
get_kind_c_stop(A,B,C,D,E,F) :-
        get_kind_c(B,C,D,E,F).
get_kind_g(A,B,C,D) :-
        require(A,E),
        filter_kind(E,B,C,D).
filter_kind((A ',' B),C,D,E) :- !,
        filter_kind(A,C,D,F),
        filter_kind(B,C,F,E).
filter_kind((A;B),C,D,E) :- !,
        filter_kind(A,C,D,F),
        filter_kind(B,C,F,E).
filter_kind(deref(A),deref,B,C) :-
        var(A),
        !,
        'C'(B,A,C).
filter_kind(rderef(A),deref,B,C) :-
        var(A),
        !,
        'C'(B,A,C).
filter_kind(A,B,C,D) :-
        D=C.
insert_derefs(A,B,C,D,E,F) :-
        varset(A,G),
        intersectv(B,G,H),
        insert_derefs_loop(A,H,C,D,E,F).
insert_derefs_loop(A,[],B,B,C,D) :- !,
        D=C.
insert_derefs_loop(A,[B|C],D,E,F,G) :-
        head_reg(A,B,H),
        rtest(deref(B),H,D,I,fail,F,J),
        insert_derefs_loop(A,C,I,E,J,G).
det_code(A,B,C,D,E,v(F),G,H,I) :-
        type(E),
        !,
        head_reg(A,F,J),
        rtest(deref(F),J,B,K,fail,H,L),
        type_test(E,F,M),
        rtest_in(M,J,K,N,O,L,P),
        logical_simplify(not(M),Q),
        choice(true,A,M,K,C,D,G,R,P,S),
        choice(false,A,Q,K,C,D,G,O,S,I).
det_code(A,B,C,D,comparison(E,arith),v(F,G),H,I,J) :- !,
        head_reg(A,F,K),
        head_reg(A,G,L),
        rtest(deref(F),K,B,M,fail,I,N),
        rtest(deref(G),L,M,O,fail,N,P),
        expand_cmp_det(E,F,G,K,L,true,Q,O,R,P,S),
        arith_test(T,F,G,E),
        logical_simplify(not(T),U),
        choice(false,A,U,R,C,D,H,V,S,W),
        choice(true,A,T,R,C,D,H,Q,W,J).
det_code(A,B,C,D,hash(E),v(F),G,H,I) :- !,
        head_reg(A,F,J),
        rtest(deref(F),J,B,K,fail,H,L),
        type_test(E,F,M),
        rtest_if_structure(E,M,J,K,N,O,L,P),
        'C'(P,hash(E,J,Q),R),
        'C'(R,label(O),S),
        insert(T,U,S,V),
        hash_table(A,N,C,D,G,W,0,X,Q,[],V,I),
        code(A,K,C,D,W,T,U).
det_code(A,B,C,D,switch(E),v(F),G,H,I) :-
        tag(E,J),
        !,
        head_reg(A,F,K),
        rtest(deref(F),K,B,L,fail,H,M),
        'C'(M,switch(J,K,N,O,P),Q),
        type_test(E,F,R),
        (disj_test(var(F),R,S),
        not_test(S,T)),
        choice(other,A,T,L,C,D,G,P,Q,U),
        choice(var,A,var(F),L,C,D,G,N,U,V),
        choice(E,A,R,L,C,D,G,O,V,I).
det_code(A,B,C,D,equal,v(E,F),G,H,I) :- !,
        head_reg(A,E,J),
        head_reg(A,F,K),
        rtest(deref(E),J,B,L,fail,H,M),
        rtest(deref(F),K,L,N,fail,M,O),
        'C'(O,equal(J,K,P),Q),
        choice(true,A,E==F,N,C,D,G,R,Q,S),
        choice(false,A,E\==F,N,C,D,G,P,S,I).
det_code(A,B,C,D,equal(atomic,E),v(F),G,H,I) :- !,
        head_reg(A,F,J),
        rtest(deref(F),J,B,K,fail,H,L),
        atomic_word(E,M),
        'C'(L,equal(J,M,N),O),
        choice(true,A,F=E,K,C,D,G,P,O,Q),
        choice(false,A,F\=E,K,C,D,G,N,Q,I).
det_code(A,B,C,D,equal(structure,E/F),v(G),H,I,J) :- !,
        head_reg(A,G,K),
        rtests((deref(G)',' structure(G)),K,B,L,fail,I,M),
        tag(atom,N),
        pragma_tag(K,structure,M,O),
        'C'(O,equal([K],N^ (E/F),P),Q),
        choice(true,A,'$name_arity'(G,E,F),L,C,D,H,R,Q,S),
        choice(false,A,not('$name_arity'(G,E,F)),L,C,D,H,P,S,J).
rtest_if_structure(structure,A,B,C,D,E,F,G) :- !,
        rtest(A,B,C,D,E,F,G).
rtest_if_structure(A,B,C,D,D,E,F,G) :- !,
        G=F.
atomic_word(A,B^A) :-
        atomic(A),
        !,
        term_tag(A,B).
choice(A,B,C,D,E,F,G,fail,H,I) :-
        mutex(C,D,left),
        !,
        'C'(H,fail,I).
choice(A,B,C,D,E,F,G,H,I,J) :-
        choice('$test'(A,K,L,M,N),G),
        !,
        'C'(I,label(H),O),
        update_head(M,L,D,P,E,F,B,Q,O,R),
        subsume(L,N,S),
        code(Q,P,E,F,S,R,J).
choice(A,B,C,D,E,F,G,fail,H,I) :-
        \+choice('$test'(A,J,K,L,M),G),
        choice('$else'(N,O,fail),G),
        !,
        'C'(H,fail,I).
choice(A,B,C,D,E,F,G,H,I,J) :-
        \+choice('$test'(A,K,L,M,N),G),
        choice('$else'(O,P,Q),G),
        \+Q=fail,
        !,
        'C'(I,label(H),R),
        update_head(P,C,D,S,E,F,B,T,R,U),
        subsume(C,Q,V),
        code(T,S,E,F,V,U,J).
choice(A,A) :-
        \+A= (B;C).
choice(A,A) :-
        \+A= (B;C).
choice(A,(B;C)) :-
        choice(A,C).
choice(A,(B;C)) :-
        choice(A,B).
hash_table(A,B,C,D,'$else'(E,F,G),G,H,H,I,I,J,K) :- !,
        K=J.
hash_table(A,B,C,D,('$test'(E,F,G,H,I);J),K,L,M,[N-O|P],Q,R,S) :- !,
        make_hash_entry(E,N),
        T is L+1,
        'C'(R,label(O),U),
        update_head(H,G,B,V,C,D,A,W,U,X),
        code(W,V,C,D,I,X,Y),
        hash_table(A,B,C,D,J,K,T,M,P,Q,Y,S).
make_hash_entry(A,B^A) :-
        atomic(A),
        !,
        term_tag(A,B).
make_hash_entry(A/B,C^ (A/B)) :-
        tag(atom,C).
update_head([],A,B,C,D,E,F,F,G,H) :-
        (!,
        update_formula(A,B,C)),
        H=G.
update_head(A,B,C,D,E,F,G,G,H,I) :-
        (\+A=[],
        !,
        update_formula(B,C,D)),
        I=H.
head_reg(A,B,C) :-
        var(B),
        !,
        functor(A,D,E),
        head_reg(1,E,A,B,F),
        G is F+0-1,
        C=r(G).
head_reg(A,B,C^B) :-
        atomic(B),
        !,
        term_tag(B,C).
head_reg(A,B,r(complex_type_error)) :-
        compound(B),
        !.
head_reg(A,B,C,D,E) :-
        A>B,
        !,
        E=r(arity_error).
head_reg(A,B,C,D,E) :-
        A=<B,
        arg(A,C,F),
        F==D,
        !,
        E=A.
head_reg(A,B,C,D,E) :-
        A=<B,
        arg(A,C,F),
        F\==D,
        !,
        G is A+1,
        head_reg(G,B,C,D,E).
head_regs(A,B,C) :-
        head_regs(A,B,C,[]).
head_regs(A,B,C,D) :-
        functor(A,E,F),
        G=0,
        head_regs(F,A,G,B,C,D).
head_regs(A,B,C,D,E,F) :-
        (A=<0,
        !),
        F=E.
head_regs(A,B,C,D,E,F) :-
        (A>0,
        arg(A,B,G),
        inv(G,D)),
        !,
        'C'(E,r(H),I),
        J is A-1,
        H is A+C-1,
        head_regs(J,B,C,D,I,F).
head_regs(A,B,C,D,E,F) :-
        A>0,
        !,
        G is A-1,
        head_regs(G,B,C,D,E,F).
testset(A) :-
        testset(A,B,C,D,E).
testset(A,B,C,D,E) :-
        testset(A,B,true,C,D,E).
testset(A,B,C,D,E,F) :-
        testset(A,B,C,D,E,F,G).
goodness_testset(key(A,B),C,D) :-
        number_of_direcs(C,E),
        goodness_key(A,F),
        ((   A=hash(G),
            E<5 ->
            D=0
        ;   D is 1000*E+F
        )),
        !,
        true.
goodness_key(equal(atomic,[]),132).
goodness_key(equal(atomic,0),132).
goodness_key(switch(negative),130).
goodness_key(switch(nonnegative),130).
goodness_key(switch(atom),130).
goodness_key(switch(float),130) :-
        float.
goodness_key(switch(integer),129).
goodness_key(switch(A),131).
goodness_key(cons,122).
goodness_key(structure,121).
goodness_key(var,120).
goodness_key(atom,120).
goodness_key(float,120) :-
        float.
goodness_key(integer,120).
goodness_key(equal,85).
goodness_key(equal(atomic,A),80).
goodness_key(comparison(A,B),80).
goodness_key(atomic,79).
goodness_key(compound,79).
goodness_key(negative,78).
goodness_key(nonnegative,78).
goodness_key(equal(structure,A),60).
goodness_key(simple,50).
goodness_key(hash(denumerable),41).
goodness_key(hash(float),41) :-
        float.
goodness_key(hash(structure),40).
number_of_direcs(A,B) :-
        get_direcs(A,C),
        sort(C,D),
        length(D,B).
get_direcs([],[]).
get_direcs([val(A,B,C,D,E,F)|G],[E|H]) :-
        get_direcs(G,H).
relational_testset(comparison(A,arith)).
full_testset(switch(A),v(B),C,D) :- !,
        switch_testset_list(A,B,E),
        update_testset(C,E,C,D).
full_testset(A,B,C,C).
update_testset([val(A,B,C,D,E,F)|G],H,I,J) :-
        delete(H,val(K,L,M,N,E,O),P),
        update_testset(G,P,I,J).
update_testset([],A,B,C) :-
        append(B,A,C).
switch_testset_list(A,B,[val(C,var(B),none,D,var,E),val(F,G,none,H,A,E),val(I,J,none,K,other,E)]) :-
        E= ('$sel_error' ',' true),
        type_test(A,B,G),
        disj_test(var(B),G,L),
        not_test(L,J).
testset(A,'$name_arity'(B,C,0),D,equal(atomic,C),v(B),true,false) :-
        test_type_name_arity(A,B,E,C,0),
        atomic_type(E).
testset(A,not('$name_arity'(B,C,0)),D,equal(atomic,C),v(B),false,true) :-
        logical_simplify(not(A),E),
        test_type_name_arity(E,B,F,C,0),
        atomic_type(F).
testset(A,'$name_arity'(B,C,D),E,equal(structure,C/D),v(B),true,false) :-
        test_type_name_arity(A,B,structure,C,D).
testset(A,not('$name_arity'(B,C,D)),E,equal(structure,C/D),v(B),false,true) :-
        logical_simplify(not(A),F),
        test_type_name_arity(F,B,structure,C,D).
testset(A,'$name_arity'(B,C,D),E,hash(F),v(B),G,not(G)) :-
        test_type_name_arity(A,B,H,C,D),
        H\==cons,
        ((   H==float ->
            F=float
        ;   denumerable_type(H) ->
            F=denumerable
        ;   F=structure
        )),
        (   D>0 ->
            G=C/D
        ;   G=C
        ).
testset(A,A,B,comparison(C,D),v(E,F),G,H) :-
        D=arith,
        encode_relop(A,E,I,F,D),
        E@=<F,
        map_relop(A,C,G,H).
testset(A,A,B,comparison(C,D),v(E,F),G,H) :-
        D=arith,
        encode_relop(A,F,I,E,D),
        E@=<F,
        flip(I,J),
        encode_relop(K,E,J,F,D),
        map_relop(K,C,G,H).
testset(A,B,C,D,v(E),F,G) :-
        many_way(A,B,E,D,F,G).
testset(A,B,C,switch(D),v(E),F,not(F)) :-
        many_way(A,B,E,G,true,false),
        tag_type(D),
        D\==var,
        \+implies(C,nonvar(E)),
        map_three(D,G,F).
test_type_name_arity(A,B,C,D,E) :-
        encode_name_arity(A,B,D,E,true),
        name_arity_type(D,E,C).
name_arity_type(A,B,atom) :-
        atom(A),
        integer(B),
        B=:=0.
name_arity_type(A,B,float) :-
        float,
        float(A),
        integer(B),
        B=:=0.
name_arity_type(A,B,integer) :-
        integer(A),
        integer(B),
        B=:=0.
name_arity_type(A,B,structure) :-
        nonvar(A),
        integer(B),
        B>0,
        \+ (A='.' ',' B=:=2).
name_arity_type(A,B,cons) :-
        A=='.',
        integer(B),
        B=:=2.
map_relop(A,B,true,false) :-
        arith_test(A,B),
        special_cond(B).
map_relop(A,B,false,true) :-
        opposite(A,C),
        arith_test(C,B),
        special_cond(B).
many_way(A,A,B,C,true,false) :-
        type_test(C,B,A).
many_way(A,B,C,D,true,false) :-
        test_type_name_arity(A,C,D,E,F),
        type_test(D,C,B).
many_way(A,B,C,D,E,F) :-
        negation(A,G),
        many_way(G,H,C,D,F,E),
        out_negation(H,B).
many_way(A,nonvar(B),B,var,false,true) :-
        test_varbag(A,C),
        member(B,C),
        implies(A,nonvar(B)).
negation(\+A,A) :- !.
negation(not(A),A) :- !.
out_negation(not(A),A) :- !.
out_negation(A,not(A)) :- !.
map_three(A,var,var).
map_three(A,A,A).
clause_code_list([],A,B,C) :- !,
        C=B.
clause_code_list([body((A:-B),C)|D],E,F,G) :-
        nonvar(C),
        !,
        split_uninit_list(C,H,I,J,K),
        intersectv_list(H,L),
        intersectv_list(I,M),
        functor(A,N,O),
        insert_uninit(H,A,L,C,N/O,F,P),
        intersect_formula_list(K,Q),
        uninit_origins(J,R),
        make_uninit_mem_formula(L,R,S,Q),
        make_uninit_reg_formula(M,T,S),
        'C'(P,label(N/O),U),
        clause_code((A:-B),E,return,T,U,V),
        clause_code_list(D,E,V,G).
clause_code_list([body((A:-B),C)|D],E,F,G) :-
        var(C),
        !,
        clause_code_list(D,E,F,G).
split_uninit_list([],[],[],[],[]).
split_uninit_list([entry(A,B)|C],[D|E],[F|G],[H|I],[J|K]) :-
        split_uninit(B,H,J),
        uninit_set_type(mem,H,D),
        uninit_set_type(reg,H,F),
        split_uninit_list(C,E,G,I,K).
insert_uninit([],A,B,[],C,D,E) :-
        E=D.
insert_uninit([A|B],C,D,[entry(E,F)|G],H,I,J) :-
        diffv(A,D,K),
        'C'(I,label(E),L),
        init_code_block(K,C,L,M),
        'C'(M,jump(H),N),
        insert_uninit(B,C,D,G,H,N,J).
init_code_block([],A,B,C) :-
        C=B.
init_code_block([A|B],C,D,E) :-
        find_arg(F,C,A),
        !,
        G is 0+F-1,
        pragma_tag(G,var,D,H),
        'C'(H,move(G,[G]),I),
        init_code_block(B,C,I,E).
init_code_block([A|B],C,D,E) :-
        error(C,['Variable ',A,' is not initialized.']),
        init_code_block(B,C,D,E).
make_uninit_mem_formula([],A,B,C) :-
        C=B.
make_uninit_mem_formula([A|B],C,D,E) :-
        member_origin(A-F,C),
        !,
        co(uninit(mem,A,F),D,G),
        make_uninit_mem_formula(B,C,G,E).
make_uninit_mem_formula([A|B],C,D,E) :-
        co(uninit(A),D,F),
        make_uninit_mem_formula(B,C,F,E).
make_uninit_reg_formula([],A,B) :-
        B=A.
make_uninit_reg_formula([A|B],C,D) :-
        co(uninit(reg,A),C,E),
        make_uninit_reg_formula(B,E,D).
member_origin(A-B,[C-D|E]) :-
        A==C,
        !,
        B=D.
member_origin(A-B,[C|D]) :-
        member_origin(A-B,D).
uninit_origins(A,B) :-
        origin_fragments(A,C,[]),
        keysort(C,D),
        origin_merge(D,B).
origin_fragments([],A,B) :-
        B=A.
origin_fragments([A|B],C,D) :-
        origin_formula(A,C,E),
        origin_fragments(B,E,D).
origin_formula((A ',' B),C,D) :- !,
        origin_formula(A,C,E),
        origin_formula(B,E,D).
origin_formula(uninit(mem,A,B),C,D) :- !,
        'C'(C,A-B,D).
origin_formula(A,B,C) :-
        C=B.
origin_merge([],[]).
origin_merge([A-B|C],D) :-
        origin_merge(C,A,E,D,[]).
origin_merge([],A,B,C,D) :-
        'C'(C,A-B,D).
origin_merge([A-B|C],D,E,F,G) :-
        D==A,
        !,
        append(B,E,H),
        origin_merge(C,D,H,F,G).
origin_merge([A-B|C],D,E,F,G) :-
        D\==A,
        !,
        'C'(F,D-E,H),
        origin_merge(C,A,B,H,G).
clause_code(A,B,C,D,E,F) :-
        clause_code(A,B,C,D,G,E,F).
clause_code(A,B,C,D,E,F,G) :-
        standard_form(A,H,I),
        logical_simplify(D,J),
        clause_code_3((H:-I),B,C,J,E,F,G).
clause_code_3(A,B,C,fail,fail,D,E) :- !,
        'C'(D,fail,E).
clause_code_3(A,B,C,D,E,F,G) :-
        \+D=fail,
        'C'(F,H,I),
        copy_term([A|D],[J|K]),
        clause(J,B,L,K,M,I,N),
        copy_term([J|M],[A|E]),
        'C'(N,O,P),
        return_jump(C,P,G),
        clause_allocate(L,Q,R),
        environment(Q,R,H,O),
        !.
return_jump(return,A,B) :-
        'C'(A,return,B).
return_jump(jump(A),B,C) :-
        'C'(B,jump(A),C).
environment(no,A,nop,nop).
environment(yes,A,allocate(A),deallocate(A)).
clause((A:-B),C,(A:-D),E,F,G,H) :-
        uninit_set_type(reg,E,I),
        head_moves_pre(A,I,J,K,G,L),
        find_gperms((A:-B),M),
        uninit_allowset(B,C,N),
        varbag((A:-B),O),
        filter_uniq(O,P),
        body(B,no,Q,M,N,C,P,[],R,[],S,[],T,[],U,J,V,E,F,L,W),
        head_moves_post_c(A,I,X,T,U,W,H),
        flat_conj(('$varlist'(K)',' Q ',' '$varlist'(X)),D).
uninit_allowset(A,B,C) :-
        uninit_allowbag(A,B,D,E,[],[],F),
        sort(E,C).
uninit_allowbag((A ',' B),C,D,E,F,G,H) :- !,
        uninit_allowbag(A,C,I,E,J,G,K),
        uninit_allowbag(B,I,D,J,F,K,H).
uninit_allowbag((A;B),C,D,E,F,G,H) :- !,
        uninit_allowbag(A,C,I,E,J,G,K),
        uninit_allowbag(B,I,D,J,F,K,H).
uninit_allowbag('$body'((A:-B),C,D),E,F,G,H,I,J) :- !,
        uninit_allowbag(B,E,F,G,H,I,J).
uninit_allowbag(A,B,B,C,D,E,F) :-
        functor(A,G,H),
        true,
        member(stree(G/H,(I:-J),(K:-L),M,N,O,P),B),
        !,
        copy_term((K:-L),(A:-Q)),
        uninit_bag(Q,C,R),
        copy_term((I:-J),(A:-S)),
        B=T,
        uninit_allowbag(S,N,U,R,D,E,F),
        U=V.
uninit_allowbag(A,B,B,C,D,E,E) :-
        require(A,F),
        uninit_bag(F,C,D).
body(A,B,fail,C,D,E,F,G,G,H,H,I,I,J,J,K,K,L,L,M,N) :-
        true,
        L=fail,
        !,
        M=[fail|N],
        true.
body(true,no,'$varlist'(A),B,C,D,E,F,F,G,G,H,H,I,I,J,K,L,M,N,O) :- !,
        init_uninit([],A,[],J,K,L,M,N,O).
body((A ',' B),no,C,D,E,F,G,H,I,J,K,L,M,N,O,P,Q,R,S,T,U) :- !,
        efficient_entry(A,V,G,R,W,P,X),
        flat_conj(V,Y),
        union_conj_eff(Y,B,Z,A1),
        body(Z,A1,C,D,E,F,G,H,I,J,K,L,M,N,O,X,Q,W,S,T,U).
body((A ',' B),(yes ',' C),(D ',' E ',' F ',' G ',' H),I,J,K,L,M,N,O,P,Q,R,S,T,U,V,W,X,Y,Z) :-
        W=A1,
        true,
        split_formula(B1,U,A,A1,C1,D1),
        last_goal_adjust(B,C1,D1,E1,F1),
        perm_c(A,D,I,M,G1,O,H1,Q,I1,S,J1,U,K1,E1,L1,Y,M1),
        true,
        true,
        map_terms(G1,H1,A,N1),
        map_terms(G1,H1,L1,O1),
        true,
        uninit_bag_type(mem,O1,P1),
        goal_c(N1,E,Q1,R1,S1,J,K,T1,P1,I1,U1,J1,V1,K1,W1,O1,X1,M1,Y1),
        sort(T1,Z1),
        make_indirect(Z1,A2),
        append(Z1,U1,B2),
        append(A2,V1,C2),
        x_call_moves_post_c2(Q1,F,B2,D2,C2,E2,Y1,F2),
        args_post_c2(R1,G,D2,G2,E2,H2,W1,I2,X1,J2,F2,K2),
        (update_formula(S1,J2,L2),
        true),
        map_terms(H1,G1,L2,M2),
        M2=N2,
        combine_formula(N2,F1,O2),
        body(B,C,H,I,J,K,L,G1,N,H1,P,G2,R,H2,T,I2,V,O2,X,K2,Z).
last_goal_adjust(true,A,B,C,D) :- !,
        split_uninit(B,E,D),
        combine_formula(E,A,C).
last_goal_adjust(A,B,C,B,C) :-
        \+A=true,
        !.
union_conj_eff((A ',' B),C,(A ',' D),(yes ',' E)) :-
        union_conj_eff(B,C,D,E).
union_conj_eff(true,A,A,no).
goal_c(A,B,C,D,E,F,G,H,I,J,K,L,L,M,N,O,P,Q,R) :-
        true,
        cons(J),
        !,
        true,
        goal(A,S,C,D,E,F,G,H,I,J,K,M,N,O,P,T,[]),
        map_instr_list(T,J,L,Q,R),
        map_varlist(S,B,J).
goal_c(A,B,C,D,E,F,G,H,I,J,K,L,L,M,N,O,P,Q,R) :-
        goal(A,B,C,D,E,F,G,H,I,J,K,M,N,O,P,Q,R).
head_moves_post_c(A,B,C,D,E,F,G) :-
        cons(D),
        !,
        head_moves_post(A,B,H,I,[]),
        map_instr_list(I,D,E,F,G),
        map_varlist_list(H,C,D).
head_moves_post_c(A,B,C,D,E,F,G) :-
        head_moves_post(A,B,C,F,G).
perm_c(A,B,C,D,E,F,G,H,H,I,I,J,K,L,M,N,O) :-
        true,
        cons(H),
        !,
        true,
        perm(A,P,C,D,E,F,G,J,K,L,M,Q,[]),
        map_instr_list(Q,H,I,N,O),
        map_varlist(P,B,H).
perm_c(A,B,C,D,E,F,G,H,H,I,I,J,K,L,M,N,O) :-
        perm(A,B,C,D,E,F,G,J,K,L,M,N,O).
x_call_moves_post_c1(A,B,data(A,B)).
x_call_moves_post_c2(data(A,B),C,D,D,E,E,F,G) :-
        true,
        cons(D),
        !,
        true,
        x_call_moves_post(A,B,H,[],I,[]),
        map_instr_list(I,D,E,F,G),
        map_varlist_goal(H,C,D).
x_call_moves_post_c2(data(A,B),'$varlist'(C),D,D,E,E,F,G) :- !,
        x_call_moves_post(A,B,C,[],F,G).
x_call_moves_post_c2(none,'$varlist'([]),A,A,B,B,C,C).
args_post_c1(A,B,C,data(A,B,C)).
args_post_c2(data(A,B,C),D,E,E,F,F,G,H,I,J,K,L) :-
        true,
        cons(E),
        !,
        true,
        args_post(A,B,C,M,[],G,H,I,J,N,[]),
        map_instr_list(N,E,F,K,L),
        map_varlist_goal(M,D,E).
args_post_c2(data(A,B,C),'$varlist'(D),E,E,F,F,G,H,I,J,K,L) :- !,
        args_post(A,B,C,D,[],G,H,I,J,K,L).
args_post_c2(none,'$varlist'([]),A,A,B,B,C,C,D,D,E,E).
make_indirect([],[]).
make_indirect([A|B],[[A]|C]) :-
        make_indirect(B,C).
map_varlist(A,B,C) :-
        bodylist(A,D,[]),
        map_varlist_goal(D,B,C).
map_varlist_goal(A,'$varlist'(B,C),D) :-
        map_varlist_list(A,D,B,C).
map_varlist_list(A,B,C) :-
        map_varlist_list(A,C,B,[]).
map_varlist_list([],A,B,C) :-
        C=B.
map_varlist_list([A,B,C|D],E,F,G) :-
        A==pref,
        ((   memberv(B,E)
        ;   memberv(C,E)
        )),
        !,
        ('C'(F,B,H),
        'C'(H,C,I)),
        map_varlist_list(D,E,I,G).
map_varlist_list([A|B],C,D,E) :-
        'C'(D,A,F),
        map_varlist_list(B,C,F,E).
goal(A,'$varlist'(B),C,none,true,D,E,F,F,G,G,H,I,J,K,L,M) :-
        call_p(A),
        unwrap_goal(A,N,yes),
        !,
        init_uninit(N,B,O,H,P,J,Q,L,R),
        functor(N,S,T),
        gensym([36,101,95],S/T,U),
        unwrap_form(A,U/T,Q,V),
        true,
        uninit_set_type(reg,V,W),
        x_call_moves_pre(N,W,O,X,R,Y),
        fence_if_die(N,X,[]),
        (Y=[call(U/T)|M],
        true),
        x_call_moves_post_c1(N,W,C),
        unionv(W,P,I),
        remove_vars(V,Z),
        remove_all_uninit(Z,K).
goal(A,B,none,C,D,E,F,G,H,I,I,J,K,L,M,N,O) :-
        call_p(A),
        unwrap_goal(A,P,no),
        !,
        functor(P,Q,R),
        P=..[Q|S],
        B= ('$varlist'(T)',' U ',' '$varlist'(V)',' W),
        parameter_setup(P,X,Y,T,Z,J,A1,L,B1,N,C1),
        args_pre(X,S,D1,G,H,Z,[],A1,E1,B1,F1,C1,G1),
        H1=..[Q|D1],
        rtests_m(Y,U,F1,I1,G1,J1),
        warn_fail(A,I1,K1),
        init_uninit(pair(S,D1),V,[],E1,K,K1,L1,J1,M1),
        the_call(P,H1,W,X,D1,F,L1,N1,M1,O),
        remove_all_uninit(N1,O1),
        after(P,P1),
        tmpdrf_to_rderef(P1,D),
        map_vars(S,D1,D,Q1),
        (update_formula(Q1,O1,M),
        true),
        args_post_c1(X,S,D1,C).
goal(A=B,'$varlist'(C),none,none,true,D,E,F,F,G,H,I,J,K,L,M,N) :-
        init_uninit(A=B,C,O,I,P,K,Q,M,R),
        unify_g(A=B,O,D,P,J,Q,L,R,N,G,H).
tmpdrf_to_rderef(true,true).
tmpdrf_to_rderef(tmpdrf(A),rderef(A)).
tmpdrf_to_rderef((A ',' B),(C ',' D)) :-
        tmpdrf_to_rderef(A,C),
        tmpdrf_to_rderef(B,D).
tmpdrf_to_rderef((A;B),(C;D)) :-
        tmpdrf_to_rderef(A,C),
        tmpdrf_to_rderef(B,D).
tmpdrf_to_rderef(A,A).
unify_g(A=B,C,D,E,F,G,H,I,J,K,K) :-
        (var(A),
        compound(B)),
        true,
        memberv(A,K),
        true,
        \+implies(G,unbound(A)),
        !,
        unify_goal((A=L ',' L=B),C,D,E,F,G,H,I,J).
unify_g(A=B,C,D,E,F,G,H,I,J,K,K) :-
        (var(B),
        compound(A)),
        true,
        memberv(B,K),
        true,
        \+implies(G,unbound(B)),
        !,
        unify_goal((B=L ',' L=A),C,D,E,F,G,H,I,J).
unify_g(A=B,C,D,E,F,G,H,I,J,K,K) :-
        unify_goal(A=B,C,D,E,F,G,H,I,J).
warn_fail(A,B,B) :-
        B=fail,
        !,
        warning(['Bad require modes--the goal ',A,' can never be reached.']).
warn_fail(A,B,B).
unwrap_goal('$body'((A:-B),C,D),A,yes) :- !.
unwrap_goal(A,A,no).
unwrap_form('$body'((A:-B),C,D),E,F,F) :- !,
        end_of_list(D,G),
        G=[entry(E,F)|H].
unwrap_form(A,B,C,C).
end_of_list(A,B) :-
        var(A),
        !,
        A=B.
end_of_list(A,B) :-
        nonvar(A),
        !,
        A=[C|D],
        end_of_list(D,B).
init_uninit(A,B,C,D,E,F,G,H,I) :-
        true,
        varbag(A,J),
        init_uninit(J,F,B,C,D,E,H,I,K,[]),
        remove_uninit(K,F,G).
init_uninit(A,(B ',' C),D,E,F,G,H,I,J,K) :- !,
        init_uninit(A,B,D,L,F,M,H,N,J,O),
        init_uninit(A,C,L,E,M,G,N,I,O,K).
init_uninit(A,B,C,D,E,F,G,H,I,J) :-
        (an_uninit_mode(B,mem,K),
        \+memberv(K,A)),
        !,
        pragma_tag(K,var,G,L),
        (I=[K|J],
        true),
        (C=[K|D],
        true),
        (includev(K,E,F),
        true),
        L=[move(K,[K])|H],
        true.
init_uninit(A,B,C,D,E,F,G,H,I,J) :-
        (an_uninit_mode(B,reg,K),
        \+memberv(K,A)),
        !,
        (I=[K|J],
        true),
        new_var_nf(K,E,F,C,D,G,H).
init_uninit(A,B,C,C,D,D,E,E,F,F).
init_uninit_set([],A,B,B,C,C,D,D,E,E) :- !.
init_uninit_set([A|B],C,D,E,F,G,H,I,J,K) :-
        inv(A,C),
        !,
        pragma_tag(A,var,J,L),
        (D=[A|M],
        true),
        (includev(A,F,N),
        true),
        (L=[move(A,[A])|O],
        true),
        init_uninit_set(B,C,M,E,N,G,H,I,O,K).
init_uninit_set([A|B],C,D,E,F,G,H,I,J,K) :-
        \+inv(A,C),
        !,
        new_var_nf(A,F,L,D,M,J,N),
        init_uninit_set(B,C,M,E,L,G,H,I,N,K).
macro_expand(A,B,C,D,E,F,G) :-
        macro(A,B,C,D,E,H),
        sort(H,I),
        unionv(I,F,G).
the_call(A,B,C,D,E,F,G,H,I,J) :-
        expand(A,B,C,G,H,I,J),
        !.
the_call(A,B,'$varlist'(C,D),E,F,G,H,H,I,J) :-
        macro_expand(B,I,J,C,K,L,M),
        !,
        fence_if_die(B,K,D).
the_call(A,B,'$varlist'(C),D,E,F,G,H,I,J) :-
        \+anyregs(B),
        !,
        K=0,
        call_moves_pre(K,D,E,C,L,I,M),
        fence_if_die(B,L,N),
        functor(B,O,P),
        call_instruction(O/P,B,F,M,Q),
        call_moves_post(K,D,E,N,[],Q,J),
        remove_vars(G,H).
the_call(A,B,B,C,D,E,F,G,H,I) :-
        anyregs(B),
        !,
        (H=[call(B)|I],
        true),
        functor(B,J,K),
        remove_vars(F,G).
call_instruction(A,B,C,D,E) :-
        true,
        F=stree(A,G,H,I,J,K,L),
        member(F,C),
        !,
        compile_stree(F,nopeep,jump(M),noheader,D,E).
call_instruction(A,B,C,D,E) :-
        survive(B),
        !,
        D=[simple_call(A)|E],
        true.
call_instruction(A,B,C,D,E) :-
        \+survive(B),
        !,
        D=[call(A)|E],
        true.
parameter_setup(A,B,C,D,E,F,G,H,I,J,K) :-
        functor(A,L,M),
        A=..[L|N],
        true,
        true,
        uninit_set(H,O),
        uninit_set_type(mem,H,P),
        term_dupset_varset(A,Q,R),
        diffv(R,F,S),
        unionv(S,O,T),
        intersectv(Q,T,U),
        warn_dup_uninit(A,U),
        init_uninit_set(U,P,D,E,F,G,H,V,J,K),
        remove_uninit(U,V,I),
        true,
        true,
        uninit_set_type(reg,I,W),
        uninit_set_type(mem,I,X),
        get_given_flags(W,X,G,N,B),
        require(A,Y),
        split_uninit(Y,Z,C),
        uninit_set_type(reg,Z,A1),
        uninit_set_type(mem,Z,B1),
        get_req_flags(A1,B1,N,B),
        warn_req_uninit(1,A,B,L/M).
warn_dup_uninit(A,[]) :- !.
warn_dup_uninit(A,[B]) :- !,
        comment(A,['Argument ',B,' of ',A,' is duplicated.']).
warn_dup_uninit(A,B) :-
        cons(B),
        !,
        comment(A,['Arguments ',B,' of ',A,' are duplicated.']).
warn_req_uninit(A,B,[],C) :- !.
warn_req_uninit(A,B,[flag(ini,mem)|C],D) :- !,
        arg(A,B,E),
        warning(B,['Argument ',E,' of ',B,' is given an init but requires an uninit.']),
        F is A+1,
        warn_req_uninit(F,B,C,D).
warn_req_uninit(A,B,[C|D],E) :-
        F is A+1,
        warn_req_uninit(F,B,D,E).
get_given_flags(A,B,C,[],[]) :- !.
get_given_flags(A,B,C,[D|E],[flag(F,G)|H]) :-
        get_given_one(A,B,C,D,F),
        get_given_flags(A,B,C,E,H).
get_given_one(A,B,C,D,ini) :-
        nonvar(D),
        !.
get_given_one(A,B,C,D,mem) :-
        var(D),
        inv(D,B),
        !.
get_given_one(A,B,C,D,ini) :-
        var(D),
        inv(D,C),
        !.
get_given_one(A,B,C,D,reg(sf)) :-
        var(D),
        \+inv(D,C),
        !.
get_given_one(A,B,C,D,reg(uni)) :-
        var(D),
        inv(D,A),
        !.
get_req_flags(A,B,[],[]) :- !.
get_req_flags(A,B,[C|D],[flag(E,F)|G]) :-
        get_req_one(A,B,C,F),
        get_req_flags(A,B,D,G).
get_req_one(A,B,C,mem) :-
        inv(C,B),
        !.
get_req_one(A,B,C,reg) :-
        inv(C,A),
        !.
get_req_one(A,B,C,ini).
args_pre([],[],[],A,A,B,B,C,C,D,D,E,E) :- !.
args_pre([flag(A,B)|C],[D|E],[F|G],H,I,J,K,L,M,N,O,P,Q) :-
        one_arg_pre(A,B,D,F,H,R,J,S,L,T,N,U,P,V),
        args_pre(C,E,G,R,I,S,K,T,M,U,O,V,Q).
args_post([],[],[],A,A,B,B,C,C,D,D) :- !.
args_post([flag(A,B)|C],[D|E],[F|G],H,I,J,K,L,M,N,O) :-
        one_arg_post(A,B,D,F,H,P,J,Q,L,R,N,S),
        args_post(C,E,G,P,I,Q,K,R,M,S,O).
one_arg_pre(reg(A),reg,B,B,C,C,D,D,E,E,F,F,G,G) :- !.
one_arg_pre(mem,reg,A,B,C,D,E,E,F,F,G,G,H,H) :- !,
        C=[A|D],
        true.
one_arg_pre(ini,reg,A,B,C,C,D,D,E,E,F,F,G,G) :- !.
one_arg_pre(reg(uni),mem,A,B,C,D,E,F,G,H,I,I,J,K) :- !,
        (includev(B,G,H),
        true),
        (C=[B|D],
        true),
        (E=[B|L],
        L=[B|F],
        true),
        tag(var,M),
        (J=[move(M^r(h),B)|N],
        N=[adda(r(h),1,r(h))|K],
        true),
        true.
one_arg_pre(reg(sf),mem,A,B,C,D,E,F,G,H,I,I,J,K) :- !,
        (includev(A,G,L),
        includev(B,L,H),
        true),
        (C=[A|M],
        M=[B|D],
        true),
        (E=[A|N],
        N=[pref|O],
        O=[A|P],
        P=[B|Q],
        Q=[B|F],
        true),
        tag(var,R),
        (J=[move(R^r(h),A)|S],
        S=[move(R^r(h),B)|T],
        T=[adda(r(h),1,r(h))|K],
        true),
        true.
one_arg_pre(mem,mem,A,A,B,C,D,D,E,E,F,F,G,G) :- !,
        B=[A|C],
        true.
one_arg_pre(ini,mem,A,B,C,D,E,F,G,H,I,J,K,L) :- !,
        (includev(B,G,H),
        true),
        (C=[B|D],
        true),
        (E=[B|M],
        M=[B|F],
        true),
        tag(var,N),
        (K=[move(N^r(h),B)|O],
        O=[adda(r(h),1,r(h))|L],
        true),
        combine_formula(uninit(B),I,J).
one_arg_pre(reg(uni),ini,A,B,C,D,E,F,G,H,I,J,K,L) :- !,
        (C=[B|D],
        true),
        new_var(B,G,H,E,F,I,J,K,L).
one_arg_pre(reg(sf),ini,A,B,C,D,E,F,G,H,I,J,K,L) :- !,
        (C=[A|M],
        M=[B|D],
        true),
        new_var(A,B,G,H,E,F,I,J,K,L).
one_arg_pre(mem,ini,A,B,C,D,E,F,G,H,I,J,K,L) :- !,
        (includev(B,G,H),
        true),
        (C=[A|M],
        M=[B|D],
        true),
        (E=[A|N],
        N=[pref|O],
        O=[A|P],
        P=[B|F],
        true),
        pragma_tag(A,var,K,Q),
        (Q=[move(A,[A])|R],
        R=[move(A,B)|L],
        true),
        combine_formula((deref(A)',' var(A)',' A==B),I,J).
one_arg_pre(ini,ini,A,B,C,D,E,F,G,H,I,J,K,L) :- !,
        varset(A,M),
        true,
        diffv(M,G,N),
        difflist(N,C,D),
        create_arg(A,B,G,H,E,F,I,J,K,L).
one_arg_post(reg(A),reg,B,B,C,C,D,E,F,F,G,G) :- !,
        includev(B,D,E),
        true.
one_arg_post(mem,reg,A,B,C,D,E,F,G,G,H,I) :- !,
        (includev(B,E,F),
        true),
        (C=[B|J],
        J=[A|D],
        true),
        H=[move(B,A)|I],
        true.
one_arg_post(ini,reg,A,B,C,D,E,F,G,H,I,J) :- !,
        (includev(B,E,K),
        true),
        unify(B=A,K,F,C,D,G,H,I,J).
one_arg_post(reg(uni),mem,A,B,C,D,E,F,G,G,H,I) :- !,
        (includev(A,E,F),
        true),
        (C=[B|J],
        J=[A|D],
        true),
        H=[move(B,A)|I],
        true.
one_arg_post(reg(sf),mem,A,B,C,C,D,D,E,E,F,F) :- !.
one_arg_post(mem,mem,A,B,C,C,D,D,E,E,F,F) :- !.
one_arg_post(ini,mem,A,B,C,D,E,F,G,H,I,J) :- !,
        unify(B=A,E,F,C,D,G,H,I,J).
one_arg_post(reg(uni),ini,A,B,C,D,E,F,G,G,H,I) :- !,
        (includev(A,E,F),
        true),
        (C=[B|J],
        J=[A|D],
        true),
        H=[move(B,A)|I],
        true.
one_arg_post(reg(sf),ini,A,B,C,C,D,D,E,E,F,F) :- !.
one_arg_post(mem,ini,A,B,C,C,D,D,E,E,F,F) :- !.
one_arg_post(ini,ini,A,B,C,C,D,D,E,E,F,F) :- !.
head_moves_pre(A,B,C,D,E,F) :-
        A=..[G|H],
        I=0,
        head_moves_pre_2(H,I,B,D,E,F),
        sort(H,J),
        diffv(J,B,C).
head_moves_pre_2([],A,B,[],C,D) :- !,
        D=C.
head_moves_pre_2([A|B],C,D,E,F,G) :-
        inv(A,D),
        !,
        H is C+1,
        head_moves_pre_2(B,H,D,E,F,G).
head_moves_pre_2([A|B],C,D,[pref,r(C),A|E],F,G) :-
        'C'(F,move(r(C),A),H),
        I is C+1,
        head_moves_pre_2(B,I,D,E,H,G).
head_moves_post(A,B,C,D,E) :-
        head_moves_post_2(B,A,C,D,E).
head_moves_post_2([],A,[],B,C) :-
        C=B.
head_moves_post_2([A|B],C,[pref,A,D|E],F,G) :-
        head_reg(C,A,D),
        'C'(F,move(A,D),H),
        head_moves_post_2(B,C,E,H,G).
x_call_moves_pre(A,B,C,D,E,F) :-
        varset(A,G),
        diffv(G,B,H),
        x_call_moves_pre_2(H,A,C,D,E,F).
x_call_moves_pre_2([],A,B,B,C,D) :-
        D=C.
x_call_moves_pre_2([A|B],C,[pref,A,D|E],F,G,H) :-
        head_reg(C,A,D),
        'C'(G,move(A,D),I),
        x_call_moves_pre_2(B,C,E,F,I,H).
x_call_moves_post(A,B,C,D,E,F) :-
        x_call_moves_post_2(B,A,C,D,E,F).
x_call_moves_post_2([],A,B,B,C,D) :-
        D=C.
x_call_moves_post_2([A|B],C,[pref,D,A|E],F,G,H) :-
        head_reg(C,A,D),
        'C'(G,move(D,A),I),
        x_call_moves_post_2(B,C,E,F,I,H).
call_moves_pre(A,[],[],B,B,C,D) :- !,
        D=C.
call_moves_pre(A,[flag(B,reg)|C],[D|E],F,G,H,I) :- !,
        J is A+1,
        call_moves_pre(J,C,E,F,G,H,I).
call_moves_pre(A,[B|C],[D|E],[pref,D,r(A)|F],G,H,I) :-
        'C'(H,move(D,r(A)),J),
        K is A+1,
        call_moves_pre(K,C,E,F,G,J,I).
call_moves_post(A,[],[],B,B,C,D) :- !,
        D=C.
call_moves_post(A,[flag(B,reg)|C],[D|E],[pref,r(A),D|F],G,H,I) :- !,
        'C'(H,move(r(A),D),J),
        K is A+1,
        call_moves_post(K,C,E,F,G,J,I).
call_moves_post(A,[B|C],[D|E],F,G,H,I) :-
        J is A+1,
        call_moves_post(J,C,E,F,G,H,I).
perm(A,'$varlist'(B),C,D,E,F,G,H,I,J,K,L,M) :- !,
        true,
        vars_to_rename(A,J,N),
        true,
        intersectv(N,C,O),
        true,
        intersectv(O,H,P),
        (copy_term(P,Q),
        sort(Q,R)),
        update_mapping(P,R,S,D,E,F,G),
        init_extra_vars(P,R,S,B,[],H,I,J,K,L,M).
vars_to_rename(A,B,C) :-
        survive(A),
        !,
        vars_to_be_dereffed(A,B,D),
        bindset(A,B,E),
        unionv(D,E,C).
vars_to_rename(A,B,C) :-
        \+survive(A),
        !,
        vars_to_be_dereffed(A,B,C).
vars_to_be_dereffed(A,B,C) :-
        require(A,D),
        split_deref(D,E),
        varset(E,F),
        not_deref(F,B,C).
not_deref([],A,[]) :- !.
not_deref([A|B],C,[A|D]) :-
        \+implies(C,deref(A)),
        !,
        not_deref(B,C,D).
not_deref([A|B],C,D) :-
        not_deref(B,C,D).
update_mapping(A,B,C,D,E,F,G) :-
        map_terms(D,F,A,C),
        map_terms(C,B,F,H),
        sort(A,I),
        sort(D,J),
        diffv(I,J,K),
        map_terms(A,B,K,L),
        append(L,H,G),
        append(K,D,E).
init_extra_vars([],[],[],A,A,B,B,C,C,D,D) :- !.
init_extra_vars([A|B],[C|D],[E|F],G,H,I,J,K,L,M,N) :-
        init_extra_var(A,C,E,G,O,I,P,K,Q,M,R),
        init_extra_vars(B,D,F,O,H,P,J,Q,L,R,N).
init_extra_var(A,B,C,D,E,F,G,H,H,I,J) :-
        true,
        implies(H,deref(A)),
        !,
        (includev(B,F,G),
        true),
        (D=[pref|K],
        K=[C|L],
        L=[B|E],
        true),
        I=[move(C,B)|J],
        true.
init_extra_var(A,B,C,D,E,F,G,H,I,J,K) :-
        (includev(B,F,G),
        true),
        (D=[pref|L],
        L=[C|M],
        M=[B|E],
        true),
        (J=[deref(C,B)|K],
        true),
        update_formula(deref(A),H,I),
        true.
find_gperms(A,B) :-
        split(A,C,D),
        varset(C,E),
        gpermvars(D,E,F,[],G,[],B).
gpermvars(true,A,A,B,B,C,C) :- !.
gpermvars((A ',' B),C,D,E,F,G,H) :-
        gpermstep(A,C,I,E,J,G,K),
        gpermsurv(A,I,L,J,M),
        gpermvars(B,L,D,M,F,K,H).
gpermstep(A,B,C,D,D,E,F) :-
        varset(A,G),
        true,
        intersectv(G,D,H),
        (unionv(E,H,F),
        true),
        unionv(B,G,C),
        true.
gpermsurv(A,B,B,C,C) :-
        survive(A),
        !.
gpermsurv(A,B,B,C,D) :-
        \+survive(A),
        !,
        true,
        unionv(C,B,D),
        true.
efficient_entry(A,B,C,D,D,E,E) :-
        modal_entry(A,F),
        add_uninit_void(A,E,C,D,G),
        tree_trav_entry(F,G,B),
        !,
        true.
efficient_entry(A,A,B,C,C,D,D).
efficient_entry(A,B,C) :-
        modal_entry(A,D),
        tree_trav_entry(D,C,B),
        !,
        true.
efficient_entry(A,A,B).
tree_trav_entry(entry(A),B,A).
tree_trav_entry(mode(A,B,C),D,E) :-
        (   implies(D,A) ->
            tree_trav_entry(B,D,E)
        ;   tree_trav_entry(C,D,E)
        ).
add_uninit_void(A,B,C,D,E) :-
        var_args(A,F),
        term_dupset(A,G),
        diffv(F,G,H),
        diffv(H,B,I),
        uninit_set(D,J),
        diffv(I,J,K),
        make_uninit(K,L,true),
        intersectv(I,C,M),
        make_voids(M,N,L),
        union_formula(N,D,O),
        squeeze_conj(O,E).
make_uninit([],A,B) :-
        B=A.
make_uninit([A|B],C,D) :-
        co(uninit(either,A),C,E),
        make_uninit(B,E,D).
make_voids([],A,B) :-
        B=A.
make_voids([A|B],C,D) :-
        co(void(A),C,E),
        make_voids(B,E,D).
clause_allocate(A) :-
        clause_allocate(A,B,C).
clause_allocate(A,B,C) :-
        varlist(A,D),
        local_allocate(D,B,C).
clause_allocate(A,B,C) :-
        error(['Register allocation could not be done for the clause:',nl,A,nl,'because of a bug in the register allocation routine.']).
local_allocate(A) :-
        local_allocate(A,B,C).
local_allocate(A,B,C) :-
        usage(A,D),
        alloc_voids(D),
        find_perms(A,E),
        split_temps(D,E,F),
        alloc_temps(F,A),
        split_perms(D,G),
        alloc_perms(G,A),
        num_perms(G,C),
        env_needed(A,C,B),
        !.
varlist(A,B) :-
        varlist(A,B,[]).
varlist((A:-B),C,D) :-
        bodylist(B,C,D),
        !.
bodylist((A ',' B),C,D) :- !,
        bodylist(A,C,E),
        bodylist(B,E,D).
bodylist(A,B,C) :-
        goallist(A,B,C).
goallist('$varlist'(A),B,C) :- !,
        difflist(A,B,C).
goallist('$varlist'(A,B),C,D) :- !,
        insert(A,B,C,D).
goallist(A,B,C) :-
        anyregs(A),
        !,
        varbag(A,B,D),
        fence_if_die(A,D,C).
goallist(A,B,C) :-
        \+anyregs(A),
        !,
        (A=..[D|E],
        F=0),
        goallist(F,E,B,G),
        fence_if_die(A,G,C).
goallist(A,[],B,C) :-
        C=B.
goallist(A,[B|C],D,E) :-
        var(B),
        !,
        ('C'(D,pref,F),
        'C'(F,B,G),
        'C'(G,r(A),H)),
        I is A+1,
        goallist(I,C,H,E).
goallist(A,[B|C],D,E) :-
        nonvar(B),
        !,
        'C'(D,r(A),F),
        G is A+1,
        goallist(G,C,F,E).
fence_if_die(A,B,C) :-
        (survive(A),
        !),
        C=B.
fence_if_die(A,B,C) :-
        \+survive(A),
        !,
        'C'(B,fence,C).
env_needed(A,B,yes) :-
        B>0,
        !.
env_needed(A,B,yes) :-
        env_needed(A),
        !.
env_needed(A,B,no).
env_needed([A|B]) :-
        A==fence,
        \+trivial_moves(B).
env_needed([A|B]) :-
        env_needed(B).
trivial_moves([]).
trivial_moves([pref,A,A|B]) :-
        trivial_moves(B).
split_temps([],A,[]) :- !.
split_temps([A|B],C,[A|D]) :-
        get_usage(A,E,F,G),
        \+inv(E,C),
        !,
        split_temps(B,C,D).
split_temps([A|B],C,D) :-
        split_temps(B,C,D).
split_perms([],[]).
split_perms([A|B],[A|C]) :-
        get_usage(A,D,E,F),
        var(D),
        !,
        split_perms(B,C).
split_perms([A|B],C) :-
        split_perms(B,C).
usage(A,B) :-
        varset(A,C),
        init_usage(C,B),
        first_usage(A,1,B),
        length(A,D),
        reverse(A,E),
        last_usage(E,D,B).
init_usage([],[]) :- !.
init_usage([A|B],[var(C,D,A)|E]) :-
        init_usage(B,E).
first_usage([],A,B) :- !.
first_usage([A|B],C,D) :-
        var(A),
        !,
        E is C+1,
        find_usage(A,D,F,G),
        fix_it(C,F),
        first_usage(B,E,D).
first_usage([A|B],C,D) :-
        nonvar(A),
        !,
        E is C+1,
        first_usage(B,E,D).
last_usage([],A,B) :- !.
last_usage([A|B],C,D) :-
        var(A),
        !,
        E is C-1,
        find_usage(A,D,F,G),
        fix_it(C,G),
        last_usage(B,E,D).
last_usage([A|B],C,D) :-
        nonvar(A),
        !,
        E is C-1,
        last_usage(B,E,D).
find_usage(A,[var(B,C,D)|E],F,G) :-
        (   A==D ->
            F=C,
            G=B
        ;   find_usage(A,E,F,G)
        ).
fix_it(A,B) :-
        (   var(B) ->
            A=B
        ;   true
        ).
get_usage(var(A,B,C),C,B,A).
find_perms(A,B) :-
        permvars(A,[],C,[],D,[],B).
permvars([],A,A,B,B,C,C) :- !.
permvars([A|B],C,D,E,F,G,H) :-
        var(A),
        !,
        (includev(A,C,I),
        true),
        permstep(A,E,J,G,K),
        permvars(B,I,D,J,F,K,H).
permvars([A|B],C,D,E,F,G,H) :-
        A==fence,
        !,
        true,
        (unionv(E,C,I),
        true),
        permvars(B,C,D,I,F,G,H).
permvars([A|B],C,D,E,F,G,H) :-
        (nonvar(A),
        A\==fence),
        !,
        permvars(B,C,D,E,F,G,H).
permstep(A,B,B,C,D) :-
        true,
        inv(A,B),
        !,
        includev(A,C,D),
        true.
permstep(A,B,B,C,C) :- !.
alloc_perms(A,B) :-
        naive_alloc_perms(B).
naive_alloc_perms(A) :-
        reverse(A,B),
        C=0,
        naive_alloc_perms(B,C,D).
naive_alloc_perms([],A,B) :- !,
        B=A.
naive_alloc_perms([A|B],C,D) :-
        alloc_if_var(A,C,E),
        naive_alloc_perms(B,E,D).
alloc_if_var(A,B,C) :-
        (   var(A) ->
            C is B+1,
            A=p(B)
        ;   C=B
        ).
num_perms(A,B) :-
        C is 0-1,
        num_perms(A,C,D),
        B is D-C.
num_perms([],A,A).
num_perms([A|B],C,D) :-
        get_usage(A,p(E),F,G),
        max(C,E,H),
        num_perms(B,H,D).
alloc_temps(A,B) :-
        pref_closure(A,B),
        rest_temps(A,B,A).
pref_closure(A,B) :-
        pref_temps(A,B,A,0,C),
        pref_closure(A,B,C).
pref_closure(A,B,C) :-
        C>0,
        !,
        pref_closure(A,B).
pref_closure(A,B,C) :-
        C=0,
        !.
pref_temps([],A,B,C,C) :- !.
pref_temps([A|B],C,D,E,F) :-
        get_usage(A,G,H,I),
        ((   var(G),
            pref_allocate(G,C,D,H,I) ->
            J is E+1
        ;   J=E
        )),
        pref_temps(B,C,D,J,F).
pref_allocate(A,B,C,D,E) :-
        D=:=E,
        prefer(A,B,F),
        A=F.
pref_allocate(A,B,C,D,E) :-
        D=\=E,
        prefer(A,B,F),
        \+already_used(A,F,D,E,B,C),
        A=F.
rest_temps([],A,B) :- !.
rest_temps([A|B],C,D) :-
        get_usage(A,E,F,G),
        ((   var(E),
            rest_allocate(E,C,D,F,G) ->
            pref_closure(D,C)
        ;   true
        )),
        rest_temps(B,C,D).
rest_allocate(A,B,C,D,E) :-
        F=0,
        G=300,
        range(F,H,G),
        I=r(H),
        \+already_used(A,I,D,E,B,C),
        A=I.
already_used(A,B,C,D,E,F) :-
        usage_overlap(C,D,F,B),
        !.
already_used(A,B,C,D,E,F) :-
        reg_overlap(A,B,1,C,D,E),
        !.
reg_overlap(A,B,C,D,E,[F|G]) :-
        C=<D,
        H is C+1,
        reg_overlap(A,B,H,D,E,G).
reg_overlap(A,B,C,D,E,F) :-
        D<C,
        C<E,
        no_conflict(A,B,F,G),
        H is C+1,
        reg_overlap(A,B,H,D,E,G).
reg_overlap(A,B,C,D,E,[F|G]) :-
        D<C,
        C<E,
        B==F.
no_conflict(A,B,[C,D,E|F],F) :-
        pref(C),
        ((   A==D,
            B==E
        ;   A==E,
            B==D
        )),
        !.
no_conflict(A,B,[C|D],D) :-
        B\==C,
        !.
usage_overlap(A,B,[C|D],E) :-
        get_usage(C,F,G,H),
        nonvar(F),
        overlap(A,B,G,H),
        F=E,
        !.
usage_overlap(A,B,[C|D],E) :-
        usage_overlap(A,B,D,E).
overlap(A,B,C,D) :-
        A<C,
        C<B.
overlap(A,B,C,D) :-
        A<D,
        D<B.
overlap(A,B,C,D) :-
        A<C,
        D<B.
overlap(A,B,C,D) :-
        C<A,
        B<D.
prefer(A,[B,C,D|E],D) :-
        pref(B),
        A==C,
        temp_register(D).
prefer(A,[B,C,D|E],C) :-
        pref(B),
        A==D,
        temp_register(C).
prefer(A,[B|C],D) :-
        prefer(A,C,D).
pref(A) :-
        A==pref.
temp_register(A) :-
        nonvar(A),
        A=r(B),
        integer(B).
alloc_voids([]).
alloc_voids([A|B]) :-
        get_usage(A,C,D,E),
        ((   D=E ->
            C=r(void)
        ;   true
        )),
        alloc_voids(B).
ct_u(nonvar(A),B,B,C,C) :-
        true,
        inv(A,C),
        !.
ct_u(A,B,C,D,D) :-
        ctest(A,B,C).
rt_d(A,A,B,B,C,C,D,D,E,E) :-
        true,
        inv(A,E),
        !.
rt_d(A,B,C,D,E,F,G,H,I,I) :-
        rtest_deref(A,B,C,D,E,F,G,H).
rt_in_d(A,A,B,B,C,C,D,D,E,E) :-
        true,
        inv(A,E),
        !.
rt_in_d(A,B,C,D,E,F,G,H,I,I) :-
        rtest_in_deref(A,B,C,D,E,F,G,H).
unify(A=B,C,D,E,F,G) :-
        unify(A=B,C,D,H,E,F,G).
unify(A=B,C,D,E,F,G,H) :-
        unify(A=B,E,C,D,F,I,G,H).
unify(A=B,C,D,E,F,G,H,I) :-
        unify(A=B,D,E,C,[],F,G,H,I).
unify(A=B,C,D,E,F,G,H,I,J) :-
        varset(A=B,K),
        unify(A=B,K,C,D,E,F,G,H,fail,I,J).
unify_goal(A,B,C,D,E,F,G,H,I) :-
        unify(A,C,D,E,B,[],F,G,fail,H,I).
unify(A=B,C,D,E,F,G,H,I,J,K,L) :-
        D=M,
        true,
        uninit_set(H,N),
        diffv(M,N,O),
        grounds_in_form(H,P),
        rderef_set(H,Q),
        intersectv(Q,P,R),
        uninit_set_type(mem,H,S),
        unify_2(A,B,R,T,P,U,S,C,O,V,F,G,H,W,J,K,L),
        V=X,
        (varset(A=B,Y),
        unionv(X,Y,E)),
        intersectv(N,X,Z),
        remove_uninit(Z,W,A1),
        update_formula(A=B,M,A1,I).
unify((A ',' B),C,D,E,F,G,H,I,J,K,L) :-
        unify(A,C,D,M,F,N,H,O,J,K,P),
        unify(B,C,M,E,N,G,O,I,J,P,L).
unify_2(A,B,C,D,E,F,G,H,I,J,K,L,M,N,O,P,Q) :-
        (var(A),
        var(B)),
        !,
        unify_var(A,B,C,D,E,F,G,H,I,J,K,L,M,N,O,P,Q).
unify_2(A,B,C,D,E,F,G,H,I,J,K,L,M,N,O,P,Q) :-
        (var(A),
        nonvar(B)),
        !,
        unify_3(A,B,C,D,E,F,G,H,I,J,K,L,M,N,O,P,Q).
unify_2(A,B,C,D,E,F,G,H,I,J,K,L,M,N,O,P,Q) :-
        (nonvar(A),
        var(B)),
        !,
        unify_3(B,A,C,D,E,F,G,H,I,J,K,L,M,N,O,P,Q).
unify_2(A,B,C,D,E,F,G,H,I,J,K,L,M,N,O,P,Q) :-
        (nonvar(A),
        nonvar(B)),
        !,
        unify_nonvar(A,B,C,D,E,F,G,H,I,J,K,L,M,N,O,P,Q).
unify_nonvar(A,B,C,D,E,F,G,H,I,J,K,L,M,N,O,P,Q) :-
        (functor(A,R,S),
        functor(B,R,S)),
        !,
        unify_nonvar(A,B,1,S,C,D,E,F,G,H,I,J,K,L,M,N,O,P,Q).
unify_nonvar(A,B,C,C,D,D,E,F,G,G,H,H,I,J,K,L,M) :-
        (L=[fail|M],
        true),
        update_formula(fail,I,J),
        true.
unify_nonvar(A,B,C,D,E,E,F,F,G,H,I,I,J,J,K,K,L,M,M) :-
        C>D,
        !.
unify_nonvar(A,B,C,D,E,F,G,H,I,J,K,L,M,N,O,P,Q,R,S) :-
        C=<D,
        !,
        arg(C,A,T),
        arg(C,B,U),
        unify_2(T,U,E,V,G,W,I,J,K,X,M,Y,O,Z,Q,R,A1),
        B1 is C+1,
        unify_nonvar(A,B,B1,D,V,F,W,H,I,J,X,L,Y,N,Z,P,Q,A1,S).
unify_3(A,B,C,D,E,F,G,H,I,J,K,L,M,N,O,P,Q) :-
        true,
        \+inv(A,I),
        !,
        uninit_unify(A,B,nonlast,R,C,D,E,F,G,H,I,S,K,L,M,N,P,Q),
        includev(A,S,J),
        true.
unify_3(A,B,C,D,E,F,G,H,I,J,K,L,M,N,O,P,Q) :-
        true,
        inv(A,E),
        !,
        init_unify(A,B,nonlast,R,C,D,E,F,G,H,I,J,K,L,M,N,O,P,Q).
unify_3(A,B,C,D,E,F,G,H,I,J,K,L,M,N,O,P,Q) :-
        unify_depth(A,B,R,S,T),
        init_unify(A,R,nonlast,U,C,V,E,W,G,H,I,X,K,Y,M,Z,O,P,A1),
        unify_3_conj(T,V,D,W,F,G,H,X,J,Y,L,Z,N,O,A1,Q).
unify_3_conj(true,A,A,B,B,C,D,E,E,F,F,G,G,H,I,I).
unify_3_conj((A=B ',' C),D,E,F,G,H,I,J,K,L,M,N,O,P,Q,R) :-
        unify_2(A,B,D,S,F,T,H,I,J,U,L,V,N,W,P,Q,X),
        unify_3_conj(C,S,E,T,G,H,I,U,K,V,M,W,O,P,X,R).
unify_var(A,B,C,D,E,F,G,H,I,J,K,L,M,N,O,P,Q) :-
        true,
        (inv(A,I),
        inv(B,I)),
        !,
        unify_var_i(A,B,C,D,E,F,G,H,I,J,K,L,M,N,O,P,Q).
unify_var(A,B,C,C,D,D,E,F,G,H,I,J,K,L,M,N,O) :-
        true,
        (inv(A,G),
        \+inv(B,G)),
        !,
        uninit_dest(B,P,Q,E),
        cond_pref(Q,I,R),
        (R=[A|S],
        S=[B|J],
        true),
        map_formula(A,B,K,L),
        cond_pragma_tag(Q,B,N,T),
        (T=[move(A,P)|O],
        true),
        includev(B,G,H),
        true.
unify_var(A,B,C,C,D,D,E,F,G,H,I,J,K,L,M,N,O) :-
        true,
        (\+inv(A,G),
        inv(B,G)),
        !,
        uninit_dest(A,P,Q,E),
        cond_pref(Q,I,R),
        (R=[B|S],
        S=[A|J],
        true),
        map_formula(B,A,K,L),
        cond_pragma_tag(Q,A,N,T),
        (T=[move(B,P)|O],
        true),
        includev(A,G,H),
        true.
unify_var(A,B,C,D,E,F,G,H,I,J,K,L,M,N,O,P,Q) :-
        true,
        (\+inv(A,I),
        \+inv(B,I)),
        !,
        unify_var_u(A,B,C,D,E,F,G,I,J,K,L,M,N,P,Q).
cond_pref(yes,A,B) :- !,
        A=[pref|B],
        true.
cond_pref(no,A,A) :- !,
        true.
cond_pragma_tag(yes,A,B,B).
cond_pragma_tag(no,A,B,C) :-
        pragma_tag(A,var,B,C).
uninit_dest(A,A,yes,B) :-
        true,
        \+inv(A,B),
        !.
uninit_dest(A,[A],no,B) :-
        true,
        inv(A,B),
        !.
map_formula(A,B,C,D) :-
        map_terms([A],[B],C,E),
        union_formula(C,E,D).
unify_var_i(A,B,C,D,E,F,G,H,I,J,K,L,M,N,O,P,Q) :-
        true,
        atomic_value(M,A,R),
        !,
        unify_2(B,R,C,D,E,F,G,H,I,J,K,L,M,N,O,P,Q).
unify_var_i(A,B,C,D,E,F,G,H,I,J,K,L,M,N,O,P,Q) :-
        true,
        atomic_value(M,B,R),
        !,
        unify_2(A,R,C,D,E,F,G,H,I,J,K,L,M,N,O,P,Q).
unify_var_i(A,B,C,C,D,D,E,F,G,G,H,I,J,K,L,M,N) :-
        ctest(atomic(A),J,O),
        ctest(atomic(B),O,P),
        !,
        rtest_in_deref(A,Q,H,R,P,S,M,T),
        rtest_in_deref(B,U,R,V,S,K,T,W),
        (V=[Q|X],
        X=[U|I],
        true),
        true,
        W=[equal(Q,U,L)|N],
        true.
unify_var_i(A,B,C,D,E,F,G,H,I,J,K,L,M,N,O,P,Q) :-
        true,
        unify_flag(M,A,R),
        unify_flag(M,B,S),
        unify_var_i(R,S,A,B,C,D,E,F,G,H,I,J,K,L,M,N,O,P,Q).
unify_var_i(var,nonvar,A,B,C,C,D,D,E,F,G,G,H,I,J,K,L,M,N) :- !,
        rtest_in_deref(A,O,H,P,J,Q,M,R),
        rtest_in(trail(O),O,Q,S,L,R,T),
        (P=[B|U],
        U=[O|I],
        true),
        pragma_tag_form(O,S,K,T,V),
        V=[move(B,[O])|N],
        true.
unify_var_i(nonvar,var,A,B,C,C,D,D,E,F,G,G,H,I,J,K,L,M,N) :- !,
        rtest_in_deref(B,O,H,P,J,Q,M,R),
        rtest_in(trail(O),O,Q,S,L,R,T),
        (P=[A|U],
        U=[O|I],
        true),
        pragma_tag_form(O,S,K,T,V),
        V=[move(A,[O])|N],
        true.
unify_var_i(A,B,C,D,E,E,F,F,G,H,I,I,J,K,L,M,N,O,P) :-
        explicit_deref(C,Q,G,J,R,L,S,O,T),
        explicit_deref(D,U,G,R,V,S,W,T,X),
        (V=[Q|Y],
        Y=[U|Z],
        true),
        fence_if_nosurvive(Z,K),
        true,
        (X=[unify(Q,U,A,B,N)|P],
        true),
        remove_vars(W,M).
explicit_deref(A,B,C,D,E,F,F,G,H) :-
        true,
        (var(A),
        \+memberv_conj(deref(A),F),
        \+memberv_conj(rderef(A),F)),
        !,
        (D=[pref|I],
        I=[A|J],
        J=[B|E],
        true),
        G=[deref(A,B)|H],
        true.
explicit_deref(A,[A],B,C,C,D,D,E,E) :-
        true,
        (var(A),
        inv(A,B)),
        !.
explicit_deref(A,A,B,C,C,D,D,E,E).
fence_if_nosurvive(A,A) :-
        survive('$unify'(B,C)),
        !.
fence_if_nosurvive(A,B) :-
        \+survive('$unify'(C,D)),
        !,
        A=[fence|B],
        true.
unify_flag(A,B,nonvar) :-
        implies(A,nonvar(B)),
        !.
unify_flag(A,B,var) :-
        implies(A,var(B)),
        !.
unify_flag(A,B,any).
unify_var_u(A,B,C,C,D,D,E,F,G,H,I,J,K,L,M) :-
        true,
        (inv(A,E),
        inv(B,E)),
        !,
        (includev(A,F,N),
        includev(B,N,G),
        true),
        (update_formula(deref(A),J,O),
        update_formula(deref(B),O,P),
        update_formula(var(A),P,Q),
        update_formula(var(B),Q,K),
        true),
        (H=[A|R],
        R=[pref|S],
        S=[A|T],
        T=[B|I],
        true),
        pragma_tag(A,var,L,U),
        (U=[move(A,[A])|V],
        true),
        pragma_tag(B,var,V,W),
        W=[move(A,[B])|M],
        true.
unify_var_u(A,B,C,C,D,D,E,F,G,H,I,J,K,L,M) :-
        true,
        (inv(A,E),
        \+inv(B,E)),
        !,
        (includev(A,F,N),
        includev(B,N,G),
        true),
        (update_formula(deref(A),J,O),
        update_formula(deref(B),O,P),
        update_formula(var(A),P,Q),
        update_formula(var(B),Q,K),
        true),
        (H=[A|R],
        R=[pref|S],
        S=[A|T],
        T=[B|I],
        true),
        pragma_tag(A,var,L,U),
        (U=[move(A,[A])|V],
        true),
        V=[move(A,B)|M],
        true.
unify_var_u(A,B,C,C,D,D,E,F,G,H,I,J,K,L,M) :-
        true,
        (\+inv(A,E),
        inv(B,E)),
        !,
        (includev(A,F,N),
        includev(B,N,G),
        true),
        (update_formula(deref(A),J,O),
        update_formula(deref(B),O,P),
        update_formula(var(A),P,Q),
        update_formula(var(B),Q,K),
        true),
        (H=[pref|R],
        R=[B|S],
        S=[A|T],
        T=[A|I],
        true),
        (L=[move(B,A)|U],
        true),
        pragma_tag(A,var,U,V),
        V=[move(A,[A])|M],
        true.
unify_var_u(A,B,C,C,D,D,E,F,G,H,I,J,J,K,L) :-
        true,
        (\+inv(A,E),
        \+inv(B,E)),
        !,
        new_var_nf(A,B,F,G,H,I,K,L).
uninit_unify(A,B,C,[D|E],F,F,G,G,H,I,J,K,L,M,N,O,P,Q) :-
        compound(B),
        !,
        uninit_bind(A,B,H,L,R,N,S,P,T),
        writemode(C,A,B,D,E,H,I,J,K,R,M,S,O,T,Q).
uninit_unify(A,B,C,D,E,E,F,F,G,H,I,I,J,K,L,M,N,O) :-
        atomic(B),
        !,
        uninit_bind(A,B,G,J,K,L,M,N,O).
uninit_unify(A,B,C,D,E,F,G,H,I,J,K,L,M,N,O,P,Q,R) :-
        var(B),
        !,
        unify_var(A,B,E,F,G,H,I,J,K,L,M,N,O,P,S,Q,R).
uninit_bind(A,B,C,D,E,F,G,H,I) :-
        (D=[A|E],
        true),
        make_word(B,J),
        uninit_move(J,A,C,F,K,H,I),
        term_formula(A,B,K,G).
uninit_move(A,B,C,D,E,F,G) :-
        true,
        \+inv(B,C),
        !,
        (update_formula(deref(B),D,E),
        true),
        F=[move(A,B)|G],
        true.
uninit_move(A,B,C,D,D,E,F) :-
        true,
        inv(B,C),
        !,
        pragma_tag(B,var,E,G),
        G=[move(A,[B])|F],
        true.
term_formula(A,B,C,D) :-
        nonvar(B),
        !,
        functor(B,E,F),
        update_formula('$name_arity'(A,E,F),C,D),
        true.
term_formula(A,B,C,C) :-
        var(B),
        !.
init_unify(A,B,C,D,E,F,G,H,I,J,K,L,M,N,O,P,Q,R,S) :-
        O=T,
        true,
        split_formula(U,K,A=B,T,V,W),
        xinit_unify(A,B,C,D,E,F,G,H,I,J,K,L,M,N,V,X,Q,R,S),
        X=Y,
        combine_formula(Y,W,P).
xinit_unify(A,B,C,[D|E],F,G,H,I,J,K,L,M,N,O,P,Q,R,S,T) :-
        atomic(B),
        ct_u(nonvar(A),P,U,H,V),
        !,
        rtest_deref(A,W,N,X,U,Y,S,Z),
        unify_rm(W,B,C,E,no,F,G,V,I,J,K,L,M,X,O,Y,Q,R,Z,T).
xinit_unify(A,B,C,[D|E],F,G,H,I,J,K,L,M,N,O,P,Q,R,S,T) :-
        compound(B),
        ct_u(nonvar(A),P,U,H,V),
        !,
        rtest_deref(A,W,N,X,U,Y,S,Z),
        term_test(B,W,A1),
        rtest(A1,W,Y,B1,R,Z,C1),
        unify_rm(W,B,C,E,no,F,G,V,I,J,K,L,M,X,O,B1,Q,R,C1,T).
xinit_unify(A,B,C,[D|E],F,G,H,I,J,K,L,M,N,O,P,Q,R,S,T) :-
        nonvar(B),
        ctest(var(A),P,U),
        !,
        rtest_deref(A,V,N,W,U,X,S,Y),
        unify_wm(V,B,C,E,F,G,H,I,J,K,L,M,W,O,X,Q,R,Y,T).
xinit_unify(A,B,C,[D|E],F,F,G,G,H,I,J,J,K,L,M,N,O,P,Q) :-
        atomic(B),
        !,
        rtest_deref(A,R,K,S,M,T,P,U),
        rtest_in(trail_if_var(R),R,T,N,O,U,V),
        term_tag(B,W),
        make_word(B,X,Y),
        true,
        (S=[R|L],
        true),
        V=[unify_atomic(R,Y,O)|Q],
        true.
xinit_unify(A,B,C,[D|E],F,G,H,I,J,K,L,M,N,O,P,Q,R,S,T) :-
        nonvar(B),
        !,
        rtest_deref(A,U,N,V,P,W,S,X),
        term_tag(B,Y),
        term_test(B,U,Z),
        true,
        (V=[U|A1],
        true),
        (X=[switch(Y,U,B1,C1,R)|D1],
        true),
        W=E1,
        true,
        update_formula(var(U),E1,F1),
        (D1=[label(B1)|G1],
        true),
        unify_wm(U,B,C,E,F,H1,H,I1,J,[],L,J1,A1,K1,F1,L1,R,G1,M1),
        (M1=[jump(N1)|O1],
        true),
        update_formula(Z,E1,P1),
        (O1=[label(C1)|Q1],
        true),
        unify_rm(U,B,C,E,yes,H1,G,I1,I,J,K,L,M,K1,O,P1,R1,R,Q1,S1),
        (S1=[jump(N1)|T1],
        true),
        (T1=[label(N1)|T],
        true),
        intersect_formula(L1,R1,Q).
xinit_unify(A,B,C,[D|E],F,G,H,I,J,K,L,M,N,O,P,Q,R,S,T) :-
        var(B),
        !,
        unify_var(A,B,F,G,H,I,J,K,L,M,N,O,P,Q,R,S,T).
unify_wm(A,B,C,D,E,F,G,H,I,J,K,L,M,N,O,P) :-
        unify_wm(A,B,C,D,I,J,K,L,M,[],E,Q,N,O,F,G,P,H,[]).
unify_rm(A,B,C,D,E,F,G,H,I,J,K,L,M,N,O,P,Q,R,S) :-
        unify_rm(A,B,C,D,E,I,J,K,L,M,N,O,P,Q,R,F,G,S,H,[]).
unify_rm(A,B,C,D,E,F,G,H,I,J,K,L,M,N,O,P,Q,R,S,T) :-
        structure(B),
        !,
        (N=[A|U],
        true),
        (functor(B,V,W),
        B=..[V|X]),
        rtest_in('$name_arity'(A,V,W),A,P,Y,R,S,Z),
        unify_args(X,1,A,D,E,F,G,H,I,J,K,L,M,U,O,Y,Q,R,Z,T,structure).
unify_rm(A,B,C,D,E,F,G,H,I,J,K,L,M,N,O,P,Q,R,S,T) :-
        cons(B),
        !,
        (N=[A|U],
        true),
        (B=[V|W],
        X=[V,W]),
        unify_args(X,0,A,D,E,F,G,H,I,J,K,L,M,U,O,P,Q,R,S,T,cons).
unify_rm(A,B,C,D,E,F,F,G,G,H,I,J,J,K,L,M,N,O,P,Q) :-
        atom(B),
        !,
        (K=[A|L],
        true),
        rtest_in('$name_arity'(A,B,0),A,M,N,O,P,Q).
unify_rm(A,B,C,D,E,F,F,G,G,H,I,J,J,K,L,M,N,O,P,Q) :-
        number(B),
        !,
        (K=[A|L],
        true),
        rtest_in('$name_arity'(A,B,0),A,M,N,O,P,Q).
unify_wm(A,B,C,[D|E],F,F,G,G,H,I,J,K,L,M,N,O,P,Q,R) :-
        compound(B),
        !,
        (L=[A|S],
        true),
        rtest_in(trail(A),A,N,T,P,Q,U),
        term_tag(B,V),
        pragma_tag(A,var,U,W),
        (W=[move(V^r(h),[A])|X],
        true),
        writemode(C,A,B,D,E,H,I,J,K,S,M,T,O,X,R).
unify_wm(A,B,C,D,E,E,F,F,G,H,I,I,J,K,L,M,N,O,P) :-
        atomic(B),
        !,
        (J=[A|K],
        true),
        term_tag(B,Q),
        rtest_in(trail(A),A,L,M,N,O,R),
        pragma_tag(A,var,R,S),
        S=[move(Q^B,[A])|P],
        true.
unify_args(A,B,C,D,E,F,G,H,I,J,K,L,M,N,O,P,Q,R,S,T,U) :-
        unify_args([],A,B,C,D,E,F,G,H,I,J,K,L,M,N,O,P,Q,R,S,T,U).
unify_args([],[],A,B,C,D,E,E,F,F,G,H,I,I,J,J,K,K,L,M,M,N) :- !.
unify_args(A,[B],C,D,E,no,F,G,H,I,J,K,L,M,N,O,P,Q,R,S,T,U) :- !,
        unify_arg(A,V,B,C,D,nonlast,E,F,G,H,I,J,K,L,M,N,O,P,Q,R,S,T,U).
unify_args(A,[B],C,D,E,yes,F,G,H,I,J,K,L,M,N,O,P,Q,R,S,T,U) :- !,
        unify_arg(A,V,B,C,D,last,E,F,G,H,I,J,K,L,M,N,O,P,Q,R,S,T,U).
unify_args(A,[B,C|D],E,F,G,H,I,J,K,L,M,N,O,P,Q,R,S,T,U,V,W,X) :- !,
        unify_arg(A,Y,B,E,F,nonlast,Z,I,A1,K,B1,M,N,O,C1,Q,D1,S,E1,U,V,F1,X),
        G1 is E+1,
        unify_args(Y,[C|D],G1,F,G,H,A1,J,B1,L,M,N,C1,P,D1,R,E1,T,U,F1,W,X).
unify_arg(A,B,C,D,E,F,G,H,I,J,K,L,M,N,O,P,Q,R,S,T,U,V,W) :-
        var(C),
        true,
        \+inv(C,N),
        true,
        \+inv(C,L),
        !,
        move_arg(A,B,E,D,C,H,I,J,K,N,X,P,Q,R,S,U,V,W),
        sort(X,O).
unify_arg(A,B,C,D,E,F,G,H,I,J,K,L,M,N,O,P,Q,R,S,T,U,V,W) :-
        move_arg(A,B,E,D,X,H,Y,J,Z,N,A1,P,B1,R,C1,U,D1,W),
        init_unify(X,C,F,G,Y,I,Z,K,L,M,A1,O,B1,Q,C1,S,T,D1,V).
move_arg([A|B],B,C,D,A,E,E,F,F,G,G,H,H,I,I,J,J,K).
move_arg([],[],A,B,C,D,E,F,G,H,I,J,K,L,M,N,O,P) :-
        move_arg(A,B,C,D,E,F,G,H,I,J,K,L,M,N,O,P).
move_arg(A,B,C,D,E,F,G,H,I,J,K,L,M,N,O,P) :-
        true,
        pragma_tag(A,P,N,Q),
        pragma_align(A,B,Q,R),
        (R=[move([A+B],C)|O],
        true),
        (J=[A|S],
        S=[C|K],
        true),
        (includev(C,H,I),
        true),
        gnd_drf_update(C,A,D,E,F,G,L,M).
pragma_tag(A,B,C,D) :-
        tag(B,E),
        C=[pragma(tag(A,E))|D],
        true.
pragma_tag_form(A,B,B,C,D) :-
        true,
        get_tag(B,A,E),
        !,
        C=[pragma(tag(A,E))|D],
        true.
pragma_tag_form(A,B,B,C,C).
pragma_align(A,B,C,C).
gnd_drf_update(A,B,C,D,E,F,G,H) :-
        true,
        inv(B,E),
        !,
        (includev(A,E,F),
        true),
        combine_formula(ground(A),G,I),
        drf_update(A,B,C,D,I,H).
gnd_drf_update(A,B,C,C,D,D,E,E).
drf_update(A,B,C,D,E,F) :-
        true,
        inv(B,C),
        !,
        (includev(A,C,D),
        true),
        combine_formula(rderef(A),E,F).
drf_update(A,B,C,C,D,D).
create_arg(A,A,B,B,C,C,D,D,E,E) :-
        var(A),
        true,
        inv(A,B),
        !.
create_arg(A,B,C,D,E,F,G,G,H,I) :-
        var(A),
        true,
        \+inv(A,C),
        !,
        new_var_nf(A,B,C,D,E,F,H,I).
create_arg(A,B,C,C,D,D,E,E,F,F) :-
        atomic(A),
        !,
        make_word(A,B).
create_arg(A,B,C,D,E,F,G,H,I,J) :-
        compound(A),
        !,
        term_formula(B,A,G,K),
        combine_formula(deref(B),K,H),
        (E=[B|L],
        true),
        (includev(B,C,M),
        true),
        make_word(A,N),
        (I=[move(N,B)|O],
        true),
        M=P,
        true,
        uninit_set(H,Q),
        intersectv(P,Q,R),
        diffv(P,R,S),
        uninit_set_type(mem,H,T),
        writemode(A,T,S,U,L,F,O,J),
        U=V,
        unionv(V,R,D).
new_var_nf(A,B,C,D,E,F,G) :-
        (includev(A,B,C),
        true),
        (D=[A|H],
        H=[A|E],
        true),
        tag(var,I),
        (F=[move(I^r(h),A)|J],
        true),
        (J=[pragma(push(variable))|K],
        true),
        (K=[push(A,r(h),1)|G],
        true),
        true.
new_var_nf(A,B,C,D,E,F,G,H) :-
        A\==B,
        !,
        (includev(A,C,I),
        includev(B,I,D),
        true),
        (E=[A|J],
        J=[pref|K],
        K=[A|L],
        L=[B|M],
        M=[B|F],
        true),
        tag(var,N),
        (G=[move(N^r(h),A)|O],
        true),
        (O=[move(N^r(h),B)|P],
        true),
        (P=[pragma(push(variable))|Q],
        true),
        (Q=[push(B,r(h),1)|H],
        true),
        true.
new_var_nf(A,B,C,D,E,F,G,H) :-
        A==B,
        !,
        new_var_nf(A,C,D,E,F,G,H).
new_var(A,B,C,D,E,F,G,H,I) :-
        combine_formula((deref(A)',' var(A)),F,G),
        new_var_nf(A,B,C,D,E,H,I).
new_var(A,B,C,D,E,F,G,H,I,J) :-
        A\==B,
        !,
        combine_formula((deref(A)',' var(A)',' deref(B)',' var(B)),G,H),
        new_var_nf(A,B,C,D,E,F,I,J).
new_var(A,B,C,D,E,F,G,H,I,J) :-
        A==B,
        !,
        new_var(A,C,D,E,F,G,H,I,J).
new_umemvar_nf(A,B,C,D,E,F,G) :-
        (includev(A,B,C),
        true),
        (D=[A|H],
        H=[A|E],
        true),
        tag(var,I),
        (F=[move(I^r(h),A)|J],
        true),
        (J=[adda(r(h),1,r(h))|G],
        true),
        true.
new_vars(A,B,C,D,E,F,G,H,I) :-
        sort(A,J),
        true,
        diffv(J,B,K),
        true,
        uninit_set_type(mem,F,L),
        uninit_set_type(reg,F,M),
        diffv(K,M,N),
        new_var_list(N,L,B,C,D,E,F,G,H,I).
new_var_list([],A,B,B,C,C,D,D,E,E).
new_var_list([A|B],C,D,E,F,G,H,I,J,K) :-
        inv(A,C),
        !,
        new_umemvar_nf(A,D,L,F,M,J,N),
        new_var_list(B,C,L,E,M,G,H,I,N,K).
new_var_list([A|B],C,D,E,F,G,H,I,J,K) :-
        \+inv(A,C),
        !,
        new_var(A,D,L,F,M,H,N,J,O),
        new_var_list(B,C,L,E,M,G,N,I,O,K).
writemode(A,B,C,D,E,F,G,H) :-
        writemode(nonlast,none,A,I,J,B,[],C,D,E,F,true,K,G,H).
writemode(last,A,B,C,D,E,F,G,G,H,H,I,I,J,K) :- !,
        J=[jump(C)|K],
        true.
writemode(nonlast,A,B,C,D,E,F,G,H,I,J,K,L,M,N) :- !,
        (M=[pragma(push(term(O)))|P],
        true),
        b_writemode(B,D,E,F,G,H,I,J,K,L,P,N,A,0,O).
b_writemode(A,B,C,D,E,F,G,H,I,J,K,L,M,N,O) :-
        structure(A),
        !,
        tag(atom,P),
        functor(A,Q,R),
        (K=[pragma(push(structure(R)))|S],
        true),
        (S=[push(P^ (Q/R),r(h),1)|T],
        true),
        A=..[Q|U],
        V is R+1,
        W=V,
        true,
        X is N+1,
        (Y is N+W,
        true),
        fill_slots(U,Z,C,D,E,A1,G,B1,I,C1,T,D1,M),
        b_writeargs(U,X,Z,B,C,D,A1,F,B1,H,C1,J,D1,L,M,Y,O).
b_writemode(A,B,C,D,E,F,G,H,I,J,K,L,M,N,O) :-
        cons(A),
        !,
        (A=[P|Q],
        R=[P,Q]),
        S=2,
        true,
        T=N,
        (U is N+S,
        true),
        (K=[pragma(push(cons))|V],
        true),
        fill_slots(R,W,C,D,E,X,G,Y,I,Z,V,A1,M),
        b_writeargs(R,T,W,B,C,D,X,F,Y,H,Z,J,A1,L,M,U,O).
b_writemode(A,[],B,C,D,D,E,E,F,F,G,G,H,I,I) :-
        atomic(A),
        !.
b_writemode(A,[],B,C,D,D,E,E,F,F,G,G,H,I,I) :-
        var(A),
        !.
b_writeargs([],A,[],[],B,C,D,D,E,E,F,F,G,G,H,I,I) :- !.
b_writeargs([A],B,[C],[D|E],F,G,H,I,J,K,L,M,N,O,P,Q,R) :- !,
        true,
        C is Q-B,
        (N=[label(D)|S],
        true),
        b_writemode(A,E,F,G,H,I,J,K,L,M,S,O,P,Q,R).
b_writeargs([A,B|C],D,[E|F],G,H,I,J,K,L,M,N,O,P,Q,R,S,T) :- !,
        true,
        E is S-D,
        U is D+1,
        b_writemode(A,V,H,I,J,W,L,X,N,Y,P,Z,R,S,A1),
        b_writeargs([B|C],U,F,G,H,I,W,K,X,M,Y,O,Z,Q,R,A1,T).
fill_slots([],[],A,B,C,C,D,D,E,E,F,F,G) :- !.
fill_slots([A|B],[C|D],E,F,G,H,I,J,K,L,M,N,O) :- !,
        make_word(A,C,P),
        initialize_var(A,P,E,F,G,Q,I,R,K,S,M,T,O),
        fill_slots(B,D,E,F,Q,H,R,J,S,L,T,N,O).
make_word(A,B,C^ (r(h)+B)) :-
        compound(A),
        term_tag(A,C),
        !.
make_word(A,B,C^A) :-
        atomic(A),
        term_tag(A,C),
        !.
make_word(A,B,A) :-
        var(A),
        !.
make_word(A,B^r(h)) :-
        compound(A),
        term_tag(A,B),
        !.
make_word(A,B^A) :-
        atomic(A),
        term_tag(A,B),
        !.
make_word(A,A) :-
        var(A),
        !.
initialize_var(A,B,C,D,E,F,G,H,I,J,K,L,M) :-
        is_uninit_mem(A,C,E,N,I,O),
        !,
        remove_uninit(mem,[A],O,P),
        combine_formula(var(A),P,J),
        (G=[A|Q],
        Q=[A|H],
        true),
        (includev(A,N,F),
        true),
        pragma_tag(A,var,K,R),
        (R=[move(A,[A])|S],
        true),
        S=[push(B,r(h),1)|L],
        true.
initialize_var(A,B,C,D,E,F,G,H,I,J,K,L,M) :-
        var(A),
        true,
        \+inv(A,E),
        !,
        tag(var,N),
        (G=[A|O],
        O=[A|P],
        true),
        (K=[move(N^r(h),A)|Q],
        true),
        push_if_init(A,B,C,D,E,F,P,H,I,J,Q,L,M).
initialize_var(A,B,C,D,E,E,F,G,H,H,I,J,K) :-
        var(A),
        true,
        inv(A,E),
        !,
        (F=[A|G],
        true),
        I=[push(B,r(h),1)|J],
        true.
initialize_var(A,B,C,D,E,E,F,F,G,G,H,I,J) :-
        nonvar(A),
        !,
        H=[push(B,r(h),1)|I],
        true.
is_uninit_mem(A,B,C,C,D,D) :-
        var(A),
        true,
        true,
        (inv(A,B),
        \+inv(A,C)),
        !.
is_uninit_mem(A,B,C,C,D,E) :-
        var(A),
        ctest(uninit(mem,A),D,E),
        !.
push_if_init(A,B,C,D,E,E,F,F,G,H,I,J,K) :-
        true,
        inv(A,D),
        !,
        (I=[adda(r(h),1,r(h))|J],
        true),
        true,
        combine_formula(uninit(mem,A,[K]),G,H).
push_if_init(A,B,C,D,E,F,G,G,H,I,J,K,L) :-
        true,
        \+inv(A,D),
        !,
        (J=[push(B,r(h),1)|K],
        true),
        (includev(A,E,F),
        true),
        combine_formula((var(A)',' deref(A)),H,I).
unify_depth(A,B,C,D,E) :-
        unify_depth_2(0,B,C,F,true,G,[]),
        sort(G,D),
        flat_conj(F,E).
unify_depth_2(A,B,C,D,D,E,E) :-
        simple(B),
        !,
        C=B.
unify_depth_2(A,B,C,D,E,F,G) :-
        A>=2,
        !,
        (D= (H=B ',' I),
        true),
        (I= (H=C ',' E),
        true),
        (F=[C|G],
        true),
        true.
unify_depth_2(A,B,C,D,E,F,G) :-
        functor(B,H,I),
        functor(C,H,I),
        J is A+1,
        unify_depth_2(1,I,J,B,C,D,E,F,G).
unify_depth_2(A,B,C,D,E,F,F,G,G) :-
        A>B,
        !.
unify_depth_2(A,B,C,D,E,F,G,H,I) :-
        A=<B,
        !,
        arg(A,D,J),
        arg(A,E,K),
        unify_depth_2(C,J,K,F,L,H,M),
        N is A+1,
        unify_depth_2(N,B,C,D,E,L,G,M,I).
