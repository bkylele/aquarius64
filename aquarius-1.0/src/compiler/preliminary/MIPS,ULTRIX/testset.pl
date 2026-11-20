testset(Goal) :-
	testset(Goal, _, _, _, _).
testset(Goal, Test, Name, Ident, Direc) :-
	testset(Goal, Test, true, Name, Ident, Direc).
testset(Goal, Test, Form, Name, Ident, Direc) :-
	testset(Goal, Test, Form, Name, Ident, Direc, _).
goodness_testset(key(Key,_), Values, Goodness) :-
	number_of_direcs(Values, N),
	goodness_key(Key, C),
	(  Key=hash(_),
	   N < 5
	-> Goodness = 0
	;  Goodness is 1000*N+C
	), !,
	true.
goodness_key(equal(atomic,[]),      132).
goodness_key(equal(atomic,0),	    132).
goodness_key(switch(negative),      130).
goodness_key(switch(nonnegative),   130).
goodness_key(switch(atom),          130).
goodness_key(switch(float),         130) :-
	float.
goodness_key(switch(integer),       129).
goodness_key(switch(_),             131).
goodness_key(cons,                  122).
goodness_key(structure,             121).
goodness_key(var,                   120).
goodness_key(atom,                  120).
goodness_key(float,                 120) :-
	float.
goodness_key(integer,               120).
goodness_key(equal,                  85).
goodness_key(equal(atomic,_),        80).
goodness_key(comparison(_,_),        80).
goodness_key(atomic,                 79).
goodness_key(compound,               79).
goodness_key(negative,               78).
goodness_key(nonnegative,            78).
goodness_key(equal(structure,_),     60).
goodness_key(simple,                 50).
goodness_key(hash(denumerable),      41).
goodness_key(hash(float),            41) :-
	float.
goodness_key(hash(structure),        40).
number_of_direcs(Values, N) :-
	get_direcs(Values, Direcs),
	sort(Direcs, Sort),
	length(Sort, N).
get_direcs([], []).
get_direcs([val(_,_,_,_,D,_)|Values], [D|Direcs]) :- get_direcs(Values, Direcs).
relational_testset(comparison(_,arith)).
full_testset(switch(Kind), v(X), TS, NewTS) :- !,
	switch_testset_list(Kind, X, TL),
	update_testset(TS, TL, TS, NewTS).
full_testset(_, _, TS, TS).
update_testset([val(_,_,_,_,Direc,_)|TS], TL, OldTS, NewTS) :-
	delete(TL, val(_,_,_,_,Direc,_), NewTL),
	update_testset(TS, NewTL, OldTS, NewTS).
update_testset([], TL, OldTS, NewTS) :- append(OldTS, TL, NewTS).
switch_testset_list(Kind, X,
	[val(_,var(X),none,_,  var,ErrCl),
	 val(_,  Test,none,_, Kind,ErrCl),
	 val(_, OTest,none,_,other,ErrCl)]) :-
	ErrCl = ('$sel_error',true),
	type_test(Kind, X, Test),
	disj_test(var(X), Test, NT),
	not_test(NT, OTest).
testset(Goal, '$name_arity'(A,Na,0), _,
	    equal(atomic,Na), v(A), true, false) :-
	test_type_name_arity(Goal, A, Type, Na, 0),
	atomic_type(Type).
testset(Goal, not('$name_arity'(A,Na,0)), _,
	    equal(atomic,Na), v(A), false, true):-
	logical_simplify(not(Goal), NotG),
	test_type_name_arity(NotG, A, Type, Na, 0),
	atomic_type(Type).
testset(Goal, '$name_arity'(A,Na,Ar), _,
	    equal(structure,Na/Ar),v(A),true,false):-
	test_type_name_arity(Goal, A, structure, Na, Ar).
testset(Goal, not('$name_arity'(A,Na,Ar)), _,
	    equal(structure,Na/Ar), v(A),false,true):-
	logical_simplify(not(Goal), NotG),
	test_type_name_arity(NotG, A, structure, Na, Ar).
testset(Goal, '$name_arity'(A,Na,Ar), _, hash(Type), v(A), Direc, not(Direc)) :-
	test_type_name_arity(Goal, A, T, Na, Ar),
	T\==cons,
	( T==float ->
	  Type=float
	; denumerable_type(T) ->
	  Type=denumerable
	; Type=structure
	),
	(Ar>0 -> Direc=(Na/Ar); Direc=Na).
testset(Goal, Goal, _, comparison(Class,Kind), v(A,B), Direc, NotD) :-
	Kind=arith,
	encode_relop(Goal, A, _J, B, Kind),
	A@=<B,
	map_relop(Goal, Class, Direc, NotD).
testset(Goal, Goal, _, comparison(Class,Kind), v(A,B), Direc, NotD) :-
	Kind=arith,
	encode_relop(Goal, B, J, A, Kind),
	A@=<B,
	flip(J, I),
	encode_relop(Flip, A, I, B, Kind),
	map_relop(Flip, Class, Direc, NotD).
testset(Goal, Test, _, Type, v(A), True, False) :-
	many_way(Goal, Test, A, Type, True, False).
testset(Goal, Test, Form, switch(T1), v(A), Direc, not(Direc)) :-
	many_way(Goal, Test, A, T2, true, false),
	tag_type(T1), T1\==var,
	\+implies(Form, nonvar(A)),
	map_three(T1, T2, Direc).
test_type_name_arity(Goal, A, Type, Na, Ar) :-
	encode_name_arity(Goal, A, Na, Ar, true),
	name_arity_type(Na, Ar, Type).
name_arity_type(Na, Ar, atom) :-
	atom(Na), integer(Ar), Ar=:=0.
name_arity_type(Na, Ar, float) :-
	float,
	float(Na), integer(Ar), Ar=:=0.
name_arity_type(Na, Ar, integer) :-
	integer(Na), integer(Ar), Ar=:=0.
name_arity_type(Na, Ar, structure) :-
	nonvar(Na), integer(Ar), Ar>0, \+((Na='.', Ar=:=2)).
name_arity_type(Na, Ar, cons) :-
	Na=='.', integer(Ar), Ar=:=2.
map_relop(Test, Cond, true, false) :-
	arith_test(Test, Cond),
	special_cond(Cond).
map_relop(Test, Cond, false, true) :-
	opposite(Test, NotT),
	arith_test(NotT, Cond),
	special_cond(Cond).
many_way(Test, Test, X, Type, true, false) :- type_test(Type, X, Test).
many_way(Goal, Test, A, Type, true, false) :-
	test_type_name_arity(Goal, A, Type, _Na, _Ar),
	type_test(Type, A, Test).
many_way(Not,  NotT, A, Type, True, False) :-
	negation(Not, Goal),
	many_way(Goal, Test, A, Type, False, True),
	out_negation(Test, NotT).
many_way(Goal, nonvar(X), X, var, false, true) :-
	test_varbag(Goal, Vs),
	member(X, Vs),
	implies(Goal, nonvar(X)).
negation(\+(Goal), Goal) :- !.
negation(not(Goal), Goal) :- !.
out_negation(not(Goal), Goal) :- !.
out_negation(Goal, not(Goal)) :- !.
map_three(_Type,    var,   var).
map_three(Type,   Type,  Type).
