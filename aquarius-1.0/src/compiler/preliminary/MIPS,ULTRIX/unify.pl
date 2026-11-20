acc_info(    sf, V,  InSF,  OutSF, includev(V,InSF,OutSF)).
acc_info(   gnd, X, InGnd, OutGnd, includev(X,InGnd,OutGnd)).
acc_info(   drf, D, InDrf, OutDrf, includev(D,InDrf,OutDrf)).
acc_info(    vl, V,   Out,     In, Out=[V|In]).
acc_info(  form, F,   InF,   OutF, update_formula(F,InF,OutF)).
acc_info(  code, I,   Out,     In, Out=[I|In]).
acc_info(offset, S, InOff, OutOff, (OutOff is InOff+S)).
acc_info(newvar, V,   Out,     In, Out=[V|In]).
acc_info(  conj, C,   Out,     In, Out=(C,In)).
pass_info(fail).
pass_info(type).
pass_info(aun, []).
pass_info(um, []).
pass_info(top, none).
pred_info(       unify, 1,   [           aun,sf,vl,form,fail,code]).
pred_info(     unify_2, 2,   [drf,gnd,um,aun,sf,vl,form,fail,code]).
pred_info(     unify_3, 2,   [drf,gnd,um,aun,sf,vl,form,fail,code]).
pred_info(unify_3_conj, 1,   [drf,gnd,um,aun,sf,vl,form,fail,code]).
pred_info(unify_nonvar, 2,   [drf,gnd,um,aun,sf,vl,form,fail,code]).
pred_info(unify_nonvar, 4,   [drf,gnd,um,aun,sf,vl,form,fail,code]).
pred_info(   unify_var, 2,   [drf,gnd,um,aun,sf,vl,form,fail,code]).
pred_info(    unify_rm, 5,   [drf,gnd,um,aun,sf,vl,form,fail,code]).
pred_info(    unify_rm, 8,   [drf,gnd,um,aun,sf,vl,     fail     ]).
pred_info(    unify_wm, 4,   [drf,gnd,um,aun,sf,vl,form,fail,code]).
pred_info(    unify_wm, 8,   [drf,gnd,um,       vl,     fail     ]).
pred_info(  unify_args, 5,   [drf,gnd,um,aun,sf,vl,form,fail,code,type]).
pred_info(  unify_args, 6,   [drf,gnd,um,aun,sf,vl,form,fail,code,type]).
pred_info(   unify_arg, 7,   [drf,gnd,um,aun,sf,vl,form,fail,code,type]).
pred_info(  init_unify, 4,   [drf,gnd,um,aun,sf,vl,form,fail,code]).
pred_info( xinit_unify, 4,   [drf,gnd,um,aun,sf,vl,form,fail,code]).
pred_info(uninit_unify, 4,   [drf,gnd,um,aun,sf,vl,form,     code]).
pred_info( unify_var_i, 2,   [drf,gnd,um,aun,sf,vl,form,fail,code]).
pred_info( unify_var_i, 4,   [drf,gnd,um,aun,sf,vl,form,fail,code]).
pred_info( unify_var_u, 2,   [drf,gnd,um,    sf,vl,form,     code]).
pred_info(    create_arg, 2, [           sf,vl,form,     code]).
pred_info(    new_var_nf, 1, [           sf,vl,          code]).
pred_info(    new_var_nf, 2, [           sf,vl,          code]).
pred_info(new_umemvar_nf, 1, [           sf,vl,          code]).
pred_info(       new_var, 1, [           sf,vl,form,     code]).
pred_info(       new_var, 2, [           sf,vl,form,     code]).
pred_info(      new_vars, 1, [           sf,vl,form,     code]).
pred_info(  new_var_list, 2, [           sf,vl,form,     code]).
pred_info(     writemode, 1, [    um,    sf,vl,          code]).
pred_info(     writemode, 5, [    um,aun,sf,vl,form,     code]).
pred_info(   b_writemode, 2, [    um,aun,sf,vl,form,     code,top,offset]).
pred_info(   b_writeargs, 4, [    um,aun,sf,vl,form,     code,top,offset]).
pred_info(    fill_slots, 2, [    um,aun,sf,vl,form,     code,top]).
pred_info(initialize_var, 2, [    um,aun,sf,vl,form,     code,top]).
pred_info(  push_if_init, 2, [    um,aun,sf,vl,form,     code,top]).
pred_info( is_uninit_mem, 1, [    um,    sf,   form          ]).
pred_info(          move_arg, 5, [drf,gnd,sf,vl,form,code,type]).
pred_info(          move_arg, 3, [drf,gnd,sf,vl,form,code,type]).
pred_info(    gnd_drf_update, 2, [drf,gnd,      form]).
pred_info(        drf_update, 2, [drf,          form]).
pred_info(      pragma_align, 2, [code]).
pred_info(        pragma_tag, 2, [code]).
pred_info(   cond_pragma_tag, 2, [code]).
pred_info(   pragma_tag_form, 1, [form,code]).
pred_info(         align_pad, 1, [code]).
pred_info(       uninit_dest, 3, [um]).
pred_info(         cond_pref, 1, [vl]).
pred_info(       uninit_bind, 2, [um,vl,form,code]).
pred_info(       uninit_move, 2, [um,   form,code]).
pred_info(      term_formula, 2, [form]).
pred_info(fence_if_nosurvive, 0, [vl]).
pred_info(     unify_depth_2, 3, [conj,newvar]).
pred_info(     unify_depth_2, 5, [conj,newvar]).
pred_info( remove_uninit, 1, [form]).
pred_info( remove_uninit, 2, [form]).
pred_info(          ct_u, 1, [form,gnd]).
pred_info(         ctest, 1, [form]).
pred_info(         rtest, 2, [   form,fail,code]).
pred_info(      rtest_in, 2, [   form,fail,code]).
pred_info(   rtest_deref, 2, [vl,form,     code]).
pred_info(rtest_in_deref, 2, [vl,form,     code]).
pred_info(explicit_deref, 2, [um,vl,form,     code]).
pred_info(          rt_d, 2, [vl,form,     code,drf]).
pred_info(       rt_in_d, 2, [vl,form,     code,drf]).
ct_u(nonvar(X)) -->> Gnd/gnd, {inv(X, Gnd)}, !.
ct_u(Test)      -->> ctest(Test).
rt_d(X, X) -->> Drf/drf, {inv(X, Drf)}, !.
rt_d(X, T) -->> rtest_deref(X, T).
rt_in_d(X, X) -->> Drf/drf, {inv(X, Drf)}, !.
rt_in_d(X, T) -->> rtest_in_deref(X, T).
unify(X=Y, ISF, OSF, IF) --> unify(X=Y, ISF, OSF, _, IF).
unify(X=Y, ISF, OSF, VList, IF) -->
	unify(X=Y, VList, ISF, OSF, IF, _).
unify(X=Y, VList, ISF, OSF, IF, OF) -->
	unify(X=Y, ISF, OSF, VList, [], IF, OF).
unify(X=Y, ISF, OSF, Vs, Vl, IF, OF) -->
	{varset(X=Y, Aun)},
	unify(X=Y, Aun, ISF, OSF, Vs, Vl, IF, OF, fail).
unify_goal(Unify, VList, Aun, ISF, OSF, IF, OF) -->
	unify(Unify, Aun, ISF, OSF, VList, [], IF, OF, fail).
unify(X=Y) -->>
	insert(ExtInSF, IntInSF):sf,
	IF/form,
	{uninit_set(IF, UnAll)},
	{diffv(ExtInSF, UnAll, IntInSF)},
		{grounds_in_form(IF, Gnd)},
		{rderef_set(IF, Drf)},
		{intersectv(Drf, Gnd, StayDrf)},
		{uninit_set_type(mem, IF, UM)},
		unify_2(X, Y):[drf(StayDrf,_),gnd(Gnd,_),um(UM)],
	insert(IntOutSF, ExtOutSF):sf,
	{varset(X=Y, Vars), unionv(IntOutSF, Vars, ExtOutSF)},
	{intersectv(UnAll, IntOutSF, OutInit)},
	remove_uninit(OutInit),
	update_formula(X=Y, ExtInSF):form.
unify((U1,U2)) -->> unify(U1), unify(U2).
unify_2(X, Y) -->> {   var(X),    var(Y)}, !, unify_var(X, Y).
unify_2(X, Y) -->> {   var(X), nonvar(Y)}, !, unify_3(X, Y).
unify_2(X, Y) -->> {nonvar(X),    var(Y)}, !, unify_3(Y, X).
unify_2(X, Y) -->> {nonvar(X), nonvar(Y)}, !, unify_nonvar(X, Y).
unify_nonvar(X, Y) -->> {functor(X, N, A), functor(Y, N, A)}, !,
	unify_nonvar(X, Y, 1, A).
unify_nonvar(_X, _Y) -->> [fail]:code, [fail]:form.
unify_nonvar(_X, _Y, I, A) -->> {I>A}, !.
unify_nonvar(X, Y, I, A) -->> {I=<A}, !,
	{arg(I, X, Xi)},
	{arg(I, Y, Yi)},
	unify_2(Xi, Yi),
	{I1 is I+1},
	unify_nonvar(X, Y, I1, A).
unify_3(X, Y) -->> SF/sf, {\+inv(X, SF)}, !,
	uninit_unify(X, Y, nonlast, _),
	[X]:sf.
unify_3(X, Y) -->> Gnd/gnd, {inv(X, Gnd)}, !,
	init_unify(X, Y, nonlast, _).
unify_3(X, Y) -->>
	{unify_depth(X, Y, NewY, _Vars, Conj)},
	init_unify(X, NewY, nonlast, _),
	unify_3_conj(Conj).
unify_3_conj(true) -->> [].
unify_3_conj((X=Y,Conj)) -->> unify_2(X, Y), unify_3_conj(Conj).
unify_var(X, Y) -->> SoFar/sf, {inv(X, SoFar),   inv(Y, SoFar)}, !,
	unify_var_i(X, Y).
unify_var(X, Y) -->> SoFar/sf, {inv(X, SoFar), \+inv(Y, SoFar)}, !,
	uninit_dest(Y, YDest, Flag),
	cond_pref(Flag),
	[X,Y]:vl,
	map_formula(X, Y):form,
	cond_pragma_tag(Flag, Y),
	[move(X,YDest)]:code,
	[Y]:sf.
unify_var(X, Y) -->> SoFar/sf, {\+inv(X, SoFar),   inv(Y, SoFar)}, !,
	uninit_dest(X, XDest, Flag),
	cond_pref(Flag),
	[Y,X]:vl,
	map_formula(Y, X):form,
	cond_pragma_tag(Flag, X),
	[move(Y,XDest)]:code,
	[X]:sf.
unify_var(X, Y) -->> SoFar/sf, {\+inv(X, SoFar), \+inv(Y, SoFar)}, !,
	unify_var_u(X, Y).
cond_pref(yes) -->> !, [pref]:vl.
cond_pref( no) -->> !, [].
cond_pragma_tag(yes, _) -->> [].
cond_pragma_tag(no,  X) -->> pragma_tag(X, var).
uninit_dest(X,  X, yes) -->> UM/um, \+inv(X, UM), !.
uninit_dest(X, [X], no) -->> UM/um,   inv(X, UM), !.
map_formula(X, Y, InF, OutF) :-
	map_terms([X], [Y], InF, InFY),
	union_formula(InF, InFY, OutF).
unify_var_i(X, Y) -->> Form/form, {atomic_value(Form, X, A)}, !,
	unify_2(Y, A).
unify_var_i(X, Y) -->> Form/form, {atomic_value(Form, Y, A)}, !,
	unify_2(X, A).
unify_var_i(X, Y) -->> ctest(atomic(X)), ctest(atomic(Y)), !,
	rtest_in_deref(X, T),
	rtest_in_deref(Y, U),
	[T,U]:vl,
	Fail/fail,
	[equal(T,U,Fail)]:code.
unify_var_i(X, Y) -->>
	Form/form,
	{unify_flag(Form, X, Xf)},
	{unify_flag(Form, Y, Yf)},
	unify_var_i(Xf, Yf, X, Y).
unify_var_i(var, nonvar, X, Y) -->> !,
	rtest_in_deref(X, T),
	rtest_in(trail(T), T),
	[Y,T]:vl,
	pragma_tag_form(T),
	[move(Y,[T])]:code.
unify_var_i(nonvar, var, X, Y) -->> !,
	rtest_in_deref(Y, T),
	rtest_in(trail(T), T),
	[X,T]:vl,
	pragma_tag_form(T),
	[move(X,[T])]:code.
unify_var_i(Xf, Yf, X, Y) -->>
	explicit_deref(X, T), % 12.3.93
	explicit_deref(Y, U), % 12.3.93
	[T,U]:vl, % 12.3.93
	fence_if_nosurvive,
	Fail/fail,
        [unify(T,U,Xf,Yf,Fail)]:code, % *** Call to general unify ***
	remove_vars:form.	% Because binding has many effects.
explicit_deref(X, Y) -->>
	InF/form,
        {var(X), \+memberv_conj(deref(X),InF), \+memberv_conj(rderef(X),InF)},
        !,
	[pref,X,Y]:vl,
        [deref(X,Y)]:code.
explicit_deref(X, [X]) -->>
        UM/um, {var(X), inv(X,UM)},
        !.
explicit_deref(X, X) -->> [].
fence_if_nosurvive -->> {  survive('$unify'(_,_))}, !.
fence_if_nosurvive -->> {\+survive('$unify'(_,_))}, !, [fence]:vl.
unify_flag(Form, X, nonvar) :- implies(Form, nonvar(X)), !.
unify_flag(Form, X,    var) :- implies(Form, var(X)), !.
unify_flag(_Form, _X,  any).
unify_var_u(X, Y) -->> UM/um, {inv(X, UM), inv(Y, UM)}, !,
	[X,Y]:sf,
	[deref(X),deref(Y),var(X),var(Y)]:form,
	[X,pref,X,Y]:vl,
	pragma_tag(X, var),
	[move(X,[X])]:code,
	pragma_tag(Y, var),
	[move(X,[Y])]:code.
unify_var_u(X, Y) -->> UM/um, {inv(X, UM), \+inv(Y, UM)}, !,
	[X,Y]:sf,
	[deref(X),deref(Y),var(X),var(Y)]:form,
	[X,pref,X,Y]:vl,
	pragma_tag(X, var),
	[move(X,[X])]:code,
	[move(X,Y)]:code.
unify_var_u(X, Y) -->> UM/um, {\+inv(X, UM), inv(Y, UM)}, !,
	[X,Y]:sf,
	[deref(X),deref(Y),var(X),var(Y)]:form,
	[pref,Y,X,X]:vl,
	[move(Y,X)]:code,
	pragma_tag(X, var),
	[move(X,[X])]:code.
unify_var_u(X, Y) -->> UM/um, {\+inv(X, UM), \+inv(Y, UM)}, !,
	new_var_nf(X, Y).
uninit_unify(X, Term, Last, [Lbl|LLbls]) -->> {compound(Term)}, !,
	uninit_bind(X, Term),
	writemode(Last, X, Term, Lbl, LLbls).
uninit_unify(X, Term, _Last, _LLbls) -->> {atomic(Term)}, !,
	uninit_bind(X, Term).
uninit_unify(X, Var, _Last, _LLbls) -->> {var(Var)}, !,
	unify_var(X, Var).
uninit_bind(X, Term) -->>
	[X]:vl,
	{make_word(Term, Word)},
	uninit_move(Word, X),
	term_formula(X, Term).
uninit_move(Word, X) -->> UM/um, {\+inv(X, UM)}, !,
	[deref(X)]:form,
	[move(Word,X)]:code.
uninit_move(Word, X) -->> UM/um,   {inv(X, UM)}, !,
	pragma_tag(X, var),
	[move(Word,[X])]:code.
term_formula(X, Term) -->> {nonvar(Term)}, !,
	{functor(Term, Na, Ar)},
	['$name_arity'(X,Na,Ar)]:form.
term_formula(_X, Term) -->> {var(Term)}, !.
init_unify(X, T, L, LL) -->>
	insert(InF, InInitF):form,
	SoFar/sf,
	{split_formula(_, SoFar, X=T, InF, InInitF, RestF)},
	xinit_unify(X, T, L, LL),
	insert(OutInitF, OutF):form,
	{combine_formula(OutInitF, RestF, OutF)}.
xinit_unify(X, Term, Last, [_Lbl|LLbls]) -->> {atomic(Term)}, ct_u(nonvar(X)),!,
	rtest_deref(X, T),
	unify_rm(T, Term, Last, LLbls, no).
xinit_unify(X, Term, Last, [_Lbl|LLbls]) -->>{compound(Term)}, ct_u(nonvar(X)),!,
	rtest_deref(X, T),
	{term_test(Term, T, Test)},
	rtest(Test, T),
	unify_rm(T, Term, Last, LLbls, no).
xinit_unify(X, Term, Last, [_Lbl|LLbls]) -->> {nonvar(Term)}, ctest(var(X)), !,
	rtest_deref(X, T),
	unify_wm(T, Term, Last, LLbls).
xinit_unify(X, Term, _Last, [_Lbl|_LLbls])-->>
	{atomic(Term)}, !,
	rtest_deref(X, T),
	rtest_in(trail_if_var(T), T),
	{term_tag(Term, _Tag)},
	{make_word(Term, _, Word)},
	Fail/fail,
	[T]:vl,
	[unify_atomic(T,Word,Fail)]:code.
xinit_unify(X, Term, Last, [_Lbl|LLbls]) -->> {nonvar(Term)}, !,
	rtest_deref(X, T),
	{term_tag(Term, Tag)},
	{term_test(Term, T, Test)},
	Fail/fail,
	[T]:vl,
	[switch(Tag,T,WriteLabel,ReadLabel,Fail)]:code,
	insert(Form, OutF):form,
	SoFar/sf,
	{update_formula(var(T), Form, WForm)},
	[label(WriteLabel)]:code,
	unify_wm(T, Term, Last, LLbls):[aun([]),form(WForm,OutFW),sf(SoFar,_)],
	[jump(EndLabel)]:code,
	{update_formula(Test, Form, RForm)},
	[label(ReadLabel)]:code,
	unify_rm(T, Term, Last, LLbls, yes):[form(RForm,OutFR)],
	[jump(EndLabel)]:code, % peep_flat did this
	[label(EndLabel)]:code,
	{intersect_formula(OutFW, OutFR, OutF)}.
xinit_unify(X, Term, _Last, [_Lbl|_LLbls]) -->> {var(Term)}, !,
	unify_var(X, Term).
unify_wm(X, T, Last, LLbls, SF, IF, OF, Code) -->>
	unify_wm(X,T, Last, LLbls):[aun([]),form(IF,OF),sf(SF,_),code(Code,[])].
unify_rm(X, T, Last, LLbls, Opt, IF, OF, Code) -->>
	unify_rm(X, T, Last, LLbls, Opt):[form(IF,OF),code(Code,[])].
unify_rm(X, Term, _Last, LLbls, Opt) -->> {structure(Term)}, !,
	[X]:vl,
	{functor(Term, N, A), Term=..[N|Args]},
	rtest_in('$name_arity'(X,N,A), X),
	unify_args(Args, 1, X, LLbls, Opt):type(structure).
unify_rm(X, Term, _Last, LLbls, Opt) -->> {cons(Term)}, !,
	[X]:vl,
	{Term=[Hd|Tl], Args=[Hd,Tl]},
	unify_args(Args, 0, X, LLbls, Opt):type(cons).
unify_rm(X, Term, _Last, _LLbls, _Opt) -->> {atom(Term)}, !,
	[X]:vl,
	rtest_in('$name_arity'(X,Term,0), X).
unify_rm(X, Term, _Last, _LLbls, _Opt) -->> {number(Term)}, !,
	[X]:vl,
	rtest_in('$name_arity'(X,Term,0), X).
unify_wm(X, Term, Last, [Lbl|LLbls]) -->>
	{compound(Term)}, !,
	[X]:vl,
	rtest_in(trail(X), X),
	{term_tag(Term, Tag)},
	pragma_tag(X, var),
	[move(Tag^r(h),[X])]:code,
	writemode(Last, X, Term, Lbl, LLbls).
unify_wm(X, Term, _Last, _LLbls) -->>
	{atomic(Term)}, !,
	[X]:vl,
	{term_tag(Term, Tag)},
	rtest_in(trail(X), X),
	pragma_tag(X, var),
	[move(Tag^Term,[X])]:code.
unify_args(Args, I, X, LLbls, Opt) -->> unify_args([], Args, I, X, LLbls, Opt).
unify_args( [],  [], _I, _X, _LLbls, _Opt) -->> !.
unify_args(InV, [A], I, X, LLbls, no) -->> !,
	unify_arg(InV, _, A, I, X, nonlast, LLbls).
unify_args(InV, [A], I, X, LLbls, yes) -->> !,
	unify_arg(InV, _, A, I, X, last, LLbls).
unify_args(InV, [A,B|Args], I, X, LLbls, Opt) -->> !,
	unify_arg(InV, OutV, A, I, X, nonlast, _),
	{I1 is I+1},
	unify_args(OutV, [B|Args], I1, X, LLbls, Opt).
unify_arg(InV, OutV, A, I, X, _Last, _LLbls) -->> {var(A)},
	SoFar/sf, {\+inv(A,SoFar)},
	UM/um, {\+inv(A,UM)}, !,
	move_arg(InV, OutV, X, I, A),
	sort:sf.
unify_arg(InV, OutV, A, I, X, Last, LLbls) -->>
	move_arg(InV, OutV, X, I, Y),
	init_unify(Y, A, Last, LLbls).
move_arg([Y|Vs], Vs, _X, _I, Y) -->> [].
move_arg([],     [], X, I, Y) -->> move_arg(X, I, Y).
move_arg(X, I, Y) -->>
	Type/type,
	pragma_tag(X, Type),
	pragma_align(X, I),
	[move([X+I],Y)]:code,
	[X,Y]:vl,
	[Y]:sf,
	gnd_drf_update(Y, X).
pragma_tag(X, Type) -->>
	{tag(Type, Tag)},
	[pragma(tag(X,Tag))]:code.
pragma_tag_form(X) -->> F/form, {get_tag(F, X, Tag)}, !,
	[pragma(tag(X,Tag))]:code.
pragma_tag_form(_) -->> [].
pragma_align(_X, _I) -->> [].
gnd_drf_update(Y, X) -->> Gnd/gnd, {inv(X, Gnd)}, !, [Y]:gnd,
	combine_formula(ground(Y)):form,
	drf_update(Y, X).
gnd_drf_update(_, _) -->> [].
drf_update(Y, X) -->> Drf/drf, {inv(X, Drf)}, !, [Y]:drf,
	combine_formula(rderef(Y)):form.
drf_update(_, _) -->> [].
create_arg(Var, Var) -->> {var(Var)}, SoFar/sf, {inv(Var, SoFar)}, !.
create_arg(Var, Var2) -->> {var(Var)}, SoFar/sf, {\+inv(Var, SoFar)}, !,
	new_var_nf(Var, Var2).
create_arg(Term, Word) -->> {atomic(Term)}, !, {make_word(Term, Word)}.
create_arg(Term, X) -->> {compound(Term)}, !,
	term_formula(X, Term),
	combine_formula(deref(X)):form,
	[X]:vl,
	[X]:sf, % Added Jan. 11
	{make_word(Term, Word)},
	[move(Word,X)]:code,
	insert(ExtInSF, IntInSF):sf,
	InF/form,
	{uninit_set(InF, Uninit)},
	{intersectv(ExtInSF, Uninit, UNSF)},
	{diffv(ExtInSF, UNSF, IntInSF)},
	{uninit_set_type(mem, InF, UM)},
		writemode(Term):um(UM),
	insert(IntOutSF, ExtOutSF):sf,
	{unionv(IntOutSF, UNSF, ExtOutSF)}.
new_var_nf(X) -->>
	[X]:sf,
	[X,X]:vl,
	{tag(var, Tvar)},
	[move(Tvar^r(h),X)]:code,
	[pragma(push(variable))]:code,
	[push(X,r(h),1)]:code,
	true.
new_var_nf(X, Y) -->>
	{X\==Y}, !,
	[X,Y]:sf,
	[X,pref,X,Y,Y]:vl,
	{tag(var, Tvar)},
	[move(Tvar^r(h),X)]:code,
	[move(Tvar^r(h),Y)]:code,
	[pragma(push(variable))]:code,
	[push(Y,r(h),1)]:code,
	true.
new_var_nf(X, Y) -->>
	{X==Y}, !,
	new_var_nf(X).
new_var(X) -->>
	combine_formula((deref(X),var(X))):form,
	new_var_nf(X).
new_var(X, Y) -->>
	{X\==Y}, !,
	combine_formula((deref(X),var(X),deref(Y),var(Y))):form,
	new_var_nf(X, Y).
new_var(X, Y) -->>
	{X==Y}, !,
	new_var(X).
new_umemvar_nf(X) -->>
	[X]:sf,
	[X,X]:vl,
	{tag(var, Tvar)},
	[move(Tvar^r(h),X)]:code,
	[adda(r(h),1,r(h))]:code,
	true.
new_vars(VarBag) -->>
	{sort(VarBag, Vars)},
	SF/sf, {diffv(Vars, SF, NewVars)},
	F/form,
	{uninit_set_type(mem, F, UMemVars)},
	{uninit_set_type(reg, F, URegVars)},
	{diffv(NewVars, URegVars, IVars)},
	new_var_list(IVars, UMemVars).
new_var_list([], _) -->> [].
new_var_list([V|Vars], UMemVars) -->> {inv(V, UMemVars)}, !,
	new_umemvar_nf(V),
	new_var_list(Vars, UMemVars).
new_var_list([V|Vars], UMemVars) -->> {\+inv(V, UMemVars)}, !,
	new_var(V),
	new_var_list(Vars, UMemVars).
writemode(Term) -->>
	writemode(nonlast, none, Term, _, _):[form(true,_)].
writemode(last, _X, _Term, Lbl, _) -->> !,
	[jump(Lbl)]:code.
writemode(nonlast, X, Term, _, LLbls) -->> !,
	[pragma(push(term(Size)))]:code,
	b_writemode(Term, LLbls):[offset(0,Size),top(X)].
b_writemode(Str, LLbls) -->> {structure(Str)}, !,
	tag(atom, Tatm),
	{functor(Str, F, A)},
	[pragma(push(structure(A)))]:code,
	[push(Tatm^(F/A),r(h),1)]:code,
	{Str=..[F|Args]},
	{S is A+1},
	Size = S,
	Offset/offset,
	{T is Offset+1},
	[Size]:offset,
	fill_slots(Args, Offsets),
	b_writeargs(Args, T, Offsets, LLbls).
b_writemode(Cons, LLbls) -->> {cons(Cons)}, !,
	{Cons=[Hd|Tl], Args=[Hd,Tl]},
	Size = 2,
	Offset/offset,
	{T=Offset},
	[Size]:offset,
	[pragma(push(cons))]:code,
	fill_slots(Args, Offsets),
	b_writeargs(Args, T, Offsets, LLbls).
b_writemode(Atom, []) -->> {atomic(Atom)}, !.
b_writemode(Var,  []) -->> {var(Var)}, !.
b_writeargs([], _, [], []) -->> !.
b_writeargs([A], S, [IO], [Lbl|LLbls]) -->> !,
	Offset/offset,
	{IO is Offset-S},
	[label(Lbl)]:code,
	b_writemode(A, LLbls).
b_writeargs([A,B|Args], S, [IO|Offsets], LLbls) -->> !,
	Offset/offset,
	{IO is Offset-S},
	{S1 is S+1},
	b_writemode(A, _),
	b_writeargs([B|Args], S1, Offsets, LLbls).
fill_slots([], []) -->> !.
fill_slots([A|Args], [Off|Offsets]) -->> !,
	{make_word(A, Off, Word)},
	initialize_var(A, Word),
	fill_slots(Args, Offsets).
make_word(C, Off, (Tcom^(r(h)+Off))) :- compound(C), term_tag(C, Tcom), !.
make_word(A,_Off, (Tag^A))           :- atomic(A), term_tag(A, Tag), !.
make_word(V,_Off, (V))               :- var(V), !.
make_word(C, (Tcom^r(h))) :- compound(C), term_tag(C, Tcom), !.
make_word(A, (Tag^A))     :- atomic(A), term_tag(A, Tag), !.
make_word(V, (V))         :- var(V), !.
initialize_var(V, Word) -->> is_uninit_mem(V), !,
	remove_uninit(mem, [V]),
	combine_formula(var(V)):form,
	[V,V]:vl,
	[V]:sf,
	pragma_tag(V, var),
	[move(V,[V])]:code,
	[push(Word,r(h),1)]:code.
initialize_var(V, Word) -->> {var(V)}, SoFar/sf, {\+inv(V, SoFar)}, !,
	{tag(var, Tvar)},
	[V,V]:vl,
	[move(Tvar^r(h),V)]:code,
	push_if_init(V,Word).
initialize_var(V, Word) -->> {var(V)}, SoFar/sf, {  inv(V, SoFar)}, !,
	[V]:vl,
	[push(Word,r(h),1)]:code.
initialize_var(V, Word) -->> {nonvar(V)}, !,
	[push(Word,r(h),1)]:code.
is_uninit_mem(V) -->> {var(V)}, UM/um, SF/sf, {inv(V,UM), \+inv(V,SF)}, !.
is_uninit_mem(V) -->> {var(V)}, ctest(uninit(mem,V)), !.
push_if_init(V, _Word) -->> Us/aun, inv(V, Us), !,
	[adda(r(h),1,r(h))]:code,
	X/top,
	combine_formula(uninit(mem,V,[X])):form.
push_if_init(V, Word) -->> Us/aun, \+inv(V, Us), !,
	[push(Word,r(h),1)]:code,
	[V]:sf,
	combine_formula((var(V),deref(V))):form.
unify_depth(_X, Y, NewY, VSet, Flat) :-
	unify_depth_2(0, Y, NewY, Conj, true, VBag, []),
	sort(VBag, VSet),
	flat_conj(Conj, Flat).
unify_depth_2(_, Y, Z) -->> {simple(Y)},            !, {Z=Y}.
unify_depth_2(D, Y, Z) -->>
	{D >= 2}, !,
	[V=Y]:conj, [V=Z]:conj,
	[Z]:newvar,
	true.
unify_depth_2(D, Y, Z) -->>
	{functor(Y, Na, Ar)},
	{functor(Z, Na, Ar)},
	{D1 is D+1},
	unify_depth_2(1, Ar, D1, Y, Z).
unify_depth_2(I, Ar, _D, _Y, _Z) -->> {I>Ar}, !.
unify_depth_2(I, Ar, D, Y, Z) -->> {I=<Ar}, !,
	{arg(I, Y, Yi)},
	{arg(I, Z, Zi)},
	unify_depth_2(D, Yi, Zi),
	{I1 is I+1},
	unify_depth_2(I1, Ar, D, Y, Z).
