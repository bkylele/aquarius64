% Checkpoint C: programs calling the shipped library, linked natively with
% every procedure library.x names (translator/link.pl). Programs are
% hand-written BAM that follows the library's entry modes (the "% mode(...)"
% lines of library.b.Z), e.g. write/1 requires a dereferenced argument.
% Expected outputs come from Aquarius 1.0 behaviour: '/' yields a float
% (user manual, arithmetic), error texts are '$ error_data'/4 entries of
% library/sources/Prolog/errors.cpp.
:- use_module('../../translator/link').
:- use_module('../../runtime/boundary').

link_generate(Dir) :-
    make_directory_path(Dir),
    atomic_list_concat([Dir,'/library.ll'],Library), library_module(Library),
    atomic_list_concat([Dir,'/boundary.ll'],Boundary), write_boundary(Boundary),
    forall(link_case(Name,Program,Out,Err,Status),
      ( atomic_list_concat([Dir,'/',Name],Base),
        atomic_list_concat([Base,'.ll'],Code), atomic_list_concat([Base,'.tables.ll'],Tables),
        program_module(Program,Code,Tables,_),
        write_text(Base,'.stdout',Out), write_text(Base,'.stderr',Err),
        format(atom(S),'~d~n',[Status]), write_text(Base,'.status',S) )).
write_text(Base,Ext,Text) :-
    atomic_list_concat([Base,Ext],Path),
    setup_call_cleanup(open(Path,write,S),format(S,'~w',[Text]),close(S)).

% Fresh unbound heap variable in r(R).
fresh(R,[move(tvar^r(h),r(R)),push(r(R),r(h),1)]).
% write/1 then nl/0 of a dereferenced permanent variable.
show(P,[deref(p(P),r(0)),call(write/1),call(nl/0)]).
show_atom(A,[move(tatm^A,r(0)),call(write/1),call(nl/0)]).

link_case(initialize_only,[procedure(main/0),return],'','',0).
link_case(write_atom,P,'hello\n','',0) :-
    show_atom(hello,W), append([[procedure(main/0),allocate(0)],W,[deallocate(0),return]],P).
link_case(write_structure,P,'f(a,[1,2],-3,X)\n','',0) :-
    append([[procedure(main/0),allocate(0)],
            [move(tstr^r(h),r(0)),push(tatm^(f/4),r(h),1),push(tatm^a,r(h),1),
             push(tlst^(r(h)+3),r(h),1),push(tint^(-3),r(h),1),push(tatm^'X',r(h),1),
             push(tint^1,r(h),1),push(tlst^(r(h)+1),r(h),1),
             push(tint^2,r(h),1),push(tatm^[],r(h),1),
             call(write/1),call(nl/0),deallocate(0),return]],P).
link_case(is_integer,P,'23\n','',0) :-
    is_program(tstr^r(h),[push(tatm^((+)/2),r(h),1),push(tint^3,r(h),1),
      push(tstr^(r(h)+1),r(h),1),push(tatm^((*)/2),r(h),1),push(tint^4,r(h),1),
      push(tint^5,r(h),1)],P).
link_case(is_float_division,P,'5.0\n','',0) :-
    is_program(tstr^r(h),[push(tatm^((/)/2),r(h),1),push(tint^10,r(h),1),
      push(tint^2,r(h),1)],P).
% errors.cpp: '$ error_data'(155,'WARNING',"~q does not evaluate to a number",fail).
% With a bound first argument, is/2 evaluates into a fresh result variable
% ('$ is *1'/2), and the error goal shows that variable: var_number/2 names
% it by its heap offset (foreigns.c varNumber), so the name is deterministic.
link_case(is_error,P,'','[WARNING: foo+1 does not evaluate to a number:\n _219 is foo+1]\n',1) :-
    append([[procedure(main/0),allocate(0),move(tint^5,r(0)),
             move(tstr^r(h),r(1)),push(tatm^((+)/2),r(h),1),push(tatm^foo,r(h),1),
             push(tint^1,r(h),1),call((is)/2)],
            [move(tatm^unreachable,r(0)),call(write/1),deallocate(0),return]],P).
link_case(setof_facts,P,'[a,b,c]\n','',0) :-
    setof_program(p(facts),Prog), Facts=[c,a,b,a],
    facts(Facts,FactsBAM), append(Prog,FactsBAM,P).
% findall/3 copies each structured instance to the firm heap and back
% ('@ make_firm_copy'/2, '@ make_copy'/2 structure and list cases).
% Fresh tail variables are named with numbervars/3 (write/1 prints
% '$VAR'(N) as a letter), so the output does not depend on heap offsets.
link_case(findall_structures,P,'[f(c,[c|A]),f(a,[a|B]),f(b,[b|C]),f(a,[a|D])]\n','',0) :-
    fresh(0,X), fresh(3,T), fresh(2,L),
    append([[procedure(main/0),allocate(1)],X,T,
            [move(tstr^r(h),r(1)),push(tatm^(f/2),r(h),1),push(r(0),r(h),1),
             push(tlst^(r(h)+1),r(h),1),push(r(0),r(h),1),push(r(3),r(h),1),
             move(r(1),r(4)),move(tstr^r(h),r(1)),push(tatm^(p/1),r(h),1),
             push(r(0),r(h),1),move(r(4),r(0))],L,
            [move(r(2),p(0)),call(findall/3),deref(p(0),r(0)),move(tint^0,r(1))],
            [move(tvar^r(h),r(2)),push(r(2),r(h),1),call(numbervars/3),
             deref(p(0),r(0)),call(write/1),call(nl/0),deallocate(1),return]],Main),
    facts([c,a,b,a],Facts), append(Main,Facts,P).
% Thousands of solutions: bagof's firm-heap copies, keysort and merge.
link_case(setof_many,P,'3000\n1\n','',0) :-
    fresh(0,X), fresh(2,L),
    append([[procedure(main/0),allocate(2)],X,
            [move(tstr^r(h),r(1)),push(tatm^(nat/2),r(h),1),push(tint^3000,r(h),1),
             push(r(0),r(h),1)],L,
            [move(r(2),p(0)),call(setof/3),
             deref(p(0),r(0)),move(r(0),p(0))],
            [move(tvar^r(h),r(1)),push(r(1),r(h),1),move(r(1),p(1)),call(length/2)],
            [deref(p(1),r(0)),call(write/1),call(nl/0),
             deref(p(0),r(0)),deref([r(0)],r(0)),call(write/1),call(nl/0),
             deallocate(2),return]],Main),
    nat(Nat), append(Main,Nat,P).
% Thousands of new atoms: '# get_atom' extends the atom table, system heap
% and firm heap past their initial images; the final lookup must find the
% first atom created through the relocated name hash table.
link_case(atom_growth,P,'a1\nsame\n','',0) :-
    fresh(1,Ds), fresh(0,A), fresh(0,B),
    append([[procedure(main/0),allocate(4),move(tint^6000,p(0)),
             label(l(main/0,1))],Ds,
            [move(r(1),p(1)),move(p(0),r(0)),call(number_chars/2),
             deref(p(1),r(2)),move(tlst^r(h),r(1)),push(tint^0'a,r(h),1),
             push(r(2),r(h),1)],A,
            [move(r(0),p(2)),call(atom_chars/2),
             sub(ti,p(0),tint^1,p(0)),jump(ti,ne,p(0),tint^0,l(main/0,1)),
             deref(p(2),r(0)),move(r(0),p(3)),call(write/1),call(nl/0),
             move(tlst^r(h),r(1)),push(tint^0'a,r(h),1),push(tlst^(r(h)+1),r(h),1),
             push(tint^0'1,r(h),1),push(tatm^[],r(h),1)],B,
            [move(r(0),p(1)),call(atom_chars/2),
             deref(p(1),r(0)),equal(r(0),p(3),l(main/0,2))],
            [move(tatm^same,r(0)),call(write/1),call(nl/0),deallocate(4),return,
             label(l(main/0,2)),move(tatm^different,r(0)),call(write/1),call(nl/0),
             deallocate(4),return]],P).
link_case(garbage_collect,P,'[1,2]\n','',0) :-
    append([[procedure(main/0),allocate(1),
             move(tlst^r(h),r(0)),push(tint^1,r(h),1),push(tlst^(r(h)+1),r(h),1),
             push(tint^2,r(h),1),push(tatm^[],r(h),1),move(r(0),p(0)),
             move(tlst^r(h),r(1)),push(tint^9,r(h),1),push(tatm^[],r(h),1),
             call(garbage_collect/0)],[deref(p(0),r(0)),call(write/1),call(nl/0),
             deallocate(1),return]],P).
link_case(halt,P,'before\n','',0) :-
    show_atom(before,W1), show_atom(after,W2),
    append([[procedure(main/0),allocate(0)],W1,[call(halt/0)],W2,
            [deallocate(0),return]],P).
link_case(global_failure,[procedure(main/0),fail],'','',1).

% X is Expression, write(X): Expression is built at H by Build.
is_program(Expr,Build,P) :-
    fresh(0,X),
    append([[procedure(main/0),allocate(1)],X,[move(r(0),p(0)),move(Expr,r(1))],Build,
            [call((is)/2)],[deref(p(0),r(0)),call(write/1),call(nl/0),
            deallocate(1),return]],P).
% setof(X, Goal(X), L), write(L) for a unary goal predicate.
setof_program(p(_),P) :-
    fresh(0,X), fresh(2,L),
    append([[procedure(main/0),allocate(1)],X,
            [move(tstr^r(h),r(1)),push(tatm^(p/1),r(h),1),push(r(0),r(h),1)],L,
            [move(r(2),p(0)),call(setof/3)],[deref(p(0),r(0)),call(write/1),
            call(nl/0),deallocate(1),return]],P).
% p(c). p(a). p(b). p(a).  as compiled try/retry/trust clauses.
facts(Atoms,[procedure(p/1)|Clauses]) :-
    length(Atoms,N), findall(C,(nth1(I,Atoms,A),fact_clause(I,N,A,C)),Cs), append(Cs,Clauses).
fact_clause(I,N,A,Code) :-
    Next is I+1,
    ( I < N -> Retry = l(p/1,Next) ; Retry = fail ),
    ( I =:= 1 -> Head = [] ; Head = [label(l(p/1,I))] ),
    append(Head,[choice(I/N,[0],Retry),move(tatm^A,r(1)),
                 unify(r(0),r(1),any,any,fail),return],Code).
% nat(N,X): X = N ; N > 1, nat(N-1,X).
nat([procedure(nat/2),entry(nat/2,2),choice(1/2,[0,1],l(nat/2,1)),
     unify(r(1),r(0),any,any,fail),return,
     label(l(nat/2,1)),choice(2/2,[0,1],fail),deref(r(0),r(0)),
     equal(r(0),tint^1,l(nat/2,2)),fail,
     label(l(nat/2,2)),sub(ti,r(0),tint^1,r(0)),jump(nat/2)]).
