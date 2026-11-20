clause_allocate(AllocCl) :- clause_allocate(AllocCl, _, _).
clause_allocate(AllocCl, EnvNeeded, NumPerms) :-
	varlist(AllocCl, Varlist),
	local_allocate(Varlist, EnvNeeded, NumPerms).
clause_allocate(AllocCl, _, _) :-
	error(['Register allocation could not be done for the clause:', nl,
	       AllocCl, nl,
	       'because of a bug in the register allocation routine.']).
local_allocate(Varlist) :- local_allocate(Varlist, _, _).
local_allocate(Varlist, EnvNeeded, NumPerms) :-
	usage(Varlist, Usage),
	alloc_voids(Usage),
	find_perms(Varlist, Perms),
	split_temps(Usage, Perms, TempUsage),
	alloc_temps(TempUsage, Varlist),
	split_perms(Usage, PermUsage),
	alloc_perms(PermUsage, Varlist),
	num_perms(PermUsage, NumPerms),
	env_needed(Varlist, NumPerms, EnvNeeded),
	!.
varlist(Cl, Varlist) :- varlist(Cl, Varlist, []).
varlist((_Head:-Body)) --> bodylist(Body), !.
bodylist((Goal,Body)) --> !, bodylist(Goal), bodylist(Body).
bodylist(Goal) --> goallist(Goal).
goallist('$varlist'(VarList)) --> !, difflist(VarList).
goallist('$varlist'(VarList,Link)) --> !, insert(VarList,Link).
goallist(Goal) --> {  anyregs(Goal)}, !,
	varbag(Goal), fence_if_die(Goal).
goallist(Goal) --> {\+anyregs(Goal)}, !,
	{Goal=..[_G|Args],
	 L = 0},
	goallist(L, Args), fence_if_die(Goal).
goallist(_I, []) --> [].
goallist(I, [A|Args]) --> {var(A)}, !,
	[pref,A,r(I)], {I1 is I+1}, goallist(I1, Args).
goallist(I, [A|Args]) --> {nonvar(A)}, !,
	[r(I)], {I1 is I+1}, goallist(I1, Args).
fence_if_die(Goal) --> {  survive(Goal)}, !.
fence_if_die(Goal) --> {\+survive(Goal)}, !, [fence].
env_needed(_,  NPerms, yes) :- NPerms>0, !.
env_needed(Varlist, _, yes) :- env_needed(Varlist), !.
env_needed(_Varlist, _, no).
env_needed([V|Vs]) :- V==fence, \+trivial_moves(Vs).
env_needed([_|Vs]) :- env_needed(Vs).
trivial_moves([]).
trivial_moves([pref,R,R|Vs]) :- trivial_moves(Vs).
split_temps([], _, []) :- !.
split_temps([U|Usage], Perms, [U|TempUsage]) :-
	get_usage(U, V, _, _), \+inv(V, Perms), !,
	split_temps(Usage, Perms, TempUsage).
split_temps([_|Usage], Perms, TempUsage) :-
	split_temps(Usage, Perms, TempUsage).
split_perms([], []).
split_perms([U|Usage], [U|PermUsage]) :-
	get_usage(U, V, _, _), var(V), !,
	split_perms(Usage, PermUsage).
split_perms([_|Usage], PermUsage) :- 
	split_perms(Usage, PermUsage).
usage(Varlist, Usage) :-
	varset(Varlist, Varset),
	init_usage(Varset, Usage),
	first_usage(Varlist, 1, Usage),
	length(Varlist, N),
	reverse(Varlist, Reverse),
	last_usage(Reverse, N, Usage).
init_usage([], []) :- !.
init_usage([V|Varset], [var(_L,_F,V)|Usage]) :-
	init_usage(Varset, Usage).
first_usage([], _, _) :- !.
first_usage([X|Varlist], I, Usage) :-
	var(X), !,
	I1 is I+1,
	find_usage(X, Usage, First, _),
	fix_it(I, First),
	first_usage(Varlist, I1, Usage).
first_usage([X|Varlist], I, Usage) :-
	nonvar(X), !,
	I1 is I+1,
	first_usage(Varlist, I1, Usage).
last_usage([], _, _) :- !.
last_usage([X|Reverse], I, Usage) :-
	var(X), !,
	I1 is I-1,
	find_usage(X, Usage, _, Last),
	fix_it(I, Last),
	last_usage(Reverse, I1, Usage).
last_usage([X|Reverse], I, Usage) :-
	nonvar(X), !,
	I1 is I-1,
	last_usage(Reverse, I1, Usage).
	
find_usage(X, [var(L,F,V)|Set], First, Last) :-
	(X==V
	 -> First=F, Last=L
	  ; find_usage(X, Set, First, Last)
	).
fix_it(I, X) :- (var(X) -> I=X; true).
get_usage(var(L,F,V), V, F, L).
acc_info(vars,  V,  In, Out, includev(V,In,Out)). % Variables
acc_info(half,  Vs, In, Out, unionv(In,Vs,Out)).  % Half-permanents
acc_info(perms, V,  In, Out, includev(V,In,Out)). % Permanents
pred_info(permvars, 1, [vars,half,perms]).
pred_info(permstep, 1, [     half,perms]).
find_perms(Varlist, Perms) :-
	permvars(Varlist, [], _Vars, [], _Half, [], Perms).
permvars([]) -->> !.
permvars([V|Vs]) -->> {var(V)},   !,  [V]:vars, permstep(V), permvars(Vs).
permvars([V|Vs]) -->> {V==fence}, !, Vars/vars, [Vars]:half, permvars(Vs).
permvars([V|Vs]) -->> {nonvar(V), V\==fence}, !, permvars(Vs).
permstep(V) -->> Half/half, {inv(V, Half)}, !, [V]:perms.
permstep(_V) -->> !.
alloc_perms(_,   Varlist) :-   naive_alloc_perms(Varlist).
naive_alloc_perms(Varlist) :-
	reverse(Varlist, Reverse),
	L = 0,
	naive_alloc_perms(Reverse, L, _).
naive_alloc_perms([]) --> !.
naive_alloc_perms([V|Vs]) --> alloc_if_var(V), naive_alloc_perms(Vs).
alloc_if_var(V, I, I1) :- (var(V) -> I1 is I+1, V=p(I); I1=I).
num_perms(PermUsage, NumPerms) :-
	P1 is 0 - 1,
	num_perms(PermUsage, P1, NP),
	NumPerms is NP-P1.
num_perms([], N, N).
num_perms([U|PermUsage], I, N) :-
	get_usage(U, p(J), _, _),
	max(I, J, K),
	num_perms(PermUsage, K, N).
alloc_temps(Usage, Varlist) :-
	pref_closure(Usage, Varlist), % Allocate preferred registers.
	rest_temps(Usage, Varlist, Usage). % Allocate other registers.
pref_closure(Usage, Varlist) :-
	pref_temps(Usage, Varlist, Usage, 0, NewN),
	pref_closure(Usage, Varlist, NewN).
pref_closure(Usage, Varlist, NewN) :- NewN>0, !, pref_closure(Usage, Varlist).
pref_closure(_Usage, _Varlist, NewN) :- NewN=0, !.
pref_temps([], _, _, InN, InN) :- !.
pref_temps([X|Usage], Varlist, AllUsage, InN, OutN) :-
	get_usage(X, V, First, Last),
	( var(V), pref_allocate(V, Varlist, AllUsage, First, Last)
	-> MidN is InN+1
	 ; MidN = InN
	),
	pref_temps(Usage, Varlist, AllUsage, MidN, OutN).
pref_allocate(V, Varlist, _AllUsage, First, Last) :-
	First=:=Last,
	prefer(V, Varlist, R), V=R.
pref_allocate(V, Varlist, AllUsage, First, Last) :-
	First=\=Last,
	prefer(V, Varlist, R),
	\+already_used(V, R, First, Last, Varlist, AllUsage),
	V=R.
rest_temps([], _, _) :- !.
rest_temps([X|Usage], Varlist, AllUsage) :-
	get_usage(X, V, First, Last),
	( var(V), rest_allocate(V, Varlist, AllUsage, First, Last)
	-> % Optimization: interleave rest & pref calculation:
	   pref_closure(AllUsage, Varlist) 
	 ; true
	),
	rest_temps(Usage, Varlist, AllUsage).
rest_allocate(V, Varlist, AllUsage, First, Last) :-
	L = 0,
	H = 300,
	range(L, I, H), R=r(I),
	\+already_used(V, R, First, Last, Varlist, AllUsage),
	V=R.
already_used(_V, R, First, Last, _Varlist, Usage) :-
	usage_overlap(First, Last, Usage, R), !.
already_used(V, R, First, Last, Varlist, _Usage) :-
	reg_overlap(V, R, 1, First, Last, Varlist), !.
reg_overlap(V, R, I, First, Last, [_|Varlist]) :- I=<First,
	I1 is I+1,
	reg_overlap(V, R, I1, First, Last, Varlist).
reg_overlap(V, R, I, First, Last, Varlist) :- First<I, I<Last,
	no_conflict(V, R, Varlist, NewVL),
	I1 is I+1,
	reg_overlap(V, R, I1, First, Last, NewVL).
reg_overlap(_V, R, I, First, Last, [R2|_Varlist]) :- First<I, I<Last,
	R==R2.
no_conflict(V, R, [P,X,Y|VL], VL) :- pref(P), (V==X, R==Y; V==Y, R==X), !.
no_conflict(_V, R,     [P|VL], VL) :- R\==P, !.
usage_overlap(First, Last, [X|_Usage], R) :-
	get_usage(X, V, F, L), nonvar(V),
	overlap(First, Last, F, L),
	V=R, !.
usage_overlap(First, Last, [_|Usage], R) :-
	usage_overlap(First, Last, Usage, R).
overlap(A, B, C, _D) :- A<C, C<B. % Left edge overlaps.
overlap(A, B, _C, D) :- A<D, D<B. % Right edge overlaps.
overlap(A, B, C, D) :- A<C, D<B. % Inside.
overlap(A, B, C, D) :- C<A, B<D. % Outside.
prefer(V, [P,X,R|_Varlist], R) :-
	pref(P),
	V==X, temp_register(R).
prefer(V, [P,R,X|_Varlist], R) :-
	pref(P),
	V==X, temp_register(R).
prefer(V, [_|Varlist], R) :- prefer(V, Varlist, R).
pref(P) :- P==pref.
temp_register(R) :- nonvar(R), R=r(I), integer(I).
alloc_voids([]).
alloc_voids([U|Usage]) :-
	get_usage(U, V, F, L),
	(F=L -> V=r(void) ; true),
	alloc_voids(Usage).
