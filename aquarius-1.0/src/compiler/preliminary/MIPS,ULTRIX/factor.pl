factor_ptrees(Ps, Ps) :- \+compile_option(factor), !.
factor_ptrees([], []) :-   compile_option(factor), !.
factor_ptrees([D|Ps], [D|FPs]) :- compile_option(factor),
	directive(D), !,
	factor_ptrees(Ps, FPs).
factor_ptrees([P|Ps], [FP|FPs]) :- compile_option(factor), !,
	factor_dlist(P, DP),
	get_factor_args(P, Args),
	factor_args_ptree(Args, DP, FP),
	factor_ptrees(Ps, FPs).
factor_dlist(ptree(NaAr,Cls,M,D), ptree(NaAr,Cls,M,ND)) :-
	factor_ptrees(D, ND).
factor_args_ptree([], P, P).
factor_args_ptree([N|Args], ptree(NaAr,Cls,M,D), ptree(NaAr,NCls,M,ND)) :-
	factor_arg_cls(NaAr, N, Cls, NCls, M, Ptrees, []),
	factor_args_ptrees(Args, Ptrees, ND, D).
factor_args_ptrees(_, [], Link, Link).
factor_args_ptrees(Args, [P|Ptrees], [NP|NPtrees], Link) :-
	factor_args_ptree(Args, P, NP),
	factor_args_ptrees(Args, Ptrees, NPtrees, Link).
factor_arg_cls(NaAr, N, Cls, NewCls, Mode, Ptrees, Link) :-
	check_arity(Cls, N),
	get_arg(Cls, N, Args),
	solution_order(Args, OrderArgs),
	collect_info(NaAr, OrderArgs, Info, MsgList),
	cons(Info),
	check_heuristic(MsgList),
	!,
	transform(Cls, 1, N, Info, NewCls, DummyProcs),
	keysort(DummyProcs, SortProcs),
	collect_ptrees(SortProcs, N, Mode, Ptrees, Link).
factor_arg_cls(_NaAr, _N, Cls, Cls, _Mode, Link, Link).
solution_order(Args, Args).
check_heuristic(MsgList) :-
	keysort(MsgList, Sort),
	\+adjacent_nontrivial(Sort).
adjacent_nontrivial([X-_,Y-_|_]) :- msg(X, Y, Z), compound(Z).
adjacent_nontrivial([_|L]) :- adjacent_nontrivial(L).
get_factor_args(ptree(_Name/Arity,Cls,(_:-_Form),_), Args) :-
	bagof(N, (range(1,N,Arity),test_arg(N,Cls)), Args), !.
get_factor_args(_, []).
test_arg(N, Cls) :-
	bagof(X-nop, H^(a_head(Cls, H),arg(N,H,X),compound(X)), SetArgs),
	keysort(SetArgs, SortArgs),
	similar_args(SortArgs), !.
a_head(Cls, H) :- member(Cl, Cls), split(Cl, H, _).
similar_args([X-nop,Y-nop|_Set]) :- similar(X,Y), !.
similar_args([_|Set]) :- similar_args(Set).
similar(A, B) :-
	functor(A, Name, Arity),
	functor(B, Name, Arity).
check_arity([Cl|_Cls], N) :-
	split(Cl, Head, _),
	functor(Head, _, Ar),
	N=<Ar.
get_arg(Clauses, N, Args) :-
	get_arg(Clauses, N, Args, 1).
get_arg([], _, [], _).
get_arg([Cl|Cls], N, [Arg-I|Args], I) :-
	head_arg(N, Cl, Arg),
	I1 is I+1,
	get_arg(Cls, N, Args, I1).
head_arg(N, Cl, Arg) :-
	(Cl=(H:-_)
	 -> arg(N, H, Arg)
	  ; arg(N, Cl, Arg)
	).
collect_info(NaAr, Args, Info, MsgList) :-
	collect_msg(Args, MsgList),
	remove_single(MsgList, Msgs),
	list_clauses(Msgs, NaAr, Unorder, []),
	keysort(Unorder, Info).
collect_msg([], []).
collect_msg([Arg-I|Args], Collect) :-
	collect_msg(Args, Arg, [I], Collect).
collect_msg([], CurMsg, CurIs, [CurMsg-CurIs]) :-   compound(CurMsg), !.
collect_msg([], CurMsg,_CurIs,             []) :- \+compound(CurMsg), !.
collect_msg(Args,         CurMsg,_CurIs, Collect) :-
	\+compound(CurMsg), !,
	collect_msg(Args, Collect).
collect_msg([Arg-I|Args], CurMsg, CurIs, Collect) :-
	compound(CurMsg),
	msg(Arg, CurMsg, Msg),
	( nonvar(Msg)
	-> collect_msg(Args, Msg, [I|CurIs], Collect)
	 ; Collect = [CurMsg-CurIs|NewColl],
	   collect_msg(Args, Arg, [I], NewColl)
	).
remove_single([], []).
remove_single([MI|Msgs], RMsgs) :-
	MI=(_-[_]), !,
	remove_single(Msgs, RMsgs).
remove_single([MI|Msgs], [MI|RMsgs]) :-
	\+(MI=(_-[_])), !,
	remove_single(Msgs, RMsgs).
list_clauses([], _) --> [].
list_clauses([Msg-Is|Msgs], NaAr) -->
	{gensym("$fac_", NaAr, Dummy)},
	{varset(Msg,VS), length(VS,V)},
	expand_clauses(Is, Msg, Dummy, V, first),
	list_clauses(Msgs, NaAr).
expand_clauses([], _, _, _, _) --> [].
expand_clauses([I|Is], Msg, Dummy, Varnum, Rank) -->
	{copy_term(Msg, Copy)}, % 24.9
	[I-info(Copy,Dummy,Varnum, Rank)],
	expand_clauses(Is, Msg, Dummy, Varnum, notfirst).
transform(Cls, _, _, [], Cls, []) :- !.
transform([Cl|Cls], I, N, [J-Q|Info], NCls, [X|Procs]) :-
	I=:=J, !,
	split(Cl, Head, Body),
	Q=info(Msg,Dummy,Varnum,Rank),
	functor(Head, Name, Arity),
	functor(NHead, Name, Arity),
	calc_darity(Head, Varnum, DArity),
	functor(DHead1, Dummy, DArity),
	functor(DHead2, Dummy, DArity),
	minimum(Arity, DArity, MinArity),
	match_most(1, N, MinArity, Head, DHead2),
	match_most(1, N, MinArity, NHead, DHead1),
	match_rest(N, Arity, Head, NHead, DHead1, DHead2, Msg),
	X=(Dummy/DArity-info2(Msg,Varnum,(DHead2:-Body))),
	(Rank=first
	 -> NCls=[(NHead:-DHead1)|NCls2]
	  ; NCls=NCls2
	),
	I1 is I+1,
	transform(Cls, I1, N, Info, NCls2, Procs).
transform([Cl|Cls], I, N, [J-Q|Info], [Cl|NCls], Procs) :-
	I<J, !,
	I1 is I+1,
	transform(Cls, I1, N, [J-Q|Info], NCls, Procs).
transform([Cl|Cls], I, N, [J-_|Info], [Cl|NCls], Procs) :-
	I>J, !,
	I1 is I+1,
	transform(Cls, I1, N, Info, NCls, Procs).
calc_darity(Head, Varnum, DArity) :- 
        functor(Head, _, Arity), 
        DAr is (Arity+Varnum-1),
        maximum(DAr, Arity, DArity).    % Just in case MSG is an atom!
match_most(I, _, A, _, _) :- I>A, !.
match_most(I, N, A, Head, DHead) :- I=\=N, I=<A, !,
        arg(I, Head, Arg),    
        arg(I, DHead, Arg),
        I1 is I+1,
        match_most(I1, N, A, Head, DHead).
match_most(I, N, A, Head, DHead) :- I=:=N, I=<A, !,
        I1 is I+1, 
        match_most(I1, N, A, Head, DHead).
match_all(L, R, _, _) :- L>R, !.
match_all(L, R, Head, DHead) :- L=<R, !,
        arg(L, Head, Arg),    
        arg(L, DHead, Arg),
        L1 is L+1,
        match_all(L1, R, Head, DHead).
match_offset(L, R, _, _, _) :- L>R, !.
match_offset(L, R, Head, F, DHead) :- L=<R, !,
	arg(L, Head, Arg),
	arg(F, DHead, Arg),
	L1 is L+1,
	F1 is F+1,
	match_offset(L1, R, Head, F1, DHead).
match_rest(N, A, _Head, _NHead, _DHead1, _DHead2, _Msg) :- N>A, !.
match_rest(N, A, Head, NHead, DHead1, DHead2, Msg) :- N=<A, !,
	arg(N, NHead, Msg),
	arg(N, Head, Term),
	corresponding_vars(Msg, Term, Msgvars, Termargs),
	(cons(Msgvars)
	-> NA is A+1,
	   arg(N, DHead2, A2), Termargs=[A2|ET],
	   end_fill_args(ET, DHead2, NA),
	   arg(N, DHead1, A1), Msgvars=[A1|EM],
	   end_fill_args(EM, DHead1, NA)
	;  true
	).
end_fill_args([], _, _) :- !.
end_fill_args([X|L], Pred, I) :-
	arg(I, Pred, X),
	I1 is I+1,
	end_fill_args(L, Pred, I1).
corresponding_vars(Msg, Term, Msgvars, Termargs) :-
	corr_vars(Msg, Term, [], Msgvars, [], Termargs).
corr_vars(Msg, Term, IV, OV, IT, OT) :- nonvar(Msg), !,
	functor(Msg, N, Arity),
	functor(Term, N, Arity),
	corr_args(1, Arity, Msg, Term, IV, OV, IT, OT).
corr_vars(Msg, Term, IV, [Msg|IV], IT, [Term|IT]) :- var(Msg).
corr_args(I, A, _, _, IV, IV, IT, IT) :- I>A, !.
corr_args(I, A, Msg, Term, IV, OV, IT, OT) :- I=<A, !,
	arg(I, Msg, MA),
	arg(I, Term, TA),
	corr_vars(MA, TA, IV, MV, IT, MT),
	I1 is I+1,
	corr_args(I1, A, Msg, Term, MV, OV, MT, OT).
msg_vars(Msg, Msgvars) :- msg_vars(Msg, [], Msgvars).
msg_vars(Msg, IV, OV) :- nonvar(Msg), !,
	functor(Msg, _, Arity),
	msg_args(1, Arity, Msg, IV, OV).
msg_vars(Msg, IV, [Msg|IV]) :- var(Msg).
msg_args(I, A, _, IV, IV) :- I>A, !.
msg_args(I, A, Msg, IV, OV) :- I=<A, !,
	arg(I, Msg, MA),
	msg_vars(MA, IV, MV),
	I1 is I+1,
	msg_args(I1, A, Msg, MV, OV).
collect_ptrees([], _, _) --> [].
collect_ptrees([NaAr-Info2|KeyCls], N, Mode) -->
	{Info2=info2(Msg,Varnum,Cl)},
	{Mode=(H:-_)},
	{require(H, Req)},
	{before(H, Bef)},
	{make_dformula((H:-Req), NaAr, Msg, N, Varnum, (DH:-DReq))},
	{make_dformula((H:-Bef), NaAr, Msg, N, Varnum, (DH:-DBef))},
	{flat_conj((DReq,DBef), DForm)},
	[ptree(NaAr,[Cl|Proc],(DH:-DForm),[])],
	{(mode_option(H,_,_,_,_) ->
	    add_mode_option(dummy_mode(DH,DReq,DBef))
	 ;  true)},
	{collect_proc(KeyCls, NaAr, NextCls, Proc)},
	collect_ptrees(NextCls, N, Mode).
collect_proc([], _, [], []).
collect_proc([X|Cls], NaAr, [X|Cls], []) :-
	X=(NNaAr-info2(_,_,_Cl)),
	NaAr\==NNaAr, !.
collect_proc([X|Cls], NaAr, NewCls, [Cl|Proc]) :-
	X=(NaAr-info2(_,_,Cl)),
	collect_proc(Cls, NaAr, NewCls, Proc).
make_dformula((Head:-Form), DN/DA, Msg, Argnum, _Varnum, (DHead:-NewForm)) :-
	functor(Head, _N, A),
	functor(DHead, DN, DA),
	minimum(A, DA, Min),
        match_most(1, Argnum, Min, Head, DHead),
	arg(Argnum, Head, X),
	msg_vars(Msg, Msgvars),
	(cons(Msgvars)
	-> Msgvars=[Hd|Tl],
	   arg(Argnum, DHead, Hd),
	   NA is A+1,
	   end_fill_args(Tl, DHead, NA)
	 ; true
	),
	(type_propagate(Form, X, Type)
	-> mode_propagate(Msgvars, Type, NewForm, Form)
	 ; NewForm=Form
	).
type_propagate(Form, X, uninit) :- implies(Form, uninit(X)), !.
type_propagate(Form, X,    var) :- implies(Form, var(X)), !.
type_propagate(Form, X, ground) :- implies(Form, ground(X)), !.
type_propagate(Form, X, rderef) :- implies(Form, rderef(X)), !.
mode_propagate([], _Type) --> !.
mode_propagate([V|Msgvars], Type) -->
	one_propagate(Type, V),
	mode_propagate(Msgvars, Type).
one_propagate(uninit, V) --> co(uninit(V)), !.
one_propagate(   var, V) --> co(var(V)), !.
one_propagate(ground, V) --> co(ground(V)), !.
one_propagate(rderef, V) --> co(rderef(V)), !.
msg(A, B, G) :-
	nonvar(A), nonvar(B), !,
	(functor(A, Na, Ar),
	 functor(B, Na, Ar)
	 -> A=..[Na|AArgs],
	    B=..[Na|BArgs],
	    msg_args(AArgs, BArgs, GArgs),
	    G=..[Na|GArgs]
	  ; true
	).
msg(A, B, A) :- A==B, !.
msg(A, B, _) :- \+(A==B), !.
msg_args([], [], []).
msg_args([A|AArgs], [B|BArgs], [G|GArgs]) :-
	msg(A, B, G),
	msg_args(AArgs, BArgs, GArgs).
