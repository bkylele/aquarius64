:- dynamic(duration/1).
:- dynamic(subsequent_selection/0).
:- dynamic(time/1).
:- dynamic(num/1).
:- dynamic(strategy/1).

% :- option(analyze).
% :- option(float).

% Top level query (for benchmark, PVR 27.07.92)
main :-  do_bench(query(X)).

% Dynamic predicates:

time(0).

num(1).

strategy(highest).

/************************************************************************
 *									*
 *		     Common Code for Static Simulators			*
 *		     =================================			*
 *									*
 *		    Separated from simulators: 5 Nov 88			*
 *									*
 *				 Kish Shen				*
 *				1988,  1989				*
 *									*
 *			   Last Edit: 17 Mar 89				*
 *									*
 ************************************************************************/

:-op(100,fx,?). /* ? is used here for indicating variables in the
                   clauses that are passed to the simulator 
                */
:-op(100,fx,@). /* @ is used to indicate local or-parallel points */

:-op(100,fx,^^). /* ^^ is used to indicate `or-under' */

:-op(100,fx,\). /* \ is used to indicate `condor' */

:-op(100,fx,\&). /* \& is `or-under' with itself not parallelised */

:-op(720,xfy,&). /* & is used for conjunctions in CGE tests  */

:- op(740,xfy,'|'). /* '|' is used for disjunctions in CGE tests */
 
/* procedure_for picks up the procedures corresponding to 1st argument 
   this is rewritten for efficiency
*/
procedure_for(Query, Goal, Rest, Procedure, Mode, ParCon, ParCon1, Gen) :-
   head_and_body(Query, PreGoal, Rest),
   goal_type(PreGoal, Goal, GoalType),
   get_goal_conditions(GoalType, Goal, ParCon, Gen, Procedure, Mode, ParCon1).

goal_type(@(Goal), Goal, localor) :- !.
goal_type(^^(Goal), Goal, orunder) :- !.
goal_type(\&(Goal), Goal, inc_orunder) :- !.
goal_type(\(Goal), Goal, cond) :- !.
goal_type(Goal, Goal, normal).

get_goal_conditions(localor, Goal, ParCon, _, Procedure, orpar, ParCon) :-
/* This is the or parallel case on the query, marked by @ */
   functor(Goal, Predicate, Arity),
   procedure(Predicate, Arity,_, Procedure).
   /* Type is not important here */
get_goal_conditions(orunder, Goal, orunder(Gen), _, Procedure, orpar, orunder(Gen)) :-
/* This is the case where we meet another `orunder' while an `orunder' is already in effect.
   Since earlier `orunder' must be earlier in generation (otherwise it would have been canceled)
   The earlier generation is kept */
   !, functor(Goal, Predicate, Arity), 
   procedure(Predicate, Arity,_, Procedure).
get_goal_conditions(orunder, Goal, normal, Gen, Procedure, orpar, orunder(Gen)) :-
/* This is the case where we meet an `orunder' */
   functor(Goal, Predicate, Arity), 
   procedure(Predicate, Arity,_, Procedure).
get_goal_conditions(inc_orunder, Goal, orunder(Gen), Gen, Procedure, normal, orunder(Gen)) :-
/* There is two types of `orunder': one that include itself as or-parallel, (^^), and one 
   exclude itself (\&) 
   This is the case where we meet another `orunder' while an `orunder' is already in effect.
   Since earlier `orunder' must be earlier in generation (otherwise it would have been canceled)
   The earlier generation is kept */
   !, functor(Goal, Predicate, Arity), 
   procedure(Predicate, Arity,_, Procedure).
get_goal_conditions(inc_orunder, Goal, normal, Gen, Procedure, normal, orunder(Gen)) :-
/* This is the case where we meet an `orunder' */
   functor(Goal, Predicate, Arity), 
   procedure(Predicate, Arity,_, Procedure).
get_goal_conditions(cond, Goal, orunder(Gen), _, Procedure, orpar, orunder(Gen)) :-
/* this is the case for meeting a condor while in orunder */
   !, functor(Goal, Predicate, Arity),
   procedure(Predicate, Arity,_, Procedure).
get_goal_conditions(cond, Goal, normal, _, Procedure, Type, normal) :-
/* Case for meeting condor with no orunder in effect */
   functor(Goal, Predicate, Arity),
   procedure(Predicate, Arity, Type, Procedure).
get_goal_conditions(normal, Goal, ParCon, _, Procedure, Type, ParCon) :-
   /* pick up first predicate from the query list */
   functor(Goal, Predicate, Arity),
   procedure(Predicate, Arity, Type, Procedure). 
   /* This picks up the Procedures corresponding to the name Predicate */


head_and_body([X|L], X, L).


/* cap is used to seal the tail of a list */

cap([]).
cap([_|L]) :- cap(L).


/* filter_and checks out old Pass_firsts if there are any */

filter_and(_, Pass_first) :-
   var(Pass_first), !.  % If Pass_first is a variable, have not meet an and_end
filter_and(Generation, Generation).
% If the generation of Pass_first in the same as current, it is correct


/* join_type determines the type of join node (1 or 3) that is created. If and_first,
   a join1 is created, if and_sub, a join3 is created. The difference is that join3
   requires no synchronisation
*/

join_type(and_first, join1).
join_type(and_sub, join3).

/* check_gen checks that the generations (And_Gen and Current Gen) are the same */

check_gen(Gen,Gen).

/* check_and_end_mode checks to see that modes at execute with and_end is as expected */

check_and_end_mode(and_first,Join,[Join]). % Cap Tail of Branch_List as well
check_and_end_mode(and_sub,_,_).  % Expect either and_first or and_sub, for and_sub, noting to cap


/* fill fills in the value of the Ex_Node of a node in the shape tree with
   '*' if it is a variable (so that the shape tree generated will not 
   contain any variables), or leave it if it is already instantiated to '*'
   (i.e. there is at least one extra node )
*/

fill(*) :- !. /* instantiate ex-node slot to '*' if it is a variable */
fill(node(_,_,_,_,_,_,Ex_Node)):- fill(Ex_Node). /* go down to next level */

/* try_disjunct tries out the right part of a disjunction */
try_disjunct(Q, Modes, Regions, Generation, Rest, NodeNo, NodeNo1, And_Env, Package) :-
     flatten(Q, Goals, []),
     nextbranch(Goals,Modes,Regions,Generation,Rest,NodeNo,NodeNo1,And_Env,Package).


/* insert_ex_node inserts the node of the 1'st arguement into the first 
   free extra-node slot of the 3'rd arguement */

insert_ex_node(node(Type,_,Dep,Num,Li,No,Ex), Data, Main):-
    var(Main), !, /* we have found the slot */
    Main = node(Type,Data, Dep, Num, Li, No, Ex). /* put Data in its rightful place */
insert_ex_node(Node, Data, node(_,_,_,_,_,_,Main)):-
    insert_ex_node(Node, Data, Main). /* try next-level down */

/* pass_up is used for passing up an or-parallel node through the normal nodes */

pass_up(Node1, Node2, Node):- /* if any side contain an or-parallel node, pass it up */
    (nonvar(Node1), !, Node = Node1)
   ;(nonvar(Node2), !, Node = Node2).
pass_up(_,_,_). /* neither side is defined, so no defined Node yet */


/* gen_data generates the statistical data that is to be stored in nodes of the shade tree */

gen_data(stat(S1,F1), stat(S2, F2), stat(S,F)):-
    S is S2 - S1,
    F is F2 - F1.

/* fill_list instantiates the unistantiated elements of a list to 0 */

fill_list([]):- !.
fill_list([E|L]):-
    var(E), !, E = 0, fill_list(L).
fill_list([_|L]):- fill_list(L).


/* call_buildin executes the buildin procedures */
call_buildin(put(T1), Env, Env, NQ, NQ, Condition):-
     copy_term(T1, T2, Env), 
     ( (evaluate(T2, T3), !,
           Condition = success,
           put(T3)
       )
      ;(write('Prolog engine error: non-arithematic expression as argument for "put"'),
        nl,
        Condition = failure
       )
      ).
call_buildin(\==(T1, T2),Env, Env, NQ, NQ, Condition):-
     copy_term(T1, T3, Env),
     copy_term(T2, T4, Env),
     (T3 \== T4 ->   % We can do this because variables are in form ?N
          Condition = success
        ;
          Condition = failure
     ).
call_buildin(==(T1, T2),Env, Env, NQ, NQ, Condition):-
     copy_term(T1, T3, Env),
     copy_term(T2, T4, Env),
     (T3 == T4 ->   % We can do this because variables are in form ?N
          Condition = success
        ;
          Condition = failure
     ).
call_buildin(@<(T1, T2), Env, Env, NQ, NQ, Condition) :-
     copy_term(T1, Te1, Env),
     copy_term(T2, Te2, Env),
     comparing(Te1, Te2, Op),
     (Op = '<' -> Condition = success ;Condition = failure).
call_buildin(@>(T1, T2), Env, Env, NQ, NQ, Condition) :-
     copy_term(T1, Te1, Env),
     copy_term(T2, Te2, Env),
     comparing(Te1, Te2, Op),
     (Op = '>' -> Condition = success ;Condition = failure).
call_buildin(@=<(T1, T2), Env, Env, NQ, NQ, Condition) :-
     copy_term(T1, Te1, Env),
     copy_term(T2, Te2, Env),
     comparing(Te1, Te2, Op),
     (Op \== '>' -> Condition = success ;Condition = failure).
call_buildin(@>=(T1, T2), Env, Env, NQ, NQ, Condition) :-
     copy_term(T1, Te1, Env),
     copy_term(T2, Te2, Env),
     comparing(Te1, Te2, Op),
     (Op \== '<' -> Condition = success ;Condition = failure).
call_buildin(=\=(T1, T2), Env, Env, NQ, NQ, Condition):-
     copy_term(T1, T3,  Env), 
     copy_term(T2, T4, Env),
     ( (evaluate(T3, T5), evaluate(T4, T6), !,
        ( (=\=(T5, T6), !,
             Condition = success
          )
         ;Condition = failure
        )
       ;(write('Prolog engine error: non-number found in arithematic expression'),
         write(' for =\= predicate.'),
         nl, /* evaluate has failed: must be non-number */
         Condition = failure
        )
       )
     ).
call_buildin(=:=(T1, T2), Env, Env, NQ, NQ, Condition):-
     copy_term(T1, T3,  Env), 
     copy_term(T2, T4, Env),
     ( (evaluate(T3, T5), evaluate(T4, T6), !,
        ( (=:=(T5, T6), !,
             Condition = success
          )
         ;Condition = failure
        )
       ;(write('Prolog engine error: non-number found in arithematic expression'),
         write(' for =:= predicate.'),
         nl, /* evaluate has failed: must be non-number */
         Condition = failure
        )
       )
     ).
call_buildin(>(T1, T2), Env, Env, NQ, NQ, Condition):-
     copy_term(T1, T3,  Env), 
     copy_term(T2, T4, Env),
     ( (evaluate(T3, T5), evaluate(T4, T6), !,
        ( (>(T5, T6), !,
             Condition = success
          )
         ;Condition = failure
        )
       ;(write('Prolog engine error: non-number found in arithematic expression'),
         write(' for > predicate.'),
         nl, /* evaluate has failed: must be non-number */
         Condition = failure
        )
       )
     ).
call_buildin(>=(T1, T2), Env, Env, NQ, NQ, Condition):-
     copy_term(T1, T3,  Env), 
     copy_term(T2, T4, Env),
     ( (evaluate(T3, T5), evaluate(T4, T6), !,
        ( (>=(T5, T6), !,
             Condition = success
          )
         ;Condition = failure
        )
       ;(write('Prolog engine error: non-number found in arithematic expression'),
         write(' for >= predicate.'),
         nl, /* evaluate has failed: must be non-number */
         Condition = failure
        )
       )
     ).
call_buildin(<(T1, T2), Env, Env, NQ, NQ, Condition):-
     copy_term(T1, T3,  Env), 
     copy_term(T2, T4, Env),
     ( (evaluate(T3, T5), evaluate(T4, T6), !,
        ( (<(T5, T6), !,
             Condition = success
          )
         ;Condition = failure
        )
       ;(write('Prolog engine error: non-number found in arithematic expression'),
         write(' for < predicate.'),
         nl, /* evaluate has failed: must be non-number */
         Condition = failure
        )
       )
     ).
call_buildin(=<(T1, T2), Env, Env, NQ, NQ, Condition):-
     copy_term(T1, T3,  Env), 
     copy_term(T2, T4, Env),
     ( (evaluate(T3, T5), evaluate(T4, T6), !,
        ( (=<(T5, T6), !,
             Condition = success
          )
         ;Condition = failure
        )
       ;(write('Prolog engine error: non-number found in arithematic expression'),
         write(' for =< predicate.'),
         nl, /* evaluate has failed: must be non-number */
         Condition = failure
        )
       )
     ).
call_buildin(=(T1, T2), Env, Env1, NQ, NQ, Condition):-
     copy_term(T1, T3,  Env),
     copy_term(T2, T4, Env),
     ( (unify(T3, T4, Env, Env1), !,
       /* the `=' predicate may be reguarded as unification */
            Condition = success
       )
      ;(Condition = failure,
        Env1 = Env /* set the correct values */
       )
     ).
call_buildin(\=(T1, T2), Env, Env1, NQ, NQ, Condition):-
     copy_term(T1, T3,  Env),
     copy_term(T2, T4, Env),
     ( (unify(T3, T4, Env, Env1), !,
       /* the `\=' predicate may be reguarded as succeding when unification fails */
            Condition = failure
       )
      ;(Condition = success,
        Env1 = Env /* set the correct values */
       )
     ).
call_buildin(integer(T), Env, Env, NQ, NQ, Condition):-
     copy_term(T, T1, Env),
     ( (integer(T1), !,
           Condition = success
       )
      ;Condition = failure
     ).
call_buildin(float(T), Env, Env, NQ, NQ, Condition):-
     copy_term(T, T1, Env),
     ( (float(T1), !,
           Condition = success
       )
      ;Condition = failure
     ).
call_buildin(number(T), Env, Env, NQ, NQ, Condition):-
     copy_term(T, T1, Env),
     ( (number(T1), !,
           Condition = success
       )
      ;Condition = failure
     ).
call_buildin(atom(T), Env, Env, NQ, NQ, Condition):-
     !, copy_term(T, T1, Env),
     ( (atom(T1), !,
           Condition = success
       )
      ;Condition = failure
     ).
call_buildin(atomic(T), Env, Env, NQ, NQ, Condition):-
     copy_term(T, T1, Env),
     ( (atomic(T1), !,
           Condition = success
       )
      ;Condition = failure
     ).
call_buildin(is(T1, T2), Env, Env1, NQ, NQ, Condition):-
    copy_term(T1, T3, Env),
    copy_term(T2, T4, Env),
    ( (evaluate(T4, T5), !,
         ( (unify(T3, T5, Env, Env1), !,
           /* only evaluate RHS of `is', as in Prolog */
               Condition = success
           )
          ;(Condition = failure,
            Env1 = Env
           )
         )
      )
     ;(Condition = failure,
       write('Prolog engine error: non-number found in arithematic expression'),
       write(' for "is" predicate:'), nl,
       write(T4), nl,
       Env1 = Env
      )
    ).
call_buildin(var(T), Env, Env, NQ, NQ, Condition):-
    copy_term(T, T1, Env),
    ( (T1 = ?(_), /* representation of a variable in this engine */
          Condition = success
      )
     ;Condition = failure
    ).
call_buildin(nonvar(T), Env, Env, NQ, NQ, Condition):-
    copy_term(T, T1, Env),
    ( (\+(T1 = ?(_)), /* representation of a variable in this engine */
          Condition = success
      )
     ;Condition = failure
    ).
call_buildin(compare(Op, T1, T2), Env, Env1, NQ, NQ, Condition) :-
    copy_term(Op, Op1, Env),
    copy_term(T1, Te1, Env),
    copy_term(T2, Te2, Env),
    comparing(Te1, Te2, Op2),
    (unify(Op1, Op2, Env, Env1) -> Condition = success
	;(Env1 = Env, Condition = failure)
    ).
call_buildin(functor(T1,T2,T3), Env, Env1, NQ, NQ1, Condition):-
    !, copy_term(T1, Te1, Env),
    copy_term(T2, Te2, Env),
    copy_term(T3, Te3, Env),
    ( (Te1 = ?(_), /* if the first term is a variable, then other two terms must be instantiated */
           ( (\+(Te2 = ?(_)), \+(Te3 = ?(_)),
              functor(St, Te2, Te3), /* St is the structure constructed by Te2 and Te3 */
              !, /* if any of the above three conditions fails, then the simulator's functor will fail */
              fill_in(Te3, St, NQ), /* Convert the variables in St from underlying Prolog format to the ?(N) format */ 
              /* Te3 is the arity of St */
              NQ1 is NQ + Te3,
              ( (unify(Te1, St, Env, Env1), !,
                     Condition = success
                )
               ;(write('Internal error message -- functor not functioning....'), nl)
              )
             )
            ;(Condition = failure, /* simulator's functor has failed */
               Env = Env1, NQ1 is NQ
             )
            )
      )
     ;(/* The first term is not a variable */
           (do_functor(Te1, Te2, Te3, T2, T3, Env, Env1), !,
                  Condition = success, NQ1 is NQ
            )
           ;(Condition = failure,
             Env = Env1, NQ1 is NQ
            )
      )
    ).
call_buildin(arg(T1,T2,T3), Env, Env1, NQ, NQ, Condition):-
     copy_term(T1, Te1, Env),
     copy_term(T2, Te2, Env),
     /* T1 and T2 needs to be instantiated */
     ( (\+(Te1 = ?(_)), \+(Te2 = ?(_)), !,
                 copy_term(T3, Te3, Env),
                 ( (arg(Te1, Te2, X), /* X is the Te1'th argument of Te2 */
                    unify(Te3, X, Env, Env1), !,
                         Condition = success
                   )
                  ;(Condition = failure, /* arg has failed, or T3 failed to unify with X */
                    Env = Env1
                   )
                 )
       )
      ;(Condition = failure, /* Te1 or Te2 are not variables */
        Env = Env1
       )
     ).
call_buildin(numbervars(T,N0,N1), Env, Env1, NQ, NQ, Condition):-
     copy_term(T, T1, Env),
     copy_term(N0, N, Env),
     ( (integer(N), !,
             number_vars(T, T1, N, Nu, Env, Env2),
             /* recursively number variables in T, Nu is the next number value */
             ( (unify(N1, Nu, Env2, Env1), !,
                     Condition = success
               )
              ;(Condition = failure, /* unification failed, something wrong with third argument */
                Env2 = Env1
               )
             )
       )
      ;(write('Prolog engine error -- 2nd argument of numbervars not integer'),nl,
        Condition = failure,
        Env = Env1
       )
     ).
call_buildin(T=..L, Env, Env1, NQ, NQ, Condition) :-
	copy_term(T, Te1, Env),
	copy_term(L, Le1, Env),
	( (Te1 = ?(_), Le1 = ?(_)) ->  /* failure if both terms are variables */
		(Env = Env1, NQ is NQ, Condition = failure,
		 write('Prolog engine error: Invalid argument(s) for =../2'), nl)
	; (Te1 = ?(_) ->
		(T1=..Le1 ->
			(unify(Te1, T1, Env, Env1), Condition = success)
		     ;  /* univ failed......  */
			Env = Env1, Condition = failure
		)
	; (Le1 = ?(_) ->
		(Te1=..L1 ->
			(unify(Le1, L1, Env, Env1), Condition = success)
		     ;  Env = Env1, Condition = failure
		)
	; /* both are non-variables */
	   deal_with_univ(Te1, Le1, Env, Env1, Condition)
	  ) ) 
	).
call_buildin(see(File), Env, Env, NQ, NQ, Condition) :-
     copy_term(File, File1,  Env),
     (see(File1) -> Condition = success ; Condition = failure).
call_buildin(tell(File), Env, Env, NQ, NQ, Condition) :-
     copy_term(File, File1,  Env),
     (tell(File1) -> Condition = success ; Condition = failure).
call_buildin(fail, Env, Env, NQ, NQ, failure).
call_buildin(false, Env, Env, NQ, NQ, failure).
call_buildin(nl, Env, Env, NQ, NQ, success) :- nl.
call_buildin(true, Env, Env, NQ, NQ, success).
call_buildin(write(T1), Env, Env, NQ, NQ, success):-
/* write always suceeds */
     copy_term(T1, T2, Env), write(T2).
/* for write or any other buildin predicates with argument, use copy_term */
call_buildin(read(T1), Env, Env1, NQ, NQ1, Condition) :-
     copy_term(T1, T2, Env),
     read(T),
     convert_vars(T, NQ, NQ1),  /* convert any variables to internal format */
     (unify(T, T2, Env, Env1) -> Condition = success ; Env = Env1, Condition = failure).
call_buildin(seen, Env, Env, NQ, NQ, success) :- 
     seen.
call_buildin(told, Env, Env, NQ, NQ, success) :- 
     told.
call_buildin(engine_debug, Env, Env, NQ, NQ, success) :-
     write('Prolog engine debugging breakpoint'), nl,
     read(_). /* just a dummy term to allow programmer a breakpoint */
call_buildin(display(T1), Env, Env, NQ, NQ, success):-
     copy_term(T1, T2, Env), display(T2).

comparing(?N1, ?N2, Op) :-
     integer(N1), integer(N2), !,
     (N1 > N2 -> Op = '>'
     ;(N1 < N2 -> Op = '<'
     ;Op = '=' ) ).
comparing(?N1, _, <) :- % Only N1 is a variable, must be smaller
     integer(N1), !.
comparing(_, ?N2, >) :-
     integer(N2), !.
comparing(A1, A2, Op) :-
     atomic(A1), !, 
     (atomic(A2) -> 
	compare(Op, A1, A2)
     ; /* A2 is not an atom or number, A1 must be smaller */
      Op = '<'
     ).
comparing(_, N2, >) :-
     atomic(N2), !. /* Only N2  is atomic */
comparing(T1, T2, Op) :-  /* we've got compound terms */
     functor(T1,F1,N1),
     functor(T2,F2, N2), 
     (N1 > N2 -> Op = '>'
     ;(N2 > N1 -> Op = '<'   % else same arity
     ;(F1 == F2 -> /* same functor, same arity */
	compare_body(1, N1, T1, T2, Op)
     ;compare(Op, F1, F2) /* just compare the functor */
      ))).

compare_body(N, N, T1, T2, Op) :-
     !, arg(N, T1, SubT1),
     arg(N, T2, SubT2),
     comparing(SubT1, SubT2, Op).
compare_body(N, Max, T1, T2, Op) :-
     arg(N, T1, SubT1),
     arg(N, T2, SubT2),
     comparing(SubT1, SubT2, Op1),
     (Op1 \== '=' -> Op1 = Op   /* only carry on if subterms are equal */
     ;(N1 is N + 1, compare_body(N1, Max, T1, T2, Op))
     ).

check_second_arg([Head|Tail], Head, Tail) :-
     (number(Head) -> Tail == [] ;true).

convert_vars(V, NQ, NQ1) :-
     var(V), !,
     NQ1 is NQ + 1,
     V = ?(NQ1).
convert_vars(A, NQ, NQ) :- atomic(A), !.
convert_vars(S, NQ, NQ1) :-	% S is a structure
     convert_vars1(S, 1, NQ, NQ1).

convert_vars1(S, N, NQ, NQ1):-
     arg(N,S,SubTerm), !,
     convert_vars(SubTerm, NQ, NQ2),
     N1 is N + 1,
     convert_vars1(S, N1, NQ2, NQ1).
convert_vars1(_,_,NQ,NQ).

deal_with_univ(Te1, Le1, Env, Env1, Condition) :-
	( check_second_arg(Le1, Head, Tail) ->
	/* Make sure second argument is correct.... */
		(functor(Te1,Head1,_), unify(Head1, Head, Env, Env2) ->
			/* need to unify each argument.... */
			check_argument(Tail, Te1, 1, Env2, Env3, Condition),
			(Condition = success -> Env3 = Env1 
					; Env = Env1 /* use Env before... */
			)
		    ;  Condition = failure, Env = Env1
		)
	     ;  (write('Prolog engine error: Incorrect second argument for =../2'), nl, nl,
		Env = Env1, Condition = failure
		)
	).

create_univ_tail(Te1, N, [Arg|Tail]) :-
	arg(N, Te1, Arg), !,
	N1 is N + 1,
	create_univ_tail(Te1, N1, Tail).
create_univ_tail(_,_, []).
 
check_argument([], _, _, Env, Env, success).
check_argument(?(A), Te1, N, Env, Env1, success):- 
	create_univ_tail(Te1, N, Tail),
	unify(?(A), Tail, Env, Env1).
check_argument([Arg|Tail], Te1, N, Env, Env1, Condition) :-
	((arg(N, Te1, Arg1), unify(Arg, Arg1, Env, Env2) ) -> 
		N1 is N + 1, check_argument(Tail, Te1, N1, Env2, Env1, Condition)
	     ;  Condition = failure
	).

number_vars(T, ?(_), N, Nu, Env, Env1):-
/* structure is a variable, unify it with $VAR(I) */
      !, Nu is N + 1, unify(T, '$VAR'(N), Env, Env1).
number_vars(T, T1, N, Nu, Env, Env1):-
/* T is the simulator variable associated with T1, the structure */
      functor(T1,_,N1), /* N1 is the arity of T1 */
      number_vars(0, N1, T, T1, N, Nu, Env, Env1).

number_vars(Max,Max,_,_,N,N,Env,Env):- !. /* finish numbering structure */
number_vars(I, Max, T, T1, N, Nu, Env, Env1):-
     I1 is I + 1, /* number (if needed) the I'th + 1 argument for structure T1 */
     arg(I1,T1,A), /* get the I'th + 1 argument */
     copy_term(A, A1, Env),
     number_vars(A, A1, N, Nu1, Env, Env2),
     /* recursively number sub-terms */
     number_vars(I1, Max, T, T1, Nu1, Nu, Env2, Env1).
    /* go for next term in T */

fill_in(0,_,_):- !.
fill_in(N, St, NQ):-
    arg(N, St, X), N1 is NQ + N,
    X = ?(N1), N2 is N - 1, /* rename the variables */
    fill_in(N2, St, NQ).

do_functor(T, ?(_I1), ?(_I2), T2, T3, Env, Env1):-
    !, functor(T, F, N), /* get F and N */
    unify(T2, F, Env, Env2),
    unify(T3, N, Env2, Env1).
do_functor(T, ?(_I1), N, T2,_, Env, Env1):-
/* N is not a variable */
   !, functor(T, F, N), /* get F */
   unify(T2, F, Env, Env1).
do_functor(T, F, ?(_I2),_, T3, Env, Env1):-
/* N is a variable */
   !, functor(T, F, N), /* get N */
   unify(T3, N, Env, Env1).
do_functor(T, F, N, _, _, Env, Env) :-   
/* everything is non-variable */
   functor(T, F, N).

/* evaluate evaluates an arithematic expression */
evaluate(T1 + T2, T3):- !,
    evaluate(T1, N1), 
    evaluate(T2, N2), 
    T3 is N1 + N2.
evaluate(T1 - T2, T3):- !,
    evaluate(T1, N1), 
    evaluate(T2, N2), 
    T3 is N1 - N2.
evaluate(T1 * T2, T3):- !,
    evaluate(T1, N1), 
    evaluate(T2, N2), 
    T3 is N1 * N2.
evaluate(T1 / T2, T3):- !,
    evaluate(T1, N1), 
    evaluate(T2, N2), 
    ( (N2 = 0, !, 
         write('Prolog engine error- division by zero: answer set to zero'),
         nl, T3 is 0
      )
      ;(T3 is N1 / N2)
    ).
evaluate(T1 // T2, T3):- !,
    evaluate(T1, N1), 
    evaluate(T2, N2), 
    ( (N2 = 0, !, 
         write('Prolog engine error- division by zero: answer set to zero'),
         nl, T3 is 0
      )
      ;(T3 is N1 // N2)
    ).
evaluate(T1 mod T2, T3):- !,
    evaluate(T1, N1), 
    evaluate(T2, N2), 
    ( (N2 = 0, !, 
         write('Prolog engine error- division by zero: answer set to zero'),
         nl, T3 is 0
      )
      ;(T3 is N1 mod N2)
    ).
evaluate(integer(X), X1) :- !,
    X1 is integer(X).
evaluate(float(X), X1) :- !,
    X1 is float(X).
evaluate(T1/\T2, T3) :- !,
    evaluate(T1, N1),
    evaluate(T2, N2),
    T3 is N1/\N2.
evaluate(T1\/T2, T3) :- !,
    evaluate(T1, N1),
    evaluate(T2, N2),
    T3 is N1\/N2.
evaluate(T1<<T2, T3) :- !,
    evaluate(T1, N1),
    evaluate(T2, N2),
    T3 is N1<<N2.
evaluate(T1>>T2, T3) :- !,
    evaluate(T1, N1),
    evaluate(T2, N2),
    T3 is N1>>N2.
evaluate(\(T1), T2) :- !,
    evaluate(T1, N1),
    T2 is \(N1).
evaluate([X], X) :- !, number(X).
evaluate(T, T):- number(T).


/* copy_term dereferences a term and all its variables and copies its contents to its 2'nd argument */

copy_term(T1, T3, Env):- 
    dereference(T1, T2, Env), 
    copy_term0(T2, T3, Env).
copy_term0(?(N), ?(N), _):- !.
copy_term0(T, T, _):- atomic(T), !.
copy_term0(T1, T2, Env):-
    functor(T1, F, N), functor(T2, F, N), copy_terms(N, T1, T2, Env).
copy_terms(0,_,_,_):- !.
copy_terms(N, T1, T2, Env):-
    arg(N, T1, X1), arg(N, T2, X2), copy_term(X1, X2, Env),
    N1 is N - 1, copy_terms(N1, T1, T2, Env).


/* finalise checks if a node exists, if it does, then add info to the data-up
   position, otherwise create a tip node
*/
finalise(Node, Data) :-
     var(Node), !,  % If node is uninstantiated, we've hit a tip
     Node = branch(_,_,Data,*,tip).
finalise(Node, Data) :-
     Node = branch(_,_,_,Data,Ex),  % Put info. in data-up position and fill extra
     fill(Ex).


/* update_parcon updates the Parcon variable before a new unification */
update_parcon(normal, normal,_). /* if it is normal to start off with, then no problem */
update_parcon(orunder(Gen), orunder(Gen), Gen1) :- Gen1 > Gen, !.
/* ParCon is propagated as long as the clause's is of a younger generation */
update_parcon(orunder(_), normal,_).

 
/* reset_generation resets the Generation (and Regions) at the end of a clause's body */
reset_generation([],_,G,G,M,M,empty):- !. /* at end of query */
reset_generation([##|R], R1, G, G1, [_M|Ms], Ms1, State):- 
     !, reset_generation(R,R1, G, G2, Ms, Ms1, State), 
     G1 is G2 - 1.
/* ## indicates one more level has been entered, thus remove it. R1 is
   the new Rest with all '##' (level markers) removed
 */
reset_generation(L, L, G, G, M, M, not_empty). /* exhausted levels, return */

% used with ignore 
reset_generation([],_,G,G,empty):- !. /* at end of query */
reset_generation([##|R], R1, G, G1, State):- reset_generation(R,R1,G,G2,State), !, G1 is G2 - 1.
/* ## indicates one more level has been entered, thus remove it. R1 is
   the new Rest with all '##' (level markers) removed
 */
reset_generation(L, L, G, G, not_empty). /* exhausted levels, return */

/* set_condition sets the condition to be returned to the parent node of a or-parallel node */

set_condition(G, cut(G1), cut(G2), Backtrack_Con):- /* use smaller generation */
    !, ( (G2 < G1, !, filter(G, G2, Backtrack_Con) )
                  ;filter(G, G1, Backtrack_Con)
    ).
set_condition(G, cut(G1),_, Backtrack_Con):- !, filter(G, G1, Backtrack_Con).
set_condition(G,_, cut(G1), Backtrack_Con) :- !, filter(G, G1, Backtrack_Con). 
/* if the branch, or any on it's right have beened cuted- filter the cut */
set_condition(_,_,_, normal).


/* filter is used to filter a 'cut' condition- if cut occurs in a brother predicate
   (i.e. the cut and the current predicate are in same generation), then pass cut up
*/
filter(Generation, Generation, cut(Generation)):- !.
filter(Gen,Cut_Gen, cut(Cut_Gen)):- Gen > Cut_Gen, !. /* if 'cut' is in an older gen. */
filter(_,_, normal). /* reached its parent, so reset cut */


/* match attemps to unify Goal (6th argument) with the alternatives in Procedure (1st
   argument), returning the new Environement (7th arg.) and success/failure (10th arg.)
*/

match([],[],[], NQ, NQ,_, Env, Env, failure, Stat, Stat).
/* all alternatives exhausted */

match([NC-Clause|Clauses], Body, Clauses1, NQ, NQ1, Goal, Env, Env1, Condition,
      stat(Successes, Failures), stat(Successes1, Failures) ):-
    rename_vars(Clause, NQ, [Head|Body1]), 
    ( (unify(Goal, Head, Env, Env2), !, 
          append(Body1,[##], Body), /* add in a new level */
          Clauses1 = Clauses, Condition = success,
          NQ1 is NQ + NC, Env1 = Env2,
          Successes1 is Successes + 1
      )
        ;(match(Clauses, Body, Clauses1, NQ, NQ1, Goal, Env, Env1, Condition, 
                stat(Successes, Failures), stat(Successes1, Failures))
          /* try other alternatives if first fails */
         )
    ).


/* rename_vars renames the variable from the form ?I to ?(I1) for later
   to avoid duplication of variable names
*/

rename_vars(?I, NQ, ?(I1)):-
     !, I1 is I + NQ.
    /* rename variables from I to I1 to avoid duplication */
rename_vars([X|L], NQ, [X1|L1]) :-
    !, rename_vars(X, NQ, X1), rename_vars(L, NQ, L1).
rename_vars(T,_,T):- atomic(T), !.
rename_vars(T, NQ, T1):- /* T is a clause here */
    functor(T, F, N), functor(T1, F, N), rename_vars(N, T, NQ, T1).
    /* rename each argument of T in turn */


rename_vars(0,_,_,_):- !.
rename_vars(N, T, NQ, T1):-
    arg(N, T, X), arg(N, T1, X1), rename_vars(X, NQ, X1),
    /* rename the N'th arg. of T to the N'th arg. of T1 */
    N1 is N-1, rename_vars(N1, T, NQ, T1).


/* unify attemps to unify a goal (1'st arg.) to an alternative (2'nd arg.) in 
   the database. The last arg. indicates if the attempt is successful or not
*/

unify(?(I), ?(I), Env, Env):- !.
unify(?(I1), ?(I2), Env, Env1):- !, 
/* two different variables */
    ( (I1 < I2, !, bind(?(I2), ?(I1), Env, Env1))
                 ;(bind(?(I1), ?(I2), Env, Env1))
    ).
    /* binds the later variable to the earlier one */
unify(?(I), T, Env, Env1):-
    !, bind(?(I), T, Env, Env1).
unify(T, ?(I), Env, Env1):- 
    !, bind(?(I), T, Env, Env1).
/* bind the non-var term to the variable */
unify(T1, T2, Env, Env):- atomic(T1), T1 = T2, !.
unify(T1, T2, Env, Env1):- 
    functor(T1, F, N), functor(T2, F, N),
    unify(0, N, T1, T2, Env, Env1).


unify(N,N,_,_,Env,Env):- !.
unify(I,N,T1,T2,Env0,Env):-
    I < N, I1 is I + 1,
    arg(I1, T1, X1), arg(I1, T2, X2),
    dereference(X1, Y1, Env0),
    dereference(X2, Y2, Env0),
    unify(Y1, Y2, Env0, Env1), 
    unify(I1, N, T1, T2, Env1, Env).


/* dereference gets the 'value' of a variable by look-up of Array and
   dereferencing through the reference chain
*/

dereference(?(I), Y, env(Size, Array)):-
    I < 1<<Size, 
    N is Size-2, Subindex is I>>N /\ 3, 
    array_item(Subindex, N, I, Array, X), !,
    dereference(X, Y, env(Size, Array)).
dereference(X,X,_).

/* bind binds two terms together */

bind(?(I), X, env(Size, Array), env(Size1, Array1)):-
    enlarge_array(I, Size, Array, Size1, Array0), !,
    update_array_item(Size1, I, Array0, X, Array1). /* put in value */

enlarge_array(I, Size, Array, Size, Array):- I < 1<<Size, !.
/* variable-cell has been added to Array, no need to expand */
enlarge_array(I, Size0, Array0, Size, Array):-
    Size1 is Size0 + 2,
    Array1 = $(Array0, $,$, $), !,
    enlarge_array(I, Size1, Array1, Size, Array).


array_item(0, 0, _Index, $(Item,_,_,_), Item):- !, not_undef(Item).
array_item(0, N, Index, $(Array,_,_,_), Item):-
    N1 is N - 2,
    Subindex is Index >> N1 /\ 3,
    array_item(Subindex, N1, Index, Array, Item).
array_item(1, 0, _Index, $(_,Item,_,_), Item):- !, not_undef(Item).
array_item(1, N, Index, $(_, Array,_,_), Item):-
    N1 is N - 2,
    Subindex is Index >> N1 /\ 3,
    array_item(Subindex, N1, Index, Array, Item).
array_item(2, 0, _Index, $(_,_,Item,_), Item):- !, not_undef(Item).
array_item(2, N, Index, $(_,_,Array,_), Item):-
    N1 is N - 2,
    Subindex is Index >> N1 /\ 3,
    array_item(Subindex, N1, Index, Array, Item).    
array_item(3, 0, _Index, $(_,_,_,Item), Item):- !, not_undef(Item).
array_item(3, N, Index, $(_,_,_,Array), Item):- 
    N1 is N - 2,
    Subindex is Index >> N1 /\ 3,
    array_item(Subindex, N1, Index, Array, Item).


not_undef($):- !, fail. /* $ is the symbol used for undefined in array */
not_undef(_).


update_array_item(0, _Index, _Item, NewItem, NewItem):- !.
update_array_item(N, Index, Array, NewItem, NewArray):-
    N1 is N - 2,
    Subindex is Index >> N1 /\ 3,
    update_subarray(Subindex, Array, Array1, NewArray1, NewArray),
    update_array_item(N1, Index, Array1, NewItem, NewArray1).


update_subarray(I, '$', X, X1, Array):- !,
    update_subarray(I, $($,$,$,$), X, X1, Array).
update_subarray(0, $(W,X,Y,Z), W, W1, $(W1,X,Y,Z)).
update_subarray(1, $(W,X,Y,Z), X, X1, $(W,X1,Y,Z)).
update_subarray(2, $(W,X,Y,Z), Y, Y1, $(W,X,Y1,Z)).
update_subarray(3, $(W,X,Y,Z), Z, Z1, $(W,X,Y,Z1)).


append([], L, L).
append([X|L1],L2,[X|L3]):- append(L1,L2,L3).

/* do_tests performs the CGE tests */

do_tests(call(Test), S, S1, Env, NQ, Type, Condition) :-
	do_tests(Test, S, S1, Env, NQ, Type, Condition).

do_tests( (Test1 & Test2), S, S1, Env, NQ, Type, Condition) :-
% Conjunction of tests
        !, do_tests(Test1, S, S2, Env, NQ, Type1, Condition1),
        and(Condition1, Test2, S2, S1, Env, NQ, Type1, Type, Condition). % 'Smart' and
do_tests( (Test1 , Test2), S, S1, Env, NQ, Type, Condition) :-
% Conjunction of tests, compatability
        !, do_tests(Test1, S, S2, Env, NQ, Type1, Condition1),
        and(Condition1, Test2, S2, S1, Env, NQ, Type1, Type, Condition). % 'Smart' and
do_tests( (Test1 ; Test2), S, S1, Env, NQ, Type, Condition) :-
% Disjunction of tests
        !, do_tests(Test1, S, S2, Env, NQ, Type1, Condition1),
        or(Condition1, Test2, S2, S1, Env, NQ, Type1, Type, Condition). % 'Smart' or
do_tests( (Test1 | Test2), S, S1, Env, NQ, Type, Condition) :-
% Disjunction of tests
        !, do_tests(Test1, S, S2, Env, NQ, Type1, Condition1),
        or(Condition1, Test2, S2, S1, Env, NQ, Type1, Type, Condition). % 'Smart' or
do_tests(Test, S, S1, Env, NQ, Type, Condition) :-
% Got to an individual test
        perform_test(Test, S, S1, Env, NQ, Type, Condition).

/* or is a 'smart' or used by do_tests: only do second test if previous
   test returned failure
*/

or(success,_,C,C,_,_,T,T,success). % No need to do anything
or(failure, Test, C, C1, Env, NQ, Type1, Type, Condition) :-
% Previous test failed, need to try Test
        do_tests(Test, C, C1, Env, NQ, Type2, Condition),
	modify_type(Type1, Type2, Type). 

/* and is a 'smart' and used by do_tests: only do second test if
   previous test returned success
*/

and(failure,_,C,C,_,_,T,T,failure).
and(success,Test, C, C1, Env, NQ, Type1, Type, Condition) :-
        do_tests(Test, C, C1, Env, NQ, Type2, Condition),
	modify_type(Type1, Type2, Type).

/* modify types modifies the type of the test condition */

modify_type(complex, _, complex) :- !.
modify_type(_, complex, complex) :- !.
modify_type(fail,_, fail) :- !.
modify_type(_, fail, fail) :- !.
modify_type(unconditional, unconditional, unconditional) :- !.
modify_type(unconditional, Type, Type) :- !.
modify_type(ground, ground, mground) :- !.
modify_type(ground, mground, mground) :- !.
modify_type(mground, ground, mground) :- !.
modify_type(indep, indep, mindep) :- !.
modify_type(indep, mindep, mindep) :- !.
modify_type(mindep, indep, mindep):- !.
modify_type(Type, unconditional, Type) :- !.
modify_type(_,_,complex).


perform_test(true,C,C,_,_,unconditional,success).  % assume true does not cost. Optimised by compiler
perform_test(false,C,C,_,_,fail,failure).  % assume false does not cost. Optimised by compiler
perform_test(ground(VarList), C0, C, Env, NQ, ground, Condition) :-
	C1 is C0 + 5, % Cost of each individual test
        ground(VarList, C1, C, Env, NQ, Condition).
perform_test(indep(VarList), C0, C, Env, NQ, indep, Condition) :-
	C1 is C0 + 5,
        indep(VarList, C1, C, Env, NQ, Condition).

/* update_cge_stats updates the statistics for CGE tests */

update_cge_stats(unconditional, _, _, cge_stats(Un,Gr,MGr,In,MIn,Co), 
    cge_stats(Un1,Gr,MGr,In,MIn,Co)) :-
	Un1 is Un + 1.
update_cge_stats(ground, Condition, Cost, cge_stats(Un,Gr,MGr,In,MIn,Co),
    cge_stats(Un,Gr1,MGr,In,MIn,Co)) :-
	update_cge_stats1(Condition, Cost, Gr, Gr1).
update_cge_stats(mground, Condition, Cost, cge_stats(Un,Gr,MGr,In,MIn,Co),
    cge_stats(Un,Gr,MGr1,In,MIn,Co)) :-
	update_cge_stats1(Condition, Cost, MGr, MGr1).
update_cge_stats(indep, Condition, Cost, cge_stats(Un,Gr,MGr,In,MIn,Co),
    cge_stats(Un,Gr,MGr,In1,MIn,Co)) :-
	update_cge_stats1(Condition, Cost, In, In1).
update_cge_stats(mindep, Condition, Cost, cge_stats(Un,Gr,MGr,In,MIn,Co),
    cge_stats(Un,Gr,MGr,In,MIn1,Co)) :-
	update_cge_stats1(Condition, Cost, MIn, MIn1).
update_cge_stats(complex, Condition, Cost, cge_stats(Un,Gr,MGr,In,MIn,Co),
    cge_stats(Un,Gr,MGr,In,MIn,Co1)) :-
	update_cge_stats1(Condition, Cost, Co, Co1).
update_cge_stats(fail,_,_,S,S).

update_cge_stats1(success, Cost, s(NSu,CSu,NFa,CFa), s(NSu1,CSu1,NFa,CFa)) :-
	NSu1 is NSu + 1,
	CSu1 is CSu + Cost.
update_cge_stats1(failure, Cost, s(NSu,CSu,NFa,CFa), s(NSu,CSu,NFa1,CFa1)) :-
	NFa1 is NFa + 1,
	CFa1 is CFa + Cost.
/* add_cge_count increments NSu if tests succeeds, increments NFa otherwise */

add_cge_count(success, NSu, NFa, NSu1, NFa) :-  NSu1 is NSu + 1.
add_cge_count(failure, NSu, NFa, NSu, NFa1) :-  NFa1 is NFa + 1.


/* write_cge_stats actually outputs the CGE statistics */

write_cge_stats(Type, s(NSu,CSu,NFa,CFa)) :-
	(NSu =\= 0 ->
	  write('Total number of successful '), write(Type), write(' CGE tests and average cost: '),
	  Av_CSu is CSu/15/NSu,  % 15 is conversion fact to resolutions
	  write(NSu), write('   '), write(Av_CSu), nl
	; true
	),
	(NFa =\= 0 ->
	  write('Total number of failed '), write(Type), write(' CGE tests and average cost: '),
	  Av_CFa is CFa/15/NFa,  % 15 is conversion fact to resolutions
	  write(NFa), write('   '), write(Av_CFa), nl
	; true
	).

flatten((P,Q),L0,L) :- !,
   flatten(P,L0,L1),
   flatten(Q,L1,L).
flatten(P,[P|L],L).
/************************************************************************
 *                                                                      *
 *                      AND-OR STATIC SIMULATOR                         *
 *                      =======================                         *
 *                                                                      *
 *                       MINIMUM BACKTRACKING                           *
 *                             VERSION                                  *
 *                        (NO OR UNDER AND)                             *
 *                                                                      *
 *                 Kish Shen 1986, 1987, 1988, 1989                     *
 *                       Last edit: 15 Apr 89                           *
 *                                                                      *
 ************************************************************************/
 
do(Query, NQ, Tree, NBase) :-
   rename_vars(Query, 0, Query1),
   /* rename the variables in query from the form ?I to ?(I1) */
   ( (procedure_for(Query1, Goal, Rest, Procedure, Type, normal, ParCon, 0), 
   /* Picks up a procedure from the test database corresponding to the
      first predicate of Query1 in name, and indicate if or-parallel
      The second last term specifies if we're at a or-under condition when the procedure
      is to be picked. Last term is the condition after.
   */        
       !, 
       execute(Type, [normal], [normal], Procedure, 0, _Backtrack_Con, 0, _,and_env([],[],_,_),
            pack(Local_Branch, stat(0,0),stat(0,0),Last,static(0,0,0,0,0,cge_stats(0,
	    s(0,0,0,0),s(0,0,0,0),s(0,0,0,0),s(0,0,0,0),s(0,0,0,0))),nodes(Node,Nodes)), 
            pack(NQ,Goal,Rest,1,0,Total_Branches,env(0,$),Stat,Static,ParCon)),
       ( (nonvar(Node), !, /* Node is nonvar ==> meet orpar nodes */
             gen_data(Last, Stat, Data_up),
             (finalise(Node,Data_up) -> /* slot in Data_up */
		true ;Data_up= stat(0,0) /* can be just one or-node */
	     ),
             ( (Type = orpar, !, 
                   append(Nodes, [Node], Nodes1),
                   Tree = branch(@,_,stat(0,0),stat(0,0),
			node(or,*,1,Local_Branch,Nodes1,0,*))
                   /* no Data_down (2'nd arg.), top of tree */
               )
                  ;Tree = branch(@,_,stat(0,0),stat(0,0),
			node(or,*,1,1,[Node],0,*))
                  /* if the root node is a normal node, treat as single parallel or-node */
             ),
             write_stat(-1, Total_Branches, Stat, Static, NBase)
         )
           ;(gen_data(stat(0,0), Stat, Data_up),
             /* no or-parallel branches: all variable references must be private,
                therefore 3'rd arg is uninstantiated.
             */
             write_stat(-1, Total_Branches, Stat, Static, NBase),
	     Tree = branch(@,*,Data_up,*,tip) 
            )
       ) 
   )
   ;write(failure),nl, 
    Tree = branch(@,*,stat(0,1),*,tip) /* could not find predicate */ 
  ).



/* write_stat prints out the general satistics on this try */
write_stat(Start_Br, Total_Branches, stat(Success,Failure), static(ISu,IFa,
        NSu_Con,NFa_Con,Cost, cge_stats(Un,Gr,MGr,In,MIn,Co)), NBase):-
   nl, write('***********************************************************'),
   nl,
   Br is Total_Branches - Start_Br,
   write('Total number of main branches: '),write(Br),nl,
   write('Total number of successful resolutions: '),write(Success),nl,
   write('Total number of failed resolutions: '),write(Failure),nl, nl,
   write('Total number of parallel CGE: '),write(NSu_Con),nl,
   write('Total number of sequential CGE: '),write(NFa_Con),nl,
   write('Total number of resolutions in conditional tests: '),write(Cost),nl,nl,
   write('Total number of unconditional CGE: '),write(Un),nl,
   write_cge_stats(ground, Gr),
   write_cge_stats('multiple ground', MGr),
   write_cge_stats(independent, In),
   write_cge_stats('multiple independent', MIn),
   write_cge_stats(complex, Co), nl,
   Su is Success - Cost, 
   write('Total number of successful user resolutions: '),write(Su),nl,
   write('Total number of failed user resolutions: '),write(Failure),nl,
   write('Total number of successful ignored resolutions: '),write(ISu),nl,
   write('Total number of failed ignored resolutions: '),write(IFa), nl,
   NBase is Su + Failure + ISu + IFa. 
   % NBase is the number of resolutions performed by a normal sequential Prolog


/* next_execute is used by execute on encountering a CGE and its tests, the
   decision on what to do will depend on if the tests were successful or not.
*/

next_execute(success, Modes, Regions, Branch, Backtrack_Con, NodeNo, NodeNo2, and_env(And_Gens,
	     And_nodes,Pass_first,Join_Info), pack(1,S1,Last,S2,St1,Node), 
	     pack(NQ,_Goal,[_|Rest],Depth,Generation,Branch1,Env,S2,St2,ParCon)) :-
% Tests succeeded, form a CGE
    And_node = node(and,*,Depth,Next_Node,Branch_List,NodeNo,_), % Create and-node
    Generation1 is Generation + 1, % Keep grow_branch happy
    NodeNo1 is NodeNo + 1,
    nextbranch(and_first, [and_first1|Modes], [and|Regions], Generation1, Rest, NodeNo1, NodeNo2,
	       and_env([Generation|And_Gens],[[And_node,Branch_List]|And_nodes],
               [Pass_first1|Pass_first],Join_Info), pack(pack(NQ,Branch,Depth,Branch1,Env,
               Backtrack_Con,S1,S2,S1,Old_Current,St1,St2,Next_Node), ParCon)),
    cap(Branch_List),
    filter_and(Generation, Pass_first1), 
    gen_data(Last,S1,Data_down),
    gen_data(Old_Current,S2,Data_up),
    Node = branch(_,_,Data_down,_,And_node),
    finalise(Next_Node, Data_up).
next_execute(failure, Modes, Regions, Branch, Backtrack_Con, NodeNo, NodeNo1, 
	     And_Env, pack(1,S1,Last,Current,St1,Node), pack(NQ,_Goal,[_|Rest],
	     Depth,Generation,Branch1,Env,S2,St2,ParCon)) :-
    Generation1 is Generation + 1,
    % Need a fail marker to properly mark position of failed and_begin..end
    nextbranch(##, Modes, [normal,fail|Regions], Generation1, Rest, NodeNo, NodeNo1, And_Env, pack(pack(NQ,
               Branch,Depth,Branch1,Env,Backtrack_Con,S1,S2,Last,Current,St1,St2,Node),ParCon)).

/* new_and_mode sets what the and_mode should be after an and_end -- if the first
   mode is and_first or and_sub, we are still in a CGE, and must set mode to 
   and_sub
*/

new_and_mode(and_first, [and_first|Modes],[and_sub|Modes],_,[Pass_Gen|_]) :-
% Since the mode is and_first, must at least have one element in Pass_first (Pass_Gen)
        nonvar(Pass_Gen), !. % Pass_Gen has been initialise, so pass something
new_and_mode(and_first, [and_first|Modes],[and_first|Modes],_,[Pass_Gen|_]) :-
        var(Pass_Gen). % Pass_Gen is still uninstantiated
new_and_mode(and_sub, [and_sub|Modes], [and_sub|Modes],[And_Gen|_],[And_Gen|_]).
new_and_mode(normal, [normal], [normal],_,_).


/* check_and_end_region checks to make sure thast the region at and_end is
   and or ifail (i.e. ignored and_begins)
*/

check_and_end_region(and).
check_and_end_region(ifail). % ignore and_begin..and_end


get_first_mode([First|_], First).

 
/* execute is used to drive the resolution and the building of the shape-tree
*/

execute(and_endii, Modes, [Region|Regions], and_end, Branch, Backtrack_Con, 
	NodeNo, NodeNo1, And_Env, pack(1,S1,Last,Current,St1,_), pack(NQ,_,
	Rest,Depth,Generation,Branch1,Env,S2,St2,ParCon)) :-
% We are enbedded in more than one ignored CGE, so pop the last one only
    Generation1 is Generation + 1,
    check_and_end_region(Region), !,
    nextbranch(##, [ignore|Modes], Regions, Generation1, Rest, NodeNo, NodeNo1,
	       And_Env, pack(pack(NQ,Branch,Depth,Branch1,Env,Backtrack_Con,S1,
	       S2,Last,Current,St1,St2,_),ParCon)).
execute(and_endi, Modes, [and|Regions], and_end, Branch, Backtrack_Con, NodeNo, NodeNo1, and_env([And_Gen|
        And_Gens],[_|And_Nodes],[And_Gen|Pass_first],join(Old,New)), pack(1,S1,_,
        S2,St1,_), pack(NQ,_,Rest,Depth,Generation,Branch1,Env,S2,St2,ParCon)) :-
% Only one ignore left, so pop it and construct a branch
    !, Generation1 is Generation + 1,
    check_gen(Generation, And_Gen),
    get_first_mode(Modes, First),
    new_and_mode(First, Modes, Modes1, And_Gens, Pass_first), % Set mode to either and_sub or normal 
    Branch2 is Branch + 1, % Consider this a new branch
    nextbranch(##, Modes1, [normal|Regions], Generation1, Rest, NodeNo, NodeNo1, 
	  and_env(And_Gens,And_Nodes,Pass_first,_), pack(pack(NQ,Branch2,Depth,
	  Branch1,Env,Backtrack_Con,S1,S2,S1,Old_Current,St1,St2,Node),ParCon)), 
    gen_data(Old_Current, S2, Data),
    finalise(Node, Data),
    Old = [Node|New]. % Add it to the join's branch-list
execute(and_endi, Modes, [fail|Regions], and_end, Branch, Backtrack_Con, NodeNo,
	NodeNo1, And_Env, pack(1,S1,Last,Current,St1,_), pack(NQ,_,[_|Rest],
	Depth,Generation,Branch1,Env,S2,St2,ParCon)) :-
% Only one ignore left, but we've hit a failed and_begin, so continue with ignore
% Can assume Rest contains test (which is discarded as this is not first time
    !, Generation1 is Generation + 1,
    nextbranch(##, [ignore|Modes], Regions, Generation1, Rest, NodeNo, NodeNo1,
	  And_Env, pack(pack(NQ,Branch,Depth,Branch1,Env,Backtrack_Con,S1,
          S2,Last,Current,St1,St2,_Node),ParCon)). 
execute(and_begini, Modes, Regions, and_begin, Branch, Backtrack_Con, NodeNo,
	NodeNo1, And_Env, pack(1,S1,Last,Current,St1,_), pack(NQ,_,Rest,
	Depth,Generation,Branch1,Env,S2,St2,ParCon)) :-
% We meet an and_begin while in ignore, add another layer of ignore
    !, Generation1 is Generation + 1,
    nextbranch(##, [ignore, ignore|Modes], [ifail|Regions], Generation1, Rest,
	NodeNo, NodeNo1, And_Env, pack(pack(NQ,
        Branch,Depth,Branch1,Env,Backtrack_Con,S1,S2,Last,Current,St1,St2,_),ParCon)).
execute(ignore(Type), Modes, Regions, Procedure, Branch, Backtrack_Con, 
	NodeNo, NodeNo1, And_Env, Package1, Package2) :-
/* If we are in ignore mode, call special execute */
    !, execute(ignore, Type, [ignore|Modes], Regions, Procedure, Branch, Backtrack_Con,
            NodeNo, NodeNo1, And_Env, Package1, Package2).
execute(and_begin, Modes, Regions, and_begin, Branch, Backtrack_Con, NodeNo,
	NodeNo1, And_Env, pack(1,S,Last,Current,St1,nodes(Node,_)), Package) :-
% Meet the start of a CGE
    !, Package = pack(NQ,_,[Test_Con|_],_,_,_,Env,_,_,_),
    /* Test_Con are the conditions for the CGE, all in one goal */
    (do_tests(Test_Con, 0, C, Env, NQ, TType, Condition) -> 
	% See if test succeeds
	true
     ;	write(user, 'Prolog engine error: error in CGE tests'), 
	nl(user), nl(user),
	TType = unconditional, C is 0, Condition = failure
    ), 
    add_static(C, S, S1, St1, St2, TType, Condition),
    next_execute(Condition, Modes, Regions, Branch, Backtrack_Con, NodeNo,
		 NodeNo1, And_Env, pack(1,S1,Last,Current,St2,Node), Package).
execute(and_end, [Mode|Modes], [and|Regions], and_end, Branch, Backtrack_Con, 
	NodeNo, NodeNo2, and_env([And_Gen|And_Gens],[[_,Branch_List]|
	And_Nodes],[And_Gen|Pass_first],_), pack(1,S1,Last,S2,St1,nodes(Join,_)),
	pack(NQ,_Goal,Rest,Depth,Generation,Branch1,Env,S2,St2,ParCon)) :-
/* Meet and_end with either and_first or and_sub; cap branch-list of last
   and-node and drop it, Pass And_Gen up with Pass_first, create join cell
   Last node of branch list is the Join node
*/
    !, check_and_end_mode(Mode,Join,Branch_List), % Check that the mode is correct
    Generation1 is Generation + 1,
    check_gen(And_Gen, Generation), % Check that the and-generation is correct
    Branch2 is Branch + 1,
    get_first_mode(Modes, First),
    new_and_mode(First, Modes, Modes1, And_Gens, Pass_first),
    NodeNo1 is NodeNo + 1,
    nextbranch(##, Modes1, [normal|Regions], Generation1, Rest, NodeNo1, NodeNo2,
	and_env(And_Gens,And_Nodes,Pass_first,_), pack(pack(NQ,Branch2,Depth,
	Branch1,Env,Backtrack_Con,S1,S2,S1,Old_Current,St1,St2,Node),ParCon)),
    gen_data(Last, S1, Data_down), % Generate data for join node
    join_type(Mode, Join_Type), % If Mode is and_first, Type is join1, else join3 if and_sub
    Join = branch(_,_,Data_down,_,node(Join_Type,*,Depth,*,Node,NodeNo,_)), % Create Join
    gen_data(Old_Current, S2, Data), % Up data for node below
    finalise(Node, Data).
execute(and_end, Modes, [fail|Regions],_, Branch, Backtrack_Con, NodeNo,
	NodeNo1, And_Env, pack(1,S,Last,Current,St1,nodes(Node,[])), pack(NQ,
	_Goal,Rest,Depth,Generation,Branch1,Env,S1,St2,ParCon)) :-
/* We have and_end in fail mode. Assume that we hit an unsucessful CGE
*/
    !, Generation1 is Generation + 1,
    nextbranch(##, Modes, [normal|Regions], Generation1, Rest, NodeNo, NodeNo1,
	And_Env, pack(pack(NQ,Branch,Depth,Branch1,Env,Backtrack_Con,S,S1,Last,
	Current,St1,St2,Node),ParCon)).    
execute(buildin, Modes, Regions, buildin, Branch, Backtrack_Con, NodeNo, 
	NodeNo1, And_Env, pack(1,stat(S,F),Last,Current,St1,nodes(Node,[])), 
	pack(NQ,Goal,Rest,Depth,Generation,Branch1,Env0,Stat,St2,ParCon)) :-
/* deal with buidin predicates */
    !, Depth1 is Depth + 1,
    call_buildin(Goal, Env0, Env, NQ, NQ1, Condition), 
    (Condition = success -> /* if build-in predicate had suceeded */
         Generation1 is Generation + 1,
         S1 is S + 1, 
         nextbranch(##, Modes, [normal|Regions], Generation1, Rest, NodeNo,
		NodeNo1, And_Env, pack(pack(NQ1, Branch, Depth1, Branch1, 
		Env, Backtrack_Con, stat(S1,F), Stat, Last, Current, 
		St1, St2, Node), ParCon))
      /* If there is a cut, must be from a sibling goal (i.e. same generation),
         therefore, pass it up without question
      */

     ;(F1 is F + 1,
       Stat = stat(S,F1),
       Branch1 is Branch,
       Backtrack_Con = normal,
       St2 = St1,
       Current = Last,
       NodeNo1 is NodeNo
      )
    ).
execute(disjunct, Modes, Regions, _, Branch, Backtrack_Con, NodeNo, NodeNo1, 
	And_Env, pack(Local_Branch, S, Last, Current1, St1, nodes(Node,[])), 
	pack(NQ,(P;Q),Rest,Depth,Generation,Branch3,Env,S2,St3,ParCon)) :-
% deal with disjunction
    flatten(P, Goals, []),
    nextbranch(Goals, Modes, Regions, Generation, Rest, NodeNo, NodeNo2,
	And_Env, pack(pack(NQ, Branch, Depth, Branch1, Env, Backtrack_Con1, S,
	S1, Last, Current, St1, St2, Node2), ParCon)),
    (Backtrack_Con1 = cut(_) ->  
    /* there has been a cut, do not try disjunction */
	Node2 = Node,
	Local_Branch is 1, NodeNo1 is NodeNo2,
	Branch3 is Branch1, S2 = S1, Current1 = Current,
	St3 = St2, Backtrack_Con = Backtrack_Con1
    ; % No cut, try disjuction
	Branch2 is Branch1 + 1,
	try_disjunct(Q, Modes, Regions, Generation, Rest, NodeNo2, NodeNo1, 
	    And_Env, pack(pack(NQ, Branch2, Depth, Branch3, Env, Backtrack_Con,
	    S1, S2, Current, Current1, St2, St3, Node1), ParCon)),
        ( (nonvar(Node1), nonvar(Node2)) -> 
	/* has or-parallel been meet on both sides ? 
           note: Node2 is the left-node, Node1 is the right-node */
        (Node2 = branch(Parent,_,_,Data_Up, node(_,*,_,_,_,_,Ex_Node)),
         Node1 = branch(Parent,_,Data,Data_Up,Node_R),
	 % Need to link Parent/Data_Up of Node1 to Node2, as may 
	 % be already be placed on a and-node's branchlist. 
           insert_ex_node(Node_R, Data, Ex_Node),
         /* insert Node_R (the right-node's data) into Ex_Node of the left-node */
         Node = Node2 /* pass the left-node up */
        )
        ;   pass_up(Node1, Node2, Node) /* pass up the Node that is or-parallel */
        ),

	Local_Branch is 2
    ).
execute(cut, Modes, Regions, [!], Branch, cut(Cut_Generation), NodeNo, NodeNo1,
	And_Env, pack(1,stat(S,F),Last,Current,St1,nodes(Node,[])), pack(NQ,!,
	Rest,Depth,Generation,Branch1,Env,Stat,St2,ParCon)):-
/* Special case of cut as goal. Need special treatment on backtracking */
    Generation1 is Generation + 1,
    Depth1 is Depth + 1,
    S1 is S + 1,
    nextbranch(##, Modes, [normal|Regions], Generation1, Rest, NodeNo, NodeNo1,
	       And_Env, pack(pack(NQ, Branch, Depth1, Branch1, Env, 
	       Backtrack_Con1, stat(S1,F), Stat, Last, Current, St1, St2, Node), ParCon)),
    ( (Backtrack_Con1 = cut(Cut_Generation), !,
      /* Is there a 'cut' from deeper down the tree? If so, use its generation */
       true)
      ;Cut_Generation is Generation /* if not, use current generation */
    ).          
execute(call, Modes, Regions, _, Branch, Backtrack_Con, NodeNo, NodeNo1, 
	And_Env, pack(1,S,Last,Current,St1,nodes(Node,[])), pack(NQ,CallGoal,
	Rest,Depth,Generation,Branch1,Env,S1,St2,ParCon) ) :-
    /* deal with call/1 and calling variables as goals */
    (CallGoal = call(Goal) -> true ;Goal = CallGoal),
    /* deal with calling a variable as a goal */
    copy_term(Goal, NewGoal, Env), /* need to dereference goal */
    (NewGoal = ?(_) -> /* If NewGoal is still a variable, we are calling a variable */
	(S = stat(S,F), F1 is F + 1, S1 = stat(S,F1), St1 = St2,
	 Backtrack_Con = normal, Branch1 is Branch, Last = Current, NodeNo1 is NodeNo,
	 write('Prolog engine error: Variable called as goal'), nl
	)
      ; find_and_execute(Modes, Regions, Generation, [NewGoal], Rest, NodeNo,
	    NodeNo1, And_Env, pack(NQ, Branch, Depth, Branch1, Env, 
	    Backtrack_Con, S, S1, Last, Current, St1, St2, Node), ParCon)
     ).
execute(normal, Modes, Regions, Procedure, Branch, Backtrack_Con, NodeNo, 
	NodeNo1, And_Env, Package0, Package) :-
    Package0 = pack(Local_Branch,S,Last,Current,St1,nodes(_,[])),
    Package =  pack(NQ,Goal,Rest,Depth,Generation,Branch1,Env,S1,St2,ParCon),
    Depth1 is Depth + 1,
    match(Procedure, First_alternative_body, Rest_of_rule, NQ, NQ1, Goal, Env, Env1,
          Condition1, S, S2),
     (Condition1 = failure ->
         (Local_Branch is 0, 
          Backtrack_Con = normal,
          Branch1 is Branch, /* normal node, so no change */
          S = S1,
          St1 = St2,
          Last = Current,
	  NodeNo1 is NodeNo
         )
       ; 
	 ( (Rest_of_rule = [] ; First_alternative_body = [!|_]) ->
	  % deterministic optimisation
		(Generation1 is Generation + 1,
		 deterministic_expand_body(First_alternative_body, Modes,Regions, 
		     Package0, NQ1, NodeNo, NodeNo1, And_Env, Env1, S2, Rest, 
		     Depth1, Generation1, Branch, Branch1, S1, St2, ParCon, Backtrack_Con1),
		 set_condition(Generation, Backtrack_Con1, normal, Backtrack_Con)
		)
	     ;  nondeterministic_expand_body(First_alternative_body,
		     Rest_of_rule, Modes, Regions, Depth1, NQ1, NodeNo, NodeNo1,
		     And_Env, Env1, Branch, S2, Package0, Package, Backtrack_Con)
	 )
     ).

execute(orpar, Modes, Regions, Procedure, Branch, Backtrack_Con, NodeNo, 
	NodeNo1, And_Env, Package0, Package) :-
    Package0 = pack(Local_Branch,S,Last,Current,St1,Nodes),
    Package = pack(NQ,Goal,Rest,Depth,Generation,Branch1,Env,S1,St2,ParCon),
    Depth1 is Depth + 1,
    match(Procedure, First_alternative_body, Rest_of_rule, NQ, NQ1, Goal, Env,
          Env1, Condition1, S, S2),
    /* Matches Goal against the rule-heads in Procedure, returning the first
       one that matches. The body of the clause is First_alternative_body,
       the rest of the alternatives are Rest_of_rule. Condition1 indicates success
       or failure to match anything
    */
    (Condition1 = failure ->
        (Local_Branch is 0,
         Backtrack_Con = normal, 
         Branch1 is Branch,
         S1 = S,
         /* the Goal failed to match the clauses in the database, so this
            branch has failed
         */
         St1 = St2,
         Nodes = nodes(_,[]),
         Current = Last,
	 NodeNo1 is NodeNo
        )
       ;(
         S2 = stat(Su,Fa), Su1 is Su - 1,
         /* exclude the sucessful unifcation in match */
         Current1 = stat(Su1, Fa),
	 get_nextbranch_arg(First_alternative_body, First_alternative_body1),
	 (Rest_of_rule = [] ->
	      (Nodes = nodes(Node,[]), Local_Branch is 1, S1 = Current,
	       orpardet_expand_body(First_alternative_body1, Modes, Regions, 
		  St1, Node, Current1, NQ1, NodeNo, NodeNo1, And_Env, Env1, S2,
		  Rest, Depth1, Generation, Branch, Branch1, S1, St2, ParCon, Backtrack_Con)
	      )
	    ; orparndet_expand_body(First_alternative_body1, Rest_of_rule, Modes,
		  Regions, Depth1, NQ1, NodeNo, NodeNo1, And_Env, Env1, Branch,
		  S2, Current1, Package0, Package, Backtrack_Con)
         )
	)
    ).

execute(ignore, buildin, Modes, Regions, buildin, Branch, Backtrack_Con, NodeNo,
    NodeNo1, And_Env, pack(1,Stat,Last,Current,static(ISu,IFa,NSu,NFa,Cost,T_St),
    _), pack(NQ,Goal,Rest,Depth,Generation,Branch1,Env0,Stat1,St2,ParCon)) :-
/* deal with buidin predicates */
    !, Depth1 is Depth + 1,
    call_buildin(Goal, Env0, Env, NQ, NQ1, Condition),
    ( (Condition = success, !, /* if build-in predicate had suceeded */
         Generation1 is Generation + 1,
         ISu1 is ISu + 1,
         nextbranch(##, Modes, Regions, Generation1, Rest, NodeNo, NodeNo1,
		    And_Env, pack(pack(NQ1, Branch, Depth1, Branch1, Env, 
		    Backtrack_Con, Stat, Stat1, Last,
                    Current,static(ISu1,IFa,NSu,NFa,Cost,T_St),St2,_), ParCon))
      /* If there is a cut, must be from a sibling goal (i.e. same generation),
         therefore, pass it up without question
      */
      )
     ;(Stat1 = Stat,
       IFa1 is IFa + 1,
       St2 = static(ISu,IFa1,NSu,NFa,Cost,T_St),
       Branch1 is Branch,
       Backtrack_Con = normal,
       Current = Last,
       NodeNo1 is NodeNo,
       And_Env = and_env(_,_,_,join(T,T)) % Make New tail same as old
      )
    ).
execute(ignore, disjunct, Modes, Regions, _, Branch, Backtrack_Con, NodeNo, NodeNo1, 
	And_Env, pack(Local_Branch, S, Last, Current1,St1,_), 
	pack(NQ,(P;Q),Rest,Depth,Generation,Branch2,Env,S2,St3,ParCon)) :-
% deal with disjunction
    !, 
    flatten(P, Goals, []),
    nextbranch(Goals, Modes, Regions, Generation, Rest, NodeNo, NodeNo2,
	And_Env, pack(pack(NQ, Branch, Depth, Branch1, Env, Backtrack_Con1, S,
	S1, Last, Current, St1, St2, _), ParCon)),
    (Backtrack_Con1 = cut(_) ->  
    /* there has been a cut, do not try disjunction */
	Local_Branch is 1, NodeNo1 is NodeNo2,
	Branch2 is Branch1, S2 = S1, Current1 = Current, 
	St3 = St2, Backtrack_Con = Backtrack_Con1
    ; % No cut, try disjuction
	try_disjunct(Q, Modes, Regions, Generation, Rest, NodeNo2, NodeNo1, 
	    And_Env, pack(pack(NQ, Branch1, Depth, Branch2, Env, Backtrack_Con,
	    S1, S2, Current, Current1, St2, St3, _), ParCon)),
	Local_Branch is 2
    ).
execute(ignore, cut, Modes, Regions, [!], Branch, cut(Cut_Generation), NodeNo,
	NodeNo1, And_Env, pack(1,Stat,Last,Current,static(ISu,IFa,NSu,NFa,Cost,T_St)
	,_), pack(NQ,!,Rest,Depth,Generation,Branch1,Env,Stat1,St2,ParCon)):-
/* Special case of cut as goal. Need special treatment on backtracking */
    !, Generation1 is Generation + 1,
    Depth1 is Depth + 1,
    ISu1 is ISu + 1,
    nextbranch(##, Modes, Regions, Generation1, Rest, NodeNo, NodeNo1, And_Env,
	       pack(pack(NQ, Branch, Depth1, Branch1, Env, Backtrack_Con1, Stat,
	       Stat1, Last, Current,static(ISu1,IFa,NSu,NFa,Cost,T_St),St2,_), ParCon)),
    ( (Backtrack_Con1 = cut(Cut_Generation), !,
      /* Is there a 'cut' from deeper down the tree? If so, use its generation */
       true)
      ;Cut_Generation is Generation /* if not, use current generation */
    ).
execute(ignore, call, Modes, Regions, _, Branch, Backtrack_Con, NodeNo, NodeNo1,
	And_Env, pack(1,S,Last,Current,St1,nodes(Node,[])), pack(NQ,CallGoal,
	Rest,Depth,Generation,Branch1,Env,S1,St2,ParCon) ) :-
    /* deal with call/1 and calling variables as goals */
    !, (CallGoal = call(Goal) -> true ;Goal = CallGoal),
    /* deal with calling a variable as a goal */
    copy_term(Goal, NewGoal, Env), /* need to dereference goal */
    (NewGoal = ?(_) -> /* If NewGoal is still a variable, we are calling a variable */
	(St1 = static(ISu,IFa,NSu,NFa,Cost,T_St), 
	 IFa1 is IFa + 1, St2 = static(ISu,IFa1,NSu,NFa,Cost,T_St), 
	 S = S1, NodeNo1 is NodeNo,
	 Backtrack_Con = normal, Branch1 is Branch, Last = Current,
	 write('Prolog engine error: Variable called as goal'), nl
	)
      ; find_and_execute(Modes, Regions, Generation, NewGoal, Rest, NodeNo,
	    NodeNo1, And_Env, pack(NQ, Branch, Depth, Branch1, Env, 
	    Backtrack_Con, S, S1, Last, Current, St1, St2, Node), ParCon)
     ).
execute(ignore,_, Modes, Regions, Procedure, Branch, Backtrack_Con, NodeNo,
	NodeNo1, and_env(And_Gens,And_Nodes,Pass_first,join(Tail1,Tail)),
	pack(Local_Branch,S,Last,Current,static(ISu,IFa,NSu,NFa,Cost,T_St),_), Package) :-
/* In ignore, orpar and normal are treated in the same way */
    !, Package =  pack(NQ,Goal,Rest,Depth,Generation,Branch1,Env,S1,St2,ParCon),
    Depth1 is Depth + 1,
    match(Procedure, First_alternative_body, Rest_of_rule, NQ, NQ1, Goal, Env, Env1,
          Condition1, S, _),
     ( (Condition1 = failure, !,
          Local_Branch is 0, 
          Backtrack_Con = normal,
          Branch1 is Branch, /* normal node, so no change */
          S = S1,
	  St2 = static(ISu,IFa,NSu,NFa,Cost,T_St),
          Last = Current,
          Tail1 = Tail,
	  NodeNo1 is NodeNo
      )
        ;(Generation1 is Generation + 1,
	  ISu1 is ISu + 1,
	  get_nextbranch_arg(First_alternative_body, First_alternative_body1),
          nextbranch(First_alternative_body1, Modes, Regions, Generation1, 
		     Rest, NodeNo, NodeNo2, and_env(And_Gens,And_Nodes,
		     Pass_first,join(Tail1,Tail2)), pack(pack(NQ1, Branch, 
		     Depth1, Branch3, Env1, Backtrack_Con2, S, S3, Last, 
		     Current1,static(ISu1,IFa,NSu,NFa,Cost,T_St),St3,_), ParCon)),
          !, backtrack(normal, Modes, Regions, Rest_of_rule, Branch3, Backtrack_Con2, Backtrack_Con,
          NodeNo2, NodeNo1, and_env(And_Gens,And_Nodes,Pass_first,join(Tail2,
	  Tail)), pack(Local_Branch2,S3,Current1,Current,St3,_), Package),
          % Use normal for backtracking, should not matter
          Local_Branch is Local_Branch2 + 1
         )
    ).


deterministic_expand_body(First_alternative_body1, Modes, Regions, pack(1,_,
	Last,Current,St1,nodes(Node,_)), NQ1, NodeNo, NodeNo1, And_Env, Env1, S2,
	Rest, Depth1, Generation1, Branch, Branch1, S1, St2, ParCon, Backtrack_Con) :-
/* this is an optimisation to save time and space with TRO, caled by 
   execute(normal, ... where determinsitic 
*/
    (First_alternative_body1 = [!|First_alternative_body2] ->
	% optimise out the cut
	(S2 = stat(Su,Fa), Su1 is Su + 1, S3 = stat(Su1,Fa))
      ; (S2 = S3, First_alternative_body2 = First_alternative_body1)
    ),
    get_nextbranch_arg(First_alternative_body2, First_alternative_body),
    nextbranch(First_alternative_body, Modes, [normal|Regions], Generation1, 
	   Rest, NodeNo, NodeNo1, And_Env, pack(pack(NQ1, Branch, Depth1, Branch1,
	   Env1, Backtrack_Con, S3, S1, Last, Current, St1, St2, Node), ParCon)).

nondeterministic_expand_body(First_alternative_body1, Rest_of_rule, Modes, 
	Regions, Depth1, NQ1, NodeNo, NodeNo1, And_Env, Env1, Branch, S2, 
	pack(Local_Branch,_,Last,Current,St1,nodes(Node,_)), Package, Backtrack_Con) :-
/* called by execute(normal,... where nondeterministic */
    Package =  pack(_NQ,_Goal,Rest,_Depth,Generation,_B1,_Env,_S1,_St2,ParCon),
    Generation1 is Generation + 1,
    get_nextbranch_arg(First_alternative_body1, First_alternative_body),
    nextbranch(First_alternative_body, Modes, [normal|Regions], Generation1, 
        Rest, NodeNo, NodeNo2, And_Env, pack(pack(NQ1, Branch, Depth1, Branch3, Env1, 
        Backtrack_Con2, S2, S3, Last, Current1, St1, St3, Node2), ParCon)),
        !, check(Modes, New_Modes, And_Env),
        backtrack(normal, New_Modes, Regions, Rest_of_rule, Branch3, Backtrack_Con2,
	    Backtrack_Con, NodeNo2, NodeNo1, And_Env, pack(Local_Branch2,S3,
	    Current1,Current, St3,nodes(Node1,_)), Package),
            Local_Branch is Local_Branch2 + 1,
            /* if both Node and Node1/Nodes1 are or-parallel nodes, we've
               embedded ornodes
            */
            ( (nonvar(Node1), nonvar(Node2)) -> 
	    /* has or-parallel been meet on both sides ? 
               note: Node2 is the left-node, Node1 is the right-node */
            	  (Node2 = branch(Parent,_,_,Data_Up, node(_,*,_,_,_,_,Ex_Node)),
               	   Node1 = branch(Parent,_,Data,Data_Up,Node_R),
		   % Need to link Parent/Data_Up of Node1 to Node2, as may 
		   % be already be placed on a and-node's branchlist. 
                   insert_ex_node(Node_R, Data, Ex_Node),
                   /* insert Node_R (the right-node's data) into Ex_Node of the left-node */
                   Node = Node2 /* pass the left-node up */
              	  )
               ;   pass_up(Node1, Node2, Node) /* pass up the Node that is or-parallel */
            ).


orpardet_expand_body(First_alternative_body1, Modes, Regions, St1, Node, Current1,
	NQ1, NodeNo, NodeNo1, And_Env, Env1, S2, Rest, Depth1, Generation, 
	Branch, Branch1, Current, St2, ParCon, Backtrack_Con) :-
/* called by execute(orpar,... determinate case (last predicate) */
   Generation1 is Generation + 1,
   nextbranch(First_alternative_body1, Modes, [normal|Regions], Generation1, Rest, 
		   NodeNo, NodeNo1, And_Env, pack(pack(NQ1, Branch, Depth1,
		   Branch1, Env1, Backtrack_Con1,
                   S2, Current, Current1, Child, St1, St2, Node), ParCon)),
         /* Try the body of the successful head (if any), and then the other
            outstanding goals, Child will hold the conditions on backtracking
            to the last or-parallel node
         */
         gen_data(Child, Current, Data_up), /* get the data_up stats */
         (var(Node) -> /* if Node1 is a variable ==> have not meet a shape-
                              tree node, i.e. we're at a tip of the shape tree 
                          */
               Node = branch(_,_,Data_up, *, tip)
               /* set node as tip - put Data_up in Data_down's slot */
            ; (Node = branch(_,_,_,Data_up,node(_,_,_,_,_,_,Ex_Node)), /* instan. the Data_up slot */
                fill(Ex_Node)  /* fill in the value of Ex_Node properly */
              )
         ), set_condition(Generation, Backtrack_Con1, normal, Backtrack_Con).


orparndet_expand_body(First_alternative_body1, Rest_of_rule, Modes, Regions, 
	Depth1, NQ1, NodeNo, NodeNo1, And_Env, Env1, Branch, S2, Current1, 
	pack(Local_Branch, _, _, Current, St1, nodes(Node, Nodes)), Package, Backtrack_Con) :-
   Package = pack(_NQ,_G,Rest,_Depth,Generation,_Br1,_Env,Current,_St2,ParCon),
   Generation1 is Generation + 1,
   nextbranch(First_alternative_body1, Modes, [normal|Regions], Generation1, 
		   Rest, NodeNo, NodeNo2, And_Env, pack(pack(NQ1, Branch, Depth1, 
		   Branch3, Env1, Backtrack_Con2, S2, S3, Current1, Child, St1,
		   St3, Node1), ParCon)),
         /* Try the body of the successful head (if any), and then the other
            outstanding goals, Child will hold the conditions on backtracking
            to the last or-parallel node
         */
         gen_data(Child, S3, Data_up), /* get the data_up stats */
         (var(Node1) -> /* if Node1 is a variable ==> have not meet a shape-
                              tree node, i.e. we're at a tip of the shape tree 
                          */
               Node1 = branch(_,_,Data_up, *, tip)
               /* set node as tip - put Data_up in Data_down's slot */
            ; (Node1 = branch(_,_,_,Data_up,node(_,_,_,_,_,_,Ex_Node)), /* instan. the Data_up slot */
                fill(Ex_Node)  /* fill in the value of Ex_Node properly */
              )
         ),
	 backtrack(orpar, Modes, Regions, Rest_of_rule, Branch3, Backtrack_Con2, 
	     Backtrack_Con, NodeNo2, NodeNo1, And_Env, pack(Local_Branch2, S3,
	     Child, _, St3, nodes(Node, Nodes2)), Package),
	 (nonvar(Node) -> /* Node is rightmost node */
		[Node1|Nodes2] = Nodes /* glue the branches */
	      ; (Node1 = Node, /* Node1 is rightmost */
		 Nodes = []
		)
	 ),
	 Local_Branch is Local_Branch2 + 1.



get_nextbranch_arg([##], ##) :- !.
get_nextbranch_arg(Body, Body).


/* nextbranch explores a branch of the tree from point of call */

nextbranch(##, [ignore|Modes], Regions, Generation, Rest, NodeNo, NodeNo1, 
	And_Env, Package) :-
% Case for ignore 
    !,
    reset_generation(Rest, Rest1, Generation, Generation1, State),
    grow_branch(State, [ignore|Modes], Regions, Generation1, Rest1, NodeNo, 
	NodeNo1, And_Env, Package).
nextbranch(##, Modes, [_|Regions], Generation, Rest, NodeNo, NodeNo1, And_Env, Package) :-
/* the body of the current predicate has been exhausted; expand Rest */
    reset_generation(Rest, Rest1, Generation, Generation1, Regions, Regions1, State),
    check_and_mode(Modes, Regions1, State, Generation1, Rest1, NodeNo, 
	NodeNo1, And_Env, Package). 
nextbranch(and_first, [and_first1|Modes], [and|Regions], Generation, Rest, 
	NodeNo, NodeNo1, And_Env, Package) :-
% Just began a CGE. ParCon should already be up to date...
    (reset_generation(Rest, _, Generation, Generation, not_empty) ->
         grow_branch(not_empty, [and_first|Modes], [and|Regions], Generation, 
		Rest, NodeNo, NodeNo1, And_Env, Package)
        ;(write('Prolog engine error - nothing follows and_begin'), nl, nl)
    ).
nextbranch([A|B], Modes, Regions, Generation, Rest, NodeNo, NodeNo1, 
	And_Env, pack(InnerPackage,ParCon)) :-
/* There are body goals, try them */
    [A|B] = Body,  /* split up just to get indexing */
    update_parcon(ParCon, ParCon1, Generation),
    find_and_execute(Modes, Regions, Generation, Body, Rest, NodeNo, NodeNo1,
	And_Env, InnerPackage, ParCon1).




/* check_and_mode checks if we are in and_first/and_sub mode, if so, special procedure
   is needed for dealing with spawn/join nodes. Note nodes with and_first/and_sub
   should only occur after a nextbranch(##,...
*/

check_and_mode([and_first|Modes], [and|Regions], not_empty, Generation, Rest, 
	NodeNo, NodeNo1, And_Env, Package) :-
% We are at an and_first goal (i.e. first time execution of a and-goal).
    !, And_Env = and_env([And_Gen|_],_,_,_),  % Get the current and-generation
    Generation1 is Generation - 1, % For this '##'
    % and_first etc. not added here to save a little space
    grow_branch(first, Generation1, And_Gen, Modes, Regions, Rest, NodeNo,
	NodeNo1, And_Env, Package).
check_and_mode([and_sub|Modes], [and|Regions], not_empty, Generation, Rest,
	NodeNo, NodeNo1, And_Env, Package) :-
% We are at an and_sub mode, which needs to be turn into ignore
    !, And_Env = and_env([And_Gen|_],_,_,_),  % Get the current and-generation
    Generation1 is Generation - 1, % For this '##'
    grow_branch(sub, Generation1, And_Gen, Modes, Regions, Rest, NodeNo,
	NodeNo1, And_Env, Package).
check_and_mode(Modes, Regions, State, Generation, Rest, NodeNo, NodeNo1, And_Env, Package) :-
% The general case....
    grow_branch(State, Modes, Regions, Generation, Rest, NodeNo, NodeNo1, And_Env, Package).


get_grow_spawn_cases([and_end|Rest], and_end, Rest) :- !.
get_grow_spawn_cases(Rest, general, Rest).


/* grow_spawn is used by grow_branch/8 to grow a spawn-node during and_first */

grow_spawn(and_end, Rest, Generation, Modes, Regions, NodeNo, NodeNo1,
	And_Env, pack(Package,ParCon)) :-
% The goal is actually and_end; don't generate an and_spawn cell
     update_parcon(ParCon, ParCon1, Generation), !,
     % Need to add and_first back, taken away by check_and_mode
     find_and_execute([and_first|Modes], [and|Regions], Generation, 
	[and_end|Rest], NodeNo, NodeNo1, And_Env, Package, ParCon1).
grow_spawn(general, Rest, Generation, Modes, Regions, NodeNo, NodeNo2,
	and_env(And_Gens,[[And_Node,Last_Spawn]|And_Nodes],Pass_first,
	Join_Info), pack(pack(NQ,Branch,Depth,Branch1,Env,Backtrack_Con,S1,
	S2,Last,S2,St1,St2,Spawn),ParCon)) :-
% We are encountering an and_goal for the first time
     update_parcon(ParCon, ParCon1, Generation),
     Branch2 is Branch + 1,  % We are starting a new and-branch
     gen_data(Last, S1, Data_down),
     Spawn = branch(_,_,Data_down,_,Spawn_Node),
     Spawn_Node = node(spawn,*,Depth,*,Node,NodeNo,_), % Create spawn node
     Last_Spawn = [Spawn|New_Last], % Add it to the list
     NodeNo1 is NodeNo + 1,
     find_and_execute([and_first|Modes], [and|Regions], Generation, Rest, 
	NodeNo1, NodeNo2, and_env(And_Gens,[[And_Node,New_Last]|
        And_Nodes],Pass_first,Join_Info), pack(NQ,Branch2,Depth,Branch1,Env,
        Backtrack_Con,S1,S2,S1,Old_Current,St1,St2,Node), ParCon1),
     gen_data(Old_Current, S2, Data),
     finalise(Node, Data).


/* grow_sub_branch is used in growing the join cell (either join1 or join2) */

grow_sub_branch(and_end, Rest, Generation, Modes, Regions, NodeNo, NodeNo1,
	And_Env, pack(Package,ParCon)) :-
% The goal is actually and_end; don't generate a join2 cell, let execute do a join1
     update_parcon(ParCon, ParCon1, Generation), 
     % Need to set and_sub as it is taken away by check_and_mode
     find_and_execute([and_sub|Modes], [and|Regions], Generation, 
	[and_end|Rest], NodeNo, NodeNo1, And_Env, Package, ParCon1).
grow_sub_branch(general, Rest, Generation, Modes, Regions, NodeNo, NodeNo2,
	and_env(And_Gens, And_Nodes, Pass_first,_),pack(pack(NQ,Branch,Depth,
	Branch1,Env,Backtrack_Con,S,S1,Last,Current,St1,St2,Join),ParCon)) :-
% Encountering and_goal more than once, change mode to ignore
     update_parcon(ParCon, ParCon1, Generation),
     gen_data(Last, S, Data_down),
     Join = branch(_,_,Data_down,_,node(join2,*,Depth,*,Join_Branches,NodeNo,_)), % Create join-node
     NodeNo1 is NodeNo + 1,
     Join_Info = join(Join_Branches,[]), % Initilise Join_Info and cap its tail
     find_and_execute([ignore|Modes], [and|Regions], Generation, Rest, NodeNo1,
	NodeNo2, and_env(And_Gens,And_Nodes,Pass_first,Join_Info), pack(NQ,
	Branch,Depth,Branch1,Env,Backtrack_Con,S,S1,S,Current,St1,St2,_), ParCon1).



/* grow_branch is used by nextbranch to decide if a branch should be grown,
   and if so, grow it 
*/

grow_branch(first, Generation, Generation, Modes, Regions, Rest, NodeNo, 
	NodeNo1, And_Env, Package) :-
     get_grow_spawn_cases(Rest, Case, Rest1),
     grow_spawn(Case, Rest1, Generation, Modes, Regions, NodeNo, NodeNo1, And_Env, Package).
grow_branch(sub, Generation, Generation, Modes, Regions, Rest, NodeNo,
	NodeNo1, And_Env, Package) :-
     get_grow_spawn_cases(Rest, Case, Rest1),  % also applicable to grow_sub_branch
     grow_sub_branch(Case, Rest1, Generation, Modes, Regions, NodeNo, NodeNo1,
	And_Env, Package).


grow_branch(not_empty, Modes, Regions, Generation, Rest, NodeNo, NodeNo1,
	And_Env, pack(InnerPackage,ParCon)) :-
% General non-empty Rest
     Generation1 is Generation - 1, /* for this '##' */
     update_parcon(ParCon, ParCon1, Generation1),
     find_and_execute(Modes, Regions, Generation1, Rest, NodeNo, NodeNo1, 
	And_Env, InnerPackage, ParCon1).
grow_branch(empty,_,_,_,_,No,No,_,pack(pack(_,Branch,Depth,Branch,_,normal,Stat,Stat,Current,
            Current,Static,Static,_),_)) :-
/* Have exhausted Rest, i.e. reached the end of a branch */
     write('Success'), nl, Depth1 is Depth - 1, /* report correct depth */
     write('Depth of branch is '), write(Depth1), nl, nl,
     garbage_collect,
     /* Removed statistics calls for now.  (PVR 27.07.92) */
     /* statistics(global_stack, [Sz,_]), statistics(local_stack, [Sz1,_]), */
     Sz=222222, Sz1=111111,
     write('global stack usage: '), write(Sz), nl,
     write('local stack usage: '), write(Sz1), nl,
     /* statistics(trail, [Tr,_]), */ %statistics(choice, [Ch,_]),
     Tr=55555,
     write('trail usage: '), write(Tr), nl.
     %write('choice usage: '), write(Ch), nl, nl.


/* find_and_execute finds the next goal, and executes it. */
find_and_execute([ignore|Modes], Regions, Generation, Rest, NodeNo, NodeNo1,
	And_Env, InnerPackage, ParCon) :-
/* for the nextbranch(##,... case */
     procedure_for(Rest, Goal, Rest1, Procedure, Type, ParCon, ParCon1, Generation), !,
     /* if we find a Goal, then... */
     InnerPackage = pack(NQ, Branch, Depth, Branch1, Env, Backtrack_Con, S, S1, Last, Current, St1, St3, _Node),
     key_for_execute(Type, [ignore|Modes], Key, NewModes),	
     execute(Key, NewModes, Regions, Procedure, Branch, Backtrack_Con, NodeNo,
	     NodeNo1, And_Env, pack(_, S, Last, Current,St1,_), 
	     pack(NQ, Goal, Rest1, Depth, Generation, Branch1, Env, S1, St2, ParCon1)),
     check_ignored_failure(S,S1,St1,St2,St3).
find_and_execute([ignore|_],_,_,_, NodeNo, NodeNo, and_env(_,_,_,join(Tail,
	Tail)), pack(_,Branch,_,Branch,_,normal,Stat,Stat,Current,Current,
	static(ISu,IFa,NSu,NFa,Cost,T_St),static(ISu,IFa1,NSu,NFa,Cost,T_St),_),_) :- !, IFa1 is IFa + 1.
find_and_execute(Modes, Regions, Generation, Rest, NodeNo, NodeNo2, And_Env, 
	InnerPackage, ParCon) :-
/* for the nextbranch(##,... case */
     procedure_for(Rest, Goal, Rest1, Procedure, Type, ParCon, ParCon1, Generation), !,
     /* if we find a Goal, then... */
     InnerPackage = pack(NQ, Branch, Depth, Branch1, Env, Backtrack_Con, S, _S1, Last, _Current, St1, St2, _Node),
     prevent_andor(Type, Modes, Type0),
     key_for_execute(Type0, Modes, Key, NewModes),
     NodeNo1 is NodeNo + 1,
     execute(Key, NewModes, Regions, Procedure, Branch, Backtrack_Con, NodeNo1,
	     NodeNo2, And_Env, pack(Local_Branch, S, Last, Current1, St1, Nodes1),
	     pack(NQ, Goal, Rest1, Depth, Generation, Branch1, Env, S2, St2, ParCon1)),
     make_or_node(Type0, InnerPackage, pack(S2,Current1,Nodes1,Local_Branch,NodeNo)).
find_and_execute(_,_,_,[Query|_],No,No,_,pack(_,Branch,_,Branch,_,normal,stat(S,F),stat(S,F1),
                 Current,Current,St,St,_),_) :-
/* Failed to find goal, one more failure */
     functor(Query, Fun, A),	
     write('Prolog engine warning: Goal '), write(Fun), write('/'),
     write(A), write(' not found'), nl, 
     F1 is F + 1.

find_and_execute([ignore|Modes], Regions, Generation, Body, Rest, NodeNo,
	NodeNo1, And_Env, InnerPackage, ParCon) :-
/* for the other nextbranch, should not encounter and_first/sub here */
     procedure_for(Body, Goal, Rest1, Procedure, Type, ParCon, ParCon1, Generation), !,
     /* if we find a Goal, then... */
     append(Rest1, Rest, Rest2),
     InnerPackage = pack(NQ, Branch, Depth, Branch1, Env, Backtrack_Con, S, S1, Last, Current, St1, St3, _Node),
     key_for_execute(Type, [ignore|Modes], Key, NewModes),
     execute(Key, NewModes, Regions, Procedure, Branch, Backtrack_Con, NodeNo,
	     NodeNo1, And_Env, pack(_, S, Last, Current, St1,_),
             pack(NQ, Goal, Rest2, Depth, Generation, Branch1, Env, S1, St2, ParCon1)),
     check_ignored_failure(S,S1,St1,St2,St3).
find_and_execute([ignore|_],_,_,_,_,No,No,_,pack(_,Branch,_,Branch,_,normal,
		 Stat,Stat,Current,Current,static(ISu,IFa,NSu,NFa,Cost,T_St),
		 static(ISu,IFa1,NSu,NFa,Cost,T_St),_),_):- !, IFa1 is IFa + 1.
find_and_execute(Modes, Regions, Generation, Body, Rest, NodeNo, NodeNo2,
	And_Env, InnerPackage, ParCon) :-
/* for the other nextbranch, should not encounter and_first/sub here */
     procedure_for(Body, Goal, Rest1, Procedure, Type, ParCon, ParCon1, Generation), !,
     /* if we find a Goal, then... */
     append(Rest1, Rest, Rest2),
     InnerPackage = pack(NQ, Branch, Depth, Branch1, Env, Backtrack_Con, S, _S1, 
 	Last, _Current, St1, St2, _Node),
     prevent_andor(Type, Modes, Type0),
     key_for_execute(Type0, Modes, Key, NewModes),
     NodeNo1 is NodeNo + 1,
     execute(Key, NewModes, Regions, Procedure, Branch, Backtrack_Con, NodeNo1,
	     NodeNo2, And_Env, pack(Local_Branch, S, Last, Current1, St1, Nodes1),
             pack(NQ, Goal, Rest2, Depth, Generation, Branch1, Env, S2, St2, ParCon1)),
     make_or_node(Type0, InnerPackage, pack(S2,Current1,Nodes1,Local_Branch,NodeNo)).
find_and_execute(_,_,_,[Query|_],_,No,No,_,pack(_,Branch,_,Branch,_,normal,stat(S,F),stat(S,F1),
                 Current,Current,Static,Static,_),_) :-
/* Failed to find goal, one more failure */
     functor(Query, Fun, A),	
     write('Prolog engine warning: Goal '), write(Fun), write('/'),
     write(A), write(' not found'), nl, 
     F1 is F + 1.


/* check_ignored_failure check if resolution has completely failed during ignore,
   and if so, add 1 to the ignored failure count
*/
check_ignored_failure(S,S1,St1,St2,St3) :-
	S == S1, St1 == St2, !,
	St1 = static(ISu,IFa,NSu,NFa,Cost,T_St),
	IFa1 is IFa + 1,
	St3 = static(ISu,IFa1,NSu,NFa,Cost,T_St).
check_ignored_failure(_,_,_,St,St).

/* key_for_execute is used to make execute more deterministic */
key_for_execute(and_end, [ignore, ignore|Modes], and_endii, Modes) :- !.
key_for_execute(and_end, [ignore|Modes], and_endi, Modes) :- !.
key_for_execute(and_begin, [ignore|Modes], and_begini, Modes) :- !.
key_for_execute(Type, [ignore|Modes], ignore(Type), Modes) :- !.
key_for_execute(and_end, Modes, and_end, Modes) :- !.
key_for_execute(and_begin, Modes, and_begin, Modes).
key_for_execute(buildin, Modes, buildin, Modes) :- !.
key_for_execute(cut, Modes, cut, Modes) :- !.
key_for_execute(call, Modes, call, Modes) :- !.
key_for_execute(normal, Modes, normal, Modes) :- !.
key_for_execute(orpar, [and_first|Modes], normal, [and_first|Modes]):- !.
key_for_execute(orpar, [and_sub|Modes], normal, [and_sub|Modes]) :- !.
key_for_execute(orpar, Modes, orpar, Modes) :- !.
key_for_execute(disjunct, Modes, disjunct, Modes).

/* prevent_andor prevents the creation of an or node under an and-node 

   prevent_andor(+Type, +Modes, -New_Type)
*/
prevent_andor(Orig_Type, Modes, Type) :-
    (Orig_Type = orpar ->
	    ( (Modes = [and_first|_] ; Modes = [and_sub|_]) ->
		Type = normal	;Type = orpar
	    )
	;
	    Type = Orig_Type
    ).

 
   
/* make_or_node creates an or-node if Type is orpar  */
make_or_node(orpar, pack(_,_,Depth,_,_,_,S,S1,Last,Current,_,_,Node), Extra_Info) :-
/* or-parallel node, so we want to make an or-node */
    !, gen_data(Last, S, Data_down), /* creat the data entry */
    make_or_node(pack(S1,Current,Node,Data_down,Depth), Extra_Info).
make_or_node(and_end, pack(_,_,_,_,_,_,_,S1,_,Current,_,_,Node), pack(S1,Current,nodes(Node,_),_,_)) :- !.
% and_end cannot fail

make_or_node(_Type, pack(_,_,_,_,_,_,S,S1,_,Current,St1,St2,Node), pack(S2,Current,nodes(Node,_),_,_)) :-
% Deals with all other situations
    ((S == S2,St2 == St1) -> /* Complete failure for node? */
	% must test St's as well - may have done some ignored resolutions 
        (S = stat(Su, Fa), Fa1 is Fa + 1, S1 = stat(Su, Fa1) )
       ;S1 = S2
    ).

make_or_node(Package, pack(S2,_,nodes(Node1,_),_,NodeNo)) :-
    var(Node1), !, /* there was a complete failure */
    Package = pack(Current,Current,Node,Data_down,Depth),
    /* set Current to S1, the state of data at this point */
    S2 = stat(Su,Fa),
    Fa1 is Fa + 1, /* One more failure */
    Current = stat(Su,Fa1),
    Node = branch(_,_,Data_down,_, node(or, *, Depth, 1, [branch(_,_,stat(0,1),
           *,tip)],NodeNo,_)).
make_or_node(pack(S,Current,Node,Data_down,Depth), pack(S,Current,nodes(Node1,
	Nodes),Local_Branch,NodeNo)) :-
/* successful or-node, so must glue the branches together.
   Current is set to Current1, S to S2 (what is returned by execute)
*/
    append(Nodes, [Node1], Nodes1),
    Node = branch(_,_,Data_down,_,node(or,*,Depth,Local_Branch,Nodes1,NodeNo,_)).


 
/* backtrack handles 'backtracking'- both when a branch succeeds, or when it fails */

backtrack(orpar,[Mode|_],_,_,Branch,cut(Generation1),Backtrack_Con,NodeNo,NodeNo,And_Env,
          pack(0,S,C,C,St,nodes(_,[])), pack(_,_,_,_,Generation,Branch,_,S,St,_)) :-
/* orpar node with cut passed up from lower down the branch */
    check_ignore(Mode,And_Env),  % Deal with Join in ignore
    filter(Generation, Generation1, Backtrack_Con), !.
    /* if cut occured in same generation as node, then pass it up */
backtrack(orpar, Modes, Regions, Procedure, Branch, Backtrack_Con_in, Backtrack_Con, 
          NodeNo, NodeNo1, And_Env, Package1, Package2) :-
/* node is a or-parallel node */
     Package2 = pack(_,_,_,_,Generation,_,_,_,_,_), /* Get Generation */
     ( (Procedure = [], !, Branch2 is Branch) /* keep same branch if no more or-parallel alternatives */
                          ;Branch2 is Branch + 1 
     ),
     key_for_execute(orpar, Modes, Key, NewModes),	
     execute(Key, NewModes, Regions, Procedure, Branch2, Backtrack_Con1, 
	NodeNo, NodeNo1, And_Env, Package1, Package2),
     set_condition(Generation, Backtrack_Con_in, Backtrack_Con1, Backtrack_Con).
backtrack(normal,[Mode|_],_,_,Branch,cut(Generation1),Backtrack_Con,NodeNo,NodeNo,And_Env,
          pack(0,S,C,C,St,nodes(_,[])), pack(_,_,_,_,Generation,Branch,_,S,St,_)) :-
/* normal node with cut passed up from lower down the branch */
    check_ignore(Mode,And_Env),  % Deal with Join in ignore
    filter(Generation, Generation1, Backtrack_Con), !.
    /* if cut occured in same generation as node, then pass it up */
backtrack(normal, Modes, Regions, Proc, Branch, Back_in, Backtrack_Con, NodeNo,
	NodeNo1, And_Env, Package1, Package2) :-
/*  normal node */
   Package2 = pack(_,_,_,_,Gen,_,_,_,_,_), /* get Generation */
   key_for_execute(normal, Modes, Key, NewModes),
   execute(Key, NewModes, Regions, Proc, Branch, Backtrack_Con1, NodeNo,
	NodeNo1, And_Env, Package1, Package2),
    /* try next alternative since there are no cuts */
   set_condition(Gen,Back_in,Backtrack_Con1,Backtrack_Con).

/* check_ignore deals with passing Join_Info around in ignore mode */
check_ignore(ignore, and_env(_,_,_,join(T,T))) :- !.
check_ignore(_, _).

/* check checks if the mode should be changed from and_first to and_sub */
check([and_first|Modes],[and_sub|Modes], and_env([Gen|_], _, [Gen1|_], _)):-
        nonvar(Gen1), !, Gen1 = Gen.
% Change and_first to and_sub if Generation is the same as And_node's
check(Modes,Modes,_). % Otherwise, use the same mode


/* add_static adds the static data for a CGE */

add_static(Cost, stat(Su1,Fa1), stat(Su2,Fa1), static(ISu,IFa,NSu1,NFa1,C1,
    T_St1), static(ISu,IFa,NSu2,NFa2,C2,T_St2), TType, Condition) :-
	update_cge_stats(TType, Condition, Cost, T_St1, T_St2),
	Adj_Cost is Cost // 15,  % assume 15 WAM instructions/inference
	Round_up is Cost mod 15, 
	(Round_up == 0 -> C is Adj_Cost ; C is Adj_Cost + 1),
	C2 is C1 + C, Su2 is Su1 + C,						
	add_cge_count(Condition,NSu1,NFa1,NSu2,NFa2).








/****************************************************************************
 *									    *
 *				DYNAMIC SIMULATOR			    *
 *									    *
 *			 Or- and Independent And-Parallel 		    *
 *				      version				    *
 *									    *
 *			     New version with NodeNo			    *
 *									    *
 *				     Kish Shen				    *
 *			      1986, 1987, 1988, 1989			    *
 *									    *
 *			       Last Edit:  15 Apr 89			    *
 *									    *
 ****************************************************************************/

sim(N, Tree, NBase):-
   time(Interval), 
   /* Interval is the time for starting and terminating a particular process,
      in terms of unit unification. It is assumed to be a constant and 
      identical for both starting and terminating
   */
   start(N, Tree, Interval, Stat, Hist), !,
   write_stats(N, Stat, Hist, NBase).


write_stats(N, Sys, hist(In,Out,Num), NBase):-
   write('*******************************************************************'),
   nl, nl,
   write('For '), write(N), write(' processors, '), nl, 
   nl,
   write('Swap in list: '), nl,
   print_list(In), nl,
   write('Swap-out list:'), nl,
   print_list(Out), nl,
   write('Number of active processor list: '), nl,
   print_list1(Num, Av_par), nl,
   write_duration(Total), nl, nl,
   Out = [Time-_|_], /* get time of finish */
   write('Time of finish: '), write(Time), nl,
   write('Total number of time spend on useful work: '),
   write(Total), nl,
   Speedup is Total / Time,
   write('Raw speed-up is: '), write(Speedup), nl,
   AdSpeedup is NBase / Time,
   write('Adjusted speedup is: '), write(AdSpeedup), nl,
   write('Average parallelism for this run: '), 
   write(Av_par), nl,
   Total1 is Time * N,
   Idle is Total1 - Total - Sys,
   write('Total time spend idling: '),
   write(Idle), nl,
   Percent is Idle / Total1 * 100,
   write('% of idle time: '), 
   write(Percent), write('%'),
   nl,
   write('Total time spend in system work: '),
   write(Sys), nl,
   Percent_Sys is Sys / (Total + Sys) * 100,
   write('% of time spend in system work w.r.t. non-idle time: '),
   write(Percent_Sys), write('%'), nl,
   remove_marker.

/* remove_marker removes any marker due to errors in strategy */
remove_marker :-
   retract(subsequent_selection).
remove_marker. /* remove any marker that may have been placed*/

write_duration(Total) :-
   retract(duration(Length)),
   acc_durations([Length-1], New, Number, Total1),
   /* set a dummy first element to conform to usage of update */
   /* as it assumes that there is always a smaller element than */
   /* the one it is inserting */
   Total is Total1 + Length,
   Number1 is Number + 1,
   write('Total number of processes: '), write(Number1), nl,
   write('Average length: '),
   Average is (Total1 + Length) / Number1,
   write(Average), nl,
   print_durations(1, New).


acc_durations(Old, New, N, T):-
   retract(duration(Length)), !,
   /* get next lenght if any */
   update(Old, New1, Length),
   /* insert new length into list */
   acc_durations(New1, New, N1, T1), 
   N is N1 + 1,
   T is T1 + Length, !.
acc_durations(L, L, 0, 0). /* no more durations in database, finish */


print_durations(10, [Length-N|Rest]):- /* want at most 10 entries per line */
   write(N), write(' of '),
   write(Length), nl,
   print_durations(1, Rest), !.
print_durations(Num, [Length-N|Rest]):-
   write(N), write(' of '),
   write(Length), write('  '),
   Num1 is Num + 1,
   print_durations(Num1, Rest), !.
print_durations(_, []):- nl. /* finish  */


/* print_list is used to print-out a list, breaking it down when it is too long */

print_list(L):-
   write('['), 
   print_sub(16,L).


/* print_sub prints the sub-list, i.e. dividing it to fit on a line */

print_sub(_, []):- write(']'), nl, !. /* finish */
print_sub(0, L):- nl, print_sub(16, L), !. /* start new line */
print_sub(N, [E|L]):-
   write(E), write(' '),
   N1 is N - 1,
   print_sub(N1, L).


/* print_list1 only prints out an item if it is different from the previous one */

print_list1([T-N],N):- write('['), write(T-N), write(']'), nl. /* one element list */
print_list1([Finish-Number|L], Av_par):-
   revzap([Finish-Number|L],[],L1), /* reverse the list for ease of printing */
   write('['), 
   print_sub1(16, -99999, L1, 0-0, T), /*force printing of first element with -99999 */
   Av_par is T / Finish.


print_sub1(_,_, [], _, 0):- write(']'), nl, !. /* finish */
print_sub1(0, Num, L, Last, T):- nl, print_sub1(16, Num, L, Last, T), !. /* start new line */
print_sub1(N, Num, [_-Num|L], Last, T):-
   print_sub1(N, Num, L, Last, T), !. /* element same as before, don't print */
print_sub1(N,_, [Time-Num|L], LT-LN, T):-
   write(Time), write('-'), write(Num), 
   write(' '),
   N1 is N - 1,
   print_sub1(N1, Num, L, Time-Num, T1),
   T is T1 + (Time - LT) * LN.


/* start starts off the parallel simulation */

start(N, Tree, Int, Stat, Hist):-
           strategy(Strat), /* get node-picking strategy */
	   explore(or, Int, @, Tree, 0, *, [], Task_List, [], Av_Nodes1,0,Int),
           N1 is N - 1, !, /* one processor is occupied initially */
           nextmove(Int, Task_List, Av_Nodes1, Int, Stat, hist([0-1],[0-0],[0-1]), Hist, N1, Strat).


/* explore takes an available node, and explore the subtree below it.
   Task_Type and Task_Data are determined by the type of available node
   Int is the amount of interval (overhead). Root is subtree root,
   Start is the start time of exploring, Task_List are the frozen tasks,
   Av_Nodes are the available nodes, and Stat are the statistics gathered

  explore(+Task_Type, +Int, ?RootParent, +Root, +Start, +Task_Data, +Task_List_in, 
	-Task_List_out, +Av_Nodes_in, -Av_Nodes_out, +Stat_in, -Stat_out)
*/ 

explore(Task_Type, Int, RootParent, Root, Start, Task_Data, Task_List, 
	Task_List1, Av_Nodes, Av_Nodes1, Sys, Sys1):-

   Sys1 is Sys + Int,
   extract_node_type(Root, Type),
   check_tip(Type, Int, Start, Start1), % if at a tip, add in extra overhead
   develop(Type, Task_Type, RootParent, Root, Start1, 0, Task_Data, 
	Task_List, Task_List1, Av_Nodes, [], Av_Nodes1).




/* check_tip checks if the node is a tip, and if so add the overhead to Start

   check_tip(+Node, +Int, +Start, -New_Start)
*/

check_tip(Node, Int, Start, Start1) :-
   (Node = tip ->
	/* we are at a tip */
	Start1 is Start + Int + Int
      ; /* otherwise */
	Start1 is Start + Int
   ).


/* extract_node_type extract the node type of a node 

   extract_node_type(+Node, -Type)
*/

extract_node_type(branch(_,_,_,_,Node_Data), Type) :-
    determine_node_type(Node_Data, Type).

/* determine_node_type gets the type of the node from the Data slot

   determine_node_type(+Node_Data, -Type)
*/

determine_node_type(tip, tip).
determine_node_type(node(Type,_,_,_,_,_,_), Type).


/* develop develops a subtree until the task has to be frozen by recursively
   travelling down the tree node by node.
   Node_Type is the type of the current node - Node. Parent is the parent of
   the current node (usually +). Time is current time, Elasped is time spent
   on current task so far, minus overheads. Accumulated nodes are the 
   available nodes accumulated during this subtask (to be added to available
   nodes at the end of the subtask)

   develop(+Node_Type, +Task_Type, ?Parent, +Node, +Time, +Elasped, +Task_Data,
	+Task_List_in, -Task_List_out, +Av_Nodes_in, +Accumulated_Nodes,
        -Av_Nodes_out)
*/

develop(tip, _Task_Type, Parent, branch(Parent, *, stat(Su,Fa),_,tip), Time, 
	Elasped, Task_Data, Task_List, Task_List1, Av_Nodes, Acc_Nodes, 
	Av_Nodes1) :-
% We are at a tip, need to freeze task. Note that if this is also the root
% node, the overhead has already been added to Time in explore
    Elasped1 is Su + Fa,
    Elasped2 is Elasped1 + Elasped,
    Finish is Elasped1 + Time,
    Task = task(Parent, Task_Data, Finish, Elasped2),
    insert_task(Task, Task_List, Task_List1),
    revzap(Acc_Nodes, [], Ordered_Acc),
    insert_nodes(Av_Nodes, Ordered_Acc, Av_Nodes1).

develop(or, Task_Type, Parent, Node, Time, Elasped, Task_Data, Task_List, 
	Task_List1, Av_Nodes, Acc_Nodes, Av_Nodes1) :-
    Node = branch(Parent,_,stat(Su,Fa),_,_),
    % Instantiate Parent and get statistics
    Elasped1 is Su + Fa, /* Elasped one is time to traverse this arc */
    Time1 is Time + Elasped1, /* Time1 is time at which arc is traversed */
    Elasped2 is Elasped1 + Elasped, /* Elasped2 is elasped time since start of task */
    create_or_av_nodes(Task_Type, Node, Time1, Elasped2, Task_Data, Task_List,
	Task_List1, Av_Nodes, Acc_Nodes, Av_Nodes1).

develop(and, _Task_Type, Parent, Node, Time, Elasped, Task_Data, Task_List,
	Task_List1, Av_Nodes, Acc_Nodes, Av_Nodes1) :-
    Node = branch(Parent,_,stat(Su,Fa),_,_),
    Elasped1 is Su + Fa,
    Elasped2 is Elasped1 + Elasped, Time1 is Elasped1 + Time, 
    create_and_av_nodes(Node, Time1, Task_Data, Acc_Nodes, Acc_Nodes1, New_Task_Data, Next),
    % add and av_nodes to available nodes, take topmost task, update task_data
    extract_node_type(Next, Type),
    develop(Type, and, Node, Next, Time1, Elasped2, New_Task_Data, Task_List,
	Task_List1, Av_Nodes, Acc_Nodes1, Av_Nodes1).

develop(spawn2, Task_Type, Parent, Node, Time, Elasped, Task_Data, Task_List,
	Task_List1, Av_Nodes, Acc_Nodes, Av_Nodes1) :-
    not_or(Task_Type), % defensive programmig, check task_type
    get_task_data(Task_Type, Task_Data, Real_Task_Data),
    % If task_type is andor, real task_data is parent
    Real_Task_Data = task_info(and, pub(Old_Completion,_,_), pri(_,And_Coms,_)),
    append(Relevant_Com, And_Coms, Old_Completion),
    % Get Relevant_Com from Old_Completion.
    % Relevant part of Completion are the and_tasks to the left. Note that dummy
    % and_tasks, created on backtracking pass a join node, is dealt with in a 
    % natural way
    Node = branch(Parent,_,stat(Su,Fa),_,_),
    Elasped1 is Su + Fa,
    Elasped2 is Elasped1 + Elasped, Time1 is Elasped1 + Time, 
    create_spawn2_av_nodes(Node, Time1, Relevant_Com, Task_Data, Acc_Nodes,
	Acc_Nodes1, New_Task_Data, Next),
    % Treat in much the same way as and node, with extra synchronisation info.
    extract_node_type(Next, Type),
    develop(Type, and, Node, Next, Time1, Elasped2, New_Task_Data, Task_List,
	Task_List1, Av_Nodes, Acc_Nodes1, Av_Nodes1).

develop(spawn, Task_Type, Parent, Node, Time, Elasped, Task_Data, Task_List,
	Task_List1, Av_Nodes, Acc_Nodes, Av_Nodes1) :-
    not_or(Task_Type),
    Node = branch(Parent,*,stat(Su,Fa),_,_), % Know that 2nd slot not used
    Elasped1 is Su + Fa,
    Elasped2 is Elasped1 + Elasped, Time1 is Elasped1 + Time, 
    get_task_data(Task_Type, Task_Data, Real_Task_Data),
    Real_Task_Data = task_info(and, pub(Completion,_,_), pri(_,[Com|_],[Target|_])),
    check_target(Node, Target, spawn), % defensive programming: expected node?
    check_last_complete(Completion, Com, Completed), % Is this the last to complete?
    at_spawn(Completed, Time1, Elasped2, Real_Task_Data, Task_List, Task_List1,
	Av_Nodes, Acc_Nodes, Av_Nodes1).

develop(join1, Task_Type, Parent, Node, Time, Elasped, Task_Data, Task_List,
	Task_List1, Av_Nodes, Acc_Nodes1, Av_Nodes1) :-
% Treat much the same as spawn
    not_or(Task_Type),
    Node = branch(Parent,*,stat(Su,Fa),_,_), % Know that 2nd slot not used
    Elasped1 is Su + Fa,
    Elasped2 is Elasped + Elasped1, Time1 is Elasped1 + Time, 
    get_task_data(Task_Type, Task_Data, Real_Task_Data),
    Real_Task_Data = task_info(and, pub(Completion,_,_), pri(_,[Com|_],[Target|_])),
    check_target(Node, Target, join1), % defensive programming: expected node?
    check_last_complete(Completion, Com, Completed), % Is this the last to complete?
    at_spawn(Completed, Time1, Elasped2, Real_Task_Data, Task_List, Task_List1,
	Av_Nodes, Acc_Nodes1, Av_Nodes1).

develop(join3, Task_Type, Parent, Node, Time, Elasped, Task_Data, Task_List,   
	Task_List1, Av_Nodes, Acc_Nodes1, Av_Nodes1) :-
    not_or(Task_Type),
    Node = branch(Parent,*,stat(Su,Fa),_,Node_Data), % Know that 2nd slot not used
    Elasped1 is Su + Fa,
    Elasped2 is Elasped + Elasped1, Time1 is Elasped1 + Time, 
    Node_Data = node(join3,_,Depth,_,Next,_,_),
    Next = branch(Node,_,_,_,_), % Initialise parent of Next as well
    get_task_data(Task_Type, Task_Data, Real_Task_Data),
    Real_Task_Data = task_info(and, pub(Completion,_,_), pri(_,[Com|_],_)),
    check_last_complete(Completion, Com, Completed), % Is this the last to complete?
    at_join3(Completed, Depth, Time1, Elasped2, Real_Task_Data, Next, 
	Task_List, Task_List1, Av_Nodes, Acc_Nodes1, Av_Nodes1).

develop(join2, Task_Type, Parent, Node, Time, Elasped, Task_Data, Task_List,   
	Task_List1, Av_Nodes, Acc_Nodes, Av_Nodes1) :-
% Should only encounter join2 if or not allowed under and, not need to synchronise
    is_and(Task_Type),
    Task_Data = task_info(_, pub(_,Parent_Task_Data,_),_),
    % Resume parent task; can get it directly here as no andor
    get_task_type(Parent_Task_Data, Parent_Task_Type),	% Get task type
    % use develop(or,.... to do the dirty work
    develop(or, Parent_Task_Type, Parent, Node, Time, Elasped, 
	Parent_Task_Data, Task_List, Task_List1, Av_Nodes, Acc_Nodes, Av_Nodes1).


/* not_or checks that a Task is not of type or 

   not_or(+Task_Type)
*/

not_or(or) :- write('Error - task type should not be or!'), nl.
not_or(andor).
not_or(and).


/* is_and checks that a Task is of type and

   is_and(+Task_Type)
*/

is_and(and).
is_and(or) :- write('Error - task type should and!'), nl.
is_and(andor) :- write('Error - task type should be and!'), nl.


/* check_target checks that the node (first arguement) is the same as the target 
   node

   check_target(+Node_Data, +Target, +Type)
*/

check_target(Node, Target, Type) :-
    (are_same_node(Node,Target) ->
	true
      ;
	write('Error - target node not what was expected!'), write(' (at '),
	write(Type), write(')'), nl, fail
    ).


/* create_or_av_nodes takes an or-node, travels down the leftmost child,
   and putting the other children on the accumulated nodes list. The type
   of available nodes created (or/andor) depends on the task type

   create_or_av_nodes(+Type, +Node, +Time, +Elasped, +Task_Data, +Task_List_in,
	-Task_List_out, +Av_Nodes_in, +Acc_Nodes, -Av_Nodes_out)
*/

create_or_av_nodes(or, Node, Time, Elasped, *, Task_List, Task_List1, Av_Nodes,
	Acc_Nodes, Av_Nodes1) :-
% or av_nodes
    create_or_nodes(Node, Time, Acc_Nodes, Acc_Nodes1, Left),
    extract_node_type(Left, Type),
    develop(Type, or, Node, Left, Time, Elasped, *, Task_List, Task_List1, 
	Av_Nodes, Acc_Nodes1, Av_Nodes1).

create_or_av_nodes(andor, Node, Time, Elasped, Task_Data, Task_List, Task_List1,
	Av_Nodes, Acc_Nodes, Av_Nodes1) :-
% andor av_nodes
    create_andor_nodes(Node, Time, Task_Data, Acc_Nodes, Acc_Nodes1, Left),
    extract_node_type(Left, Type),
    develop(Type, andor, Node, Left, Time, Elasped, Task_Data, Task_List, 
	Task_List1, Av_Nodes, Acc_Nodes1, Av_Nodes1).

create_or_av_nodes(and, Node, Time, Elasped, Task_Data, Task_List, Task_List1,
	Av_Nodes, Acc_Nodes, Av_Nodes1) :-
% andor av_nodes - may be should not be here
    create_andor_nodes(Node, Time, Task_Data, Acc_Nodes, Acc_Nodes1, Left),
    extract_node_type(Left, Type),
    develop(Type, and, Node, Left, Time, Elasped, Task_Data, Task_List, 
	Task_List1, Av_Nodes, Acc_Nodes1, Av_Nodes1).


/* create_or_nodes creates a list of or available nodes from an or-node. The 
   leftmost node is returned for use (not added to available nodes)

   create_or_nodes(+Node, +Time, +Acc_Nodes_in, -Acc_Nodes_out, -Left_Node)
*/

create_or_nodes(branch(_,Choice,_,_,Nodes), Time, Acc_Nodes, Acc_Nodes1, Left) :-
    Nodes = node(_,_,Depth,_,[Left|Nodes1],_,_),	% could be from or or join2
    Choice = [*|Chs],   % Mark leftmost node as taken
    add_av(Nodes1, or, *, Acc_Nodes, Choice, Chs, Depth, Time, Acc_Nodes1).


/* create_andor_nodes creates a list of andor available nodes from an or-node.
   Returning the leftmost node for use (not added to available nodes).

   create_andor_nodes(+Node, +Time, +Task_Data, +Acc_Nodes_in, -Acc_Nodes_out,
	-Left_Node)
*/

create_andor_nodes(branch(_,Choice,_,_,Nodes), Time, Task_Data, Acc_Nodes,
	Acc_Nodes1, Left) :-
    Nodes = node(_,_,Depth,_,[Left|Nodes1],_,_),
    Choice = [*|Chs],
    wrap_task_data(Task_Data, Task_Data1),
    add_av(Nodes1, andor, Task_Data1, Acc_Nodes, Choice,
	Chs, Depth, Time, Acc_Nodes1).
    % task data used is a andor task data, pointing to its parent task data


/* wrap_task_data wraps an andor task_info layer around task_data if there is
   not already such a layer

   wrap_task_data(+Task_Data, -New_Task_Data) 
*/

wrap_task_data(Task_Data, task_info(andor,Task_Data,*)) :-
     \+ (Task_Data = task_info(andor,_,_)), !.
% only provide wrap if one does not already exist
wrap_task_data(Task_Data, Task_Data).


/* create_and_av_nodes creates a list of and available nodes from an and-node.
   Returning the topmost node for use (not added to available nodes)

   create_and_av_nodes(+Node, +Time, +Task_Data, +Acc_nodes_in,
	-Acc_Nodes_out, -Topmost_And_Task_Data, -Topmost_Node)
*/

create_and_av_nodes(branch(_,Choice,_,_,node(and,_,Depth,Next,Branch_List,_,_)),
	Time, Task_Data, Acc_Nodes, Acc_Nodes1, task_info(and, Public,
	pri(Chs,Completion,Branch_List)), Next) :-
    Public = pub(Completion,Task_Data,_), % 3rd slot filled in in create_and_nodes
    Choice = [*|Chs],  % Topmost node picked
    create_and_nodes(Branch_List, Acc_Nodes, f(Depth,Time,Public,Acc_Nodes1), Completion, Chs).

/* create_spawn2_av_nodes creates a list of and-available nodes from a spawn2
   node, and put them into the accumulated node list in reverse order. The
   difference with create_and_av_nodes is that we may need to add extra "relevant
   completion" info. to the left of those nodes in the spawn2 node

   create_spawn2_av_nodes(+Spawn2_Node, +Time, +Relevant_Completion, +Task_Data, 
	+Acc_Nodes_in, -Acc_Nodes_out, -New_Task_Data, -Next_Node)
*/

create_spawn2_av_nodes(branch(_,Choice,_,_,node(spawn2,_,Depth,Branch_List,Next,_,_)),
	Time, Relevant_Com, Task_Data, Acc_Nodes, Acc_Nodes1, task_info(and, Public,
	pri(Chs,New_Completion,Branch_List)), Next) :-
    Public = pub(Completion,Task_Data,_), % 3rd slot filled in in create_and_nodes
    Choice = [*|Chs],  % Topmost node picked
    create_and_nodes(Branch_List, Acc_Nodes, f(Depth,Time,Public,Acc_Nodes1), 
	New_Completion, Chs),
    % Add the relevant completions to the left
    append(Relevant_Com, New_Completion, Completion).

/* create_and_nodes creates a list of and available nodes, and adds them
   (bottom to top) to the accumulated nodes list. Top level only, needed
   because topmost node is not placed on list.

    create_and_nodes(+Branch_List, +Acc_Nodes_in, +f(+Depth,+Time,?Public,
	-Acc_Nodes_out), ?Completion, ?Choice)
*/

create_and_nodes([], Acc_Nodes, f(_,_,pub(_,_,*),Acc_Nodes), [_], []).
/* Base case - Branch List empty ==> no join node, one unsuccessful branch */

create_and_nodes([Branch], Acc_Nodes, Data, Completion, Chs) :-  
% Only one element in the list, could be join or spawn
    !, fill_parent(Branch, Node),  % hack for setting parent of child of spawn/join1
    determine_node_type(Node, Type),	% Is this a join or spawn?
    Completion = [_|Coms],
    check_is_join(Type, Acc_Nodes, Data, Completion, Node, Chs, Coms).

create_and_nodes([Branch|Rest], Acc_Nodes, Data, Completion, Chs) :-
    fill_parent(Branch, Spawn),
    Completion = [_|Coms],
    create_and_nodes1(Rest, Acc_Nodes, Data, Completion, Spawn, Chs, Coms).


/* create_and_nodes1 is the non-top level of create_and_nodes. Note Acc_Nodes_in 
   is used as an accumulator

   create_and_nodes1(+Rest_of_Branch_List, +Acc_Nodes_in, +f(+Depth,+Time,?Public,
	-Acc_Nodes_out), ?Completion, +Start_Node, -Rest_of_Choice, -Rest_of_Completion)
*/

create_and_nodes1([Branch], Acc_Nodes, Data, Completion, Start_Node, [Ch|Chs], Coms) :- 
% Last element in list, could be join or (unsucessful) spawn
    !, fill_parent(Branch, Node),  % hack to set-up parent to the child node of a spawn node
    determine_node_type(Node, Type),
    Coms = [_|Coms1],
    Data = f(Depth,Time,Public,_),
    check_is_join(Type, [node(and,Start_Node,task_info(and,Public,pri(Chs,Coms,[Branch])),
	Ch, Completion, Depth, Time)|Acc_Nodes], Data, Completion, Node, Chs, Coms1).

create_and_nodes1(Spawns, Acc_Nodes, Data, Completion, Start_Node, [Ch|Chs], Coms) :-
    Spawns = [Branch|Rest], Coms = [_|Coms1],
    fill_parent(Branch, Spawn),
    Data = f(Depth,Time,Public,_),
    create_and_nodes1(Rest, [node(and,Start_Node,task_info(and,Public,pri(Chs,Coms,Spawns)),
	Ch,Completion,Depth,Time)|Acc_Nodes], Data, Completion, Spawn, Chs, Coms1).


/* fill_parent sets the spawn/join1 node into the parent slot of its child. 
   This is a hack needed to fix a problem with uninstantiated parent. It 
   returns the "data" part of the node as the second arguement to be 
   compatable with existing code

   fill_parent(+Node, -Node_Data)
*/

fill_parent(Node, Node_Data) :- 
    Node = branch(_,_,_,_,Node_Data),
    Node_Data = node(_,_,_,_,branch(Node,_,_,_,_),_,_).


/* check_is_join checks if the last node of an and branchlist is a join or not.
   If so, no available node are to be added to the accumulated node list. 
   Otherwise, the node has to be added

   check_is_join(+Node_Type, +Acc_Nodes, +Data, ?Completion, +Node, -Rest_of_Choice,
	-Rest_of_Completion)
*/

check_is_join(join1, Acc_Nodes, f(_,_,pub(_,_,Node),Acc_Nodes),_,Node,[],[]).
check_is_join(spawn, Acc_Nodes, f(Depth,Time,Public,[node(and,Node,task_info(and,
	Public,pri([Ch],[Com],[])),Ch,Completion,Depth,Time)|Acc_Nodes]), Completion,
	Node, [Ch], [Com]) :-
% Need to add node to list
    Public = pub(_,_,*).  % No join node - marked as "*"


/* at_spawn deals with an and task which has reached its target spawn/join1
   node. It tries to grab the next piece of available node to its right,
   or the branch after the join if it is the last and task of the CGE to
   complete. Otherwise, it terminates.

   at_spawn(+Completed, +Time, +Elasped, +Task_Data, +Task_List_in,
	-Task_List_out, +Av_Nodes_in, +Acc_Nodes, -Av_Nodes_out)
*/

at_spawn(true, Time, Elasped, task_info(_,pub(_,Parent_Task_Data,Join),pri(_,
	[Time|_],_)), Task_List, Task_List1, Av_Nodes, Acc_Nodes, Av_Nodes1) :-
% Completed, carry on!
    (Join \== *  ->  /* Did the CGE succeed? */
	Join = node(_,_,_,_,Next,_,_),	% Get Next node
	extract_node_type(Next, Type), 
	get_task_type(Parent_Task_Data, Parent_Task_Type),  % Restart Parent
	develop(Type, Parent_Task_Type, _, Next, Time, Elasped, Parent_Task_Data,
		Task_List, Task_List1, Av_Nodes, Acc_Nodes, Av_Nodes1)
      ;  % Otherwise node did not succeed, terminate task
	time(Int), Terminated is Time + Int,  % Get overhead and add it
	insert_task(task(@,*,Terminated,Elasped), Task_List, Task_List1),
	revzap(Acc_Nodes, [], Ordered_Acc),
	insert_nodes(Av_Nodes, Ordered_Acc, Av_Nodes1)
    ).

at_spawn(false, Time, Elasped, Task_Data, Task_List, Task_List1, Av_Nodes, 
	Acc_Nodes, Av_Nodes1) :-
% Not last and task of CGE to complete, freeze it
    insert_task(task(*, Task_Data, Time, Elasped), Task_List, Task_List1),
    % '*' marks task as a  spawn/join freeze
    revzap(Acc_Nodes, [], Ordered_Acc),
    insert_nodes(Av_Nodes, Ordered_Acc, Av_Nodes1).

    
/* get_task_data returns the "real" task_data from the task_data. This is 
   itself except for andor tasks, which is stored inside the task-data

   get_task_data(+Task_Type, +Task_Data, -Real_Task_Data)
*/

get_task_data(and, Task_Data, Task_Data).
get_task_data(or, Task_Data, Task_Data).
get_task_data(andor, task_info(andor,Task_Data,_), Task_Data).

/* get_task_type gets the task type of a task data

   get_task_type(+Task_Data, -Task_Type)
*/

get_task_type(*, or).  /* or does not have a task data body */
get_task_type(task_info(Type,_,_), Type).


/* check_last_complete checks that Element is the only element that may be not 
   instantiated in List. Element is not instantiated (Element assumed to be
   in the list)

   check_last_complete(+List, ?Element, -Completed)
*/

check_last_complete([],_,true).
check_last_complete([E1|L], E, Completed) :-
    (nonvar(E1) ->  
	check_last_complete(L, E, Completed)
      ; /* otherwise E1 is uninstantiated */
	(E1 == E ->	   check_last_complete(L, E, Completed)
			;  Completed = false  /* if not the same, return false */
	)
    ).


/* at_join3 deals with an and-task which has reached a join3 node. This is 
   different from at_spawn because no other task will come and pick up the 
   work following join3. A special join3 available node may need to be created.

   at_join3(+Completed, +Depth, +Time, +Elasped, +Task_Data, +Next, +Task_List_in,
	-Task_List_out, +Av_Nodes_in, +Acc_Nodes, -Av_Nodes_out)
*/

at_join3(true, _Depth, Time, Elasped, task_info(and,pub(_,Parent_Task_Data,_),_),
	Next, Task_List, Task_List1, Av_Nodes, Acc_Nodes, Av_Nodes1) :-
% We can carry on
    extract_node_type(Next, Type), get_task_type(Parent_Task_Data, Parent_Task_Type),
    develop(Type, Parent_Task_Type, _, Next, Time, Elasped, Parent_Task_Data,
	Task_List, Task_List1, Av_Nodes, Acc_Nodes, Av_Nodes1).

at_join3(false, Depth, Time, Elasped, task_info(and,pub(Completion,Parent_Task_Data,
	_),_), Next, Task_List, Task_List1, Av_Nodes, Acc_Nodes, Av_Nodes1) :-
% Freeze task and wait
    insert_task(task(join3,task_info(and,pub(Completion,Parent_Task_Data,Next),
	Depth),Time,Elasped), Task_List, Task_List1),
    % create a special "join3" frozen task. Note unusual usuage of the Task_Data slot
    revzap(Acc_Nodes, [], Ordered_Acc),
    insert_nodes(Av_Nodes, Ordered_Acc, Av_Nodes1).


/* create_list creates an empty list of N elements */
create_list(0, []):- !.
create_list(N, [_|List]) :-
    N1 is N - 1,
    create_list(N1, List).


/* add_av adds  nodes from Branch_List to the Acc_Nodes list in right to left 
   order. The various data slots are also filled in. Choice is created.

   add_av(+Branch_List, +Type, +Task_Data, +Acc_Nodes_in, +Choice, -Chs, +Depth,
	+Time, -Acc_Nodes_out)
 */

add_av([],_,_,Acc_Nodes,_,[],_,_,Acc_Nodes). /* no more nodes to add */
add_av([Node|Nodes], Type, Task_Data, Acc_Nodes1, Choice, [Ch|Chs], Depth, Time, Acc_Nodes2):-
% Ch is the current Choice elelment 
    add_av(Nodes, Type, Task_Data, [node(Type,Node,Task_Data,Ch,Choice,Depth,Time)
	|Acc_Nodes1], Choice, Chs, Depth, Time, Acc_Nodes2). /* next branch */


/* insert_task insert a new task into the task_list, at the correct time position */

insert_task(Task, [], [Task]):- !. /* if task_list is empty, just put task in */
insert_task(Task, [Task1|Tasks],Tasks1):-
    Task = task(_,_,Time,_), Task1 = task(_,_,Time1,_),
    ( (Time > Time1, !,
           insert_task(Task,Tasks,Tasks2),
           /* go on to next task in list */
           Tasks1 = [Task1|Tasks2]
      )
     ;(Tasks1 = [Task,Task1|Tasks])
     ).


/* insert_nodes insert an available node into it's proper place */

insert_nodes([], Acc_Nodes, Acc_Nodes) :- !.
insert_nodes(Av_Nodes, [], Av_Nodes) :- !.
insert_nodes(Av_Nodes, Acc_Nodes, Av_Nodes1):-
    !, Av_Nodes = [Node1|Av_Nodes2],
    Acc_Nodes = [Node2|Acc_Nodes2],
    node(_,_,_,_,_,_,Time1) = Node1, /* get out Time for Node1 */
    node(_,_,_,_,_,_,Time2) = Node2,
    ( (Time2 < Time1, !, /* are we at right position for the first node of Acc_Nodes ? */
          insert_nodes(Av_Nodes, Acc_Nodes2, Av_Nodes3), /* yes */
          Av_Nodes1 = [Node2|Av_Nodes3]
      )
     ;(insert_nodes(Av_Nodes2, Acc_Nodes, Av_Nodes3), /* no, try next Av_Node in list */
       Av_Nodes1 = [Node1|Av_Nodes3]
      )
    ).


/* nextmove is invoked after the freezing of a task, and is used to determine
   what the dynamic simulator shoould do next.

   nextmove(+Interval, +Task_List, +Av_Nodes, +Statistics_in, -Statistics_out,
	+History_in, -History_out, +Number_of_idle_workers, +Strategy)
*/

nextmove(Int, Task_List, Av_Nodes, Stat, Stat1, Hist, Hist1, N, Strat):-
    N =\= 0, /* are there processors available ? */
    pick(Av_Nodes, Work_Node, Av_Nodes1), /* pick a node to work on from the Av_Nodes */
    /* if there are no available nodes, this would fail */
    check_runnable(Work_Node, New_Work_Node, Av_Nodes1, Av_Nodes2),
    % checks if Work_Node is runnable - if it is a join3 node, and some of the
    % and-tasks have not completed yet, it is not - an alternative node is found
    % if possible, otherwise fails  
    New_Work_Node = node(Type, _Start_Node, _Task_Data, Ch, _Task_Dependent, _Depth, Time),
    /* make sure node is eligible to be ran (i.e. it happens before the finishing time of shortest task) */
    comparing(Task_List, Time),
    Ch = *, /* mark Position as taken */
    N1 is N - 1, /* one less processor available */
    (Type \== backtrack ->
	travel_down(Int, New_Work_Node, Time, Task_List, Av_Nodes2, N1, Strat,
		Hist, Hist1, Stat, Stat1) 
       ;
	travel_up(Int, New_Work_Node, Time, Task_List, Av_Nodes2, N1, Strat,
		Hist, Hist1, Stat, Stat1)
    ), !.

nextmove(Int, Task_List, Av_Nodes, Stat, Stat1, Hist, Hist1, N, Strat):-
    (Task_List = [] -> /* if there are no outstanding tasks, we've finished */
        Stat = Stat1, Hist = Hist1
      ; 
	/* otherwise, carry on */
	extend_task(Int, Task_List, Task_List1, Av_Nodes, Av_Nodes1, Hist, Hist2,
		Stat, Stat2, Condition),
	% Unfreeze earliest frozen task, and develop it further
	at_end_of_subtask(Condition, Int, Task_List1, Av_Nodes1, N, Strat, Hist2,
	       Hist1, Stat2, Stat1)
    ), !.



/* at_end_of_subtask deals with the end of a subtask

   at_end_of_subtask(+Condition, +Interval, +Task_List, +Available_Nodes,
	+Number_of_Processors, +Strategy, +History_in, -History_out, 
	+Statistics_in, -Statistics_out)
*/

at_end_of_subtask(continue, Int, Task_List, Av_Nodes, N, Strat, Hist, Hist1, Stat, Stat1) :-
/* reached the end of a subtask only, carry on */
    nextmove(Int, Task_List, Av_Nodes, Stat, Stat1, Hist, Hist1, N, Strat).


at_end_of_subtask(finish(Time), Int, Task_List, Av_Nodes, N, Strat, Hist, Hist1, 
	Stat, Stat1) :-
/* at the end of a task */
    (pick(Av_Nodes, Strat, Work_Node, Av_Nodes1, Task_List) ->
    % Try to pick a new available node to work with

	Work_Node = node(Type,_,_, *, _,_, Time2),
	% Get Time2 and Type, and mark Postion as explored (*)
	(Time > Time2 -> /* is the node created before end of the task ? */
	     Time1 is Time /* reschdule node to start at end of task */
           ; Time1 is Time2 
           /* if not, use time of creation */
        ),
	(Type \== backtrack ->		% Need to treat backtrack specially

	      travel_down(Int, Work_Node, Time1, Task_List, Av_Nodes1, N, Strat, 
		   Hist, Hist1, Stat, Stat1) 
	    ;
	      travel_up(Int, Work_Node, Time1,  Task_List, Av_Nodes1, N, Strat,
		   Hist, Hist1, Stat, Stat1)
	)

      ;

	/* pick failed - no nodes are available */
	N1 is N + 1, /* one more processor has become available */
	nextmove(Int, Task_List, Av_Nodes, Stat, Stat1, Hist, Hist1, N1, Strat)).
        
/* travel_down starts at Work_Node, and explores the shape-tree by going down

   travel_down(+Interval, +Work_Node, +Time, +Task_List, +Available_Nodes_in, 
	+Number_of_Processors, +Strategy, +History_in, -History_out, 
	+Statistics_in, -Statistics_out)
*/

travel_down(Int, node(Type, Start_Node, Task_Data,_, _Choice, _Depth,_), Time, Task_List,
	Av_Nodes, N, Strat, hist(In,Out,Num), Hist, Stat, Stat1) :- 
   get_next_node(Start_Node, Node, Type, RootParent), 
   get_task_type(Task_Data,Task_Type),
   update(In, In1, Time),
   update_num(+, Num, Num1, Time),  % update histories to reflect a new task started
   explore(Task_Type, Int, RootParent, Node, Time, Task_Data, Task_List, 
	Task_List2, Av_Nodes, Av_Nodes3, Stat, Stat2),
   nextmove(Int, Task_List2, Av_Nodes3, Stat2, Stat1, hist(In1,Out,Num1), Hist, N, Strat).


/* travel_up starts with an available backtrack node, so it travels up the tree

   travel_up(+Interval, +Work_Node, +Time, +Task_List, +Available_Nodes_in, 
	+Number_of_Processors, +Strategy, +History_in, -History_out, 
	+Statistics_in, -Statistics_out)
*/

travel_up(Int, node(_,Node,Task_Data,_,_,_,_), Time, Task_List, Av_Nodes, N, 
	Strat, hist(In,Out,Num), Hist, Stat, Stat1) :-
   update(In, In1, Time),
   update_num(+, Num, Num1, Time),  % update histories to reflect a new task started
   Time1 is Time + Int,		% Add overhead
   Stat2 is Stat + Int,
   extend_task(Int, [task(Node,Task_Data,Time1,0)|Task_List], Task_List1, Av_Nodes,
	Av_Nodes1, hist(In1,Out,Num1), Hist1, Stat2, Stat3, Condition),
   % we go up by making the node into a dummy task and extend it
   at_end_of_subtask(Condition, Int, Task_List1, Av_Nodes1, N, Strat, Hist1, Hist,
	Stat3, Stat1).


/* get_next_node gets the node that is to be the root of the subtree to be
   explored. This is different from the Start_Node in and-available nodes.
   It also returns root parent to explore what to use for the parent of the
   root

   get_next_node(+Start_Node, -Node, +Type, -RootParent)
*/

get_next_node(Start_Node, Node, Type, RootParent) :-
    (Start_Node = branch(_,_,_,_,_) -> % Is Start_Node from an and-node?
    % Would be node/7 if it was
	Node = Start_Node,  % No, so Start_Node is Node
	(Type \== join3 -> RootParent = @ ;true)
	% If node is a join3 node, do not instantiate RootParent
      ;		/* otherwise need to get next node */
	Start_Node = node(_,_,_,_,Node,_,_) % RootParent left untouched
    ).

/* trim_list is used by check_numbers for list-management */

trim_list(_, [], []):- !. /* ran out of list */
trim_list(Time, [Time1-Numbers|Rest], List):-
    ( (Time1 > Time, !, 
          List = [Time1-Numbers|Rest1], /* keep this element */
          trim_list(Time, Rest, Rest1) /* trim remainder of list */
      )
     ;List = [] /* throw away rest of list */
    ).
 

/* extend_task extends the earliest frozen task in a task_list, creating a new 
   task (if the task does not finish), and also updates history and number of 
   processors if needed

   extend_task(+Interval, +Task_List_in, -Task_List_out, +Available_Nodes_in,
	-Available_Nodes_out, +History_in, -History_out, +Stat_in, -Stat_out,
	-Condition)
*/
      
extend_task(Int, [Task|Task_List], Task_List1, Av_Nodes, Av_Nodes1, Hist, Hist1, 
	Sys, Sys1, Condition):-
    Task = task(Parent, Task_Data, Time, Elasped),
    (nonvar(Parent), Parent = branch(_, Choice,_,_, node(Type,_,_,_, Nodes, _, Ex_Nodes)) ->
    /* fails if at local root or the possible end of and-tasks (join3 or *) */

       (find_brother(Type, Choice, Nodes, Node, Av_Nodes, Av_Nodes2) -> 
       /* fails if Type not or, or no undeveloped node exists in Nodes */

	     get_task_type(Task_Data, Task_Type),	% Use old task-data
	     extract_node_type(Node, Node_Type),	% could be or/tip
             develop(Node_Type, Task_Type, Parent, Node, Time, Elasped, Task_Data,
                      Task_List, Task_List1, Av_Nodes2, [], Av_Nodes1),
             Hist = Hist1, Condition = continue, Sys1 is Sys

         ;     
	     /* no available or-alternatives, need to move up */
	     try_move_up(Type, Task, Int, Ex_Nodes, f(Task_List,Task_List1,
		 Av_Nodes, Av_Nodes1,Hist,Hist1,Sys,Sys1,Condition))
	)
     ;
     /* Parent did not match branch/5 - at possible end of task */
       deal_with_end_of_task(Parent, Int, Task, f(Task_List, Task_List1, Av_Nodes,
	    Av_Nodes1, Hist, Hist1, Sys, Sys1, Condition))
    ).

/* check_at_root checks to see if the task is at the local root, setting AtRoot
   and New_Time accordingly. If below a spawn node, we also need to set the 
   appropriate completion field (we have backtrack to the local-root)

   check_at_root(+Node, +Interval, +Time, -New_Time, -AtRoot)
*/
check_at_root(@, Int, Time, Time1, true) :- !, Time1 is Time + Int. 
/* Yes, add in Int to get time of completetion of task right */
check_at_root(_Parent, _, Time, Time, false).


/* deal_with_end_of_task deals with possible end of tasks (@,*,join3)

   deal_with_end_of_task(+End_Task_Type, +Interval, +task(_,+Task_Data,+Time,
	+Elasped), +f(+Task_List_in, -Task_List_out, +Av_Nodes_in, -Av_Nodes_out,
	+Hist_in, -Hist_out, +Stat_in, -Stat_out, -Condition))
*/

deal_with_end_of_task(@, Int, task(_,_,Time,Elasped),f(Task_List,Task_List,
	Av_Nodes,Av_Nodes,hist(In,Out,Num),Hist,Stat,Stat1,finish(Time)) ) :-
% At a true end of task. Note that the overhead Int has already been added to Time
% previously. Here we just add to the Statistics, and update the histories
    Stat1 is Stat + Int,
    asserta(duration(Elasped)),	   % Record task
    Hist = hist(In,Out1,Num1),
    update(Out,Out1,Time), 
    update_num(-,Num,Num1,Time).

deal_with_end_of_task(*, Int, task(_,task_info(_,Public,Private), Time, Elasped),
	Data) :-
/* At a possible end to an and-task. That is, we have hit the target node. The
  and-task only terminates if it can't start a right sibling, and that it is 
  not the last and-task of the CGE to hit a target node
*/
   Public = pub(Completion,_,_), 
   Private = pri(_,[Time|_],_),  
   % Put in the correct time for completion of this part of the task
   % Note this includes the overhead time as it can be used for pickable
   % time for a backtrack node 
   check_complete(Completion, Completed),
   % Note that if Completed, this task must be the last to completed.
   continue_task(Completed, Int, Public, Private, Time, Elasped, Data).

deal_with_end_of_task(join3, Int, task(_, task_info(_,pub(Completion,
	Parent_Task_Data,Next),Depth), Time, Elasped), f(Task_List,Task_List1,
	Av_Nodes,Av_Nodes1,Hist,Hist,Stat,Stat, continue) ) :-
% We are at a task that has hit join3 and had to suspend
   (check_join3_complete(Completion) ->	% special for join3, does not check last element
	% The and-tasks before have completed during the freeze, can carry on...
	extract_node_type(Next, Type), get_task_type(Parent_Task_Data, Parent_Task_Type),
	develop(Type, Parent_Task_Type,_, Next, Time, Elasped, Parent_Task_Data,
	    Task_List, Task_List1, Av_Nodes, [], Av_Nodes1)
      ;		/* otherwise, need to create join3_av_node */
	Terminated is Time + Int,
	insert_task(task(@,*,Terminated,Elasped), Task_List, Task_List1),
	/* ready the task for termination on next unfreeze */
	insert_nodes(Av_Nodes, [node(join3,Next,Parent_Task_Data,*,Completion,
	     Depth,Time)], Av_Nodes1)
	% Create a join3 av_node and push it onto the earliest possible time it
	% can be completed, i.e. now.
   ).

/* continue_task is called by deal_with_end_of_task(*,...) to continue an and-
   task. The task will either continue (restoring the parent task) after the CGE 
   if it is the last to complete, or try to pick an alternative sibling and-task 
   to the right. If it fails, the task terminates.

   continue_task(+Completed, +Int, +Public, +Private, +Time, +Elasped, +Data)
*/

continue_task(true, Int, pub(_,Parent_Task_Data,Join),_, Time, Elasped, Data) :-
    (Join \== * ->	% Is there a Join node? i.e. a successful CGE ?

	Data = f(Task_List,Task_List1,Av_Nodes,Av_Nodes1,Hist,Hist,Stat,Stat,continue),
	Join = node(_,_,_,_,Next,_,_),
	extract_node_type(Next, Type),
	get_task_type(Parent_Task_Data, Task_Type),
	develop(Type, Task_Type,_, Next, Time, Elasped, Parent_Task_Data, 
	     Task_List, Task_List1, Av_Nodes, [], Av_Nodes1)
     ;
	% No Join node. Must terminate - put to sleep as a terminating task
	Time1 is Time + Int,
	Data = f(Task_List,Task_List1,Av_Nodes,Av_Nodes,Hist,Hist,Stat,Stat,continue),
	insert_task(task(@,*,Time1,Elasped), Task_List, Task_List1)
    ).

continue_task(false, Int,_, pri(Chs, _, TargetTail), Time, Elasped, Data) :-
    (get_unclaimed(Chs, TargetTail, branch(_,_,_,_,New_Node)) ->
    /* get the first unclaimed sibling node to the right; fail if none */

	Data = f(Task_List,Task_List1,Av_Nodes,Av_Nodes1,Hist,Hist,Stat,Stat,continue),
	New_Node = node(_,_,_,_,Next,_,_),
	extract_node_type(Next, Type),
	remove_av(New_Node, Av_Nodes, Av_Nodes2, Task_Data),
	% Remove from available nodes, and get its task data
	develop(Type, and,_, Next, Time, Elasped, Task_Data, Task_List, 
	     Task_List1, Av_Nodes2, [], Av_Nodes1)
     ;
	% No right siblings, terminate
	Time1 is Time + Int,
	Data = f(Task_List,Task_List1,Av_Nodes,Av_Nodes,Hist,Hist,Stat,Stat,continue),
	insert_task(task(@,*,Time1,Elasped), Task_List, Task_List1)
    ).

   
/* try_move_up tries to move a task up a shape-tree, to an extra-node, or the
   parent of the current node. Need to deal with special cases.

   try_move_up(+Node_Type, +Task, +Interval, +Extra_Node, +Data)
*/

try_move_up(spawn, Task, Int, Ex_Nodes, Data) :-
    Task = task(_Parent, Task_Data, Time,_),
    (is_dummy_and_task(Task_Data) ->	% Is the and-task a dummy task ?
					% (i.e. backtracking from outside CGE)
	move_up(Ex_Nodes, Task, Int, Task_Data, Data)   % Dummy, so can move up
     ;
	Task_Data = task_info(and, pub(Completion, Parent_Task_Data,_), pri(_,Coms,_)),
	get_previous_element(Coms, Completion, Time_of_Completion),
	/* this check to see if the closest left and-task have completed or not.
	   If it has completed before the current time, we can safely backtrack
	   up. Otherwise may need to create a special "backtrack available node"
	*/
	(var(Time_of_Completion) ->	% If it is a variable, the previous task
					% definitely have not completed.
	     create_backtrack_av_node(Task, Time_of_Completion, Int, Data)
	  ;		% otherwise, need to check actual time....
	     (Time >= Time_of_Completion ->	% Did completion of left sibling
						% and-task occur before we got here?
		 move_up(Ex_Nodes, Task, Int, task_info(and,pub(Completion,
		     Parent_Task_Data,*),pri(*,[Time_of_Completion|Coms],*)), Data)
	      ;
	      /* otherwise, create backtrack available node */
		 create_backtrack_av_node(Task, Time_of_Completion, Int, Data)
	     )
	)
    ).

try_move_up(or, Task, Int, Ex_Nodes, Data) :-
    Task = task(_,Task_Data,_,_),	% get Task_Data to please format of move_up
    move_up(Ex_Nodes, Task, Int, Task_Data, Data).

try_move_up(join1, Task, Int, Ex_Nodes, Data) :-
    Task = task(_,Task_Data,_,_),
    move_up(Ex_Nodes, Task, Int, task_info(and,pub([*],Task_Data,*),
	pri([],[*],[*]) ), Data).
    % wrap a dummy and-node around the current task

try_move_up(join2, Task, Int, Ex_Nodes, Data) :-
    Task = task(_,Task_Data,_,_),
    move_up(Ex_Nodes, Task, Int, task_info(and,pub([*],Task_Data,*),
	pri([],[*],[*]) ), Data).

try_move_up(join3, Task, Int, Ex_Nodes, Data) :-
    Task = task(_,Task_Data,_,_),
    move_up(Ex_Nodes, Task, Int, task_info(and,pub([*],Task_Data,*),
	pri([],[*],[*]) ), Data).

try_move_up(spawn2, Task, Int, Ex_Nodes, Data) :-
    Task = task(_,Task_Data,_,_),
    move_up(Ex_Nodes, Task, Int, Task_Data, Data).
    % No need to change task - if task is not dummy, spawn2 have no Com element

try_move_up(and, Task, Int, Ex_Nodes, Data) :-
    Task = task(_,task_info(_,pub(_,Parent_Task_Data,_),_),_,_),
    % revert to Parent_Task_Data
    move_up(Ex_Nodes, Task, Int, Parent_Task_Data, Data).


/* move_up moves a task up a shape tree to the current node's parent, or to its
   extra node, if there is one. Task is just used to convienently carry the
   Parent node, Time and Elasped

   move_up(+Ex_Nodes, +Task, +Interval, +Task_Data, +Data)
*/

move_up(*, task(Node,_,Time,Elasped), Int, Task_Data, Data) :-
% There is no extra node. So we move up to the parent node
    !,     Node = branch(Parent,_,_,stat(Su,Fa),_),
    Elasped2 is Su + Fa, Time1 is Time + Elasped2,
    Elasped1 is Elasped + Elasped2,
    (nonvar(Parent) ->
    	(check_at_root(Parent, Int, Time1, Time3, AtRoot),
    	(AtRoot ->		Type = or
			     ;  Parent = branch(_,_,_,_,node(Type,_,_,_,_,_,Ex_Nodes))
    	),	% If at root, cannot go further up, treat as or-node to get node suspended
	% Otherwise, just get the node type of parent
	get_further_up_case(Type, Case_Type),
	try_move_further_up(Case_Type, task(Parent,Task_Data,Time3,Elasped1), Int, Ex_Nodes, Data) )

     ;  (Task_Data = task_info(_,pub(Completion,_,_),pri(_,Coms,_)),
	Coms = [Time1|_],
	get_previous_element(Coms,Completion,Time_of_Completion),
	create_backtrack_av_node(task(Node,Task_Data,Time1,Elasped1),Time_of_Completion,Int,Data)
	% Parent is a variable ==> we have backtracked to a spawn node through
	% a failed CGE. Create a backtrack available node, and also indicate 
	% completion of this segment
	)
    ).

move_up(Ex_Nodes, task(branch(GrandParent,_,_,Up,_),_,Time,Elasped),_, Task_Data,
	f(Task_List,Task_List1,Av_Nodes,Av_Nodes1,Hist,Hist,Sys,Sys,continue) ) :-
% There is an extra node, move to it and develop it
    Ex_Nodes = node(Type,stat(Su,Fa),_,_,_,_,_),	% Get the extra stats.
    Elasped2 is Su + Fa, Time1 is Time + Elasped2,
    Elasped1 is Elasped + Elasped2,
    New_Parent = branch(GrandParent,_,stat(0,0),Up,Ex_Nodes),
    % create a new parent to wrap around extra node
    get_task_type(Task_Data, Task_Type),
    develop(Type, Task_Type, GrandParent, New_Parent, Time1, Elasped1, Task_Data,
	Task_List, Task_List1, Av_Nodes, [], Av_Nodes1).


/* get_further_up_case is used to determine the first arguement of try_move_further_up,
   avoiding creation of choice-points and use of cut
*/

get_further_up_case(spawn, spawn).
get_further_up_case(or, or).
get_further_up_case(join2, or).  % treat as or-par node!
get_further_up_case(spawn2, general(spawn2)).
get_further_up_case(and, general(and)).
get_further_up_case(join1, general(join1)).
get_further_up_case(join3, general(join3)).


/* mark_fail_complete fills in the Complete slot if task have just finished
   working on an and-task that lead to failure (by definition of this 
   simulator, must be rightmost task in that CGE
*/

mark_fail_complete([Time], *, Time) :- !. 
/* if failure, must have only 1 element in complete_tail, and Join must be
   *, so instantiate element to Time
*/
mark_fail_complete(_, _, _).

/* try_move_further_up tries to move a task up further.

   try_move_further_up(+Case_Type, +Task, +Interval, +Extra_Nodes, +Data)
*/

try_move_further_up(spawn, Task, Int, Ex_Nodes, Data) :-
    Task = task(_,Task_Data,Time,_),
    (is_dummy_and_task(Task_Data) ->		% Is task a dummy one?

	move_up(Ex_Nodes, Task, Int, Task_Data, Data)	% Yes, can move up
      ; 
	/* otherwise, need to check if previous left and-task finished or not */
	Task_Data = task_info(and,pub(Completion,Parent_Task_Data,Join),pri(_,Coms,_)),
	mark_fail_complete(Coms, Join, Time),
	get_previous_element(Coms, Completion, Time_of_Completion),
	(var(Time_of_Completion) ->
	      Data = f(Task_List,Task_List1,Av_Nodes,Av_Nodes,Hist,Hist,Sys,Sys,continue),
	      insert_task(Task, Task_List, Task_List1)
	      % This is different from try_move_up, where an backtrack_availble
	      % node is created immediatly. Here we need to freeze before we
	      % know what to do
	    ;		/* otherwise nonvar(Time_of_Completion) */
	      (Time >= Time_of_Completion ->
		  move_up(Ex_Nodes, Task, Int, task_info(and,pub(Completion,
			Parent_Task_Data,*),pri(*,[Time_of_Completion|Coms],*)), Data)
		;
		  create_backtrack_av_node(Task, Time_of_Completion, Int, Data)
	      )
	)
    ).

try_move_further_up(or, Task,_,_, f(Task_List,Task_List1,Av_Nodes,Av_Nodes,
	Hist,Hist,Sys,Sys,continue) ) :-
% At an or-node, cannot go further up, freeze task
    insert_task(Task, Task_List, Task_List1).

try_move_further_up(general(Type), Task, Int, Ex_Nodes, Data) :-
% general `catch-all' case
    try_move_up(Type, Task, Int, Ex_Nodes, Data).

/* get_previous_element locates the element just before the tail of a list

   get_previous_element(+Tail, +List, -Element)
*/

get_previous_element(Tail, List, Element) :-
    length(Tail, Length1),
    length(List, Length2),
    Position is Length2 - Length1,
    get_element(Position, List, Element).


/* get_element returns the Position'th element of List. It assumes that Position
   lies within the List

   get_element(+Position, +List, -Element)
*/

get_element(1, [E|_], E).
get_element(N, [_|L], E) :-
    N1 is N - 1,
    get_element(N1, L, E).


/* is_dummy_and_task suceeds if task is a dummy and-task

   is_dummy_and_task(+Task_Data)
*/

is_dummy_and_task(task_info(and,pub([*],_,_),_) ).


/* check_complete checks if a CGE have been completed.

   check_complete(+List, -Completed)
*/

check_complete([], true).
check_complete([E|L], Completed) :-
    (nonvar(E) ->
	check_complete(L, Completed)	; Completed = false
    ).


/* get_unclaimed gets the leftmost piece of unclaimed work from the and-task,
   from the same CGE. Fails if no work available

   get_unclaimed(+Choice, +Branch_List, -Selected_Node)
*/

get_unclaimed([],_,_) :- !, fail.
get_unclaimed([Ch|Chs], [Node|Nodes], Selected_Node) :-
    (var(Ch) ->

	Selected_Node = Node,	% claim it
	Ch = *
      ;
	get_unclaimed(Chs, Nodes, Selected_Node)
    ).


/* create_backtrack_av_node creates a backtrack available node, which is 
   basically a task that waiting to be able to be backtracked, it also 
   set the current task up for termination. Pickable_Time is the actual
   time this node can be picked (may still not be uninstantiated)

   create_backtrack_av_node(+Task, +Pickable_Time, +Interval, +Data)
*/

create_backtrack_av_node(task(Node,Task_Data,Time,Elasped), PTime, Int, f(Task_List,
	Task_List1,Av_Nodes,Av_Nodes1,Hist,Hist,Sys,Sys,continue) ) :-
    create_backtrack_av_node1(Node, Task_Data, Time, PTime, Av_Nodes, Av_Nodes1),
    Time1 is Time + Int,
    Task = task(@,*,Time1,Elasped),	% terminate this task
    insert_task(Task, Task_List, Task_List1).


/* create_backtrack_av_node1 actually creates the available node, and put it
   onto the available nodes list. Time is the earliest time this node can
   possibly be picked (must be equal to or less than Pickable_Time)

   create_backtrack_av_node1(+Node, +Task_Data, +Time, ?Pickable_Time, 
	+Available_Nodes_in, -Available_Nodes_out)
*/

create_backtrack_av_node1(Node, Task_Data, Time, PTime, Av_Nodes, Av_Nodes1) :-
    Node = branch(_,_,_,_,node(_,_,Depth,_,_,_,_)),	% Get Depth
    (var(PTime) -> Time1 is Time ;Time1 is PTime),	% use for inserting node
    insert_nodes(Av_Nodes, [node(backtrack,Node,Task_Data,*,PTime,Depth,
	Time1)], Av_Nodes1).


/* pick/3 zaps up nodes "eagerly", i.e. it picks the first one created (i.e. same as fifo) */

pick([Work_Node|Back], Work_Node, Back).


/* pick/5 selects from Av_Nodes the Node to work with, with different strategies
   Also join3/backtrack nodes are idscarded if they are not runnable. Fail 
   if no nodes can be selected

   pick(+Available_Nodes, +Strategy, +Work_Node, +Task_List)
*/

pick([],_,_,_,_):- !, fail. /* no node to pick from, fails */
pick(Av_Nodes, Strat, Work_Node, Av_Nodes1, Task_List) :-
   select(Strat, Av_Nodes, Work_Node1, Time),
    (comparing(Task_List, Time) -> /* Is picked node eligible ? */
         Work_Node = Work_Node1,
	 remove_element(Work_Node, Av_Nodes, Av_Nodes1)
	 % stitch out old element

     ;((\+(Work_Node1 = node(backtrack,_,_,_,_,_,_)), 
	\+(Work_Node1 = node(join3,_,_,_,_,_,_)) ) ->
	 chop_list(Av_Nodes, Front, Back, Work_Node1), !,
	 /* if Work_Node1 is not a backtrack or join3 node, then there is */
         /* no need to check Back as Av_Nodes is time-ordered */
         repick(Front, Strat, Work_Node, Task_List),
	 remove_element(Work_Node, Av_Nodes, Av_Nodes1)
	 % glue things together again
      )
     ; /* otherwise if Work_Node1 is a backtrack or join3 node.... */
       /* then need to search all av_nodes, as time is suspension time */
	 remove_element(Work_Node1, Av_Nodes, Tmp_Av_Nodes1),
	 repick(Tmp_Av_Nodes1, Strat, Work_Node, Task_List), 
	 remove_element(Work_Node, Av_Nodes, Av_Nodes1)
    ).


/* repick tries to pick another node when first pick has failed because node is
   not eligible for running

   repick(+Remaining_Av_Nodes, +Strategy, +Work_Node, +Task_List)
*/

repick([],_,_,_):- !, fail. /* no node to pick from, fails */
repick(Av_Nodes, Strat, Work_Node, Task_List) :-
    select(Strat, Av_Nodes, Work_Node1, Time),
    (comparing(Task_List, Time) -> /* Is picked node eligible ? */
         Work_Node = Work_Node1

     ; /* stil not eligible; try again! */
      ((\+(Work_Node1 = node(backtrack,_,_,_,_,_,_)), 
	  \+(Work_Node1 = node(join3,_,_,_,_,_,_)) ) ->
	 chop_list(Av_Nodes, Front1, Back1, Work_Node1), !,
	 /* construct a new list without Work_Node1 */
	 repick(Front1, Strat, Work_Node, Task_List)
     ; /* otherwise we have backtrack/join3 node...... */
	 remove_element(Work_Node1, Av_Nodes, Tmp_Av_Nodes1),
	 repick(Tmp_Av_Nodes1, Strat, Work_Node, Task_List) 
	)
    ).


/* select manages the predicate (selecting) that is used to select a node, it 
   also checks and reject any join3 or backtrack available nodes that cannot  
   run yet, these nodes are rescheduled. Time is the time of availability of 
   the selected node (Work_Node)

   select(+Strategy, +Available_Nodes, +Work_Node, -Time)
*/

select(Strat, Av_Nodes, Work_Node, Time):-
    selecting(Strat, Av_Nodes, Work_Node1), /* pick the node */
    Work_Node1 = node(Type,_,_,_,_,_,_),
    catagorise_node(Type, Catagory),
    deal_with_selected_node(Catagory, Strat, Av_Nodes, 
	Work_Node1, Work_Node, Time).



/* get_greatest_join3_time gets the greatest completion time from a 
   Completion list assuming the list > 1 element (if = 1 element, should
   not need to perform this as check_join3_complete would have succeeded.
   Again, Last element is not check as it is invalid)
*/
get_greatest_join3_time([Time|Rest], Greatest) :-
	 get_greatest_join3(Rest, Time, Greatest).

get_greatest_join3([_], Time, Time) :- !.
get_greatest_join3([Time|Rest], Current_Great, Greatest) :-
	(Time > Current_Great -> Next_Great is Time 
			;	 Next_Great is Current_Great
	),
	get_greatest_join3(Rest, Next_Great, Greatest).


/* deal_with_selected_node deals the three catagories of available nodes: 
   general, where the node can be run, but backtrack and join3 may not be.

   deal_with_selected_node(+Catagory, +Strategy, +Av_Nodes_in,
	+Work_Node_out, +Av_Nodes_out, -Work_Node_out, Time, +Rescheduled_Nodes)
*/

%deal_with_selected_node(general,_, Av_Nodes, Work_Node, Av_Nodes,
%	Work_Node, Time, []) :-
%    Work_Node = node(_,_,_,_,_,_,Time).	% Get Time
%
%deal_with_selected_node(join3, Strat, Av_Nodes, Work_Node, 
%	Av_Nodes1, Work_Node1, Time, Rescheduled_Nodes) :-
%    Work_Node = node(_,_,_,_,Completion,_,SuspendTime),
%    (\+ check_join3_complete(Completion) ->		% can we run node?
%	/* no, reschedule this node, pick another one */
%	remove_element(Work_Node, Av_Nodes, Av_Nodes2),
%	Rescheduled_Nodes = [Work_Node|Rescheduled_Nodes1],
%	/* note: cannot reschedule using Next_Frozen_Time, as not garanteed
%	   to have one as "task" can be turned to backtrack/join3 av. nodes
%	   This way should not lead to infinite loops
%	*/
%	select(Strat, Av_Nodes2, Work_Node1, Time, 
%	    Av_Nodes1, Rescheduled_Nodes1)
%      ;
%	% otherwise, node can be run!
%	Work_Node = Work_Node1, Av_Nodes = Av_Nodes1,
%	get_greatest_join3_time(Completion, Greatest),
%	/* get the greatest completion time of Completion, excluding invalid
%	   last element
%	*/
%	Rescheduled_Nodes = [],
%	(Greatest > SuspendTime -> Time is Greatest ; Time is SuspendTime)
%    ).
%
%deal_with_selected_node(backtrack, Strat, Av_Nodes, Work_Node,
%	Av_Nodes1, Work_Node1, Time, Rescheduled_Nodes) :-
%    Work_Node = node(_, _, _, _, PTime, _, SuspendTime),
%    (var(PTime) -> 		% Can we run node?
%	/* No! */
%	remove_element(Work_Node, Av_Nodes, Av_Nodes2),
%	Rescheduled_Nodes = [Work_Node|Rescheduled_Nodes1],
%	select(Strat, Av_Nodes2, Work_Node1, Time, Av_Nodes1, Rescheduled_Nodes1)
%      ;
%	% otherwise, node can be run!
%	Work_Node = Work_Node1, Av_Nodes = Av_Nodes1,
%	Rescheduled_Nodes = [],
%	(PTime > SuspendTime -> Time is PTime ; Time is SuspendTime)
%    ).


deal_with_selected_node(general,_, Av_Nodes, Work_Node, Work_Node, Time) :-
    Work_Node = node(_,_,_,_,_,_,Time).	% Get Time

deal_with_selected_node(join3, Strat, Av_Nodes, Work_Node, 
	Work_Node1, Time) :-
    Work_Node = node(_,_,_,_,Completion,_,SuspendTime),
    (\+ check_join3_complete(Completion) ->		% can we run node?
	/* no, reschedule this node, pick another one */
	remove_element(Work_Node, Av_Nodes, Av_Nodes2),
	/* note: cannot reschedule using Next_Frozen_Time, as not garanteed
	   to have one as "task" can be turned to backtrack/join3 av. nodes
	   This way should not lead to infinite loops
	*/
	select(Strat, Av_Nodes2, Work_Node1, Time)
      ;
	% otherwise, node can be run!
	Work_Node = Work_Node1, 
	get_greatest_join3_time(Completion, Greatest),
	/* get the greatest completion time of Completion, excluding invalid
	   last element
	*/
	(Greatest > SuspendTime -> Time is Greatest ; Time is SuspendTime)
    ).

deal_with_selected_node(backtrack, Strat, Av_Nodes, Work_Node,
	Work_Node1, Time) :-
    Work_Node = node(_, _, _, _, PTime, _, SuspendTime),
    (var(PTime) -> 		% Can we run node?
	/* No! */
	remove_element(Work_Node, Av_Nodes, Av_Nodes2),
	select(Strat, Av_Nodes2, Work_Node1, Time)
      ;
	% otherwise, node can be run!
	Work_Node = Work_Node1, 
	(PTime > SuspendTime -> Time is PTime ; Time is SuspendTime)
    ).


/* catagorise_node catagorise available nodes into three types: join3, 
   backtrack and general (all the other types)

   catagorise_node(+Node_Type, -Catagory)
*/

catagorise_node(join3, join3).
catagorise_node(backtrack, backtrack).
catagorise_node(and, general).
catagorise_node(or, general).
catagorise_node(andor, general).


/* check_runnable checks if an available node picked off the top of the available 
   nodes list is actually runnable or not. If not, it tries and finds an 
   alternative. Fails if no node could be found

   check_runnable(+Work_Node_in, -Work_Node_out, +Available_Node_in, 
	-Available_Node_out)
*/

check_runnable(Work_Node, New_Work_Node, Av_Nodes, Av_Nodes1) :-
    Work_Node = node(Type,_,_,_,_,_,_),
    ((Type = or ; Type = and ; Type = andor) ->
	/* no problem with these nodes */
	Work_Node = New_Work_Node, Av_Nodes1 = Av_Nodes
      ;
	check_runnable1(Type, Work_Node, New_Work_Node, 
	     Rescheduled_Nodes, Av_Nodes, Av_Nodes2), !,
	insert_nodes(Rescheduled_Nodes, Av_Nodes2, Av_Nodes1)
    ).


/* check_runnable1 does the actual checking and possible repicking for the join3 
   and backtrack available nodes

   check_runnable1(+Type, +Work_Node_in, +Work_Node_out,
	-Rescheduled_Nodes, +Avaialble_Nodes_in, -Available_Nodes_out)
*/

check_runnable1(Type, Work_Node, New_Work_Node, 
	Rescheduled_Nodes, Av_Nodes, Av_Nodes1) :-
    Work_Node = node(_, Next, Task_Data,_, Runnable, Depth, Create_Time),
    (test_runnable(Type, Runnable, Create_Time, RunnableTime) ->
	/* We can run node */
	Av_Nodes = Av_Nodes1, 
	New_Work_Node = node(Type,Next,Task_Data,*,Runnable,Depth,RunnableTime),
	Rescheduled_Nodes = []
      ;
	/* we can't run node */
	pick(Av_Nodes, Work_Node1, Av_Nodes2),
	check_runnable2(Work_Node1, New_Work_Node, 
	     Rescheduled_Nodes1, Av_Nodes2, Av_Nodes1),
	Rescheduled_Nodes = [Work_Node|Rescheduled_Nodes1]
    ).


/* test_runnable tests if a join3/backtrack available node is runnable or not
   The test is performed on the Runnable_test term, also returns Runnable 
   Time.

   test_runnable(+Type, +Runnable_Test, +Create_Time, -RunnableTime)
*/

test_runnable(join3, Completed, Create_Time, RunnableTime) :-
    check_join3_complete(Completed),
    get_greatest_join3_time(Completed, RunnableTime1),
    (RunnableTime1 > Create_Time -> RunnableTime is RunnableTime1
			;	RunnableTime is Create_Time
    ).
test_runnable(backtrack, PTime, Create_Time, RunnableTime) :-
    nonvar(PTime),
    (PTime > Create_Time -> RunnableTime is PTime ; RunnableTime is Create_Time).


/* check_runnable2 is the recursive case of check_runnable. It is exactly like
   check_runnable except that it does not stick rescheduled nodes back into 
   available nodes

   check_runnable2(+Work_Node_in, -Work_Node_out, 
	Rescheduled_Nodes, +Available_Node_in, -Available_Node_out)
*/

check_runnable2(Work_Node, New_Work_Node, Rescheduled_Nodes,
	Av_Nodes, Av_Nodes1) :-
    Work_Node = node(Type,_,_,_,_,_,_),
    ((Type = or ; Type = and ; Type = andor) ->
	/* no problem with these nodes */
	Work_Node = New_Work_Node, Av_Nodes1 = Av_Nodes,
	Rescheduled_Nodes = []
      ;
	check_runnable1(Type, Work_Node, New_Work_Node, 
	     Rescheduled_Nodes, Av_Nodes, Av_Nodes1)
    ).


/* check_join3_complete is a special check for all siblings of a CGE except the
   last one (which is invalid/not needed for join3) are completed

   check_join3_complete(+Completion)
*/

check_join3_complete([_]) :- !.		% Last Element not checked
check_join3_complete([]).		% If empty
check_join3_complete([E|L]) :-
	nonvar(E),
	check_join3_complete(L).



/* chop_list chops the 1'st argument (an av_node list) into a front and back 
   portion, with the last argument being the element (the first occurance of) 
   that separates the two portions (not included */

chop_list(List, Front, Back, Elm):-
    chop_list1(List, [], Rev_Front, Back, Elm),
    revzap(Rev_Front, [], Front).


chop_list1([E|Rest], Before, After, Back, Elm):-
    ( (are_same_av_node(E,Elm), !, /* have we found the element ? */
          After = Before,
          Back = Rest
      )
     ;chop_list1(Rest, [E|Before], After, Back, Elm)
    ).


/* selecting is the predicate used to drive the selection of a node, determined by the stag. as first arg. */

selecting(fifo, [Node|_], Node). /* First-in first out, least recently created right-node */

selecting(lifo,[Node], Node). /* Last-in first-out, most recently created right-node */
selecting(lifo,[_|Rest], Node):-
    selecting(lifo, Rest, Node).

selecting(Strat, [Node1|Rest], Work_Node):- /* breath-first or depth-first */
    selection(Strat, Rest, Node1, Work_Node), !. /* need an extra predicate */



selection(highest, [Node|Rest], Running_Node, Work_Node):-
/* highest: left-highest node selected */
/* Running_Node is the current choice- need to search through the whole list to find 'best' */
    Node = node(_,_,_,_,_,Depth_N,_), /* depth of current-node */
    Running_Node = node(_,_,_,_,_,Depth_R,_), /* depth of current choice */
    ( (Depth_N < Depth_R, !, /* if current node higher-up, replace Running_Node */
    /* note: to select right-highest, use '=<' instead of '<' */
           selection(highest, Rest, Node, Work_Node)
      )
     ;selection(highest, Rest, Running_Node, Work_Node)
    ), !.
selection(highest, [], Node, Node):- !. /* reach end of Av_Nodes, commit Node */

selection(lowest, [Node|Rest], Running_Node, Work_Node):-
/* lowest: left-deepest node selected */
/* Running_Node is the current choice- need to search through the whole list to find 'best' */
    Node = node(_,_,_,_,_,Depth_N,_), /* depth of current-node */
    Running_Node = node(_,_,_,_,_,Depth_R,_), /* depth of current choice */
    ( (Depth_N > Depth_R, !, /* if current node lower-down, replace Running_Node */
    /* note: to select right-highest, use '>=' instead of '>' */
           selection(lowest, Rest, Node, Work_Node)
      )
     ;selection(lowest, Rest, Running_Node, Work_Node)
    ), !.
selection(lowest, [], Node, Node) :- !.
selection(Strat, Nodes, Running_Node, Work_Node):- !, 
    \+(subsequent_selection),
    asserta(subsequent_selection), /* only print message once */
    write('Strategy '),write(Strat),write(' not known! -- using lifo instead!'),nl,
    selection(lifo,Nodes,Running_Node,Work_Node).
selection(_, Nodes, Running_Node, Work_Node):-
    /* not first selection, no need to print warning */
    selection(lifo, Nodes, Running_Node, Work_Node).

/* comparing compares the node choosen with the task to see if the node is eligible for expansion
   or not (it must occur before the 'time' as the earliest task */

comparing([], _Time). /* no task in list, no problems */
comparing([task(_,_,Time1,_)|_], Time):- Time < Time1.
% changed from =< because we need to be sure by the time available node is picked,
% all task at that time have been extended. 



/* update updates the history of In and Out */

update([Time-N|Rest], [Time-N1|Rest], Time):- N1 is N + 1, !.
/* same time, so just add to element */
update([Time1-N|Rest], [Time-1|[Time1-N|Rest]], Time):-
    Time > Time1, !. 
/* if time of new event is greater than that in head of list, just add in
   new element, as elements in list are time-ordered */
update([Head|Rest], [Head|Rest1], Time):- 
    update(Rest, Rest1, Time), !.
update([], [Time-1], Time). /* reached end, must put it in */


/* update_num is the update to use for the history of the number of processors */

update_num(+, [Time-N|Rest], [Time-N1|Rest], Time):- !, N1 is N + 1.
update_num(+, [Time1-N|Rest], [Time-N1|[Time1-N|Rest]], Time):-
    Time > Time1, !, N1 is N + 1.
update_num(+, [T-N|Rest], [T-N1|Rest1], Time):-
/* need to modify all the front (later) portion of the history */
    N1 is N + 1, !, 
    update_num(+, Rest, Rest1, Time).
update_num(-, [Time-N|Rest], [Time-N1|Rest], Time):- N1 is N - 1, !.
update_num(-, [Time1-N|Rest], [Time-N1|[Time1-N|Rest]], Time):- 
    Time > Time1, N1 is N - 1, !.
update_num(-, [T-N|Rest], [T-N1|Rest1], Time):-
    N1 is N - 1,
    update_num(-, Rest,Rest1, Time).
 
/* find_brother finds a unexplore Node from the Node_List if Type of node is or.
   If not, or if no such node exist, it fails

   find_brother(+Type, +Choice_List, +Node_List, -Node, +Av_Nodes_in, -Av_Nodes_out)
*/


find_brother(or, [Pos|Rest], [Node|Nodes], Node1, Av_Nodes, Av_Nodes1):-
   ( (var(Pos), !, /* has this branch been explored yet ? */
          Pos = *, Node = Node1, /* no, mark it as explored, and return */
          remove_av(Node, Av_Nodes, Av_Nodes1,_)
          /* remove the node from available node list */
     )
    ;find_brother(or, Rest, Nodes, Node1, Av_Nodes, Av_Nodes1)
     /* try next right node */
   ).
find_brother(join2, [Pos|Rest], [Node|Nodes], Node1, Av_Nodes, Av_Nodes1):-
% join2 is also a node with branchlist!
   ( (var(Pos), !, /* has this branch been explored yet ? */
          Pos = *, Node = Node1, /* no, mark it as explored, and return */
          remove_av(Node, Av_Nodes, Av_Nodes1,_)
          /* remove the node from available node list */
     )
    ;find_brother(join2, Rest, Nodes, Node1, Av_Nodes, Av_Nodes1)
     /* try next right node */
   ).

/* remove_av removes the node represented by 1'st arguement from the Av_Node list */    

remove_av(Node, [node(Type,Node1,Task_Data,_,_,_,_)|Rest], Rest, Task_Data):- 
    are_same_node(Node,Node1), 
    Type \== backtrack, !. % Do not remove if it is a backtrack node! 
remove_av(Node, [Head|Rest], [Head|Rest1], Task_Data):- 
    remove_av(Node, Rest, Rest1, Task_Data).


/* are_same_av_node checks that two av_nodes are the same by checking the
   actual shape-tree nodes
*/

are_same_av_node(node(Type,Node,_,Ch,Choice,Depth,Time), node(Type,
	Node1,_,Ch1,Choice1,Depth,Time)) :-
	Ch == Ch1, Choice == Choice1, are_same_node(Node, Node1).


/* are_same_node checks that two shape-tree nodes are the same node */

are_same_node(V1, V2) :- (var(V1); var(V2)), !, V1 == V2.
are_same_node(@,@).
are_same_node(*,*).
are_same_node(branch(_,_,_,_,node(_,_,_,_,_,NodeNo,_)), branch(_,_,_,_,node(
	_,_,_,_,_,NodeNo,_))) :- !.
are_same_node(node(_,_,_,_,_,NodeNo,_), node(_,_,_,_,_,NodeNo,_)) :- !.
are_same_node(branch(Parent1,_,_,_,tip), branch(Parent2,_,_,_,tip)) :-
	are_same_node(Parent1, Parent2).

/* revzap reverses a list */

revzap([X|L],L2,L3):- revzap(L,[X|L2],L3).
revzap([],L,L).


/* remove_element: New_List is an Av_node List with first occurence (assumed only occurence)
   of Element removed

   remove_element(+Element, +List, -New_List)
*/

remove_element(E, [E1|L], L1) :-
    (are_same_av_node(E,E1) ->

	L = L1
      ;
	remove_element(E, L, L2),
	L1 = [E1|L2]
    ).







/************************************************************************
 * 									*
 *		TOP LEVEL DRIVER FOR AND-OR SIMULATOR			*
 *		=====================================			*
 *									*
 *			   Kish Shen 1988				*
 *									*
 *		       Last edit:  6 Nov 1988				*
 *									*
 ************************************************************************/

/* Same as do, with some commands in-line (PVR 27.07.92) */
/* For benchmark purposes */
do_bench(Query) :-
	internalise(Query, 0, N),
	(Query = [_|_] ->	% Is Query a list?
		do(Query, N, Tree, NBase)
	      ; do([Query], N, Tree, NBase)
	), !,
	(
	  simulate(1, Tree, NBase)
	;
	  simulate(2, Tree, NBase)
	;
	  simulate(3, Tree, NBase)
	;
	  true
	).

/* do is the entry predicate called by the user with the test queries */
do(Query) :-
/* Query can be a list of terms, or a single term */
	internalise(Query, 0, N),
	(Query = [_|_] ->	% Is Query a list?
		do(Query, N, Tree, NBase)
	      ; do([Query], N, Tree, NBase)
	), !, 
	repeat, simulate(Tree, NBase).


/* simulate is the loop that drives the dynamic simulations */
simulate(Tree, NBase) :- 
	prompt(Old,'% '), 
	read(Command), 
	prompt(_,Old),
	simulate(Command, Tree, NBase).

simulate(exit, _, _) :-
	prompt(Old,'Confirm: '), read(Choice), prompt(_,Old), nl,
	(Choice = y ->
		true	;	!, fail
	).
simulate(time(N), _, _) :-
	( (integer(N), N >= 0) ->
		retract(time(_)), asserta(time(N))
	      ;
		write('Error - '), write(N), write(' is not a valid number!'), nl
	), !, fail.
simulate(strategy(S), _, _) :-
	(valid_strategy(S) ->
		retract(strategy(_)), asserta(strategy(S))
	     ;
		write('Error - '), write(S), write(' is not a valid strategy!'), nl
	), !, fail.
simulate(N, Tree, NBase) :-
	integer(N), N > 0,
	strategy(S), time(T),
	write('*****************************************************************'),
	nl, write('For '), write(N), write(' workers, selection strategy '),
	write(S), write(', overhead '), write(T), write(' units'), nl,
	sim(N, Tree, NBase), nl, nl, !,
	fail.
simulate(_, _, _) :-
	write('Command not understood!'), nl,
	fail.


/* internalise convert a list of queries or a query into the internal format,
   and determine the number of variables in the query
*/
internalise([],N,N).
internalise([Term|Terms],N,M) :-
	internalise(Term,N,N1),
	internalise(Terms,N1,M).
internalise(Term,N,M) :-
% Case with a term
	internalise_term(Term,N,M).


/* internalise_term converts a term into the internal format */
internalise_term(X,N,M) :-
	var(X), M is N + 1, !, X = ?M.
internalise_term(A,N,N) :- atomic(A), !.
internalise_term(F,N,M) :- internalise_term(0,F,N,M).

internalise_term(I,F,N,M) :- 
	I1 is I + 1, arg(I1,F,X), !,
	internalise_term(X,N,N1),
	internalise_term(I1,F,N1,M).
internalise_term(_,_,N,N).


valid_strategy(lifo).
valid_strategy(fifo).
valid_strategy(highrst).
valid_strategy(lowest).
procedure(query,1,normal,[4 - [query([? 1,? 2,? 3,? 4]),and_begin,true,density(? 1,? 2),density(? 3,? 4),and_end,? 2 > ? 4,20 * ? 2 < 21 * ? 4]]).


%procedure(query,1,normal,[4 - [query([? 1,? 2,? 3,? 4]),density(? 1,? 2),density(? 3,? 4),? 2 > ? 4,20 * ? 2 < 21 * ? 4]]).

procedure(density,2,normal,[4 - [density(? 1,? 2),and_begin,true,pop(? 1,? 3),area(? 1,? 4),and_end,? 2 is ? 3 * 100 / ? 4]]).

procedure(pop,2, orpar ,[0 - [pop(china,8250)],0 - [pop(india,5863)],0 - [pop(ussr,2521)],0 - [pop(usa,2119)],0 - [pop(indonesia,1276)],0 - [pop(japan,1097)],0 - [pop(brazil,1042)],0 - [pop(bangladesh,750)],0 - [pop(w_germany,620)],0 - [pop(nigeria,613)],0 - [pop(mexico,581)],0 - [pop(uk,559)],0 - [pop(italy,554)],0 - [pop(france,525)],0 - [pop(philippines,415)],0 - [pop(thailand,410)],0 - [pop(turkey,383)],0 - [pop(egypt,364)],0 - [pop(spain,352)],0 - [pop(poland,337)],0 - [pop(s_korea,335)],0 - [pop(iran,320)],0 - [pop(ethiopia,272)],0 - [pop(argentina,251)]]).

procedure(area,2, orpar ,[0 - [area(china,3380)],0 - [area(india,1139)],0 - [area(ussr,8708)],0 - [area(usa,3609)],0 - [area(indonesia,570)],0 - [area(japan,148)],0 - [area(brazil,3288)],0 - [area(bangladesh,55)],0 - [area(parkistan,311)],0 - [area(w_germany,96)],0 - [area(nigeria,373)],0 - [area(mexico,764)],0 - [area(uk,86)],0 - [area(italy,116)],0 - [area(france,213)],0 - [area(philippines,90)],0 - [area(thailand,200)],0 - [area(turkey,296)],0 - [area(egypt,386)],0 - [area(spain,190)],0 - [area(poland,121)],0 - [area(s_korea,37)],0 - [area(iran,628)], 0 - [area(ethiopia,350)],0 - [area(argentina,1080)]]).

procedure(and_begin, 0, and_begin, and_begin).

procedure(and_end, 0, and_end, and_end).

procedure(put, 1, buildin, buildin).

procedure(write, 1, buildin, buildin).

procedure(display, 1, buildin, buildin).

procedure(nl, 0, buildin, buildin).

procedure(!, 0, cut, [!]).

procedure(=\=, 2, buildin, buildin).

procedure(=:=, 2, buildin, buildin).

procedure(>, 2, buildin, buildin).

procedure(>=, 2, buildin, buildin).

procedure(<, 2, buildin, buildin).

procedure(=<, 2, buildin, buildin).

procedure(integer, 1, buildin, buildin).

procedure(number, 1, buildin, buildin).

procedure(atom, 1, buildin, buildin).

procedure(atomic, 1, buildin, buildin).

procedure(var, 1, buildin, buildin).

procedure(nonvar, 1, buildin, buildin).

procedure(fail, 0, buildin, buildin).

procedure(false, 0, buildin, buildin).

procedure(true, 0, buildin, buildin).

procedure(=, 2, buildin, buildin).

procedure(\=, 2, buildin, buildin).

procedure(is, 2, buildin, buildin).

procedure(functor, 3, buildin, buildin).

procedure(arg, 3, buildin, buildin).

procedure(numbervars, 3, buildin, buildin).

procedure(\==, 2, buildin, buildin).

procedure(==, 2, buildin, buildin).

procedure(=.., 2, buildin, buildin).

procedure(seen, 0, buildin, buildin).

procedure(told, 0, buildin, buildin).

procedure(see, 1, buildin, buildin).

procedure(tell, 1, buildin, buildin).

procedure(read, 1, buildin, buildin).

procedure(call, 1, call, call).

procedure(?(_), 1, call, call).

%----------------------------------------------------------------------
% Ground tests for independent AND-parallelism
% Manuel V. Hermenegildo
% September 1986.
% Modified for Shen's andor simulator
% Kish Shen 
% January 1988
% Modified by Kish Shen to do cost of compiled tests, Oct. 88
% Last modified 15 April 89
%----------------------------------------------------------------------



%
% ground_criterion(Term,...) - selects which of various types of ground 
%                           checks will be used.
%
ground_criterion(Term,C0,C,Env,NQ,Condition):- 
	fground(Term,C0,C,Env,NQ,Condition).
%	lground(Term,3,C0,C,Env,NQ,Condition).
%	mground(Term,C0,C,Env,NQ,Condition).

%
% ground(List_of_Terms,...,Condition) - Condition returns success if all 
%			  the terms in List_of_Terms are 
%                         ground according to the ground criterion being 
%                         used. Failure otherwise.
%			  For better efficiency, of course, just
%                         substitute the appropriate call for "ground_
%                         criterion." It only makes sense to use this
%                         predicate when not using full groundness check, so
%                         that grouping terms in a list will not add a level
%                         in the analysis. Also handle cases where 
%			  List_of_Terms is a variable
%
ground([Term|Rest],Cost0,Cost,Env,NQ,Condition):- 
	ground_criterion(Term,Cost0,Cost1,Env,NQ,Condition1),
	(Condition1 = success -> % Did ground test succeed?
		ground(Rest,Cost1,Cost,Env,NQ,Condition)
		;(Cost is Cost1, Condition = failure)
	).
ground(?V,Cost0,Cost,Env,NQ,Condition):- 
% check for one variable in ground test
	ground_criterion(?V,Cost0,Cost1,Env,NQ,Condition1),
	(Condition1 = success -> % Did ground test succeed?
		ground(Rest,Cost1,Cost,Env,NQ,Condition)
		;(Cost is Cost1, Condition = failure)
	).
ground([],Cost,Cost,_,_,success).

%
% fground(Term,...) - full groundness check. Returns success if Term contains no 
%                     variables. Recursively fully traverses Term.
%
fground(Term,Cost0,Cost,Env,NQ,Condition):-
	copy_term(Term,Term1,Env),
	call_buildin(nonvar(Term1),Env,_,_,_,Condition1),
	(Condition1 = success ->
		(functor(Term1,_,N), % Term must have same arity in both forms
		 Cost1 is Cost0 + 1,
		 fground(N,Term1,Cost1,Cost,Env,NQ,Condition)
		)
		;(Condition = failure, Cost is Cost0 + 1)
		  % Term was var. Add 1 cost unit
	).

fground(N,Term,Cost0,Cost,Env,NQ,Condition):-
	N>0,
	NQ1 is NQ + 1, % Create a variable
	call_buildin(arg(N,Term,?(NQ1)),Env,Env1,NQ,_,success),
	fground(?(NQ1),Cost0,Cost1,Env1,NQ1,Condition1),
	(Condition1 = success ->
		(Cost2 is Cost1 + 1,
		 N1 is N-1,
		 fground(N1,Term,Cost2,Cost,Env,NQ,Condition)
		)
		;(Cost is Cost1 + 1, Condition = failure)
	).
fground(0,_,Cost,Cost1,_,_,success):- Cost1 is Cost + 1. % Assume failure from N>0 


%
% lground(Term,Depth,..) - limited-depth groundness check. Returns success if 
%			Term 
%                       contains no variables and is not deeper than Depth. 
%                       Recursively traverses Term up to depth Depth. This 
%                       is a conservative alternative that "gives up" on 
%                       very large terms.
%
lground(Term,Depth,Cost0,Cost,Env,NQ,Condition):-
	Depth>0,  
	copy_term(Term,Term1,Env),
	call_buildin(nonvar(Term1),Env,_,NQ,_,Condition1),
	(Condition1 = success ->
		(Cost1 is Cost0 + 1,
		 functor(Term1,_,N), % Again, no need for call_buildin
		 NDepth is Depth-1,
		 lground(N,Term1,NDepth,Cost1,Cost,Env,NQ,Condition)
		)
		;(Cost is Cost0 + 1,
		  Condition = failure
		 )
	).
lground(_,_,Cost0,Cost,_,_,failure) :-
% Assume failed with N>0 in previous clause
	Cost is Cost0 + 1.  % Assume extra cost for the depth test

lground(N,Term,Depth,Cost0,Cost,Env,NQ,Condition):-
	N>0,
	NQ1 is NQ + 1,
	call_buildin(arg(N,Term,?(NQ1)),Env,Env1,NQ1,_,success), % Must succeed
	lground(?(NQ1),Depth,Cost0,Cost1,Env1,NQ1,Condition1),
	(Condition1 = success ->
		(Cost2 is Cost1 + 1,
		 N1 is N-1,
		 lground(N1,Term,Depth,Cost2,Cost,Env,NQ,Condition)
		)
		;(Cost is Cost1 + 1,
		  Condition = failure
		 )
	).
lground(0,_,_,Cost0,Cost,_,_,success):- Cost is Cost0 + 1.

%
% mground(Term) - minimum groundness check. Succeeds if Term is atomic,
%                 conservatively fails otherwise. 
%
mground(Term,Cost0,Cost,Env,NQ,Condition):- 
	Cost is Cost0 + 1,
	call_buildin(atomic(Term),Env,_,NQ,_,Condition).



%----------------------------------------------------------------------
% Independence tests for independent AND-parallelism
% Manuel V. Hermenegildo + R. Warren, L. Naish, T. Lindholm ...
% Created:      Sep 1986 
% Last Original Update:  Jan 1988
% Modified by Kish Shen for his andor simulator
% Date Modified: Jan 1988
% Modified by Kish Shen to do cost of compiled tests, Oct. 88
% Last Edit: 8 Mar 89
%----------------------------------------------------------------------



%
% indep_criterion(TermA,TermB,..) - selects which of various types of independence
%                                checks will be used.
%
indep_criterion(TermA,TermB,C0,C,Env,NQ,Condition):- 
	findep(TermA,TermB,C0,C,Env,NQ,Condition).
%	lindep(TermA,TermB,3,C0,C,Env,NQ,Condition).
%	mindepg(TermA,TermB,C0,C,Env,NQ,Condition).
%	mindep(TermA,TermB,C0,C,Env,NQ,Condition).

%
% indep(List_of_Pairs,..) - returns success if all the pairs of terms in List_of_Pairs
%                        are independent according to the independence 
%                        criterion being used. For better efficiency, of 
%                        course, just substitute the appropriate call for 
%                        "indep_criterion." 
%
indep([[A,B]|Pairs],C0,C,Env,NQ,Condition):- 
	indep_criterion(A,B,C0,C1,Env,NQ,Condition1), 
	(Condition1 = success ->
		indep(Pairs,C1,C,Env,NQ,Condition)
		;(C is C1,
		  Condition = failure
		 )
	).
indep([],C,C,_,_,success).

%
% findep(TA,TB,..) - full independence check: returns success if TA and TB share no
%                 variables. Based on the implementation of numbervars:
%                 TA is first traversed instantiating all variables to 
%                 a magic value and TB is traversed searching for that 
%                 magic value. 
%                 Note that it does not use assert.
%                 
findep(TA,TB,C0,C,Env,NQ,Condition):- 
	dep(TA,TB,C0,C,Env,NQ,Condition1),
	% Invert the condition
	(Condition1 = success -> Condition = failure ; Condition = success).

dep(TA,TB,C0,C,Env,NQ,Condition):- 
	mark(TA,C0,C1,Env,Env1,NQ,NQ1), 
	marked(TB,C1,C2,Env1,NQ1,Condition),
	C is C2 + 1.  % assume this step costs

%
% mark(Term) - marks all variables in Term with a magic value.
%
mark(V,Cost,Cost1,Env,Env1,NQ,NQ):-
	copy_term(V,V1,Env),
	unify(V1,'* - Rendezvous With Rama - *',Env,Env1), !,
	Cost1 is Cost + 1.
mark(A,Cost,Cost1,Env,Env,NQ,NQ) :- 
	copy_term(A,A1,Env), atomic(A1), !, Cost1 is Cost + 1.
mark(F,Cost0,Cost,Env,Env1,NQ,NQ1) :- 
	mark(1,F,Cost0,Cost,Env,Env1,NQ,NQ1).

mark(I,F,Cost0,Cost,Env,Env1,NQ,NQ1) :-
   NQ2 is NQ + 1,
   call_buildin(arg(I,F,?(NQ2)),Env,Env2,NQ2,NQ2,success), !, 
   Cost1 is Cost0 + 1,
   mark(?(NQ2),Cost1,Cost2,Env2,Env3,NQ2,NQ3), NI is I+1, 
   mark(NI,F,Cost2,Cost,Env3,Env1,NQ3,NQ1).
mark(_,_,Cost0,Cost1,Env,Env,NQ,NQ):- 
  Cost1 is Cost0 +1.

%
% marked(Term) - succeeds if term contains a magic value.
%
marked(F,C0,C,Env,NQ,Condition) :- 
	copy_term(F,F1,Env),
	functor(F1,_,A), 
	(A=0, call_buildin(F1 == '* - Rendezvous With Rama - *',Env,_,NQ,_,success),
	 C is C0 + 1, Condition = success
	 
    ;
	C1 is C0 + 1,
	marked(1,F,C1,C,Env,NQ,Condition) ). % Assume failure occur with A=0


marked(I,F,C0,C,Env,NQ,Condition) :-
	NQ1 is NQ + 1,
	call_buildin(arg(I,F,?(NQ1)),Env,Env1,NQ1,_,success), !,
	C1 is C0 + 1,  
	marked(?(NQ1),C1,C2,Env1,NQ1,Condition1),
	(Condition1 = success ->
		(C is C2, Condition = success) 
	   
		;
		(I1 is I+1, 
	  	 marked(I1,F,C2,C,Env,NQ,Condition)
		) ).
marked(_,_,C0,C,_,_,failure) :- C is C0 + 1.

%
% findep(TA,TB) - full independence check: succeeds if TA and TB share no
%                 variables. Based on the implementation of numbervars:
%                 TA is first traversed instantiating all variables to 
%                 a magic value and TB is traversed searching for that 
%                 magic value. The predicate always fails so that TA and
%                 TB are left untouched.
%                 OLDER VERSION THAT USED ASSERT
%
%findep(TA,TB):- 
%	retractall('$INDEPSUCEEDED$'), 
%	mark(TA), 
%	is_clean(TB),
%	assert('$INDEPSUCEEDED$'),
%	fail.
%findep(_,_):- '$INDEPSUCEEDED$'.
%
%is_clean(X) :- var(X), !.
%is_clean(A) :- atomic(A), !, A \== '* - 2001 A Space Odyssey - *'.
%is_clean(F) :- is_clean(0,F).
%
%is_clean(I,F) :-
%   I1 is I+1, arg(I1,F,X), !, is_clean(X), is_clean(I1,F).
%is_clean(_,_).


%
% lindep(TA,TB,Depth,..) - limited-depth independence check. Similar to the
%                       limited-depth groundness check: succeeds if TA and TB
%                       are independent and they are not deeper than Depth. 
%                       Does not use assert.
%
% Note: an alternative is to not decrement the "Depth" when traversing lists.
%
lindep(TA,TB,Depth,Cost0,Cost,Env,NQ,Condition):- 
	ldep(TA,TB,Depth,Cost0,Cost,Env,NQ,Condition1),
	(Condition1 = success ->
		Condition = failure
	       ;
		Condition = success).

ldep(TA,TB,Depth,Cost0,Cost,Env,NQ,Condition):- 
	Cost1 is Cost0 + 1,
	lmark(TA,Depth,Cost1,Cost2,Env,Env1,NQ,NQ1,Condition1),
	(Condition1 = success ->
        	% if lmark succeeds, it all depends on lmarked.
		lmarked(TB,Depth,Cost2,Cost,Env1,NQ1,Condition)
	       ;
		Cost is Cost2, Condition = success
		% i.e. if lmark fails, conclude it is dependent.
	).

%
% lmark(Term,Depth,..) - marks all variables in Term with a magic value or
%                     fails if deeper than Depth.
%
lmark(V,_,C0,C,Env,Env1,NQ,NQ,success):-
	copy_term(V,V1,Env),
	unify(V1,'* - Rendezvous With Rama - *',Env,Env1),
	C is C0 + 1, !.
lmark(A,_,C0,C,Env,Env,NQ,NQ,success) :- 
	copy_term(A,A1,Env),
	atomic(A1),
	C is C0 + 1, !.
lmark(F,Depth,C0,C,Env,Env1,NQ,NQ1,Condition) :- 
	ND is Depth-1, C1 is C0 + 1, 
	lmark1(ND,F,C1,C,Env,Env1,NQ,NQ1,Condition).

lmark1(ND,F,C0,C,Env,Env1,NQ,NQ1,Condition) :-
	ND > 0, 
	lmark2(1,F,ND,C0,C,Env,Env1,NQ,NQ1,Condition).
lmark1(ND,_,_,C,C,Env,Env,NQ,NQ,failure) :-
	ND =< 0.

lmark2(I,F,D,C0,C,Env,Env3,NQ,NQ3,Condition) :-
   	NQ1 is NQ + 1,
	call_buildin(arg(I,F,?(NQ1)),Env,Env1,NQ1,NQ1,success),
	C1 is C0 + 1,
	lmark(?(NQ1),D,C1,C2,Env1,Env2,NQ1,NQ2,Condition1), 
	(Condition1 = success  ->
		NI is I+1, lmark2(NI,F,D,C2,C,Env2,Env3,NQ2,NQ3,Condition)
	    ;
		Condition = failure, C is C2, Env3 = Env2, NQ3 is NQ2
	).
lmark2(_,_,_,C0,C,Env,Env,NQ,NQ,success) :-
	% Assume failure from previous arg/3
	C is C0 + 1.

%
% lmarked(Term,Depth,..) - succeeds if term contains a magic value or is 
%                       larger than Depth.
%
lmarked(F,D,C0,C,Env,NQ,Condition) :- 
	copy_term(F,F1,Env),
	functor(F1,_,A), 
	( 
	    A=0, !,
	    call_buildin(F1 == '* - Rendezvous With Rama - *',Env,_,NQ,_,Condition),
	    C is C0 + 1
	;
	    ND is D-1,
	    ( ND < 0  -> 
		Condition = success,
		C is C0 + 1
	       ;
		C1 is C0 + 1,
		lmarked(1,F,ND,C1,C,Env,NQ,Condition)
	    )
	).

lmarked(I,F,D,C0,C,Env,NQ,Condition) :-
	NQ1 is NQ + 1,
	call_buildin(arg(I,F,?(NQ1)),Env,Env1,NQ,_,success),  
	lmarked(?(NQ1),D,C0,C1,Env1,NQ1,Condition1), 
	(Condition1 = success  ->
		C is C1 + 1, Condition = success
	    ;
		I1 is I+1, C2 is C1 + 1,
		lmarked(I1,F,D,C2,C,Env,NQ,Condition) ).
lmarked(_,_,_,C0,C,_,_,failure) :-
	C is C0 + 1.  % Assume previous failure of arg/3

%
% lindep(TA,TB,Depth) - limited-depth independence check. Similar to the
%                       limited-depth groundness check: succeeds if TA and TB
%                       are independent and they are not deeper than Depth. 
%                      
% Note: an alternative is to not decrement the "Depth" when traversing lists.
%
%lindep(TA,TB,Depth):- 
%	retractall('$INDEPSUCEEDED$'), 
%	lmark(TA,Depth), 
%	lis_clean(TB,Depth),
%	assert('$INDEPSUCEEDED$'),
%	fail.
%lindep(_,_,_):- '$INDEPSUCEEDED$'.
%
%lis_clean(X,_) :- var(X), !.
%lis_clean(A,_) :- atomic(A), !, A \== '* - 2001 A Space Odyssey - *'.
%lis_clean(F,Depth) :- NDepth is Depth-1, NDepth > 0, lis_clean(0,F,NDepth).
%
%lis_clean(I,F,Depth) :-
%   I1 is I+1, arg(I1,F,X), !, lis_clean(X,Depth), lis_clean(I1,F,Depth).
%lis_clean(_,_,_).


%
% mindepg(TA,TB,..) - minimum/ground independence check. Succeeds if TA and TB 
%                  are variables which do not share or they are ground.
%                  Conservatively fails otherwise.  Of course it only makes 
%                  sense to use this algorithm if the groundness check is
%                  cheaper than findep, as is the case if a typing / tagging
%                  algorithm is used.
%
mindepg(A,B,C0,C,Env,NQ,Condition):- 
	call_buildin(var(A),Env,_,NQ,_,Condition1),
	call_buildin(var(B),Env,_,NQ,_,Condition2),
	( (Condition1 = success, Condition2 = success)  ->
		call_buildin(A \== B,Env,_,NQ,_,Condition),
		C is C0 + 1
	     ;
		C1 is C0 + 1,
		ground([A],C1,C2,Env,NQ,Condition3),
		mindepg1(Condition3,B,C2,C,Env,NQ,Condition)
	).


mindepg1(success,_,C,C,_,_,success).
mindepg1(failure,Term,C0,C,Env,NQ,Condition) :-
	ground([Term],C0,C,Env,NQ,Condition).


%
% mindep(TA,TB,..) - minimum independence check. Succeeds if TA and TB are 
%                 variables which do not share. 
%                 Conservatively fails otherwise. 
%                 (This is DeGrooot's algorithm)
%
mindep(A,B,C0,C,Env,NQ,Condition):- 
	call_buildin(var(A),Env,_,NQ,_,Condition1),
	call_buildin(var(B),Env,_,NQ,_,Condition2),
	C is C0 + 1,
	( (Condition1 = success, Condition2 = success)  ->
		call_buildin(A \== B,Env,_,NQ,_,Condition)
	     ;
		Condition = failure % Set condition to failure 
	).


%
% ofindep(TA,TB) - an older version of the full independence check: 
%                  could be faster if numbervars is implemented natively

%                  and very efficiently. The idea here is that if two terms 
%                  TA and TB are independent, then the number of variables in 
%                  the term foo(TA,TB) should be the sum of the number of
%                  variables in TA and the number of variables in TB.
%
%ofindep(X,Y) :-
%	(	numbervars(X,0,Xn),
%		recorda(xcount,'$count'(Xn),_),
%		fail
%	;
%		numbervars(Y,0,Yn),
%		recorded(xcount,'$count'(Xn),Ref),
%		erase(Ref),
%		recorda(varcounts,'$count'(Xn,Yn),_),
%		fail
%	;
%		numbervars(foo(X,Y),0,XYn),
%		recorded(varcounts,'$count'(Xn,Yn),Ref),
%		erase(Ref),
%		XYn is Xn+Yn,
%		recorda(isindep,true,_),
%		fail
%	;	recorded(isindep,_,Ref),!,
%		erase(Ref)
%	).

%
% findep - yet another version.
%
%findep(X,Y):- 
%	assert('$A'(X)),
%	assert('$B'(Y)),
%	'$A'(A),'$B'(B),
%	numbervars(A,0,NA),
%	numbervars(B,NA,NAB),
%	'$A'(C),'$B'(D),
%	retract('$A'(_)),
%	retract('$B'(_)),
%	numbervars(C+D,NAB,N2AB),
%	N2AB is 2*NAB.


