/*
 * library/sources/Prolog/sets.cpp is part of Aquarius Prolog.
 *
 * Copyright (C) 1992 Ralph Clarke Haygood.
 */

#include "config.h"

/*
 * This code for findall/3, bagof/3 and setof/3 derives from code for these
 * predicates by Richard A. O'Keefe.
 */

% setof/3

:- entry(setof(A,B,C),(deref(A),deref(B),deref(C)),true,cons(C),n).
setof(Template, Generator, Set) :-
	is_list(Set), !,
	'$ setof *3'(Template, Generator, X), Set = X.
setof(Template, Generator, Set) :-
	'$ handle_error'(175, [Set], setof(Template, Generator, Set)).

:- entry('$ setof *3'(A,B,C),(deref(A),deref(B),uninit(C)),true,cons(C),n).
'$ setof *3'(Template, Generator, Set) :-
	'$ bagof *3'(Template, Generator, Bag),
	'$ sort 1 *2'(Bag, Set).



% bagof/3

:- entry(bagof(A,B,C),(deref(A),deref(B),deref(C)),true,cons(C),n).
bagof(Template, Generator, Bag) :-
	is_list(Bag), !,
	'$ bagof *3'(Template, Generator, X), Bag = X.
bagof(Template, Generator, Bag) :-
	'$ handle_error'(175, [Bag], bagof(Template, Generator, Bag)).

:- entry('$ bagof *3'(A,B,C),(deref(A),deref(B),uninit(C)),true,
	 (cons(C),deref(C)),n).
'$ bagof *3'(Template, Generator, Bag) :-
	'$ free_vars'(Generator, Template, [], FreeVars, 0, HowMany),
	'$ bagof'(Template, Generator, Bag, FreeVars, HowMany).

:- mode('$ bagof'(A,B,C,D,E),(deref(A),deref(B),uninit(C),deref(E)),
	(list(D),rderef(D),nonnegative(E)),(cons(C),deref(C)),n).
'$ bagof'(Template, Generator, Bag, _, HowMany) :-
	HowMany =:= 0,
	'$ save_instances'(-Template, Generator),
	'$ list_instances'([], Bag),
	Bag \== [].
'$ bagof'(Template, Generator, Bag, FreeVars, HowMany) :-
	HowMany =\= 0,
	'$ make_master_key'(HowMany, FreeVars, MasterKey),
	'$ save_instances'(MasterKey-Template, Generator),
	'$ list_instances'(MasterKey, HowMany, [], List),
	'$ keysort 1 *2'(List, List1),
	'$ enumerate_bags'(List1, MasterKey, Bag).



% findall/3

:- entry(findall(A,B,C),(deref(A),deref(B),deref(C)),true,list(C),n).
findall(Template, Generator, List) :-
	is_list(List), !,
	'$ findall *3'(Template, Generator, X), List = X.
findall(Template, Generator, List) :-
	'$ handle_error'(175, [List], findall(Template, Generator, List)).

:- entry('$ findall *3'(A,B,C),(deref(A),deref(B),uninit(C)),true,
	 (list(C),rderef(C)),n).
'$ findall *3'(Template, Generator, List) :-
	'$ save_instances'(-Template, Generator),
	'$ list_instances'([], List).



/*
 * '$ free_vars'(Generator, Template, FreeVars0, FreeVars, I0, I)
 * accumulates a list of universally quantified variables in Generator.
 * Any unbound variable is considered universally quantified unless it
 * also occurs in Template or is existentially quantified by ^, findall,
 * bagof or setof.
 */

:- mode('$ free_vars'(A,B,C,D,E,F),(deref(A),deref(B),uninit(D),deref(E),
	uninit(F)),(list(C),rderef(C),nonnegative(E)),(list(D),rderef(D),
	nonnegative(F),deref(F)),n).
'$ free_vars'(Generator, Template, FreeVars0, FreeVars, I0, I) :-
	var(Generator), !,
	'$ free_var'(Generator, Template, FreeVars0, FreeVars, I0, I).
'$ free_vars'(Generator, Template, FreeVars0, FreeVars, I0, I) :-
	'$ process_quantifier'(Generator, Template, Generator1, Template1), !,
	'$ free_vars'(Generator1, Template1, FreeVars0, FreeVars, I0, I).
'$ free_vars'(Generator, Template, FreeVars0, FreeVars, I0, I) :-
	'$ functor 1 *2 *3'(Generator, _, Arity),
	'$ free_vars'(Arity, Generator, Template, FreeVars0, FreeVars, I0, I).

:- mode('$ free_vars'(A,B,C,D,E,F,G),(deref(A),deref(B),deref(C),uninit(E),
	deref(F),uninit(G)),(nonnegative(A),nonvar(B),list(D),rderef(D),
	nonnegative(F)),true,n).
'$ free_vars'(J, _, _, FreeVars, FreeVars, I, I) :-
	J =:= 0.
'$ free_vars'(J, Generator, Template, FreeVars0, FreeVars, I0, I) :-
	J =\= 0,
	'$ arg 1 2 *3'(J, Generator, Arg),
	'$ free_vars'(Arg, Template, FreeVars0, FreeVars1, I0, I1),
	J1 is J-1,
	'$ free_vars'(J1, Generator, Template, FreeVars1, FreeVars, I1, I).

:- mode('$ free_var'(A,B,C,D,E,F),(deref(A),deref(B),uninit(D),deref(E),
	uninit(F)),(var(A),list(C),rderef(C),nonnegative(E)),true,n).
'$ free_var'(Var, Template, FreeVars, FreeVars, I, I) :-
	'$ var_in_term'(Var, Template), !.
'$ free_var'(Var, _, FreeVars, FreeVars, I, I) :-
	'$ var_in_free_vars'(Var, FreeVars), !.
'$ free_var'(Var, _, FreeVars0, [Var|FreeVars0], I0, I) :-
	I is I0+1.

:- mode('$ var_in_term'(A,B),(deref(A),deref(B)),var(A),true,n).
'$ var_in_term'(Var, Term) :-
	var(Term), !,
	'# compare_vars'(Var, Term, X), X == = .
'$ var_in_term'(Var, Term) :-
	'$ functor 1 *2 *3'(Term, _, Arity),
	'$ var_in_term'(Arity, Var, Term).

:- mode('$ var_in_term'(A,B,C),(deref(A),deref(B),deref(C)),
	(nonnegative(A),var(B),nonvar(C)),true,n).
'$ var_in_term'(I, _, _) :-
	I =:= 0.
'$ var_in_term'(I, Var, Term) :-
	I =\= 0,
	'$ arg 1 2 *3'(I, Term, Arg),
	( '$ var_in_term'(Var, Arg) ->
	    true
	; I1 is I-1,
	  '$ var_in_term'(I1, Var, Term)
	).

:- mode('$ var_in_free_vars'(A,B),deref(A),(var(A),list(B),rderef(B)),true,n).
'$ var_in_free_vars'(Var, [FreeVar|_]) :-
	'# compare_vars'(Var, FreeVar, X), X == =, !.
'$ var_in_free_vars'(Var, [_|FreeVars]) :-
	'$ var_in_free_vars'(Var, FreeVars).

:- mode('$ process_quantifier'(A,B,C,D),
	(deref(A),deref(B),uninit(C),uninit(D)),nonvar(A),deref(D),n).
'$ process_quantifier'(X^G,	       Template0, G,	Template0+X).
'$ process_quantifier'(findall(T,G,L), Template0, G+L,	Template0+T).
'$ process_quantifier'(bagof(T,G,B),   Template0, G+B,	Template0+T).
'$ process_quantifier'(setof(T,G,S),   Template0, G+S,	Template0+T).
'$ process_quantifier'(\+_,	       Template,  fail,	Template).


/*
 * '$ make_master_key'(HowMany, FreeVars, MasterKey)
 */

:- mode('$ make_master_key'(A,B,C),(deref(A),uninit(C)),
	(nonnegative(A),cons(B),rderef(B)),(structure(C),deref(C)),n).
'$ make_master_key'(HowMany, FreeVars, MasterKey) :-
	HowMany < 255,
	'$ functor *1 2 3'(MasterKey, '$ key', HowMany),
	'$ make_master_key_1'(0, HowMany, MasterKey, FreeVars, X), X=[].
'$ make_master_key'(HowMany, FreeVars, MasterKey) :-
	HowMany >= 255,
	'$ functor *1 2 3'(MasterKey, '$ key', 255),
	'$ make_master_key_1'(0, 254, MasterKey, FreeVars, FreeVars1),
	HowMany1 is HowMany-254,
	'$ make_master_key'(HowMany1, FreeVars1, MasterKey1),
	'# get_structure_arg'(255, MasterKey, X), MasterKey1 = X.

:- mode('$ make_master_key_1'(A,B,C,D,E),(deref(A),deref(B),deref(C),
	uninit(E)),(nonnegative(A),nonnegative(B),structure(C),
	cons(D),rderef(D)),(list(E),rderef(E)),n).
'$ make_master_key_1'(I, IMax, _, FreeVars, FreeVars) :-
	I =:= IMax.
'$ make_master_key_1'(I, IMax, MasterKey, [FreeVar|FreeVars1], FreeVars2) :-
	I =\= IMax,
	I1 is I+1,
	'# get_structure_arg'(I1, MasterKey, X), FreeVar = X,
	'$ make_master_key_1'(I1, IMax, MasterKey, FreeVars1, FreeVars2).


/*
 * '$ save_instances'(Term, Generator)
 */

:- mode('$ save_instances'(A,B),(deref(A),deref(B)),true,true,n).
'$ save_instances'(Term, Generator) :-
	'$ record 1 *3'(a, '$ instance', -, _),
	call(Generator),
	'$ record 1 *3'(a, '$ instance', Term, _),
	fail.
'$ save_instances'(_, _).


/*
 * '$ list_instances'(List0, List)
 * is called by findall/3 and by bagof/3 when Generator has no free variables.
 */

:- mode('$ list_instances'(A,B),uninit(B),(list(A),rderef(A)),
	(list(B),rderef(B)),n).
'$ list_instances'(List0, List) :-
	'# recorded 1 *2 *3'('$ instance', Term, RefId), !,
	'$ erase 1'(RefId),
	'$ list_instances'(Term, List0, List).

:- mode('$ list_instances'(A,B,C),uninit(C),(rderef(A),list(B),rderef(B)),true,
	n).
'$ list_instances'(-, List, List) :- !.
'$ list_instances'(-Template, List0, List) :-
	'$ list_instances'([Template|List0], List).


/*
 * '$ list_instances'(MasterKey, HowMany, List0, List)
 * calls '$ restore_free_variables'/4 to restore (original) free variables in
 * Key-Templates retrieved from the database.
 */

:- mode('$ list_instances'(A,B,C,D),(deref(A),deref(B),deref(C),uninit(D)),
	(structure(A),nonnegative(B),list(C)),(list(D),deref(D)),n).
'$ list_instances'(MasterKey, HowMany, List0, List) :-
	'# recorded 1 *2 *3'('$ instance', Term, RefId), !,
	'$ erase 1'(RefId),
	'$ list_instances'(Term, MasterKey, HowMany, List0, List).

:- mode('$ list_instances'(A,B,C,D,E),(deref(B),deref(C),deref(D),uninit(E)),
	(rderef(A),structure(B),nonnegative(C),list(D)),true,n).
'$ list_instances'(-, _, _, List, List) :- !.
'$ list_instances'(Key-Template, MasterKey, HowMany, List0, List) :-
	'$ restore_free_variables'(0, HowMany, MasterKey, Key),
	'$ list_instances'(MasterKey, HowMany, [Key-Template|List0], List).

:- mode('$ restore_free_variables'(A,B,C,D),(deref(A),deref(B),deref(C),
	deref(D)),(nonnegative(A),nonnegative(B),structure(C),structure(D)),
	true,n).
'$ restore_free_variables'(IMax, IMax, _, _) :- !.
'$ restore_free_variables'(254, IMax, MasterKey, Key) :- !,
	IMax1 is IMax-254,
	'# get_structure_arg'(255, MasterKey, MasterKey1),
	'# get_structure_arg'(255, Key, Key1),
	'$ restore_free_variables'(0, IMax1, MasterKey1, Key1).
'$ restore_free_variables'(I, IMax, MasterKey, Key) :-
	I1 is I+1,
	'# get_structure_arg'(I1, Key, X),
	( var(X) ->
	    '# get_structure_arg'(I1, MasterKey, Y), Y = X
	; true
	),
	'$ restore_free_variables'(I1, IMax, MasterKey, Key).


/*
 * '$ enumerate_bags'(Key-Vals, MasterKey, Bag).
 * takes a list of Key-Vals which has been keysorted to group identical
 * keys together and enumerates for each distinct key the corresponding
 * Bag of vals.
 */
:- mode('$ enumerate_bags'(A,B,C),(deref(B),uninit(C)),(list(A),structure(B)),
	true,n).
'$ enumerate_bags'([Key-Val|More], MasterKey, Bag) :-
	'$ enumerate_bags'(More, Key, Vals, Rest),
	'$ enumerate_bags'(Rest, Key, MasterKey, [Val|Vals], Bag).

/*
 * '$ enumerate_bags'(More, Clavis, Vals, Rest)
 * strips off the front of More the key-vals whose key is Clavis,
 * puts the vals in Vals and returns whatever is left of More in
 * Rest.
 */

:- mode('$ enumerate_bags'(A,B,C,D),(uninit(C),uninit_reg(D)),
	(list(A),structure(B)),(list(C),deref(C),list(D)),n).
'$ enumerate_bags'([Key-Val|More], Clavis, [Val|Vals], Rest) :-
	'$ compare 1'(=, Key, Clavis), !,
	'$ enumerate_bags'(More, Clavis, Vals, Rest).
'$ enumerate_bags'(Rest, _, [], Rest).

/*
 * '$ enumerate_bags'(Rest, Key, MasterKey, Vals, Bag)
 * returns Vals as the Bag, and if that is not enough, it
 * backs up and initiates computation of another solution.
 */

:- mode('$ enumerate_bags'(A,B,C,D,E),(deref(C),deref(D),uninit(E)),
	(list(A),structure(B),structure(C),cons(D)),true,n).
'$ enumerate_bags'([], MasterKey, MasterKey, Bag, Bag) :- !.
'$ enumerate_bags'(_,  MasterKey, MasterKey, Bag, Bag).
'$ enumerate_bags'(Rest, _, MasterKey, _, Bag) :-
	'$ enumerate_bags'(Rest, MasterKey, Bag).
