proc_code(Head, Disj, Modes, DList, RFlag) -->
	{copy_term(Modes, (Head:-InF))}, % 24.9
	code(Head, InF, DList, RFlag, Disj), !.
code(Head, InF, DList, RFlag, '$case'(Name,Ident,Case)) --> !,
	det_code(Head, InF, DList, RFlag, Name, Ident, Case).
code(Head, InF, DList, RFlag, Disj) -->
	{disj_p(Disj)}, !,
	choice_block(Head, InF, DList, RFlag, Disj).
code(Head, InF, DList, RFlag, Goal) -->
	{\+disj_p(Goal)},
	{\+Goal='$case'(_,_,_)}, !,
	{flat_conj(Goal, SGoal)},
	clause_code((Head:-SGoal), DList, RFlag, InF).
choice_block(Head, InF, DList, RFlag, Disj) -->
	{require_derefs(Disj, InF, DVars)},
	insert_derefs(Head, DVars, InF, MidF),
	{split_disj(Disj, _, Rest)},
	{varset_disj(Rest, DisjVars)},
	{uninit_set_type(mem, InF, UMSet)},
	{uninit_set_type(reg, InF, URSet)},
	{unionv(UMSet, DisjVars, SV)},
	{diffv(SV, URSet, SaveVars)},
	{varset_numset(Head, SaveVars, All)},
	choice_block(Head, MidF, All, UMSet,URSet, DList, RFlag, Disj, _, 0, _N).
choice_block(_Head, _F, _A, _U,_R, _DL, _RFlag, fail,    _, N, N) --> {N=0}, !, [fail].
choice_block(_Head, _F, _A, _U,_R, _DL, _RFlag, fail, fail, N, N) --> {N>0}, !, [].
choice_block(Head, F, A, U,R, DL, RFlag, (D;Disj), EntryLbl, I1, N) --> !,
	{I is I1+1},
	[label(EntryLbl)],
	{functor(Head, _, _Arity)},
	cp_instr(A, U, R, D, Head, I, N, Disj, RetryLbl),
	code(Head, F, DL, RFlag, D),
	choice_block(Head, F, A, U,R, DL, RFlag, Disj, RetryLbl, I, N).
choice_block(Head, F, A, U,R, DL, RFlag, Goal, EntryLbl, I, N) -->
	{\+disj_p(Goal)}, !,
	choice_block(Head, F, A, U,R, DL, RFlag, (Goal;fail), EntryLbl, I, N).
cp_instr(  _, _, _, _,    _, 1, _, fail,   _) --> !.
cp_instr(All, _, _, _,    _, I, N,    _, Lbl) --> {I=:=1}, !,
	[choice(I/N,All,Lbl)].
cp_instr(All, U, R, D, Head, I, N,    _, Lbl) --> {I>1}, !,
	{varset_conj(D, DVars)},
	{unionv(U, DVars, RV)},
	{diffv(RV, R, RestoreVars)},
	{varset_numset(Head, RestoreVars, DNums)},
	{format_numset(All, DNums, Nums)},
	[choice(I/N,Nums,Lbl)].
varset_numset(Head, VarSet, NumSet) :-
	functor(Head, _, Arity),
	Low = 0,
	varset_numset(1, Arity, Head, VarSet, Low, NumSet).
varset_numset(I, Arity, _Head, _VarSet, _Low, []) :- I>Arity, !.
varset_numset(I, Arity, Head, VarSet, Low, NumSet) :- I=<Arity, !,
	arg(I, Head, A),
	N is Low+(I-1),
	incl_if_inv(A, VarSet, N, NumSet, NumSet2),
	I1 is I+1,
	varset_numset(I1, Arity, Head, VarSet, Low, NumSet2).
incl_if_inv(A, VarSet, N) -->   {inv(A, VarSet)}, !, [N].
incl_if_inv(A, VarSet, _N) --> {\+inv(A, VarSet)}, !.
varset_disj(Disj, Set) :- varbag_disj(Disj, Bag, []), sort(Bag, Set).
varbag_disj((A;B)) --> !, varbag_disj(A), varbag_disj(B).
varbag_disj(Conj) --> varbag_conj(Conj).
varset_conj(Conj, Set) :- varbag_conj(Conj, Bag, []), sort(Bag, Set).
varbag_conj((A,B)) --> !, varbag_conj(A), varbag_conj(B).
varbag_conj('$body'(_,Vars,_)) --> !, difflist(Vars).
varbag_conj(Goal) --> varbag(Goal).
format_numset([N|Try], [N|Nums], [N|Out]) :- !,
	format_numset(Try, Nums, Out).
format_numset([N|Try], [M|Nums], [no|Out]) :- N<M, !,
	format_numset(Try, [M|Nums], Out).
format_numset([_N|Try], [], [no|Out]) :- !, format_numset(Try, [], Out).
format_numset([], [], []).
require_derefs(Disj, Form, ReqDeref) :-
	get_kind_d(Disj, Form, deref, DBag, []),
	sort(DBag, ReqDeref).
get_kind_d((A;B), F, K) --> !, get_kind_c(A, F, K), get_kind_d_stop(A, B, F, K).
get_kind_d(A, F, K) --> get_kind_c(A, F, K).
get_kind_d_stop(A, _, _, _) --> {success_to_cut(A)}, !.
get_kind_d_stop(_, B, F, K) -->
	get_kind_d(B, F, K).
success_to_cut('$cut_shallow'(_)).
success_to_cut('$cut_deep'(_)).
success_to_cut(('$cut_shallow'(_),_)).
success_to_cut(('$cut_deep'(_),_)).
success_to_cut((G,Conj)) :- succeeds(G), success_to_cut(Conj).
get_kind_c((A,B), F, K) --> !, get_kind_g(A, K), get_kind_c_stop(A, B, F, K).
get_kind_c(A, _, K) --> get_kind_g(A, K).
get_kind_c_stop(X=Y, _, F, _) -->
	{\+implies(F, (uninit(any,X);uninit(any,Y)))}, !.
get_kind_c_stop(_, B, F, K) -->
	get_kind_c(B, F, K).
get_kind_g(Goal, K) --> {require(Goal, Req)}, filter_kind(Req, K).
filter_kind((A,B), K) --> !, filter_kind(A, K), filter_kind(B, K).
filter_kind((A;B), K) --> !, filter_kind(A, K), filter_kind(B, K).
filter_kind(deref(X),  deref) --> {var(X)}, !, [X].
filter_kind(rderef(X), deref) --> {var(X)}, !, [X].
filter_kind(_, _) --> [].
insert_derefs(Head, DVars, InF, OutF) -->
	{varset(Head, HVars)},
	{intersectv(DVars, HVars, HDVars)},
	insert_derefs_loop(Head, HDVars, InF, OutF).
insert_derefs_loop(_Head, [], InF, InF) --> !.
insert_derefs_loop(Head, [X|Vars], InF, OutF) -->
	{head_reg(Head, X, Rx)},
	rtest(deref(X), Rx, InF, MidF, fail),
	insert_derefs_loop(Head, Vars, MidF, OutF).
det_code(Head, InF, DList, RFlag, Type, v(A), Case) --> 
	{type(Type)}, !,
	{head_reg(Head, A, Ra)},
	rtest(deref(A), Ra, InF, MidF, fail),
	{type_test(Type, A, Test)},
	rtest_in(Test, Ra, MidF, _, False),
	{logical_simplify(not(Test), NotT)},
	choice(true, Head, Test, MidF, DList, RFlag, Case,_True),
	choice(false,Head, NotT, MidF, DList, RFlag, Case,False).
det_code(Head, InF, DList, RFlag, comparison(Cond,arith), v(A,B), Case) --> !,
	{head_reg(Head, A, Ra)},
	{head_reg(Head, B, Rb)},
	rtest(deref(A), Ra, InF, MF1, fail),
	rtest(deref(B), Rb, MF1, MF2, fail),
	expand_cmp_det(Cond, A, B, Ra, Rb, true, True, MF2, OutF),
	{arith_test(Test, A, B, Cond)},
	{logical_simplify(not(Test), NotT)},
	choice(false,Head, NotT, OutF, DList, RFlag, Case,_False),
	choice(true, Head, Test, OutF, DList, RFlag, Case,True).
det_code(Head, InF, DList, RFlag, hash(Type), v(A), Case) --> !,
	{head_reg(Head, A, Ra)},
	rtest(deref(A), Ra, InF, MidF, fail),
	{type_test(Type, A, Test)},
	rtest_if_structure(Type, Test, Ra, MidF, OutF, SkipLbl),
	[hash(Type,Ra,HTable)],
	[label(SkipLbl)],
	insert(ElseCode, ELink),
	hash_table(Head, OutF, DList, RFlag, Case, Else, 0, Len, HTable, []),
	{code(Head, MidF, DList, RFlag, Else, ElseCode, ELink)}.
det_code(Head, InF, DList, RFlag, switch(Type), v(A), Case) -->
	{tag(Type, Tag)}, !,
	{head_reg(Head, A, Ra)},
	rtest(deref(A), Ra, InF, OutF, fail),
	[switch(Tag,Ra,VarLbl,TypeLbl,Other)],
	{type_test(Type, A, Test)},
	{disj_test(var(A), Test, VorT), not_test(VorT, NVorT)}, 
	choice(other,Head, NVorT,  OutF, DList, RFlag, Case,Other),
	choice(var,  Head, var(A), OutF, DList, RFlag, Case,VarLbl),
	choice(Type, Head, Test,   OutF, DList, RFlag, Case,TypeLbl).
det_code(Head, InF, DList, RFlag, equal, v(A,B), Case) --> !,
	{head_reg(Head, A, Ra)},
	{head_reg(Head, B, Rb)},
	rtest(deref(A), Ra,  InF,  MidF, fail),
	rtest(deref(B), Rb, MidF, MidF2, fail),
	[equal(Ra,Rb,False)],
	choice(true, Head, A==B,  MidF2, DList, RFlag, Case, _True),
	choice(false,Head, A\==B, MidF2, DList, RFlag, Case, False).
det_code(Head, InF, DList, RFlag, equal(atomic,Atomic), v(A), Case) --> !,
	{head_reg(Head, A, Ra)},
	rtest(deref(A), Ra, InF, MidF, fail),
	{atomic_word(Atomic, W)},
	[equal(Ra,W,False)],
	choice(true, Head, A=Atomic,  MidF, DList, RFlag, Case, _True),
	choice(false,Head, A\=Atomic, MidF, DList, RFlag, Case, False).
det_code(Head, InF, DList, RFlag, equal(structure,Na/Ar), v(A), Case) --> !,
	{head_reg(Head, A, Ra)},
	rtests((deref(A),structure(A)), Ra, InF, MidF, fail),
	{tag(atom, Tatm)},
	pragma_tag(Ra, structure),
        [equal([Ra],Tatm^(Na/Ar),False)],
	choice(true, Head,     '$name_arity'(A,Na,Ar),  MidF, DList, RFlag,
	       Case, _True),
	choice(false,Head, not('$name_arity'(A,Na,Ar)), MidF, DList, RFlag,
	       Case, False).
rtest_if_structure(structure, Test, Ra, InF, OutF, Lbl) --> !,
	rtest(Test, Ra, InF, OutF, Lbl).
rtest_if_structure(    _Other, _Test, _Ra, InF, InF, _Lbl) --> !.
atomic_word(A, Tag^A) :- atomic(A), !, term_tag(A, Tag).
choice(Direc, Head, Test, InF, _DList, _RFlag, _Case, fail) -->
	{mutex(Test, InF, left)}, !,
	[fail].
choice(Direc, Head, Test, InF, DList, RFlag, Case, Label) -->
	{choice('$test'(Direc,_Preamble,T,Bindvars,Code), Case)}, !,
	[label(Label)],
	update_head(Bindvars, T, InF, OutF, DList, RFlag,
		    Head, NewHead),
	{subsume(T, Code, SCode)},
	code(NewHead, OutF, DList, RFlag, SCode).
choice(Direc, _Head, Test, _InF, _DList, _RFlag, Case, fail) -->
	{\+choice('$test'(Direc,_Preamble,_T,_Bindvars,_), Case)}, 
	{choice('$else'(_,_,fail), Case)}, !,
	[fail].
choice(Direc, Head, Test, InF, DList, RFlag, Case, Label) -->
	{\+choice('$test'(Direc,_Preamble,_T,_Bindvars,_), Case)}, 
	{choice('$else'(_EPreamble,EBindvars,Code), Case)},
	{\+(Code=fail)}, !,
	[label(Label)],
	update_head(EBindvars, Test, InF, OutF, DList, RFlag,
		    Head, NewHead),
	{subsume(Test, Code, SCode)},
	code(NewHead, OutF, DList, RFlag, SCode).
choice(Choice, Choice) :- \+Choice=(_;_).
choice(Choice, Choice) :- \+Choice=(_;_).
choice(Choice, (_;Disj)) :- choice(Choice, Disj).
choice(Choice, (Disj;_)) :- choice(Choice, Disj).
hash_table(_Head, _InF, _DList, _RFlag,
	   '$else'(_,_,Else), Else, Len, Len,
	   HLink, HLink) --> !.
hash_table(Head, InF, DList, RFlag,
	   ('$test'(X,_,Test,Bindvars,Code);Case), Else, In, Out,
	   [E-Lbl|HT], HLink) --> !,
	{make_hash_entry(X,E)},
	{In1 is In+1},
	[label(Lbl)],
	update_head(Bindvars, Test, InF, OutF, DList, RFlag, Head, NewHead),
	code(NewHead, OutF, DList, RFlag, Code),
	hash_table(Head, InF, DList, RFlag, Case, Else, In1, Out, HT, HLink).
make_hash_entry(    A,      Tag^A) :- atomic(A), !, term_tag(A, Tag).
make_hash_entry((N/A), Tatm^(N/A)) :- tag(atom, Tatm).
update_head([], Test, InF, OutF, _DList, _RFlag, Head, Head) --> !,
	{update_formula(Test, InF, OutF)}.
update_head(Bindvars, Test, InF, OutF, _DList, _RFlag, Head, Head) -->
	{\+Bindvars=[]}, !,
	{update_formula(Test, InF, OutF)}.
head_reg(Head, Arg, Reg) :- var(Arg), !,
	functor(Head, _, Arity),
	head_reg(1, Arity, Head, Arg, WhichReg),
	R is WhichReg + 0 - 1,
	Reg=r(R).
head_reg(_Head, Arg, (Tag^Arg)) :- atomic(Arg), !,
	term_tag(Arg, Tag).
head_reg(_Head, Arg, r(complex_type_error)) :- compound(Arg), !.
head_reg(I, Max, _Head, _Var, WhichReg) :- I>Max, !, WhichReg=r(arity_error).
head_reg(I, Max, Head, Var, WhichReg) :- I=<Max,
	arg(I, Head, Arg),
	Arg==Var, !,
	WhichReg=I.
head_reg(I, Max, Head, Var, WhichReg) :- I=<Max,
	arg(I, Head, Arg),
	Arg\==Var, !,
	I1 is I+1,
	head_reg(I1, Max, Head, Var, WhichReg).
head_regs(Head, Args, Regs) :- 
	head_regs(Head, Args, Regs, []).
head_regs(Head, Args, Regs, Link) :- 
	functor(Head, _, Arity),
	L = 0,
	head_regs(Arity, Head, L, Args, Regs, Link).
head_regs(I, _, _, _) --> {I=<0}, !.
head_regs(I, Head, L, Args) --> {I>0, arg(I,Head,X), inv(X,Args)}, !,
	[r(R)],
	{I1 is I-1},
	{R is I+L-1},
	head_regs(I1, Head, L, Args).
head_regs(I, Head, L, Args) --> {I>0}, !,
	{I1 is I-1},
	head_regs(I1, Head, L, Args).
