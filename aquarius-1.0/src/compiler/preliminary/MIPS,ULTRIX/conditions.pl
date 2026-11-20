ctest(Test, Formula) --> {ctest(Test, Formula)}.
ctest(Test, Formula, Formula) :- ctest(Test, Formula).
ctest(Test, Formula) :- prolog_implies(Formula, Test).
nonvartest(V, Formula) :- ctest(nonvar(V), Formula).
vartest(V,    Formula) :- ctest(var(V),    Formula).
rtest_in(Test, Ra, InF, FailLbl) --> rtest_in(Test, Ra, InF, _, FailLbl).
rtest_in(Test, Ra, InF, InF, FailLbl) -->
	core_rtest(Test, Ra, FailLbl, InF, _, no_update).
rtests_in(T, Ra, InF, InF, FailLbl) --> {\+T=(_,_)}, !,
	rtest_in(T, Ra, InF, FailLbl).
rtests_in((T,Ts), Ra, InF, InF, FailLbl) --> !,
	rtest_in(T, Ra, InF, FailLbl),
	rtests_in(Ts, Ra, InF, _, FailLbl).
rtest(Test, Ra, InF, OutF, FailLbl) -->
	core_rtest(Test, Ra, FailLbl, InF, OutF, update).
rtest_in_deref(X, Y, [pref,X,Y|L], L, InF, InF) -->
	{var(X), \+prolog_implies(InF, deref(X))}, !,
	[deref(X,Y)].
rtest_in_deref(X, X, L, L, InF, InF) --> [].
rtest_deref(X, Y, [pref,X,Y|L], L, InF, OutF) -->
	{var(X), \+prolog_implies(InF, deref(X))}, !,
	[deref(X,Y)],
	{update_formula(deref(Y), InF, OutF)}.
rtest_deref(X, X, L, L, InF, InF) --> [].
rtests(T, Ra, InF, OutF, FailLbl) --> {\+T=(_,_)}, !,
	rtest(T, Ra, InF, OutF, FailLbl).
rtests((T,Ts), Ra, InF, OutF, FailLbl) --> !,
	rtest(T, Ra, InF, MidF, FailLbl),
	rtests(Ts, Ra, MidF, OutF, FailLbl).
rtest_1(true, _, InF, InF) --> !.
rtest_1(Test, FailLbl, InF, OutF) -->
	{arg(1, Test, A)},
	rtest(Test, A, InF, OutF, FailLbl).
rtests_1(T, FailLbl, InF, OutF) --> {\+T=(_,_)}, !,
	rtest_1(T, FailLbl, InF, OutF).
rtests_1((T,Ts), FailLbl, InF, OutF) --> !,
	rtest_1(T, FailLbl, InF, MidF),
	rtests_1(Ts, FailLbl, MidF, OutF).
core_rtest(Test, Ra, FailLbl, InF, OutF, UFlag) -->
	{\+prolog_implies(InF, Test)},
	expand_test(Test, A, Ra, InF, FailLbl),
	{var(A)}, !,
	{update_choice(UFlag, Test, InF, OutF)}.
core_rtest(_Test, _Ra, _FailLbl, F, F, _) --> [].
rtest_m(Test, Varlist, InF, OutF) -->
	rtest_m_nf(Test, Varlist, InF),
	{update_formula(Test, InF, OutF)}.
rtests_m(Tests, Varlist, InF, OutF) -->
	rtests_m_nf(Tests, Varlist, InF),
	{update_formula(Tests, InF, OutF)}.
rtest_m_nf(_Test, '$varlist'([]), fail) --> !, [fail].
rtest_m_nf(Test, Varlist,  InF) --> expand(Test, Test, Varlist, InF, _).
rtests_m_nf((T,Tests), (V,Varlist), InF) --> !,
	rtest_m_nf(T, V, InF),
	rtests_m_nf(Tests, Varlist, InF).
rtests_m_nf(T, Varlist, InF) -->
	rtest_m_nf(T, Varlist, InF).
update_choice(no_update, _, InF,  InF) :- !.
update_choice(   update, T, InF, OutF) :- update_formula(T, InF, OutF).
expand_test(Test, Ra, InF) --> expand_test(Test, Ra, InF, fail).
expand_test(Test, _Ra, InF, _Lbl) --> {prolog_implies(InF, Test)}, !.
expand_test(Test, _Ra, InF, Lbl) --> {prolog_implies(InF, not(Test))}, !,
	[jump(Lbl)].
expand_test(Test, Ra, InF, Lbl) --> expand_test(Test, _, Ra, InF, Lbl).
expand_test(deref(A), A, Ra, _, _Lbl) --> !, [deref(Ra,Ra)].
expand_test(trail(A), A, Ra, _, _Lbl) --> !, [trail(Ra)].
expand_test(trail_if_var(A), A, Ra, _, _Lbl) --> !,
	{tag(var, Tvar)},
	[test(ne,Tvar,Ra,L)],
	[trail(Ra)],
	[label(L)].
expand_test(nil(A), A, Ra, _, Lbl) --> !,
	[equal(Ra,Tatm^[],Lbl)], {tag(atom, Tatm)}.
expand_test(A==B, A, Ra, _, Lbl) --> {atomic(B)}, !,
	{atomic_word(B,W)},
	[equal(Ra,W,Lbl)].
expand_test(B==A, A, Ra, _, Lbl) --> {atomic(B)}, !,
	{atomic_word(B,W)},
	[equal(Ra,W,Lbl)].
expand_test(negative(A), A, Ra, _, Lbl) --> !,
	expand_test(integer(A), A, Ra, _, Lbl),
	{arith_test(_X>=_Y, Ges)},
	[jump(ti,Ges,Ra,tint^0,Lbl)].
expand_test(nonnegative(A), A, Ra, _, Lbl) --> !,
	expand_test(integer(A), A, Ra, _, Lbl),
	{arith_test(_X<_Y, Lts)},
	[jump(ti,Lts,Ra,tint^0,Lbl)].
expand_test(number(A), A, Ra, _, Lbl) --> {\+float}, !,
	[test(ne,Tint,Ra,Lbl)], {tag(integer,Tint)}.
expand_test(Test, A, Ra, _, Lbl) --> {test_tag(Test,A,Tag)}, !,
	[test(ne,Tag,Ra,Lbl)].
expand_test('$atom_nonnil'(A), A, Ra, _, Lbl) --> !,
	{tag(atom,Tatm)},
	[test(ne,Tatm,Ra,Lbl)],
	[equal(Ra,Tatm^[],L)],
	[jump(Lbl)],
	[label(L)].
expand_test(float(A), A, _Ra, _InF, Lbl) -->{ \+float}, !,
	[jump(Lbl)].
expand_test(nonvar(A), A, Ra, _, Lbl) --> !,
	[test(eq,Tvar,Ra,Lbl)], {tag(var, Tvar)}.
expand_test(functor(A,F,N), A, Ra, InF, Lbl) -->
	{atom(F), integer(N), F=='.', N==2},
	ctest(nonvar(A), InF), !,
	[test(ne,Tlst,Ra,Lbl)], {tag(cons, Tlst)}.
expand_test(functor(A,F,N), A, Ra, InF, Lbl) -->
	{atom(F), integer(N), N>0, (F\=='.'; N\==2)},
	ctest(nonvar(A), InF), !,
	tag(atom, Tatm),
	test_one_tag(structure(A), Ra, InF, Lbl),
	{tag(structure, Tstr)},
	[pragma(tag(Ra,Tstr))],
	[equal([Ra],Tatm^(F/N),Lbl)].
expand_test(functor(A,F,N), A, Ra, InF, Lbl) -->
	{atomic(F), integer(N), N==0},
	ctest(nonvar(A), InF), !,
	term_tag(A, Tag),
	[equal(Ra,Tag^F,Lbl)].
expand_test('$name_arity'(A,F,N), A, Ra, _InF, Lbl) -->
	{atom(F), integer(N), F=='.', N==2}, !,
	[test(ne,Tlst,Ra,Lbl)], {tag(cons, Tlst)}.
expand_test('$name_arity'(A,F,N), A, Ra, InF, Lbl) -->
	{atom(F), integer(N), N>0, (F\=='.'; N\==2)}, !,
	tag(atom, Tatm),
	test_one_tag(structure(A), Ra, InF, Lbl),
	{tag(structure, Tstr)},
	[pragma(tag(Ra,Tstr))],
	[equal([Ra],Tatm^(F/N),Lbl)].
expand_test('$name_arity'(A,F,N), A, Ra, _InF, Lbl) -->
	{atomic(F), integer(N), N==0}, !,
	term_tag(F, Tag),
	[equal(Ra,Tag^F,Lbl)].
expand_test(Test, A, Ra, InF, Lbl) -->
	{test_to_disj(Test, A, Disj)},
	expand_test_disj(Disj, Ra, InF, Lbl).
expand_test_disj(Disj, Ra, InF, Lbl) -->
	expand_test_disj(Disj, Ra, InF,_, Lbl).
expand_test_disj(fail, _, _, End, Lbl) -->
	[jump(Lbl)],
	[label(End)].
expand_test_disj((T;Disj), Ra, InF, End, Lbl) -->
	expand_test(T, Ra, InF, L),
	[jump(End)],
	[label(L)],
	expand_test_disj(Disj, Ra, InF, End, Lbl).
test_one_tag(Test, Ra, InF, Lbl) --> test_one_tag(ne, Test, Ra, InF, Lbl).
test_one_tag(Eq, Test, Ra, InF, Lbl) -->
	tag(Test, Tag),
	{\+ctest(Test, InF)}, !,
	[test(Eq,Tag,Ra,Lbl)].
test_one_tag(_Eq, _Test, _Ra, _InF, _Lbl) --> [].
acc_info(  vl, V, Out,   In, Out=[V|In]).
acc_info(code, I, Out,   In, Out=[I|In]).
acc_info(form, F, InF, OutF, update_formula(F,InF,OutF)).
pred_info(          expand, 3, [   form,code]).
pred_info(  expand_cmp_det, 7, [   form,code]). % <- Used in proc_code.pl
pred_info(      expand_cmp, 7, [vl,form,code]).
pred_info(    expand_arith, 7, [vl,form,code]).
pred_info(  expand_integer, 7, [vl,form,code]).
pred_info(  expand_integer, 5, [vl,form,code]).
pred_info(    expand_force, 8, [vl,form,code]).
pred_info(      smart_jump, 3, [   form,code]).
pred_info(   convert2float, 4, [vl,form,code]).
pred_info(     arith_error, 3, [   form,code]).
pred_info(    single_check, 5, [   form,code]).
pred_info(    divmod_check, 4, [   form,code]).
pred_info(divmod_typecheck, 4, [   form,code]).
pred_info(divmod_zerocheck, 6, [   form,code]).
 
expand(true, true, true) -->> !.
expand(_, '$equal'(A,B), '$equal'(A,B)) -->> !, [equal(A,B,fail)]:code.
expand(STest, OTest, '$varlist'([Ra])) -->>
	{arg(1,OTest,Ra)},
	InF/form,
	expand_test(STest, Ra, InF):code, !.
expand(repeat, repeat, '$varlist'([])) -->> !,[choice(1/2,[],L),label(L)]:code.
expand(_, fail, fail) -->> !, [fail]:code.
expand(A==B,        Ra==Rb, '$varlist'([Ra,Rb])) -->> InF/form,
	{implies(InF, (simple(A);simple(B)))}, !,
	[equal(Ra,Rb,fail)]:code.
expand(A\==B,      Ra\==Rb, '$varlist'([Ra,Rb])) -->> InF/form,
	{implies(InF, (simple(A);simple(B)))}, !,
	[equal(Ra,Rb,L),fail,label(L)]:code.
expand(_,   '$cut_load'(X), '$varlist'([X])) -->> !, [move(r(b),X)]:code.
expand(_,   '$cut_deep'(X), '$varlist'([X])) -->> !, [cut(X)]:code.
expand(_,'$cut_shallow'(X), '$varlist'([X])) -->> !, [cut(X)]:code.
expand('$and'(A,B,C), '$and'(Ra,Rb,Rc), '$varlist'(VL)) -->> !,
	expand_integer(and, A, B, C, Ra, Rb, Rc):vl(VL,[]).
expand('$or'(A,B,C), '$or'(Ra,Rb,Rc), '$varlist'(VL)) -->> !,
	expand_integer(or, A, B, C, Ra, Rb, Rc):vl(VL,[]).
expand('$xor'(A,B,C), '$xor'(Ra,Rb,Rc), '$varlist'(VL)) -->> !,
	expand_integer(xor, A, B, C, Ra, Rb, Rc):vl(VL,[]).
expand('$sll'(A,B,C), '$sll'(Ra,Rb,Rc), '$varlist'(VL)) -->> !,
	expand_integer(sll, A, B, C, Ra, Rb, Rc):vl(VL,[]).
expand('$sra'(A,B,C), '$sra'(Ra,Rb,Rc), '$varlist'(VL)) -->> !,
	expand_integer(sra, A, B, C, Ra, Rb, Rc):vl(VL,[]).
expand('$not'(A,C), '$not'(Ra,Rc), '$varlist'(VL)) -->> !,
	expand_integer(not, A, C, Ra, Rc):vl(VL,[]).
expand('$idiv'(A,B,C), '$idiv'(Ra,Rb,Rc), '$varlist'(VL)) -->>
	expand_integer(div, A, B, C, Ra, Rb, Rc):vl(VL,[]).
expand('$mod'(A,B,C), '$mod'(Ra,Rb,Rc), '$varlist'(VL)) -->>
	expand_integer(mod, A, B, C, Ra, Rb, Rc):vl(VL,[]).
expand(STest, OTest, '$varlist'(VL)) -->>
	{arith_test(STest, A, B, Cond)}, !,
	{arith_test(OTest, Ra, Rb, _)},
	expand_cmp(Cond, A, B, Ra, Rb, false, fail):vl(VL,[]).
expand('$add'(A,B,C), '$add'(Ra,Rb,Rc), '$varlist'(VL)) -->> !,
	expand_arith(add, A, B, C, Ra, Rb, Rc):vl(VL,[]).
expand('$sub'(A,B,C), '$sub'(Ra,Rb,Rc), '$varlist'(VL)) -->> !,
	expand_arith(sub, A, B, C, Ra, Rb, Rc):vl(VL,[]).
expand('$mul'(A,B,C), '$mul'(Ra,Rb,Rc), '$varlist'(VL)) -->> !,
	expand_arith(mul, A, B, C, Ra, Rb, Rc):vl(VL,[]).
expand('$fdiv'(A,B,C), '$fdiv'(Ra,Rb,Rc), '$varlist'(VL)) -->> !,
	expand_force(div, float, A, B, C, Ra, Rb, Rc):vl(VL,[]).
expand('$if2f'(A,B), '$if2f'(Ra,Rb), '$varlist'([pref,Ra,Rb])) -->>
	float,
	InF/form, {implies(InF, integer(A))},
	!,
	[i2f(Ra,Rb)]:code,
	[float(B)]:form.
expand('$if2f'(A,B), '$if2f'(Ra,Rb), '$varlist'([pref,Ra,Rb])) -->>
	float,
	InF/form, {implies(InF, float(A))},
	!,
	[move(Ra,Rb)]:code,
	[float(B)]:form.
expand('$if2f'(A,B), '$if2f'(Ra,Rb), '$varlist'([pref,Ra,Rb])) -->>
	float,
	!,
	jump_if(ne,integer(_),Ra,L):code,
	[i2f(Ra,Rb),jump(L2),label(L)]:code,
	arith_error(not([float(A),Ra]), yes, i2f(Ra,Rb)),
	[move(Ra,Rb),label(L2)]:code,
	[float(B)]:form.
expand('$if2f'(_,_), '$if2f'(Ra,Rb), '$varlist'([pref,Ra,Rb])) -->>
	\+float,
	!,
      warning(['Illegal use of function float(X): float option is disabled.']),
	arith_error(true, no, i2f(Ra,Rb)),
	[fail]:form.
expand('$if2i'(A,B), '$if2i'(Ra,Rb), '$varlist'([pref,Ra,Rb])) -->>
	float,
	InF/form, {implies(InF, float(A))},
	!,
	[f2i(Ra,Rb)]:code,
	[integer(B)]:form.
expand('$if2i'(A,B), '$if2i'(Ra,Rb), '$varlist'([pref,Ra,Rb])) -->>
	float,
	InF/form, {implies(InF, integer(A))},
	!,
	[move(Ra,Rb)]:code,
	[integer(B)]:form.
expand('$if2i'(A,B), '$if2i'(Ra,Rb), '$varlist'([pref,Ra,Rb])) -->>
	float,
	!,
	{tag(float, Tflt)},
	[test(ne,Tflt,Ra,L),f2i(Ra,Rb),jump(L2),label(L)]:code,
	arith_error(not([integer(A),Ra]), yes, f2i(Ra,Rb)),
	[move(Ra,Rb),label(L2)]:code,
	[integer(B)]:form.
expand('$if2i'(A,_), '$if2i'(Ra,Rb), '$varlist'([pref,Ra,Rb])) -->>
	\+float,
	!,
	arith_error(not([integer(A),Ra]), no, f2i(Ra,Rb)),
	[move(Ra,Rb)]:code.
expand_cmp_det(Cond, A, B, Ra, Rb, Dir, Lbl) -->>
	expand_cmp(Cond, A, B, Ra, Rb, Dir, Lbl):vl(VL,[]), % 18.10
	{local_allocate(VL)}.  % Should not allocate any new registers.
expand_cmp(Cond, A, B, Ra, Rb, Dir, Lbl) -->>
	\+float,
	!,
	{arith_cmp(ti, Cond, Ra, Rb, Dir, Lbl, Instr)},
	arith_error(not([integer(A),Ra]) or not([integer(B),Rb]), no, Instr),
	[Instr]:code,
	[Ra,Rb]:vl,
	[integer(A),integer(B)]:form.
expand_cmp(Cond, A, B, Ra, Rb, Dir, Lbl) -->>
	float,
	InF/form,
	{implies(InF, (integer(A),integer(B)))},
	!,
	{arith_cmp(ti, Cond, Ra, Rb, Dir, Lbl, Instr)},
	[Instr]:code,
	[Ra,Rb]:vl.
expand_cmp(Cond, A, B, Ra, Rb, Dir, Lbl) -->>
	float,
	InF/form,
	{implies(InF, (float(A);float(B)))},
	!,
	{arith_cmp(tf, Cond, Sa, Sb, Dir, Lbl, Instr)},
	convert2float(A, Ra, Sa, Instr),
	convert2float(B, Rb, Sb, Instr),
	arith_error(not([float(A),Sa]) or not([float(B),Sb]), yes, Instr),
	[Instr]:code,
	[Sa,Sb]:vl,
	{make_float_types([], Floats)},
	[Floats]:form.
expand_cmp(Cond, A, B, Ra, Rb, Dir, Lbl) -->>
	float,
	!,
	{arith_cmp(ti, Cond, Ra, Rb, Dir, Lbl, I1)},
	{arith_cmp(tf, Cond, Sa, Sb, Dir, Lbl, I2)},
	jump_if(ne,integer(_),Ra,L2):code,
	jump_if(ne,integer(_),Rb,L1):code,
	[I1]:code,
	[jump(End)]:code,
	[label(L1)]:code,
	[move(Rb,Sb)]:code, [pref,Rb,Sb]:vl, % 4.1.93 PVR
        convert2float(A, Ra, Sa, I2),
	[jump(L3)]:code,
	[label(L2)]:code,
	[move(Ra,Sa)]:code, [pref,Ra,Sa]:vl, % 4.1.93 PVR
        convert2float(B, Rb, Sb, I2),
	[label(L3)]:code,
	arith_error(not([float(A),Sa]) or not([float(B),Sb]), yes, I2),
	[I2]:code,
	[Sa,Sb]:vl,
	[label(End)]:code.
arith_cmp(Type, Cond, Ra, Rb, Dir, Lbl, Instr) :-
        arith_comparison(Type, Cond, Ra, Rb, Dir, Lbl, [Instr], []).
expand_integer(Op, A, B, C, Ra, Rb, Rc) -->>
	{arith_instr(Op, Ra, Rb, Rc, integer, IntInstr)},
	[Ra,Rb,Rc]:vl,
	( float -> FF=yes ; FF = no ),
	arith_error(not([integer(A),Ra]) or not([integer(B),Rb]),FF,IntInstr),
	[IntInstr]:code,
	[integer(A),integer(B),integer(C)]:form.
expand_integer(Op, A, C, Ra, Rc) -->>
	{arith_instr(Op, Ra, _, Rc, integer, IntInstr)},
	[Ra,Rc]:vl,
	( float -> FF=yes ; FF = no ),
	arith_error(not([integer(A),Ra]),FF,IntInstr),
	[IntInstr]:code,
	[integer(A),integer(C)]:form.
expand_arith(Op, A, B, C, Ra, Rb, Rc) -->>
	\+float,
	!,
	{arith_instr(Op, Ra, Rb, Rc, integer, IntInstr)},
	arith_error(not([integer(A),Ra]) or not([integer(B),Rb]),no,IntInstr),
	[IntInstr]:code,
	[Ra,Rb,Rc]:vl,
	[integer(A),integer(B),integer(C)]:form.
expand_arith(Op, A, B, C, Ra, Rb, Rc) -->>
	float,
	InF/form,
	{implies(InF, (integer(A),integer(B)))},
	!,
	{arith_instr(Op, Ra, Rb, Rc, integer, IntInstr)},
	[IntInstr]:code,
	[Ra,Rb,Rc]:vl,
	[integer(C)]:form.
expand_arith(Op, A, B, C, Ra, Rb, Rc) -->>
	float,
	InF/form,
	{implies(InF, (float(A);float(B)))},
	!,
	{arith_instr(Op, Sa, Sb, Rc, float, FltInstr)},
	convert2float(A, Ra, Sa, FltInstr),
	convert2float(B, Rb, Sb, FltInstr),
	arith_error(not([float(A),Sa]) or not([float(B),Sb]), yes, FltInstr),
	[FltInstr]:code,
	[Sa,Sb,Rc]:vl,
	{make_float_types([C], Floats)},
	[Floats]:form.
expand_arith(Op, A, B, _C, Ra, Rb, Rc) -->>
	float,
	!,
	{arith_instr(Op, Ra, Rb, Rc, integer, IntInstr)},
	{arith_instr(Op, Sa, Sb, Rc, float, FltInstr)},
	jump_if(ne,integer(_),Ra,L2):code,
	jump_if(ne,integer(_),Rb,L1):code,
	[IntInstr]:code,
	[jump(End)]:code,
	[label(L1)]:code,
	[move(Rb,Sb)]:code, [pref,Rb,Sb]:vl, % 4.1.93 PVR
        convert2float(A, Ra, Sa, FltInstr),
	[jump(L3)]:code,
	[label(L2)]:code,
	[move(Ra,Sa)]:code, [pref,Ra,Sa]:vl, % 4.1.93 PVR
        convert2float(B, Rb, Sb, FltInstr),
	[label(L3)]:code,
	arith_error(not([float(A),Sa]) or not([float(B),Sb]), yes, FltInstr),
	[FltInstr]:code,
	[Sa,Sb,Rc]:vl,
	[label(End)]:code.
expand_force(div, float, A, B, C, Ra, Rb, Rc) -->>
	float,
	!,
        {arith_instr(div, Sa, Sb, Rc, float, Instr)},
        convert2float(A, Ra, Sa, Instr),
        convert2float(B, Rb, Sb, Instr),
	arith_error(not([float(A),Sa]) or not([float(B),Sb]), yes, Instr),
        [Instr]:code,
        [Sa,Sb,Rc]:vl,
        {make_float_types([C], Floats)},
        [Floats]:form.
expand_force(div, float, _A, _B, _C, Ra, Rb, Rc) -->>
	\+float,
	!,
	warning(['Illegal use of X/Y: float option is disabled.']),
        {arith_instr(div, Ra, Rb, Rc, float, Instr)},
	arith_error(true, no, Instr),
        [Ra,Rb,Rc]:vl,
	[fail]:form.
smart_jump(Ch, _, _Lbl) -->> F/form, {implies(F, Ch)}, !.
smart_jump(Ch, _, Lbl) -->> F/form, {implies(F, not(Ch))}, !, [jump(Lbl)]:code.
smart_jump(Ch, R, Lbl) -->> tag_always(Ch, Tag), [test(ne,Tag,R,Lbl)]:code.
convert2float(A, Ra, Ra, _) -->> InF/form, {implies(InF, float(A))}, !.
convert2float(A, Ra, Tflt^Fa, _) -->> {integer(A)}, !, {tag(float,Tflt)},
	{Fa is float(A)}.
convert2float(A, Ra, Sa, _) -->> InF/form, {implies(InF, integer(A))}, !,
	[i2f(Ra,Sa)]:code,
	[pref,Ra,Sa]:vl.
convert2float(_, Ra, Sa, _) -->> % {\+arith_error_check}, !,
	jump_if(ne,integer(_),Ra,L):code,
	[i2f(Ra,Sa),jump(L2), 			% 4.1.93 PVR
	 label(L),move(Ra,Sa),label(L2)]:code,
	[pref,Ra,Sa]:vl.
make_integer_types([], true).
make_integer_types([A|L], F) :- nonvar(A), !,
        make_integer_types(L, F).
make_integer_types([A|L], (integer(A),F)) :- var(A), !,
        make_integer_types(L, F).
make_float_types([], true).
make_float_types([A|L], F) :- nonvar(A), !,
	make_float_types(L, F).
make_float_types([A|L], (float(A),F)) :- var(A), !,
	make_float_types(L, F).
arith_instr(and, Ra, Rb, Rc, integer, and(ti,Ra,Rb,Rc)).
arith_instr( or, Ra, Rb, Rc, integer, or(ti,Ra,Rb,Rc)).
arith_instr(xor, Ra, Rb, Rc, integer, xor(ti,Ra,Rb,Rc)).
arith_instr(sll, Ra, Rb, Rc, integer, sll(ti,Ra,Rb,Rc)).
arith_instr(sra, Ra, Rb, Rc, integer, sra(ti,Ra,Rb,Rc)).
arith_instr(not, Ra,  _, Rc, integer, not(ti,Ra,Rc)).
arith_instr(add, Ra, Rb, Rc, integer, add(ti,Ra,Rb,Rc)).
arith_instr(sub, Ra, Rb, Rc, integer, sub(ti,Ra,Rb,Rc)).
arith_instr(mul, Ra, Rb, Rc, integer, mul(ti,Ra,Rb,Rc)).
arith_instr(div, Ra, Rb, Rc, integer, div(ti,Ra,Rb,Rc)).
arith_instr(mod, Ra, Rb, Rc, integer, mod(ti,Ra,Rb,Rc)).
arith_instr(add, Ra, Rb, Rc,   float, add(tf,Ra,Rb,Rc)).
arith_instr(sub, Ra, Rb, Rc,   float, sub(tf,Ra,Rb,Rc)).
arith_instr(mul, Ra, Rb, Rc,   float, mul(tf,Ra,Rb,Rc)).
arith_instr(div, Ra, Rb, Rc,   float, div(tf,Ra,Rb,Rc)).
arith_comparison(Type, Cond, Ra, Rb) -->
	arith_comparison(Type, Cond, Ra, Rb, false, fail).
arith_comparison(Type, Cond, Ra, Rb, True) -->
        arith_comparison(Type, Cond, Ra, Rb, true, True).
arith_comparison(Type, Cond, Ra, Rb, true, TorFLbl) --> !,
	[jump(Type,Cond,Ra,Rb,TorFLbl)].
arith_comparison(Type, Cond, Ra, Rb, false, TorFLbl) --> !,
	{cond(Cond,Opp)},
	[jump(Type,Opp,Ra,Rb,TorFLbl)].
arith_error(_, _, _) -->> {\+arith_error_check}, !.
arith_error(_, _, nop) -->> !.
arith_error(true, _, Instr) -->> !,
	{error_routine(Instr, ErrName, ErrArgs)},
	[error_jump(ErrName,ErrArgs)]:code.
arith_error(not(C1) or not(C2), FF, Instr) -->>
	single_check(C1, FF, L, TestFlag, Instr),
	single_check(C2, FF, L, TestFlag, Instr),
	{TestFlag==yes},
	!,
	[jump(End)]:code,
	[label(L)]:code,
	{error_routine(Instr, ErrName, ErrArgs)},
	[error_jump(ErrName,ErrArgs)]:code,
	[label(End)]:code.
arith_error(not(C1), FF, Instr) -->>
	single_check(C1, FF, L, TestFlag, Instr),
	{TestFlag==yes},
	!,
	[jump(End)]:code,
	[label(L)]:code,
	{error_routine(Instr, ErrName, ErrArgs)},
	[error_jump(ErrName,ErrArgs)]:code,
	[label(End)]:code.
arith_error(_, _, _) -->> [].
single_check([integer(X),R], _, L, TF, div(ti,_,Rb,_)) -->> {R==Rb}, !,
	divmod_check(integer(X), R, L, TF).
single_check([integer(X),R], _, L, TF, mod(ti,_,Rb,_)) -->> {R==Rb}, !,
	divmod_check(integer(X), R, L, TF).
single_check(  [float(X),R], _, L, TF, div(tf,_,Rb,_)) -->> {R==Rb}, !,
	divmod_check(  float(X), R, L, TF).
single_check([Check,_], FF, _L, _, _) -->>
	Form/form,
	{arg(1,Check,X)}, % Extract the argument of the type check.
	{do_nothing_check(FF, Form, X)}, !.
single_check([Check,R], _, L, yes, _) -->>
	jump_if(ne, Check, R, L):code.
divmod_check(Check, R, L, TF) -->>
        divmod_typecheck(Check, R, L, TF),
        {get_typed_zero(Check, Zero, Eq)},
        divmod_zerocheck(Check, R, L, TF, Zero, Eq).
divmod_typecheck(Check, _, _L,   _) -->> Form/form, {implies(Form, Check)}, !.
divmod_typecheck(Check, R, L, yes) -->> jump_if(ne, Check, R, L):code.
divmod_zerocheck(Ch, _, _L,   _, Z, _) -->>
        F/form, {arg(1,Ch,X)}, {implies(F,X\==Z)}, !.
divmod_zerocheck( _, R, L, yes, Z, Type) -->> [jump(Type,eq,R,Z,L)]:code.
get_typed_zero(float(_), tflt^0.0, tf).
get_typed_zero(integer(_), tint^0, ti).
do_nothing_check(yes, Form, X) :- implies(Form, number(X)), !.
do_nothing_check(no,  Form, X) :- implies(Form, integer(X)), !.
jump_if(EqNe, float(_), Reg, Lbl) -->
	{float},
	!,
	{tag(float,Tag)},
	[test(EqNe,Tag,Reg,Lbl)].
jump_if(EqNe, integer(_), Reg, Lbl) --> !,
	{tag(integer,Tag)},
	[test(EqNe,Tag,Reg,Lbl)].
error_routine(jump(ti,eq,Ra,Rb,_),  '$ eq_error'/2,   [Ra,Rb]).
error_routine(jump(ti,ne,Ra,Rb,_),  '$ ne_error'/2,   [Ra,Rb]).
error_routine(jump(ti,lts,Ra,Rb,_), '$ lt_error'/2,   [Ra,Rb]).
error_routine(jump(ti,ges,Ra,Rb,_), '$ ge_error'/2,   [Ra,Rb]).
error_routine(jump(ti,gts,Ra,Rb,_), '$ gt_error'/2,   [Ra,Rb]).
error_routine(jump(ti,les,Ra,Rb,_), '$ le_error'/2,   [Ra,Rb]).
error_routine(jump(tf,eq,Ra,Rb,_),  '$ feq_error'/2,  [Ra,Rb]).
error_routine(jump(tf,ne,Ra,Rb,_),  '$ fne_error'/2,  [Ra,Rb]).
error_routine(jump(tf,lts,Ra,Rb,_), '$ flt_error'/2,  [Ra,Rb]).
error_routine(jump(tf,ges,Ra,Rb,_), '$ fge_error'/2,  [Ra,Rb]).
error_routine(jump(tf,gts,Ra,Rb,_), '$ fgt_error'/2,  [Ra,Rb]).
error_routine(jump(tf,les,Ra,Rb,_), '$ fle_error'/2,  [Ra,Rb]).
error_routine(add(ti,Ra,Rb,_),      '$ add_error'/2,  [Ra,Rb]).
error_routine(sub(ti,Ra,Rb,_),      '$ sub_error'/2,  [Ra,Rb]).
error_routine(mul(ti,Ra,Rb,_),      '$ mul_error'/2,  [Ra,Rb]).
error_routine(div(ti,Ra,Rb,_),      '$ div_error'/2,  [Ra,Rb]).
error_routine(mod(ti,Ra,Rb,_),      '$ mod_error'/2,  [Ra,Rb]).
error_routine(add(tf,Ra,Rb,_),      '$ fadd_error'/2, [Ra,Rb]).
error_routine(sub(tf,Ra,Rb,_),      '$ fsub_error'/2, [Ra,Rb]).
error_routine(mul(tf,Ra,Rb,_),      '$ fmul_error'/2, [Ra,Rb]).
error_routine(div(tf,Ra,Rb,_),      '$ fdiv_error'/2, [Ra,Rb]).
error_routine(f2i(Ra,_),            '$ int_error'/1,  [Ra]).
error_routine(i2f(Ra,_),            '$ flt_error'/1,  [Ra]).
error_routine(not(ti,Ra,_),         '$ not_error'/1,  [Ra]).
error_routine(and(ti,Ra,Rb,_),      '$ and_error'/2,  [Ra,Rb]).
error_routine(or(ti,Ra,Rb,_),       '$ or_error'/2,   [Ra,Rb]).
error_routine(xor(ti,Ra,Rb,_),      '$ xor_error'/2,  [Ra,Rb]).
error_routine(sll(ti,Ra,Rb,_),      '$ sll_error'/2,  [Ra,Rb]).
error_routine(sra(ti,Ra,Rb,_),      '$ sra_error'/2,  [Ra,Rb]).
subsume(true, G, SG) :- !,
	simplify(G, SG).
subsume(   P, G, SG) :-
	sub(P, G, X, prolog, _),
	simplify(X, SG).
logical_subsume(true, G, SG) :- !,
	logical_simplify(G, SG).
logical_subsume(   P, G, SG) :-
	sub(P, G, X, logical, _),
	logical_simplify(X, SG).
subsume_list(_, [], []).
subsume_list(P, [Cl|Cls], [(H:-SB)|SCls]) :-
	split(Cl, H, B),
	subsume(P, B, SB),
	subsume_list(P, Cls, SCls).
subdisj(P, G, DG) :-
	sub(P, G, X, prolog, _), simplify(X, Y),
	(disj_p(Y) -> DG=Y; DG=(Y;fail)).
stopflag(P, G, F) :- binding_affected(P), \+test_nobind(G), !, F=true.
stopflag(_, _, false).
binding_affected((A,_)) :- binding_affected(A), !.
binding_affected((_,B)) :- binding_affected(B), !.
binding_affected((A;_)) :- binding_affected(A), !.
binding_affected((_;B)) :- binding_affected(B), !.
binding_affected(var(_)) :- !.
binding_affected(deref(_)) :- !.
binding_affected(rderef(_)) :- !.
binding_affected(U) :- an_uninit_mode(U).
sub(P, '$case'(N,I,B),     '$case'(N,I,S), L, Stop) :- !,
	sub(P, B, S, L, Stop).
sub(P, '$test'(D,R,T,A,_), '$test'(D,R,T,A,fail), prolog, Stop) :-
	mutex(P, T, left, prolog),
	!,
	stopflag(P, T, Stop).
sub(P, '$test'(D,R,T,A,_), '$test'(D,R,T,A,fail), logical, Stop) :-
	mutex(P, T, after, logical),
	!,
	stopflag(P, T, Stop).
sub(P, '$test'(D,R,T,A,B), '$test'(D,R,T,A,S), L, Stop) :- !,
	sub(P, B, S, L, Stop).
sub(P, '$else'(R,A,B),     '$else'(R,A,S), L, Stop) :- !,
	sub(P, B, S, L, Stop).
sub(P, (A;B), (SA;SB), L, Stop) :- !,
	sub(P, A, SA, L, StopA),
	sub(P, B, SB, L, StopB),
	or(StopA, StopB, Stop).
sub(P, (A,B), (SA,SB), L, Stop) :- !,
	sub(P, A, SA, L, StopA),
	end_sub(StopA, P, B, SB, L, Stop).
sub(P, (A->B), (SA->SB), L, Stop) :- !,
	sub(P, A, SA, L, StopA),
	end_sub(StopA, P, B, SB, L, Stop).
sub(P, \+(A), \+(SA), L, false) :- !,
	sub(P, A, SA, L, _).
sub(P, not(A), not(SA), L, Stop) :- !,
	sub(P, A, SA, L, Stop).
sub(P, G, SG, L, Stop) :-
	sub_goal(P, G, SG, L, Stop).
end_sub(true,  _, B,  B, _, true).
end_sub(false, P, B, SB, L, Stop) :- sub(P, B, SB, L, Stop).
sub_goal(P, G, fail,  prolog, Stop) :-
	mutex(P, G, left, prolog),
	!,
	stopflag(P, G, Stop).
sub_goal(P, G, fail, logical, Stop) :-
	mutex(P, G, after, logical),
	!,
	stopflag(P, G, Stop).
sub_goal(P, G, true,  prolog, Stop) :-
	subsume_work(P, G, left),
	bindbag(G, P, []),
	!,
	stopflag(P, G, Stop).
sub_goal(P, G, true, logical, Stop) :-
	logical_subsume_work(P, G, after),
	!,
	stopflag(P, G, Stop).
sub_goal(P, G,    G, _, Stop) :-
	stopflag(P, G, Stop).
logical_subsume_work(P, G,    _) :- memberv_conj(G, P), !.
logical_subsume_work(P, G, Time) :- implies(P, G, Time).
subsume_work(P, G,    _) :- memberv_conj(G, P), !.
subsume_work(P, G, Time) :- prolog_implies(P, G, Time).
else(P, G, SG) :-
	simplify(not(P), NP),
	subsume(NP, G, SG).
simplify(A, SA)         :- simp_upv(A, SA, prolog), !.
logical_simplify(A, SA) :- simp_upv(A, SA, logical), !.
simpdisj(A, DSA) :- simplify(A, SA), (disj_p(SA) -> DSA=SA; DSA=(SA;fail)).
simp_upv(X,      SX, L) :- nonvar(X), !, simp_up(X, SX, L).
simp_upv(X, call(X), _) :-    var(X), !.
simp_up('$case'(N,I,C),    S,L):- !,
	simp_upv(C,B,L),simp_one('$case'(N,I,B),S,L).
simp_up('$test'(D,P,T,A,C),S,L):- !,
	simp_upv(C,B,L),simp_one('$test'(D,P,T,A,B),S,L).
simp_up('$else'(P,A,C),    S,L):- !,
	simp_upv(C,B,L),simp_one('$else'(P,A,B),S,L).
simp_up( (A,B), S, L) :- !,
	simp_upv(A,SA,L),simp_upv(B,SB,L),simp_one((SA,SB),S,L).
simp_up( (A;B), S, L) :- !,
	simp_upv(A,SA,L),simp_upv(B,SB,L),simp_one((SA;SB),S,L).
simp_up((A->B), S, L) :- !,
	simp_upv(A,SA,L),simp_upv(B,SB,L),simp_one((SA->SB),S,L).
simp_up( \+(A), S, L) :- !,
	simp_upv(A,SA,L),simp_one( \+(SA),S,L).
simp_up(not(A), S, L) :- !,
	simp_upv(A,SA,L),simp_one(not(SA),S,L).
simp_up(     A, S, L) :- simp_one(A, S, L).
det_control('$case'(_,_,_)).
det_control('$test'(_,_,_,_,_)).
det_control('$else'(_,_,_)).
diff_sol :- fail.
simp_one(not(not(G)), G, _).
simp_one(not(A=B), A\=B, logical).
simp_one( \+(A=B), A\=B, logical).
simp_one(not(G), NG, _) :- opposite(G, NG).
simp_one( \+(G), NG, _) :- opposite(G, NG).
simp_one((A;B), A, prolog) :- A==B, diff_sol, no_side_effects(A).
simp_one((A;B), A, logical) :- A==B.
simp_one((A,B), A, prolog) :- A==B, deterministic(A), no_side_effects(A).
simp_one((A,B), A, prolog) :- A==B, diff_sol, no_side_effects(A).
simp_one((A,B), A, logical) :- A==B.
simp_one((true,A), A, _).
simp_one((A,true), A, _).
simp_one((true;A), true, prolog) :- diff_sol, no_side_effects(A), no_bind(A).
simp_one((true;_), true, logical).
simp_one((A;true), true, prolog) :- diff_sol, no_side_effects(A), no_bind(A).
simp_one((_;true), true, logical).
simp_one((A,fail), fail, prolog) :- no_side_effects(A).
simp_one((_,fail), fail, logical).
simp_one((fail,_), fail, _).
simp_one((fail;A), A, _).
simp_one((A;fail), A, _).
simp_one(('$cut_shallow'(X),B;_), ('$cut_shallow'(X),B), prolog).
simp_one(   ('$cut_deep'(X),B;_),    ('$cut_deep'(X),B), prolog).
simp_one(('$cut_shallow'(X);_), ('$cut_shallow'(X)), prolog).
simp_one(   ('$cut_deep'(X);_),    ('$cut_deep'(X)), prolog).
simp_one('$cut_shallow'(_), true, logical).
simp_one(   '$cut_deep'(_), true, logical).
simp_one((true -> A;_), A, _).
simp_one((fail -> _;B), B, _).
simp_one((A -> true;_),  A, prolog) :- deterministic(A), succeeds(A).
simp_one((A -> true;_),  A, logical) :- succeeds(A).
simp_one((A -> fail;_), fail, prolog) :- no_side_effects(A), succeeds(A).
simp_one((A -> fail;_), fail, logical) :- succeeds(A).
simp_one((A -> _;B), B, prolog) :- no_side_effects(A), fails(A).
simp_one((A -> _;B), B, logical) :- fails(A).
simp_one(not((A;B)), (not(A),not(B)), _).
simp_one(Goal, fail, prolog) :- fails(Goal), no_side_effects(Goal).
simp_one(Goal, fail, logical) :- fails(Goal).
simp_one(A, true, prolog) :- diff_sol,succeeds(A),no_side_effects(A),no_bind(A).
simp_one(A, true, logical) :- succeeds(A).
simp_one(A, true, prolog) :- deterministic(A), succeeds(A), no_bind(A).
simp_one(A, true, logical) :- succeeds(A).
simp_one(deref(X), true, _) :- nonvar(X).
simp_one('$case'(_,_,true), true, _).
simp_one('$case'(_,_,fail), fail, _).
simp_one('$test'(_,_,_,_,fail), fail, _).
simp_one(A==Atm, '$name_arity'(A,Atm,0), prolog) :- var(A), atomic(Atm).
simp_one(Atm==A, '$name_arity'(A,Atm,0), prolog) :- var(A), atomic(Atm).
simp_one(functor(A,Na,Ar),  (A=Na), prolog) :- atomic(Na), integer(Ar), Ar=:=0.
simp_one(functor(A,Na,Ar), (A=Str), prolog) :- atom(Na), integer(Ar), Ar>=0,
        Ar=<5, !,
        functor(Str, Na, Ar).
simp_one(T1, T2, _) :- bitmap_simplify(T1, T2).
simp_one(A=B, true, _) :- A==B.
simp_one(G, G, _). % Need an 'else' notation for default case.
fails(fail).
fails((A,_)) :- fails(A).
fails((A,B)) :- no_side_effects(A), fails(B).
fails((A;B)) :- fails(A), fails(B).
fails(Test) :- 
	encode_test(Test, F1, _, A),
	type_flags(A, F2, _),
	0 is F1/\F2,
	\+errs(Test).
fails(Rel) :-
	encode_relop(Rel, A, Ord, B),
	negate_relop(Ord, OppOrd),
	test_relop(A, OppOrd, B),
	\+errs(Rel).
succeeds(true).
succeeds((A,B)) :- succeeds(A), succeeds(B).
succeeds((A;_)) :- succeeds(A).
succeeds((_;B)) :- succeeds(B).
succeeds(functor(F,N,A)) :-
	nonvar(F), nonvar(N), nonvar(A),
	\+errs(functor(F,N,A)), functor(F,N,A).
succeeds('$name_arity'(F,N,A)) :-
	nonvar(F), nonvar(N), nonvar(A),
	\+errs(functor(F,N,A)), functor(F,N,A).
succeeds(nonvar(A))      :- nonvar(A).
succeeds(ground(A))      :- ground(A).
succeeds(atom(A))        :- atom(A).
succeeds(nil(A))         :- nil(A).
succeeds(integer(A))     :- integer(A).
succeeds(negative(A))    :- negative(A).
succeeds(nonnegative(A)) :- nonnegative(A).
succeeds(float(A))       :- float(A).
succeeds(number(A))      :- number(A).
succeeds(atomic(A))      :- atomic(A).
succeeds(list(A))        :- list(A).
succeeds(cons(A))        :- cons(A).
succeeds(structure(A))   :- structure(A).
succeeds(compound(A))    :- compound(A).
succeeds(simple(A))      :- nonvar(A), simple(A).
succeeds(Rel)            :-
	encode_relop(Rel, A, Ord, B),
	test_relop(A, Ord, B),
	\+errs(Rel).
errs(Test) :-
	encode_relop(Test, A, _, B, arith),
	( atom(A) ; atom(B) ; compound(A) ; compound(B) ).
errs(functor(_,_,X)) :- ( atom(X) ; compound(X) ).
errs(arg(X,_,_)) :- ( atom(X) ; compound(X) ).
opposite(X, Y) :- opp(X, Y), !.
opposite(X, Y) :- opp(Y, X), !.
opposite(X, Y) :- exact_bitmap(X), not_test(X, Y).
opp(true, fail).
opp(A<B, A>=B).
opp(A>B, A=<B).
opp(A=:=B, A=\=B).
opp(A@<B, A@>=B).
opp(A@>B, A@=<B).
opp(A==B, A\==B).
opp(var(A), nonvar(A)).
no_side_effects(true) :- !.
no_side_effects(fail) :- !.
no_side_effects((A,B)) :- !, no_side_effects(A), no_side_effects(B).
no_side_effects((A;B)) :- !, no_side_effects(A), no_side_effects(B).
no_side_effects(A) :- test(A).
deterministic(true) :- !.
deterministic(fail) :- !.
deterministic((A,B)) :- !, deterministic(A), deterministic(B).
deterministic(A) :- test(A).
no_bind(true) :- !.
no_bind(fail) :- !.
no_bind((A,B)) :- !, no_bind(A), no_bind(B).
no_bind((A;B)) :- !, no_bind(A), no_bind(B).
no_bind(A) :- \+binds(A).
update_formula(G, InF, OutF) --> {update_formula(G, InF, OutF)}.
update_formula(G, InF, OutF) :-
	xupdate_formula(G, prolog, InF, yes, _, OutF).
logical_update_formula(G, InF, OutF) :-
	xupdate_formula(G, logical, InF, yes, _, OutF).
update_formula(G, SoFar, InF, OutF) :-
	xupdate_formula(G, prolog, InF, _, SoFar, OutF).
xupdate_formula(fail, _, _, _, _, fail) :- !.
xupdate_formula(_, _, fail, _, _, fail) :- !.
xupdate_formula(G, _, true, _, _, G) :- !.
xupdate_formula(true, _, G, _, _, G) :- !.
xupdate_formula(var(X), _, InF, _, _, fail) :- implies(InF, nonvar(X)), !.
xupdate_formula(var(X), _, InF, _, _, (var(X),InF)) :- !.
xupdate_formula(G, _, InF, _, _, InF) :- memberv_conj(G, InF), !.
xupdate_formula(deref(X), _, InF, _, _, InF) :- memberv_conj(rderef(X), InF), !.
xupdate_formula(deref(X), _, InF, _, _, (deref(X),InF)) :- !.
xupdate_formula(rderef(X), _, InF, _, _, (rderef(X),MidF)) :- !,
	remove_formula(deref(X), InF, MidF).
xupdate_formula((A,B), T, InF, Fl, _, OutF) :-
	nonvar(Fl), !,
	xupdate_formula(A, T, InF, Fl, _, MidF),
	xupdate_formula(B, T, MidF, Fl, _, OutF).
xupdate_formula((A,B), T, InF, Fl, SF, OutF) :-
	var(Fl), !,
	xupdate_formula(A, T, InF, _, SF, MidF),
	xupdate_formula(B, T, MidF, _, SF, OutF).
xupdate_formula(float(X), _, InF, _, _, OutF) :- !,
	i2f_formula(InF, X, MidF),
	(implies(MidF, float(X)) ->
	  OutF=MidF
	; OutF=(float(X),MidF)
	).
xupdate_formula(G, T, InF, Flag, SoFar, OutF) :-
	( T=logical ->
	  ( mutex(G, InF, after) ->
	    OutF=fail
	  ; (bitmap_combine(G, InF, OutF) -> true ; OutF=(G,InF))
	  )
	; T=prolog ->
	  ( var(Flag) -> extended_bindset(G, InF, SoFar, Bs)
	  ; nonvar(Flag) -> extended_bindset(G, InF, Bs)
	  ),
	  ( Bs=[] ->
	    ( mutex(G, InF, left, prolog) ->
	      OutF=fail
	    ; (bitmap_combine(G, InF, OutF) -> true ; OutF=(G,InF))
	    )
	  ; cons(Bs) ->
	    split_formula(Flag, SoFar, Bs, InF, SplitF, RestF),
	    remove_vars(SplitF, MidF),
	    ( mutex(G, MidF, left, prolog) ->
	      OutF=fail
	    ; combine_formula((G,MidF), RestF, OutF)
	    )
	  ; Bs=all ->
	    remove_vars(InF, MidF),
	    ( mutex(G, MidF, left, prolog) ->
	      OutF=fail
	    ; OutF=(G,MidF)
	    )
	  )
	).
step_formula(G, SoFar, InF, OutF) :-
	extended_bindset(G, InF, SoFar, Bs),
	( Bs=[] ->
	  OutF=InF
	; cons(Bs) ->
	  split_formula(_Flag, SoFar, Bs, InF, SplitF, RestF),
	  remove_vars(SplitF, MidF),
	  combine_formula(MidF, RestF, OutF)
	; Bs=all ->
	  remove_vars(InF, OutF)
	).
remove_vars(InF, OutF) :-
	remove_all_vars(InF, MidF),
	notnonvar_ground_formula(InF, NotNV, NotGnd),
	remove_all_derefs(MidF, MidF2, NotNV, NotGnd),
	squeeze_conj(MidF2, OutF), !.
remove_all_vars((A,B), (RA,RB)) :- !,
	remove_all_vars(A, RA),
	remove_all_vars(B, RB).
remove_all_vars(VDisj, true) :- var_in_disj(VDisj), !.
remove_all_vars(Goal, Goal).
var_in_disj(var(V)) :- var(V), !.
var_in_disj(simple(V)) :- var(V), !.
var_in_disj((var(V);_)) :- var(V), !.
var_in_disj((simple(V);_)) :- var(V), !.
var_in_disj((_;Disj)) :- var_in_disj(Disj), !.
remove_all_derefs((A,B), (RA,RB), NNV, NGnd) :- !,
	remove_all_derefs(A, RA, NNV, NGnd),
	remove_all_derefs(B, RB, NNV, NGnd).
remove_all_derefs( deref(V), true,  NNV,    _) :- var(V), inv(V, NNV), !.
remove_all_derefs(rderef(V), Goal,  NNV, NGnd) :- var(V), inv(V, NGnd), !,
	( inv(V, NNV) -> Goal=true ; Goal=deref(V) ).
remove_all_derefs(     Goal, Goal,    _,    _).
remove_formula(U, InF, OutF) :-
	an_uninit_mode(U, Type, X), !,
	remove_uninit(Type, [X], InF, OutF).
remove_formula(T, InF, OutF) :-
	pred_exists(T, InF), !,
	remove_form(T, InF, MidF),
	flat_conj(MidF, OutF).
remove_formula(_T, InF, InF).
remove_form(T, (A,B), (RA,RB)) :- !,remove_form(T, A, RA),remove_form(T, B, RB).
remove_form(T,     U,    true) :- T==U, !.
remove_form(_T,    U,       U) :- !.
split_from_formula(X, (A,B), (RA,RB), (SA,SB)) :- !,
	split_from_formula(X, A, RA, SA),
	split_from_formula(X, B, RB, SB).
split_from_formula(X, G, true,    G) :- varbag(G, Bag), memberv(X, Bag), !.
split_from_formula(_, G,    G, true) :- !.
pred_exists(T, (A,_)) :- pred_exists(T, A), !.
pred_exists(T, (_,B)) :- pred_exists(T, B), !.
pred_exists(T, U) :- T==U, !.
combine_formula(F1, F2, OutF) :- unionv_conj(F1, F2, OutF).
intersect_formula(F1, F2, OutF) :- intersect_formula(F1, F2, OutF, true).
intersect_formula((C1,C2), Conj) --> !,
        intersect_formula(C1, Conj),
        intersect_formula(C2, Conj).
intersect_formula(A, Conj) --> {memberv_conj(A, Conj)}, !, co(A).
intersect_formula(_A, _Conj) --> [].
intersect_formula_list([F], F) :- !.
intersect_formula_list([F1|Fs], F) :- cons(Fs), !,
        intersect_formula_list(Fs, F2),
        intersect_formula(F1, F2, F).
union_formula(F1, F2, OutF) :- unionv_conj(F1, F2, OutF).
split_deref(    (A,B),   (AD,BD)) :- !, split_deref(A, AD), split_deref(B, BD).
split_deref( deref(X),  deref(X)) :- !.
split_deref(rderef(X), rderef(X)) :- !.
split_deref(       _G,      true).
split_deref(    (A,B),   (AD,BD), (AG,BG)) :- !,
	split_deref(A, AD, AG),
	split_deref(B, BD, BG).
split_deref( deref(X),  deref(X), true) :- !.
split_deref(rderef(X), rderef(X), true) :- !.
split_deref(        G,      true,    G).
trim_mode((H:-F), (H:-NF)) :- keep_uninit(H, F, NF).
split_formula(SoFar, Term, InF, OutF, RestF) :-
	split_formula(_, SoFar, Term, InF, OutF, RestF).
split_formula(Flag, SoFar, Term, InF, OutF, RestF) :-
	vars_in_unify(Term, InF, RelVars),
	( var(Flag) ->
	  uninit_set(InF, Uni),
	  diffv(SoFar, Uni, AliVars),
	  aliasing_flag(AliVars, RelVars, Flag)
	; true
	),
	notnonvar_ground_formula(InF, NotNV, NotGnd),
	split_form_vars(Flag, NotNV, NotGnd, RelVars, InF, F1, SF1),
	logical_simplify(F1, F2),
	flat_conj(F2, F3),
	squeeze_conj(F3, OutF),
	flat_conj(SF1, RestF),
	!.
split_form_vars(Flag, NN, NG, RelVars, (A1,A2), (B1,B2), (C1,C2)) :- !,
	split_form_vars(Flag, NN, NG, RelVars, A1, B1, C1),
	split_form_vars(Flag, NN, NG, RelVars, A2, B2, C2).
split_form_vars(Flag, NN, NG, RelVars, A, B, C) :-
	split_one(Flag, NN, NG, RelVars, A, B, C).
split_one(_,    _,  _,  _,      true,      true, true) :- !.
split_one(_,    _,  _,  _,      fail,      fail, true) :- !.
split_one(yes,  _,  _,  _,    var(X),    var(X), true) :- !.
split_one(yes, NN,  _,  _,  deref(X),  deref(X), true) :- inv(X, NN), !.
split_one(yes,  _,  _,  _,  deref(X),  deref(X), deref(X)) :- !.
split_one(yes,  _, NG,  _, rderef(X), rderef(X), true) :- inv(X, NG), !.
split_one(yes,  _,  _,  _, rderef(X), rderef(X), rderef(X)) :- !.
split_one(_,    _,  _, Vs,         A,      true,    A) :-
	varset(A, VA), disjointv(VA, Vs), !.
split_one(_,    _,  _,  _,         A,         A, true).
notnonvar_formula(Form, Vars) :-
	varset(Form, VS),
	nonvar_set(Form, NVSet),
	diffv(VS, NVSet, Vars).
notnonvar_ground_formula(Form, NotNV, NotGnd) :-
	varset(Form, VS),
	nonvar_set(Form, NV),
	ground_set(Form, Gnd),
	diffv(VS, NV, NotNV),
	diffv(VS, Gnd, NotGnd).
aliasing_flag(AliVars, Rel, F) :- disjointv(AliVars, Rel), !, F=no.
aliasing_flag(_AliVars, _Rel, yes).
an_uninit_mode(U) :- an_uninit_mode(U, _, _).
an_uninit_mode(uninit(V),     mem, V).
an_uninit_mode(uninit_reg(V), reg, V).
an_uninit_mode(uninit(T,V),     T, V) :- mem_reg(T).
an_uninit_mode(uninit(T,V,_),   T, V) :- mem_reg(T).
mem_reg(mem).
mem_reg(reg).
mem_reg(either).
split_uninit((A,B), (AU,BU), (AI,BI)) :- !,
	split_uninit(A, AU, AI),
	split_uninit(B, BU, BI).
split_uninit(G, G, true) :- an_uninit_mode(G), !.
split_uninit(G, true, G).
split_uninit_deref((A,B), (AU,BU), (AI,BI)) :- !,
	split_uninit_deref(A, AU, AI),
	split_uninit_deref(B, BU, BI).
split_uninit_deref(deref(X), deref(X), true) :- !.
split_uninit_deref(       G,        G, true) :- an_uninit_mode(G), !.
split_uninit_deref(       G,     true,    G).
split_unbound((A,B), (AV,BV), (AO,BO)) :- !,
	split_unbound(A, AV, AO),
	split_unbound(B, BV, BO).
split_unbound(var(X), var(X), true) :- !.
split_unbound(     G,      G, true) :- an_uninit_mode(G), !.
split_unbound(     G,   true,    G).
uninit_set(Conj, Set) :- uninit_bag(Conj, Bag), sort(Bag, Set).
uninit_bag(Conj, Bag) :- uninit_bag(Conj, Bag, []).
uninit_set_type(T, Conj, Set) :- uninit_bag_type(T, Conj, Bag), sort(Bag, Set).
uninit_bag_type(T, Conj, Bag) :- uninit_bag_type(T, Conj, Bag, []).
uninit_bag((A,B)) --> !, uninit_bag(A), uninit_bag(B).
uninit_bag(G) --> {an_uninit_mode(G, _, V)}, !, [V].
uninit_bag(_G) --> [].
 
uninit_bag_type(T, (A,B)) --> !, uninit_bag_type(T, A), uninit_bag_type(T, B).
uninit_bag_type(T, G) --> {an_uninit_mode(G, T, V)}, !, [V].
uninit_bag_type(_T, _G) --> [].
unbound_set(Conj, Set) :- unbound_bag(Conj, Bag), sort(Bag, Set).
unbound_bag(Conj, Bag) :- unbound_bag(Conj, Bag, []).
unbound_bag((A,B)) --> !, unbound_bag(A), unbound_bag(B).
unbound_bag(var(V)) --> !, [V].
unbound_bag(G) --> {an_uninit_mode(G, _, V)}, !, [V].
unbound_bag(_G) --> [].
 
remove_uninit(Init, InF, OutF) :-
	remove_uninit(Init, InF, MidF, true),
	flat_conj(MidF, OutF).
remove_uninit(Init, (A,B)) --> !,
        remove_uninit(Init, A),
        remove_uninit(Init, B).
remove_uninit(Init, G) -->
	{an_uninit_mode(G, _, V)}, 
        {var(V), memberv(V, Init)}, !.
remove_uninit(_Init, G) -->
        co(G).
remove_uninit(Type, Init, InF, OutF) :-
	remove_uninit(Type, Init, InF, MidF, true),
	flat_conj(MidF, OutF).
remove_uninit(Type, Init, (A,B)) --> !,
        remove_uninit(Type, Init, A),
        remove_uninit(Type, Init, B).
remove_uninit(Type, Init, G) -->
	{an_uninit_mode(G, Type, V), memberv(V, Init)}, !.
remove_uninit(_Type, _Init, G) -->
        co(G).
keep_uninit(Term, InF, OutF) :-
	varbag(Term, Vars),
	keep_uninit(Vars, InF, MidF, true),
	squeeze_conj(MidF, OutF).
keep_uninit(Vars, (A,B)) --> !,
        keep_uninit(Vars, A),
        keep_uninit(Vars, B).
keep_uninit(Vars, G) -->
	{an_uninit_mode(G, _, V)}, 
        {var(V), \+memberv(V, Vars)}, !.
keep_uninit(_Vars, G) -->
	co(G).
remove_all_uninit(InF, OutF) :-
        uninit_set(InF, UnVars),
        remove_uninit(UnVars, InF, OutF).
extended_bindset( X=Y, InF, SF, Set) :-
	uninit_set(InF, Uni),
	e_bindset(X, Y, Uni, SF, Set), !.
extended_bindset(Goal, InF, SF, Set) :-
	bindset(Goal, B),
	grounds_in_form(InF, Gnd), diffv(B, Gnd, Set),
	disjointv(Set, SF), !.
extended_bindset(_Goal, _InF, _SF, all).
extended_bindset( X=Y, InF, Set) :-
	uninit_set(InF, Uni),
	e_bindset(X, Y, Uni, Set), !.
extended_bindset(Goal, InF, Set) :-
	bindset(Goal, B),
	grounds_in_form(InF, Gnd), diffv(B, Gnd, Set),
	Set=[], !.
extended_bindset(_Goal, _InF, all).
e_bindset(X, Y, U, SF, BS) :- is_new(X, U, SF), is_new(Y, U, SF), !, BS=[].
e_bindset(X, _Y, U, SF, BS) :- is_new(X, U, SF), !, BS=[X].
e_bindset(_X, Y, U, SF, BS) :- is_new(Y, U, SF), !, BS=[Y].
e_bindset(X, Y, U, BS) :- inv(X, U), inv(Y, U), !, BS=[].
e_bindset(X, _Y, U, BS) :- inv(X, U), !, BS=[X].
e_bindset(_X, Y, U, BS) :- inv(Y, U), !, BS=[Y].
is_new(X,   _, SF) :- var(X), \+inv(X, SF), !.
is_new(X, Uni,  _) :- inv(X, Uni), !.
bindset( X=Y, InF, BS) :- uninit_set(InF, U),
	(inv(X, U), !, BS=[X] ; inv(Y, U), !, BS=[Y]).
bindset(Goal, InF, BS) :-
	bindset(Goal, B), nonvar_set(InF, NV), diffv(B, NV, BS).
bindbag(Goal, InF, BBag) :- bindset(Goal, InF, BBag).
