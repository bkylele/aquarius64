:- use_module('../../translator/library').
:- use_module('../../translator/chain').
:- use_module('../../translator/tables').
:- use_module('../../translator/link').
:- use_module('../../translator/llvm').
:- begin_tests(chain).
shipped(C) :- read_chain('aquarius-1.0/src/library/preliminary/MIPS,ULTRIX/library.x',C).
% Hashing matches i3_to_i4.cpp hash_name/4 and terms.b '# hash_name'/4:
% h' = (9h + c) /\ 1023.
test(hash_name) :-
    atom_codes(ab,Cs), hash_name(Cs,1023,0,H), H =:= (9*0'a + 0'b) /\ 1023.
test(existing_ordinals) :-
    shipped(C0), symbol_ordinals(true,234,0,C0,C1), symbol_ordinals([],0,0,C1,C2),
    symbol_ordinals((+)/2,384,2,C2,C3), C3=AC+_+_, AC =:= 897.
test(new_atoms_take_next_ordinals) :-
    shipped(C0), symbol_ordinals(fresh_atom_a,O1,0,C0,C1),
    symbol_ordinals(fresh_atom_a/3,O2,3,C1,C2), symbol_ordinals(fresh_atom_b,O3,0,C2,C3),
    O1 =:= 897, O2 =:= 897, O3 =:= 898, C3=AC+_+_, AC =:= 899.
test(declare_procedures_first_and_initializers) :-
    shipped(C0),
    declare_procedures([procedure(main/0),return,procedure('$ init_x'/0),return],
                       First,C0,C1),
    First == main/0, C1=_+_+IL, memberchk('$ init_x'/0,IL),
    chain_procedures(C1,Ps), memberchk((main/0)-compiled,Ps).
test(chain_procedures_shipped) :-
    shipped(C), chain_procedures(C,Ps), length(Ps,701),
    memberchk(('! open_stream'/3)-(foreign,openStream),Ps).
:- end_tests(chain).

:- begin_tests(link_tables).
test(sections_skip_intermediate_code) :-
    tmp_file_stream(text,F,S),
    format(S,":- bam_input.~nprocedure(a/0).~nreturn.~n:- intermediate_input.~nprocedure(b/0).~nj(tcp).~n",[]),
    close(S), read_hand_written(F,Ts), delete_file(F),
    Ts == [procedure(a/0),return].
test(encode_chain_layout) :-
    read_chain('aquarius-1.0/src/library/preliminary/MIPS,ULTRIX/library.x',C0),
    declare_procedures([procedure(main/0),return],First,C0,C1),
    encode_chain(C1,First,Init,Tables),
    Init = [procedure(initialize),allocate(0),call('$ init_$ expand_arithmetic/2'/0),
            deallocate(0),jump(main/0)],
    memberchk(name_hash_table-NH,Tables), length(NH,1024),
    memberchk(initial_atom_table-AT,Tables), length(AT,898),
    memberchk(offboard_registers-OR,Tables), length(OR,320),
    memberchk(initial_system_heap-SH,Tables),
    once(append(_,[def(atom_block(897)),atom(897),ref(name(897),1)|_],SH)),
    memberchk(procedure(main/0),SH),
    memberchk(initial_firm_heap-FH,Tables),
    once(append(_,[def(name(897)),int(0'm),ref(tail(897,1),1),def(tail(897,1))|_],FH)).
test(unknown_native,[throws(error(unknown_native_routine(nope),_))]) :-
    tmp_file(ll,F), translate([procedure(a/0),call_c(nope),return],F).
:- end_tests(link_tables).
