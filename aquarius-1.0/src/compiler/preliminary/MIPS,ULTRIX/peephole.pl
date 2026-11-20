peephole(_NaAr, Code, Code, nopeep) :- !.
peephole(NaAr, Code, ICode, peep) :-
	\+compile_option(peep), !,
	FCode = Code,
	inst_labl(NaAr, FCode, ICode).
peephole(NaAr, Code, PCode, peep) :-
	compile_option(peep), !,
	xpeephole(NaAr, Code, PCode),
	true.
xpeephole(NaAr) -->
	inst_labl(NaAr),    % Instantiate labels.
	insert_error_jump,  % Convert 'error_jump' to standard instructions.
	peep_simp,	    % First optimization (to reduce code size).
	peep_closure(NaAr), % Closure on all peephole optimizations.
	!.
peep_closure(NaAr, Code, OutCode) :-
	peep_seq(NaAr, Changed, Code, SCode),
	peep_end_closure(NaAr, Changed, SCode, OutCode).
peep_end_closure(_NaAr, Changed, Code, Code) :- var(Changed), !.
peep_end_closure(NaAr, _, SCode, PCode) :- peep_closure(NaAr, SCode, PCode).
peep_seq(NaAr, Changed) -->
	peep_uniq(Changed),
	peep_dead(Changed),
	peep_jump_closure(NaAr, Changed),
	peep_inst(call, Changed),
	peep_jump_closure(NaAr, Changed),
	peep_labl(Changed),
	synonym(Changed),
	peep_inst(call, Changed),
	!.
wc(C, C) :- write_code(C).
inst_labl(NaAr, Code, Code) :- varset(Code, Vars), inst_labl_list(Vars, NaAr).
inst_labl_list([], _).
inst_labl_list([l(NA,I)|Vars], NA) :- gennum(I), inst_labl_list(Vars, NA).
insert_error_jump(Code, ECode) :- insert_error_jump(Code, ECode, []).
insert_error_jump([]) --> [].
insert_error_jump([error_jump(NaAr,Args)|Code]) --> !,
	error_jump_moves(Args, VL, LL), {LL=[]},
	{local_allocate(VL)},
	[jump(NaAr)],
	insert_error_jump(Code).
insert_error_jump([I|Code]) -->
	[I],
	insert_error_jump(Code).
error_jump_moves(Args, VL0, VL2) -->
	error_jump_1(Args, NArgs, VL0, VL1),
	{Low = 0},
	error_jump_2(NArgs, Low, VL1, VL2).
error_jump_1([], [], VL, VL) --> [].
error_jump_1([A|Args], [N|NArgs], [pref,A,N|VL0], VL1) -->
	[move(A,N)],
	error_jump_1(Args, NArgs, VL0, VL1).
error_jump_2([], _, VL, VL) --> [].
error_jump_2([N|NArgs], I, [pref,N,r(I)|VL0], VL1) -->
	[move(N,r(I))],
	{I1 is I+1},
	error_jump_2(NArgs, I1, VL0, VL1).
peep_uniq(Changed, Code, UCode) :-
	make_large_blocks(Code, Blocks),
	reverse(Blocks, Rev),
	make_unique_array(Rev, UA, 0, F),
	(F>0 ->
	   map_blocks(Code, UA, UCode),
	   Changed=yes
	;  Code=UCode
	).
make_unique_array([], UA, InF, InF) :- seal(UA).
make_unique_array([L-B|Blocks], UA, InF, OutF) :-
	get(UA, B, X), !,
	(var(X) -> X=L, MidF=InF; MidF is InF+1),
	make_unique_array(Blocks, UA, MidF, OutF).
make_unique_array([_|Blocks], UA, InF, OutF) :-
	make_unique_array(Blocks, UA, InF, OutF).
map_blocks([], _, []).
map_blocks([label(L1)|Code], UA, UCode) :-
	first_block(Code, B, Rest),
	fget(UA, B, L2),
	L1\==L2, !,
	UCode=[label(L1),jump(L2)|UC],
	map_blocks(Rest, UA, UC).
map_blocks([Branch|Code], UA, UCode) :-
	branch(Branch), \+distant_branch(Branch),
	\+Code=[label(_)|_],
	first_block(Code, B, Rest),
	fget(UA, B, L), !,
	UCode=[Branch,jump(L)|UC],
	map_blocks(Rest, UA, UC).
map_blocks([I|Code], UA, [I|UCode]) :-
	map_blocks(Code, UA, UCode).
make_large_blocks([], []).
make_large_blocks([label(L)|Code], [L-Block|Blocks]) :-
	first_block(Code, Block),
	\+has_label(Block),
	\+small_block(Block),
	!,
	make_large_blocks(Code, Blocks).
make_large_blocks([_|Code], Blocks) :- make_large_blocks(Code, Blocks).
small_block([jump(_)]).
small_block([return]).
small_block([fail]).
has_label([label(_)|_]).
has_label([_|Code]) :- has_label(Code).
peep_jump_closure(NA, Changed, Code, OutCode) :-
	peep_jump(NA, Changed2, Code, SCode),
	peep_jump_end_closure(NA, Changed, Changed2, SCode, OutCode).
peep_jump_end_closure(_NA, Changed, Changed2, Code, Code) :-
	var(Changed2), !.
peep_jump_end_closure(NA,yes,_,SCode,PCode) :-
	peep_jump_closure(NA, _, SCode, PCode).
peep_jump(NA, Changed, Code, PCode) :-
	make_block_array(Code, BArray),
	non_empty_array(BArray), !,
	get_uniq_labels(Code, UArray),
	rearr_jump(Code, Changed, NA, UArray, BArray, Code1),
	peep_choice(Code1, Changed, NA, UArray, BArray, Code2),
	peep_dead(Changed, Code2, PCode).
peep_jump(_, Code, Code).
get_uniq_labels(Code, UArray) :-
	get_label_bag(Code, LblBag, []),
	filter_uniq(LblBag, UniqSet),
	create_array(UniqSet, UArray).
get_label_bag([]) --> !.
get_label_bag([B|Code]) --> branch(B), !, get_label_bag(Code).
get_label_bag([_|Code]) --> get_label_bag(Code).
get_label_set(Code, LSet) :- get_label_bag(Code, LBag, []), sort(LBag, LSet).
peep_choice(Code, Changed, _, UArray, BArray, RCode) :-
	rearr_choice(Code, Changed, UArray, BArray, Repl, RC), 
	( Repl\==[] ->
	  repl_choice(RC, Repl, RCode, 0, N),         % Replace destinations.
	  Changed=yes
	; RC=RCode
	).
rearr_choice([], _, _, _, [], []).
rearr_choice([choice(1/_,R,L),fail|Code], yes, UA, BA, Repl, [jump(L)|RCode]):-
	fget(UA, L, _), % Label is only jumped to once.
	fget(BA, L, BlockEntry),
	BlockEntry=[choice(I/M,_,L2)|_], 1<I, I=<M,
	!,
	( I=:=M ->
	  Repl=[rep(L,Link,Link)|Repl2]
	; 
	  Repl=[rep(L,[choice(1/M,R,L2)|Link],Link)|Repl2]
	),
	rearr_choice(Code, _, UA, BA, Repl2, RCode).
rearr_choice([I|Code], Changed, UA, BA, Repl, [I|RCode]) :-
	rearr_choice(Code, Changed, UA, BA, Repl, RCode).
repl_choice([], _, [], N, N).
repl_choice([label(L),_|Code], Repl, [label(L)|RCode], N, M) :-
	member(rep(L,RCode,RC), Repl),
	!,
	N1 is N+1,
	repl_choice(Code, Repl, RC, N1, M).
repl_choice([I|Code], Repl, [I|RCode], N, M) :-
	repl_choice(Code, Repl, RCode, N, M).
rearr_jump([], _, _, _, _, []).
rearr_jump([label(L),jump(J)|Code], Changed, NA, UArray, BArray, RCode) :- !,
	RCode=[label(L),jump(J)|RC],
	rearr_jump(Code, Changed, NA, UArray, BArray, RC).
rearr_jump([jump(J)|Code], yes, NA, UArray, BArray, RCode) :-
	\+Code=[label(J)|_],
	fget(BArray, J, BlockEntry), \+no_opt_block(BlockEntry),
	first_block(BlockEntry, Block),
	( fget(UArray, J, _),
	  \+last(Block, jump(J))
	; short_block(Block),
	  \+last(Block, jump(_))
	),
	!,
	insert_block(Block, NA, RCode, RC),
	rearr_jump(Code, _, NA, UArray, BArray, RC).
rearr_jump([call(J)|Code], yes, NA, UArray, BArray, RCode) :-
	\+Code=[return,label(J)|_],
	fget(BArray, J, BlockEntry),
	first_block(BlockEntry, Block),
	(fget(UArray, J, _); short_block(Block)),
	\+has_recursion(Block, J),
	returns_or_fails(Block, Bl),
	!,
	insert_block(Bl, NA, RCode, RC),
	rearr_jump(Code, _, NA, UArray, BArray, RC).
rearr_jump([Branch|Code], yes, NA, UArray, BArray, RCode) :-
	branch(Branch, [L]), fget(BArray, L, BlockEntry),
	merge_branch(Branch, BlockEntry, Lbls, RCode, RC), !,
	inst_labl_list(Lbls, NA),
	rearr_jump(Code, _, NA, UArray, BArray, RC).
rearr_jump([Branch|Code], yes, NA, UArray, BArray, RCode) :-
	map_branches(Branch, L1s, NewBranch, L2s),
	find_real_dests(L1s, L2s, yes, BArray),
	RCode=[NewBranch|RC],
	rearr_jump(Code, _, NA, UArray, BArray, RC).
rearr_jump([I|Code], Changed, NA, UArray, BArray, [I|RC]) :-
	rearr_jump(Code, Changed, NA, UArray, BArray, RC).
find_real_dests( [], [], no, _ ).
find_real_dests( [L1|L1s], [L2|L2s], Changed, BArray ) :-
	fget( BArray, L1, Block ),
	Block = [BlockFirst|BlockRest],
	( find_real_dest(BlockFirst, BlockRest, BArray, L2) ->
	  find_real_dests( L1s, L2s, _, BArray )
	; L2 = L1,
	  find_real_dests( L1s, L2s, Changed, BArray )
	).
	
find_real_dest( fail, _, _, fail ).
find_real_dest( label(L1), Block, BArray, L2 ) :-
	( Block = [BlockNext|BlockRest],
	  find_real_dest( BlockNext, BlockRest, BArray, L2 )
	; L2 = L1
	), !.
find_real_dest( jump(L1), _, BArray, L2 ) :-
	fget( BArray, L1, Block ),
	Block = [BlockFirst|BlockRest],
	( find_real_dest( BlockFirst, BlockRest, BArray, L2 )
	; L2 = L1, DestInst = BlockFirst
	), !.
merge_branch(test(E,T,R,_), [test(E,T,R,L2)|_], []) -->
	[test(E,T,R,L2)].
merge_branch(test(ne,Tvar,R,_), [switch(T,R,fail,L2,L3)|_], [L1]) -->
	[switch(T,R,L1,L2,L3),label(L1)], {tag(var,Tvar)}.
merge_branch(choice(I/N,R,_), [jump(L)|_], []) -->
	[choice(I/N,R,L)].
merge_branch(jump(_), [test(E,Tag,R,L2),label(L3)|_], []) -->
	[test(E,Tag,R,L2),jump(L3)].
merge_branch(jump(_), [switch(T,R,L1,L2,L3)|_], []) -->
	[switch(T,R,L1,L2,L3)].
merge_branch(jump(_), [deref(S,R),test(E,Tag,R,L2),label(L3)|_], []) -->
	[deref(S,R),test(E,Tag,R,L2),jump(L3)].
merge_branch(jump(_), [deref(S,R),switch(T,R,L1,L2,L3)|_], []) -->
	[deref(S,R),switch(T,R,L1,L2,L3)].
merge_branch(jump(_), [jump(T,Cond,A,B,L2),label(L3)|_], []) -->
	[jump(T,Cond,A,B,L2),jump(L3)].
has_recursion([call(J)|_], J) :- !.
has_recursion([_|L], J) :- has_recursion(L, J).
no_opt_block([pragma(push(cons))|_]).
no_opt_block([pragma(push(structure(_)))|_]).
no_opt_block([unify_atomic(_,_,fail)|_]).
make_block_array(Code, BArray) :-
	make_blocks(Code, Blocks),
	create_array(Blocks, BArray).
make_blocks([], []).
make_blocks([label(L)|Code], [L-Code|Blocks]) :- !,
	make_blocks(Code, Blocks).
make_blocks([procedure(L)|Code], [L-Code|Blocks]) :- !,
	make_blocks(Code, Blocks).
make_blocks([_|Code], Blocks) :- make_blocks(Code, Blocks).
basic_block(Block,    Block) :- Block=[label(_)|_].
basic_block([_|Code], Block) :- basic_block(Code, Block).
first_block(Code, Block) :- first_block(Code, Block, _).
first_block([I], [I], []) :- !.
first_block([I|Code], [I|Block], Rest) :- \+end_block(I), !,
	first_block(Code, Block, Rest).
first_block([I|Rest], [I], Rest) :- end_block(I), !.
end_block(End) :- distant_branch(End).
split_block([I], [], I) :- !.
split_block([I1|Is], [I1|Is2], Last) :-
	split_block(Is, Is2, Last).
insert_block(Block, NA, Code, Link) :-
	get_labels(Block, Lbls, []),
	assoc_labels(Lbls, ALbls),
	inst_labl_list(ALbls, NA),
	replace_labels(Block, Lbls, ALbls, Code, Link).
get_labels([]) --> !.
get_labels([label(L)|Block]) --> !, [L], get_labels(Block).
get_labels([_|Block]) --> get_labels(Block).
assoc_labels([], []) :- !.
assoc_labels([_|L], [_|A]) :- assoc_labels(L, A).
replace_labels([], _, _) --> !.
replace_labels([I|Block], Lbls, ALbls) -->
	replace_labels_one(I, Lbls, ALbls),
	replace_labels(Block, Lbls, ALbls).
replace_labels_one(label(L), Lbls, ALbls, [label(A)|Link], Link) :-
	memberv2(L, Lbls, A, ALbls), !.
replace_labels_one(I, Lbls, ALbls, [J|Link], Link) :-
	map_branches(I, ILbls, J, JLbls), !,
	map_terms(Lbls, ALbls, ILbls, JLbls).
replace_labels_one(I, _, _, [I|Link], Link).
returns_or_fails(Block, Bl) :- returns_or_fails(Block, Bl, []).
returns_or_fails([fail]) --> !, [fail].
returns_or_fails([return]) --> !.
returns_or_fails([call(A)|Block]) --> !, [call(A)], returns_or_fails(Block).
returns_or_fails([I|Block]) --> {\+branch(I)}, !, [I], returns_or_fails(Block).
returns_or_fails([I|Block]) --> {pure_branch(I,Lbls), all_fails(Lbls)}, !,
	[I],
	returns_or_fails(Block).
short_block(List) :-
	N = 6,
	shorter_than(List, N).
peep_dead(Changed, Code, DCode) :-
	gather_closure(Code, Lbls),
	peep_dead(Code, Changed, Lbls, DCode).
peep_dead([], _, _, []).
peep_dead([Instr|Code], Chg, Lbls, [Instr|DCode]) :- distant_branch(Instr), !,
	to_next_label(Code, Chg, Lbls, MCode),
	peep_dead(MCode, Chg, Lbls, DCode).
peep_dead([Instr|Code], Chg, Lbls, [Instr|DCode]) :-
	peep_dead(Code, Chg, Lbls, DCode).
gather_closure(Code, Lbls) :- gather_closure(Code, [], Lbls).
gather_closure(Code, InL, OutL) :-
	gather_labels(Code, InL, MidL),
	sort(MidL, SetL),
	gather_end_closure(Code, InL, SetL, OutL).
gather_end_closure(_Code, InL, MidL, OutL) :- InL=MidL, !, OutL=MidL.
gather_end_closure(Code, _InL, MidL, OutL) :- gather_closure(Code, MidL, OutL).
gather_labels([], L, L).
gather_labels([Instr|Code], InL, OutL) :- branch(Instr, MidL, InL), !,
	next_code(Instr, Code, NCode, MidL),
	gather_labels(NCode, MidL, OutL).
gather_labels([label(L)|Code], InL, OutL) :- member(L, InL), !,
	gather_labels(Code, InL, OutL).
gather_labels([_|Code], InL, OutL) :-
	gather_labels(Code, InL, OutL).
next_code(Instr, Code, NCode, LblSF) :- distant_branch(Instr), !,
	to_next_label(Code, _, LblSF, NCode).
next_code(_, Code, Code, _).
to_next_label([], _, _, []).
to_next_label([Instr|Code], Chg, LblSF, DCode) :-
	(Instr=label(L), member(L, LblSF)
	-> DCode=[Instr|Code]
	;  Chg=yes, to_next_label(Code, _, LblSF, DCode)
	). 
peep_labl(Changed, Code, LCode) :-
	branch_dest_set(Code, Labels),
	list_to_key(Labels, KeyLabels),
	create_array(KeyLabels, LArray),
	remove_label_inst(Code, Changed, LArray, LCode).
remove_label_inst([], _, _, []).
remove_label_inst([Instr|Code], Changed, LArray, LCode) :-
	((Instr=label(Lbl), \+fget(LArray, Lbl, _))
	 -> LCode=MCode, Changed=yes
	 ;  LCode=[Instr|MCode]
	),
	remove_label_inst(Code, Changed, LArray, MCode).
branch_dest_set(Code, Set) :- branch_dest_bag(Code, Bag), sort(Bag, Set).
branch_dest_bag([], []).
branch_dest_bag([Instr|Code], Labels) :-
	(branch(Instr, Labels, L)
	 -> branch_dest_bag(Code, L)
	 ;  branch_dest_bag(Code, Labels)
	).
peep_inst(CallFlag, Changed, Code, PCode) :-
	make_block_array(Code, BArray),
	peep_inst(Code, Changed, BArray, CallFlag, PCode, []).
peep_simp([], []).
peep_simp([I|Code], PCode) :- peep_simp(I, Code, PCode).
peep_simp(move(R,R), Code, PCode) :- !, peep_simp(Code, PCode).
peep_simp(nop, Code, PCode) :- !, peep_simp(Code, PCode).
peep_simp(I, Code, [I|PCode]) :- peep_simp(Code, PCode).
peep_inst([], _, _, _) --> [].
peep_inst([choice(1/_,_,_)|Code], yes, BA, F) -->
	{success_to_cut(Code, BA)}, !,
	peep_inst(Code, _, BA, F).
peep_inst([choice(I/N,R,_)|Code], yes, BA, F) --> {1<I, I<N},
	{success_to_cut(Code, BA)}, !,
	peep_inst([choice(N/N,R,fail)|Code], _, BA, F).
peep_inst([call(X)|Code], yes, BA, call) --> {rearr_dealloc(Code, X, C)}, !,
	peep_inst(C, _, BA, call).
peep_inst([jump(L)|Code], yes, BA, F) --> {lbl(L), contains_label(Code, L)}, !,
	peep_inst(Code, _, BA, F).
peep_inst([I,J,K|Code], yes, BA, call) -->
	{cpeep3(I, J, K, C, Code)}, !,
	peep_inst(C, _, BA, call).
peep_inst([H,I,J,K|Code], yes, BA, F) --> {peep3r(I, J, K, C, Code)}, !,
	peep_inst([H|C], _, BA, F).
peep_inst([I,J,K|Code], yes, BA, F) --> {peep3r(I, J, K, C, Code)}, !,
	peep_inst(C, _, BA, F).
peep_inst([I,J,K|Code], yes, BA, F) --> {peep3(I, J, K, C, Code)}, !,
	peep_inst(C, _, BA, F).
peep_inst([H,I,J|Code], yes, BA, F) --> {peep2r(I, J, C, Code)}, !,
	peep_inst([H|C], _, BA, F).
peep_inst([I,J|Code], yes, BA, F) --> {peep2r(I, J, C, Code)}, !,
	peep_inst(C, _, BA, F).
peep_inst([I,J|Code], yes, BA, F) --> {peep2(I, J, C, Code)}, !,
	peep_inst(C, _, BA, F).
peep_inst([H,I|Code], yes, BA, F) --> peep1r(I), !,
	peep_inst([H|Code], _, BA, F).
peep_inst([I|Code], yes, BA, F) --> peep1r(I), !,
	peep_inst(Code, _, BA, F).
peep_inst([I|Code], yes, BA, F) --> peep1(I), !,
	peep_inst(Code, _, BA, F).
peep_inst([I|Code], Changed, BA, F) --> % Default case.
	[I],
	peep_inst(Code, Changed, BA, F).
contains_label([label(L)|_], L) :- !.
contains_label([label(_)|Code], L) :- contains_label(Code, L).
contains_label([pragma(_)|Code], L) :- contains_label(Code, L).
rearr_dealloc([deallocate(N)|Code], X, [deallocate(N)|RCode]) :- !,
	rearr_dealloc(Code, X, RCode).
rearr_dealloc([return|Code], X, [jump(X)|Code]).
cpeep3(call(A), label(B), return) --> [jump(A),label(B),return].
peep1r(    test(Eq,T,X,_)) --> {get_tag(X,TX), eq_ne(Eq,Ne), tmatch(Ne,T,TX)}.
peep1r(               nop) --> [].
peep1r(         cut(r(b))) --> [].
peep1r(         move(X,X)) --> [].
peep1r(  unify(X,X,_,_,_)) --> [].
peep1r(      equal(X,X,_)) --> [].
peep1r(            pad(0)) --> [].
peep1r(  jump(_,ne,R,R,_)) --> [].
peep1r(   move(_,r(void))) --> [].
peep1r(  deref(_,r(void))) --> [].
peep1(test(Eq,T,X,L)) --> {get_tag(X,TX), tmatch(Eq,T,TX)}, [jump(L)].
peep1(move(X,Y)) -->
	{X\==Y},
	{s_oper(X, PX, Chg), s_oper(Y, PY, Chg), nonvar(Chg)},
	[move(PX,PY)].
peep1(equal(X,Y,L)) -->
	{s_oper(X, PX, Chg), s_oper(Y, PY, Chg), nonvar(Chg)},
	[equal(PX,PY,L)].
peep1(unify(X,Y,Tx,Ty,L)) -->
	{s_oper(X, PX, Chg), s_oper(Y, PY, Chg), nonvar(Chg)},
	[unify(PX,PY,Tx,Ty,L)].
peep1(jump(fail)) -->
	[fail].
peep1(switch(_,_,fail,fail,fail)) -->
	[fail].
peep1(switch(_,_,L,L,L)) --> {L\==fail},
	[jump(L)].
peep1(switch(_,R,fail,L,L)) -->
	[test(ne,Tvar,R,L),fail], {tag(var,Tvar)}.
peep1(switch(_,R,L,fail,fail)) -->
	[test(eq,Tvar,R,L),fail], {tag(var,Tvar)}.
peep1(switch(T,R,fail,L,fail)) -->
	[test(eq,T,R,L),fail].
peep1(switch(T,R,L,fail,L)) -->
	[test(ne,T,R,L),fail].
peep1(jump(_,eq,R,R,fail)) --> [fail].
peep1(add(ti,tint^I,tint^J,R)) --> {K is I+J}, [move(tint^K,R)].
peep1(sub(ti,tint^I,tint^J,R)) --> {K is I-J}, [move(tint^K,R)].
peep1(mul(ti,tint^I,tint^J,R)) --> {K is I*J}, [move(tint^K,R)].
peep1(div(ti,tint^I,tint^J,R)) --> {K is I//J}, [move(tint^K,R)].
peep1(and(ti,tint^I,tint^J,R)) --> {K is I /\ J}, [move(tint^K,R)].
peep1( or(ti,tint^I,tint^J,R)) --> {K is I \/ J}, [move(tint^K,R)].
peep1(xor(ti,tint^I,tint^J,R)) --> {xor(I, J, K)}, [move(tint^K,R)].
peep1(not(ti,tint^I,R)) --> {K is \(I)}, [move(tint^K,R)].
peep1(sll(ti,tint^I,tint^J,R)) --> {K is I<<J}, [move(tint^K,R)].
peep1(sra(ti,tint^I,tint^J,R)) --> {K is I>>J}, [move(tint^K,R)].
peep1(add(nt,I,J,R)) --> {integer(I), integer(J), K is I+J}, [move(K,R)].
peep1(sub(nt,I,J,R)) --> {integer(I), integer(J), K is I-J}, [move(K,R)].
peep1(and(nt,I,J,R)) --> {integer(I), integer(J), K is I /\ J}, [move(K,R)].
peep1( or(nt,I,J,R)) --> {integer(I), integer(J), K is I \/ J}, [move(K,R)].
peep1(xor(nt,I,J,R)) --> {integer(I), integer(J), xor(I, J, K)}, [move(K,R)].
peep1(sll(nt,I,J,R)) --> {integer(I), integer(J), K is I<<J}, [move(K,R)].
peep1(sra(nt,I,J,R)) --> {integer(I), integer(J), K is I>>J}, [move(K,R)].
peep2r(add(ti,A,B,R), test(ne,T,R,_)) --> [add(ti,A,B,R)], {tag(integer,T)}.
peep2r(sub(ti,A,B,R), test(ne,T,R,_)) --> [sub(ti,A,B,R)], {tag(integer,T)}.
peep2r(div(ti,A,B,R), test(ne,T,R,_)) --> [div(ti,A,B,R)], {tag(integer,T)}.
peep2r(mul(ti,A,B,R), test(ne,T,R,_)) --> [mul(ti,A,B,R)], {tag(integer,T)}.
peep2r(pragma(X), pragma(X)) --> [pragma(X)].
peep2r(pragma(tag(_,_)), deref(X,Y)) --> {\+ind(X),\+ind(Y)}, [deref(X,Y)].
peep2r(allocate(N), deallocate(N)) --> [].
peep2r(jump(nt,_,_,_,L), label(L)) --> [label(L)].
peep2r(       Br,         I) --> {distant_branch(Br), \+I=label(_)}, [Br].
peep2r( label(L),  label(L)) --> [label(L)].
peep2r(move(X,Y), move(Y,X)) --> {\+is_in(Y,X)}, [move(X,Y)].
peep2r(move(_,Y), move(Z,Y)) --> {\+is_in(Y,Z)}, [move(Z,Y)].
peep2r(move(X,Y), move(X,Y)) --> {\+is_in(Y,X)}, [move(X,Y)].
peep2r(   return,    return) --> [return].
peep2r(move(_,R), jump(N/A)) -->
	{reg(R,I),
	 I >= A + 0},
	{functor(F, N, A), \+survive(F)},
	[jump(N/A)].
peep2r(move(_,R), call(N/A)) -->
	{reg(R,I),
	 I >= A + 0},
	{functor(F, N, A), \+survive(F)},
	[call(N/A)].
peep2r(        I,      fail) --> {local_instr(I), \+I=cut(_)}, [fail].
peep2r(        I,      fail) --> {pure_branch(I,Lbls), all_fails(Lbls)}, [fail].
peep2r(pragma(_),      fail) --> [fail].
peep2r(     fail,      fail) --> [fail].
peep2r(     fail,         I) --> {\+I=label(_)}, [fail].
peep2r(pair(A,B),         I) --> {\+I=pair(_,_), \+I=label(_)}, [pair(A,B)].
peep2r(choice(1/_,_,_),    cut(R)) --> [cut(R)].
peep2r(choice(I/N,_,L),      fail) --> [jump(L)], {I>1, I<N}.
peep2r(test(ne,T,R,L), equal(R,T^A,L)) --> {tag(atom, T)}, [equal(R,T^A,L)].
peep2r(test(_,_,_,L), label(L)) --> [label(L)].
peep2r(equal(_,_,L),  label(L)) --> [label(L)].
peep2r(     pad(N),        pad(M)) --> [pad(K)], {K is N+M}.
peep2r(test(eq,T,R,L), switch(U,R,_,A,B)) --> {tag(var,T)},
	[switch(U,R,L,A,B)].
peep2r(test(eq,T,R,L), switch(T,R,A,_,B)) -->
	[switch(T,R,A,L,B)].
peep2r(test(eq,T,R,L), switch(U,R,A,B,L)) --> {tag(var,V), T\==V, T\==U},
	[switch(U,R,A,B,L)].
peep2r(test(_E,_T,_R,L),     label(L)) --> [label(L)], {L\==fail}.
peep2r(test(A,B,C,L), test(A,B,C,_)) --> [test(A,B,C,L)].
peep2r(pragma(tag(R,_)),  move(X,r(void))) --> {is_in(R,X)}.
peep2r(pragma(tag(R,_)), deref(X,r(void))) --> {is_in(R,X)}.
peep2r(move(C,R), deref(R,R)) -->
	{reg(R), (integer(C) ; C=(T^_),tag(var,V),T\==V)},
	[move(C,R)].
integer_jump(R,TL,OL) --> {get_labels(TL,OL,PL,NL)},
	( {PL == NL} ->
	    [jump(PL)]
	;   {always_tag(positive,Tpos)},
	    [switch(R,[Tpos-PL],NL)] ).
get_labels([],L,L,L).
get_labels([Tint-L|_],_,L,L) :- tag_always(integer,Tint).
get_labels([Tpos-PL|TL],OL,PL,NL) :- tag_always(positive,Tpos),
	tag_always(negative,Tneg),
	get_int_label(TL,OL,NL,Tneg).
get_labels([Tneg-NL|TL],OL,PL,NL) :- tag_always(negative,Tneg),
	tag_always(positive,Tpos),
	get_int_label(TL,OL,PL,Tpos).
get_int_label([],L,L,_).
get_int_label([T-L|_],_,L,T).
get_int_label([_|TL],OL,IL,IT) :- get_int_label(TL,OL,IL,IT).
peep2(add(tf,A,B,R), test(ne,T,R,L)) --> [add(tf,A,B,R),jump(L)], {tag(integer,T)}.
peep2(sub(tf,A,B,R), test(ne,T,R,L)) --> [sub(tf,A,B,R),jump(L)], {tag(integer,T)}.
peep2(div(tf,A,B,R), test(ne,T,R,L)) --> [div(tf,A,B,R),jump(L)], {tag(integer,T)}.
peep2(mul(tf,A,B,R), test(ne,T,R,L)) --> [mul(tf,A,B,R),jump(L)], {tag(integer,T)}.
peep2(test(Eq,T,R,fail), jump(L)) --> {lbl(L)},
	[test(Ne,T,R,L),fail], {eq_ne(Eq,Ne)}.
peep2(move(A,B), move(B,C)) --> {perm(B), reg(C)},
	[move(A,C),move(C,B)].
peep2(deref(A,B), move(B,C)) --> {perm(B), reg(C)},
	[deref(A,C),move(C,B)].
peep2(deref(A,B), deref(B,C)) -->
	[deref(A,B),move(B,C)].
peep2(move(C,P), move(C,R)) --> {reg(R), perm(P), \+reg(C), \+is_in(P,C)},
	[move(C,R),move(R,P)].
peep2(move(C,I), move(C,R)) --> {reg(R), ind(I), \+reg(C), \+is_in(R,I)},
	[move(C,R),move(R,I)].
peep2(move(R,I), move(I,C)) --> {reg(R), \+reg(C), ind(I)},
	[move(R,I),move(R,C)].
peep2(jump(Type,Cond,R,S,fail), jump(L)) --> {cond(Cond,Inv), lbl(L)},
	[jump(Type,Inv,R,S,L),fail].
peep2(switch(_,R,fail,L,L),   label(L)) -->
	[test(eq,Tvar,R,fail),label(L)], {tag(var,Tvar)}.
peep2(switch(_,R,L,fail,fail),label(L)) -->
	[test(ne,Tvar,R,fail),label(L)], {tag(var,Tvar)}.
peep2(switch(T,R,fail,L,fail),label(L)) -->
	[test(ne,T,R,fail),label(L)].
peep2(switch(T,R,L,fail,L),   label(L)) -->
	[test(eq,T,R,fail),label(L)].
peep2(switch(T,R,L1,L2,L1),  label(L1)) --> 
	[test(eq,T,R,L2),label(L1)].
peep2(switch(T,R,L1,L2,L1),  label(L2)) -->
	[test(ne,T,R,L1),label(L2)].
peep2(switch(_,R,L1,L2,L2), label(L1)) -->
	[test(ne,Tvar,R,L2),label(L1)], {tag(var,Tvar)}.
peep2(switch(_,R,L1,L2,L2), label(L2)) -->
	[test(eq,Tvar,R,L1),label(L2)], {tag(var,Tvar)}.
peep2(I,      pad(M)) --> [pad(M),J], {inc_reg(I,r(h),M,J)}.
peep2(jump(CT,Cond,R1,R2,L1), test(Eq,Tag,R,L2)) --> {(R=R1;R=R2)},
	{tag_ftest(Tag,TT), ftest(Eq,CT,TT,L2,Instr)},
	[jump(CT,Cond,R1,R2,L1),Instr].
peep3r(Br, label(L), Br) --> {distant_branch(Br)}, [label(L),Br].
peep3r(jump(T,Cond,R,S,L1), jump(L2), label(L1)) --> {cond(Cond,Inv), lbl(L2)},
	[jump(T,Inv,R,S,L2),label(L1)].
peep3r(jump(T,Cond,R,S,L1), fail, label(L1)) --> {cond(Cond,Inv)},
	[jump(T,Inv,R,S,fail),label(L1)].
peep3r(test(Eq,T,R,L), I, test(Eq,T,R,_)) --> {no_mod(I,R), \+I=label(_)},
	[test(Eq,T,R,L),I].
peep3r(test(EqNe,A,B,L),      fail, label(L)) --> {eq_ne(EqNe, NeEq)},
	[test(NeEq,A,B,fail),label(L)].
peep3r(test(EqNe,A,B,L1), jump(L2), label(L1)) --> {eq_ne(EqNe, NeEq), lbl(L2)},
	[test(NeEq,A,B,L2),label(L1)].
peep3r(move(T^R1,R), adda(R1,N,R1), move(R,[R])) -->
	[move(T^R1,R),push(R,R1,N)],
	{tag(T),integer(N),reg(R),reg(R1),R\==R1}.
peep3r(move(C,R), move(R,P), move(X,R)) --> {reg(R),\+is_in(R,P),\+is_in(R,X)},
	[move(C,P),move(X,R)].
peep3r(pragma(tag(R,_)), pragma(align(R,_)),  move(X,r(void))) --> {is_in(R,X)}.
peep3r(pragma(tag(R,_)), pragma(align(R,_)), deref(X,r(void))) --> {is_in(R,X)}.
peep3(I, label(L), fail) --> {local_instr(I), \+I=cut(_), \+I=fail},
	[fail,label(L),fail].
peep3(pragma(tag(IR,T)), move(C,I), move(C,R)) -->
	{reg(R), ind(I, IR), a_var(IR), \+reg(C), \+is_in(R,I)},
	[move(C,R),pragma(tag(IR,T)),move(R,I)].
peep3(move(P,R), pragma(tag(P,T)), move(R,[R])) -->
	{perm(P), reg(R)},
	[move(P,R), pragma(tag(R,T)), move(R,[R])].
peep3(move(T^r(h),R), push(R,r(h),N), deref(R,S)) -->
	{reg(R), a_var(S), tag(T)},
	[move(T^r(h),R), push(R,r(h),N), move(R,S)].
success_to_cut([cut(_)|_], _) :- !.
success_to_cut([move(_,r(b))|_], _) :- !, fail.
success_to_cut([jump(L)|_], BA) :- fget(BA, L, Blk), !, success_to_cut(Blk, BA).
success_to_cut([call(L)|_], BA) :- fget(BA, L, Blk), !, success_to_cut(Blk, BA).
success_to_cut([I|Code], BA) :- local_instr(I), !, success_to_cut(Code, BA).
all_fails([]).
all_fails([X|L]) :- nonvar(X), X=fail, all_fails(L).
tf_ft(true, false).
tf_ft(false, true).
inc_reg(move(S,D), R, I, move(Sn,Dn)) :- add_ea(S,R,I,Sn), add_ea(D,R,I,Dn).
inc_reg(pragma(P), _, _, pragma(P)).
add_ea(Tag^X, Reg, Inc, Tag^Y) :- pointer_tag(Tag), add_reg(X, Reg, Inc, Y).
add_ea(  [X], Reg, Inc,   [Y]) :- add_reg(X, Reg, Inc, Y).
add_ea(    X, Reg, Inc,     Y) :- add_reg(X, Reg, Inc, Y).
add_ea( Else,   _,   _,  Else). % An addressing mode not containing Reg.
add_reg(R+N, R, M, RK) :- reg(R), integer(N), K is  N-M, make_reg(R, K, RK).
add_reg(R-N, R, M, RK) :- reg(R), integer(N), K is -N-M, make_reg(R, K, RK).
add_reg(R,   R, M, RK) :- reg(R),             K is   -M, make_reg(R, K, RK).
make_reg(R, K, R+K) :- K>0, !.
make_reg(R, K, R)   :- K=:=0, !.
make_reg(R, K, R-N) :- K<0, !, N is -K.
lbl(fail).
lbl(N/A)      :- atom(N), integer(A), A>=0.
lbl(l(N/A,I)) :- atom(N), integer(A), A>=0, integer(I).
reg(r(I)) :- atomic(I).
reg(r(I), I) :- integer(I).
perm(p(I)) :- integer(I).
a_var(R) :- reg(R).
a_var(R) :- perm(R).
an_atom(Int)     :- integer(Int).
an_atom(T^I)     :- integer(I), tag(integer, T).
an_atom(T^F)     :- float(F), tag(float, T).
an_atom(T^A)     :- atom(A), tag(atom, T).
an_atom(T^(F/N)) :- atom(F), positive(N), tag(atom, T).
ind([_]).
ind([I], I).
s_oper(X, S, yes) :- s_o(X, S), !.
s_oper(X, X, _no).
s_o(    X+0,       X) :- !.
s_o(    X-0,       X) :- !.
s_o(  [X+0],     [X]) :- !.
s_o(  [X-0],     [X]) :- !.
s_o(    X+N,     X-I) :- neg_abs(N, I), !.
s_o(    X-N,     X+I) :- neg_abs(N, I), !.
s_o(  [X+N],   [X-I]) :- neg_abs(N, I), !.
s_o(  [X-N],   [X+I]) :- neg_abs(N, I), !.
s_o(T^(r(h)+0),     T^r(h)) :- !.
s_o(T^(r(h)-0),     T^r(h)) :- !.
s_o(T^(r(h)+N), T^(r(h)-I)) :- neg_abs(N, I), !.
s_o(T^(r(h)-N), T^(r(h)+I)) :- neg_abs(N, I), !.
neg_abs(N, I) :- integer(N), N<0, I is -N.
is_in(A, A).
is_in(A, A+_).
is_in(A, A-_).
is_in(A, [A]).
is_in(A, [A+_]).
is_in(A, [A-_]).
is_in(A, Tag^A) :- pointer_tag(Tag).
is_in(A, Tag^(A+_)) :- pointer_tag(Tag).
is_in(A, Tag^(A-_)) :- pointer_tag(Tag).
get_tag(Tag^_, Tag).
eq_ne(eq, ne).
eq_ne(ne, eq).
tmatch(eq, T, T).
tmatch(eq, Tint, Tpos) :- tag(integer, Tint), tag_always(nonnegative, Tpos).
tmatch(eq, Tint, Tneg) :- tag(integer, Tint), tag_always(negative,    Tneg).
tmatch(eq, Tpos, Tint) :- tag(integer, Tint), tag_always(nonnegative, Tpos).
tmatch(eq, Tneg, Tint) :- tag(integer, Tint), tag_always(negative,    Tneg).
tmatch(ne, T, U) :- \+tmatch(eq, T, U).
arith_ftest(add(T,R1,R2,R3), T, R1, R2, R3).
arith_ftest(sub(T,R1,R2,R3), T, R1, R2, R3).
arith_ftest(mul(T,R1,R2,R3), T, R1, R2, R3).
arith_ftest(div(T,R1,R2,R3), T, R1, R2, R3).
arith_ftest(mod(T,R1,R2,R3), T, R1, R2, R3).
arith_ftest(and(T,R1,R2,R3), T, R1, R2, R3).
arith_ftest( or(T,R1,R2,R3), T, R1, R2, R3).
arith_ftest(xor(T,R1,R2,R3), T, R1, R2, R3).
arith_ftest(not(T,R1,R2),    T, R1, R2, dummy).
arith_ftest(sll(T,R1,R2,R3), T, R1, R2, R3).
arith_ftest(sra(T,R1,R2,R3), T, R1, R2, R3).
tag_ftest(Tag, tf) :- tag(float, Tag).
tag_ftest(Tag, ti) :- tag(integer, Tag).
tag_ftest(Tag, ti) :- tag(negative, Tag).
tag_ftest(Tag, ti) :- tag(nonnegative, Tag).
ftest(eq, tf, ti, _, nop).
ftest(eq, ti, tf, _, nop).
ftest(ne, tf, tf, _, nop).
ftest(ne, ti, ti, _, nop).
ftest(eq, tf, tf, L, jump(L)).
ftest(eq, ti, ti, L, jump(L)).
ftest(ne, ti, tf, L, jump(L)).
ftest(ne, tf, ti, L, jump(L)).
no_mod(   move(_,S), R) :- R\==S.
no_mod(    f2i(_,S), R) :- R\==S.
no_mod(    i2f(_,S), R) :- R\==S.
no_mod(add(_,_,_,S), R) :- R\==S.
no_mod(sub(_,_,_,S), R) :- R\==S.
no_mod(mul(_,_,_,S), R) :- R\==S.
no_mod(div(_,_,_,S), R) :- R\==S.
no_mod(mod(_,_,_,S), R) :- R\==S.
no_mod(and(_,_,_,S), R) :- R\==S.
no_mod( or(_,_,_,S), R) :- R\==S.
no_mod(xor(_,_,_,S), R) :- R\==S.
no_mod(sll(_,_,_,S), R) :- R\==S.
no_mod(sra(_,_,_,S), R) :- R\==S.
no_mod(  not(_,_,S), R) :- R\==S.
no_mod(jump(_,_,_,_,_), _).
no_mod(test(_,_,_,_), _).
no_mod(switch(_,_,_,_,_), _).
no_mod(nop, _).
