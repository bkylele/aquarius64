:- use_module('../../translator/library').
:- begin_tests(library_link).
test(complete_closure) :-
    library_closure([procedure(a/0),call(b/0),return,procedure(b/0),
      jump(l(b/0,1)),label(l(b/0,1)),return,procedure(unused/0),fail],
      [a/0],C,[]),length(C,7).
test(missing_errors_kept) :-
    library_closure([procedure(a/0),test(eq,tvar,r(0),error/1),return],
      [a/0],C,[error/1]),length(C,3).
test(recursive_closure) :-
    library_closure([procedure(a/0),call(b/0),return,
                    procedure(b/0),jump(a/0)],[a/0],C,[]),length(C,5).
test(address_dependency) :-
    library_closure([procedure(a/0),move(&(b/0),r(0)),return,
                    procedure(b/0),return],[a/0],C,[]),length(C,5).
test(duplicate_label,[throws(error(duplicate_library_label,_))]) :-
    library_closure([procedure(a/0),return,procedure(a/0),return],[a/0],_,_).
test(shipped_chain) :-
    read_chain('aquarius-1.0/src/library/preliminary/MIPS,ULTRIX/library.x',C),
    once(chain_atom(C,[],0)),once(chain_atom(C,true,234)),
    once(chain_atom(C,(+),384)),once(chain_atom(C,(-),67)),
    findall(N,chain_atom(C,_,N),Ns),sort(Ns,Ordinals),numlist(0,896,Ordinals),
    encode_atoms([tatm^[],tatm^(true/2)],C,[15,958511]).
test(missing_atom,[throws(error(missing_chain_atom(absent),_))]) :-
    functor(ST,tree_32,32),encode_atoms(tatm^absent,1+ST+[],_).
:- end_tests(library_link).
