back_end :-
        prompt(A,''),
        process_command_line_arguments,
        o(B),
        set_output(B),
        i(C),
        set_input(C),
        read(D),
        back_end(D,E,F,G),
        ((   nonvar(F) ->
            (   library ->
                output_chain(F)
            ;   encode_chain(F,G)
            )
        ;   true
        )),
        close(C),
        close(B),
        xi(H),
        close(H),
        xo(I),
        close(I).
back_end :-
        fatal('unrecoverable failure in back-end').
back_end(end_of_file,A,A,B) :- !.
back_end(A,B,C,D) :-
        ((   intermediate_input ->
            input_code(A,E,F)
        ;   input_code(A,G,F),
            b_to_i1(G,H),
            i1_to_i2(H,I),
            i2_to_i3(I,E)
        )),
        ((   intermediate_output ->
            output_intermediate(E),
            J=B
        ;   ((   var(B) ->
                input_chain(B)
            ;   true
            )),
            i3_to_i4(E,K,B,J,D),
            i4_to_i5(K,L),
            i5_to_i6(L,M),
            output_assembly(M)
        )),
        !,
        back_end(F,J,C,D).
process_command_line_arguments :-
        nofileerrors,
        unix(argv(A)),
        process_command_line_arguments(A).
process_command_line_arguments([]).
process_command_line_arguments(['-i',A|B]) :- !,
        ((   open(A,read,C) ->
            retract(i(D)),
            close(D),
            assert(i(C))
        ;   fatal('cannot read file',A)
        )),
        process_command_line_arguments(B).
process_command_line_arguments(['-o',A|B]) :- !,
        ((   open(A,write,C) ->
            retract(o(D)),
            close(D),
            assert(o(C))
        ;   fatal('cannot write file',A)
        )),
        process_command_line_arguments(B).
process_command_line_arguments(['-xi',A|B]) :- !,
        ((   open(A,read,C) ->
            retract(xi(D)),
            close(D),
            assert(xi(C))
        ;   fatal('cannot read file',A)
        )),
        process_command_line_arguments(B).
process_command_line_arguments(['-xo',A|B]) :- !,
        ((   open(A,write,C) ->
            retract(xo(D)),
            close(D),
            assert(xo(C))
        ;   fatal('cannot write file',A)
        )),
        process_command_line_arguments(B).
process_command_line_arguments(['-library'|A]) :- !,
        ((   library ->
            true
        ;   assert(library)
        )),
        process_command_line_arguments(A).
process_command_line_arguments(['-program'|A]) :- !,
        retractall(library),
        process_command_line_arguments(A).
process_command_line_arguments(['-intermediate_output'|A]) :- !,
        ((   intermediate_output ->
            true
        ;   assert(intermediate_output)
        )),
        process_command_line_arguments(A).
process_command_line_arguments(['-assembly_output'|A]) :- !,
        retractall(intermediate_output),
        process_command_line_arguments(A).
process_command_line_arguments(['-dbx'|A]) :- !,
        ((   dbx ->
            true
        ;   assert(dbx)
        )),
        process_command_line_arguments(A).
process_command_line_arguments(['-nodbx'|A]) :- !,
        retractall(dbx),
        process_command_line_arguments(A).
process_command_line_arguments(['-verbose'|A]) :- !,
        ((   verbose ->
            true
        ;   assert(verbose)
        )),
        process_command_line_arguments(A).
process_command_line_arguments(['-noverbose'|A]) :- !,
        retractall(verbose),
        process_command_line_arguments(A).
process_command_line_arguments(['-trace'|A]) :- !,
        ((   etrace ->
            true
        ;   assert(etrace)
        )),
        process_command_line_arguments(A).
process_command_line_arguments(['-notrace'|A]) :- !,
        retractall(etrace),
        process_command_line_arguments(A).
process_command_line_arguments(['-intermediate_input'|A]) :- !,
        ((   intermediate_input ->
            true
        ;   assert(intermediate_input)
        )),
        process_command_line_arguments(A).
process_command_line_arguments(['-bam_input'|A]) :- !,
        retractall(intermediate_input),
        process_command_line_arguments(A).
process_command_line_arguments(['-noexpand'|A]) :- !,
        ((   noexpand ->
            true
        ;   assert(noexpand)
        )),
        process_command_line_arguments(A).
process_command_line_arguments(['-expand'|A]) :- !,
        retractall(noexpand),
        process_command_line_arguments(A).
process_command_line_arguments(['-nopeep'|A]) :- !,
        retractall(peep),
        process_command_line_arguments(A).
process_command_line_arguments(['-peep'|A]) :- !,
        ((   peep ->
            true
        ;   assert(peep)
        )),
        process_command_line_arguments(A).
process_command_line_arguments(['-noprofile'|A]) :- !,
        retractall(profile),
        process_command_line_arguments(A).
process_command_line_arguments(['-profile'|A]) :- !,
        ((   profile ->
            true
        ;   assert(profile)
        )),
        process_command_line_arguments(A).
process_command_line_arguments([A|B]) :-
        error('invalid argument',A),
        process_command_line_arguments(B).
input_chain(A+B+C) :-
        xi(D),
        set_input(D),
        read(E),
        ((   E=end_of_file ->
            symbol_table([],0,(0 ',' F),B),
            A=1
        ;   E=chain_ac(A) ->
            functor(B,tree_32,32),
            read(G),
            input_chain(G,B,C)
        ;   fatal('invalid chain file',E)
        )).
input_chain(chain_st(A,B,C),D,E) :-
        arg(A,D,F),
        functor(F,tree_32,32),
        arg(B,F,C),
        read(G),
        input_chain(G,D,E).
input_chain(chain_il(A),B,A).
output_chain(A+B+C) :-
        xo(D),
        set_output(D),
        format([126,113,46,10],chain_ac(A)),
        output_chain(1,B),
        numbervars(C,0,E),
        format([126,113,46,10],chain_il(C)).
output_chain(33,A) :- !.
output_chain(A,B) :-
        arg(A,B,C),
        ((   var(C)
        ;   output_chain(1,A,C)
        )),
        D is A+1,
        output_chain(D,B).
output_chain(33,A,B) :- !.
output_chain(A,B,C) :-
        arg(A,C,D),
        ((   var(D)
        ;   numbervars(D,0,E),
            format([126,113,46,10],chain_st(B,A,D))
        )),
        F is A+1,
        output_chain(F,B,C).
input_code(A,B,C) :-
        i(D),
        set_input(D),
        input_code(A,1,C,B,[]).
input_code((:-intermediate_input),A,B,C,D) :- !,
        (   intermediate_input ->
            read(E),
            input_code(E,A,B,C,D)
        ;   (assert(intermediate_input),
            read(B)),
            D=C
        ).
input_code((:-bam_input),A,B,C,D) :- !,
        (   \+intermediate_input ->
            read(E),
            input_code(E,A,B,C,D)
        ;   (retractall(intermediate_input),
            read(B)),
            D=C
        ).
input_code(end_of_file,A,end_of_file,B,C) :- !,
        C=B.
input_code(procedure(A),B,procedure(A),C,D) :-
        (B>5000,
        !),
        D=C.
input_code(A,B,C,D,E) :-
        'C'(D,A,F),
        G is B+1,
        read(H),
        input_code(H,G,C,F,E).
member(A,[A|B]) :- !.
member(A,[B|C]) :-
        member(A,C).
specified_member(A,[]) :- !,
        fail.
specified_member(A,[A|B]) :- !.
specified_member(A,[B|C]) :-
        member(A,C).
insert_element(A,B,[B|A]).
search_element([A|B],A) :- !.
search_element([A|B],C) :-
        search_element(B,C).
remove_element([A|B],A,B) :- !.
remove_element([A|B],C,[A|D]) :-
        remove_element(B,C,D).
delete(A,[],B) :- !.
delete(A,[A|B],B) :- !.
delete(A,[B|C],[B|D]) :-
        delete(A,C,D).
nonnegative(A) :-
        integer(A),
        A>=0.
positive(A) :-
        integer(A),
        A>0.
error(A,B) :-
        current_output(C),
        set_output(user_error),
        format([91,69,82,82,79,82,58,32,126,97,58,32,126,113,93,10],[A,B]),
        set_output(C).
fatal(A) :-
        set_output(user_error),
        format([91,70,65,84,65,76,58,32,126,97,93,10],A),
        halt.
fatal(A,B) :-
        set_output(user_error),
        format([91,70,65,84,65,76,58,32,126,97,58,32,126,113,93,10],[A,B]),
        halt.
b_to_i1(A,B) :-
        b_to_i1(A,[]+[0|0],B,[]).
b_to_i1([],A,B,C) :- !,
        C=B.
b_to_i1([A|B],C,D,E) :-
        (var(A),
        !,
        fatal('variable instruction')),
        E=D.
b_to_i1([(:-verbose)|A],B,C,D) :- !,
        ((   (verbose,
            !),
            E=C
        ;   assert(verbose),
            E=C
        )),
        b_to_i1(A,B,E,D).
b_to_i1([(:-noverbose)|A],B,C,D) :- !,
        retractall(verbose),
        b_to_i1(A,B,C,D).
b_to_i1(A,B,C,D) :-
        b_to_i1_0(A,E,B,F,C,G),
        b_to_i1(E,F,G,D).
maybe_verbose(A,B,C) :-
        verbose,
        !,
        B=[verbose(A)|C],
        true.
maybe_verbose(A,B,B).
b_to_i1_0([A|B],C,D,D,E,E) :-
        var(A),
        !,
        fatal('variable instruction').
b_to_i1_0([pragma(tag(A,B))|C],C,D,E,F,G) :- !,
        maybe_verbose(pragma(tag(A,B)),F,G),
        declare_tag(A,B,D,E).
b_to_i1_0([pragma(align(A,B))|C],C,D,D,E,F) :- !,
        maybe_verbose(pragma(align(A,B)),E,F).
b_to_i1_0([A|B],C,D,E,F,G) :-
        ((   maybe_verbose(A,F,H),
            b_to_i1(A,B,C,D,I,H,G),
            !
        ;   (error('invalid b item',A),
            F=[invalid(b,A)|G],
            true),
            D=I
        )),
        clear_tags(I,E).
hash_table_size(A,B) :-
        length(A,C),
        next_power_of_two(C,D),
        B is D+2+1.
next_power_of_two(A,B) :-
        C is A-1,
        next_power_of_two(C,0,B).
next_power_of_two(0,A,A) :- !.
next_power_of_two(A,B,C) :-
        D is A>>1,
        E is B+1,
        next_power_of_two(D,E,C).
b_to_i1(A,B,B,C,C,D,D) :-
        var(A),
        !,
        fatal('variable instruction').
b_to_i1(deref(A,B),C,C,D,E,F,G) :- !,
        deref(A,B,D,E,F,G).
b_to_i1(equal(A,B,C),D,E,F,G,H,I) :- !,
        equal(A,B,C,D,E,F,G,H,I).
b_to_i1(unify_atomic(A,B,C),D,D,E,F,G,H) :- !,
        unify_atomic(A,B,C,E,F,G,H).
b_to_i1(unify(A,B,C,D,E),F,F,G,H,I,J) :- !,
        unify(A,B,C,D,E,G,H,I,J).
b_to_i1(trail(A),B,B,C,D,E,F) :- !,
        trail(A,C,D,E,F).
b_to_i1(move(A,B),C,C,D,E,F,G) :- !,
        move(A,B,D,E,F,G).
b_to_i1(pad(A),B,B,C,D,E,F) :- !,
        pad(A,C,D,E,F).
b_to_i1(push(A,B,C),D,D,E,F,G,H) :- !,
        push(A,B,C,E,F,G,H).
b_to_i1(adda(A,B,C),D,D,E,F,G,H) :- !,
        adda(A,B,C,E,F,G,H).
b_to_i1(fail,A,A,B,C,D,E) :- !,
        fail(B,C,D,E).
b_to_i1(hash(A,B,C),D,D,E,F,G,H) :- !,
        hash(A,B,C,E,F,G,H).
b_to_i1(switch(A,B,C,D,E),F,F,G,H,I,J) :- !,
        switch(A,B,C,D,E,G,H,I,J).
b_to_i1(test(A,B,C,D),E,E,F,G,H,I) :- !,
        test(A,B,C,D,F,G,H,I).
b_to_i1(jump(A,B,C,D,E),F,F,G,H,I,J) :- !,
        jump(A,B,C,D,E,G,H,I,J).
b_to_i1(choice(A,B,C),D,D,E,F,G,H) :- !,
        choice(A,B,C,E,F,G,H).
b_to_i1(cut(A),B,B,C,D,E,F) :- !,
        cut(A,C,D,E,F).
b_to_i1(allocate(A),B,B,C,D,E,F) :- !,
        allocate(A,C,D,E,F).
b_to_i1(deallocate(A),B,B,C,D,E,F) :- !,
        deallocate(A,C,D,E,F).
b_to_i1(call(A),B,B,C,D,E,F) :- !,
        call(A,C,D,E,F).
b_to_i1(return,A,A,B,C,D,E) :- !,
        return(B,C,D,E).
b_to_i1(simple_call(A),B,B,C,D,E,F) :- !,
        simple_call(A,C,D,E,F).
b_to_i1(simple_return,A,A,B,C,D,E) :- !,
        simple_return(B,C,D,E).
b_to_i1(jump(A),B,B,C,D,E,F) :- !,
        jump(A,C,D,E,F).
b_to_i1(add(A,B,C,D),E,E,F,G,H,I) :- !,
        add(A,B,C,D,F,G,H,I).
b_to_i1(sub(A,B,C,D),E,E,F,G,H,I) :- !,
        sub(A,B,C,D,F,G,H,I).
b_to_i1(mul(A,B,C,D),E,E,F,G,H,I) :- !,
        mul(A,B,C,D,F,G,H,I).
b_to_i1(div(A,B,C,D),E,E,F,G,H,I) :- !,
        div(A,B,C,D,F,G,H,I).
b_to_i1(mod(A,B,C,D),E,E,F,G,H,I) :- !,
        mod(A,B,C,D,F,G,H,I).
b_to_i1(sll(A,B,C,D),E,E,F,G,H,I) :- !,
        sll(A,B,C,D,F,G,H,I).
b_to_i1(sra(A,B,C,D),E,E,F,G,H,I) :- !,
        sra(A,B,C,D,F,G,H,I).
b_to_i1(and(A,B,C,D),E,E,F,G,H,I) :- !,
        and(A,B,C,D,F,G,H,I).
b_to_i1(or(A,B,C,D),E,E,F,G,H,I) :- !,
        or(A,B,C,D,F,G,H,I).
b_to_i1(xor(A,B,C,D),E,E,F,G,H,I) :- !,
        xor(A,B,C,D,F,G,H,I).
b_to_i1(not(A,B,C),D,D,E,F,G,H) :- !,
        not(A,B,C,E,F,G,H).
b_to_i1(i2f(A,B),C,C,D,E,F,G) :- !,
        i2f(A,B,D,E,F,G).
b_to_i1(f2i(A,B),C,C,D,E,F,G) :- !,
        f2i(A,B,D,E,F,G).
b_to_i1(procedure(A),B,B,C,D,E,F) :- !,
        procedure(A,C,D,E,F).
b_to_i1(entry(A,B),C,C,D,E,F,G) :- !,
        entry(A,B,D,E,F,G).
b_to_i1(simple_procedure(A),B,B,C,D,E,F) :- !,
        simple_procedure(A,C,D,E,F).
b_to_i1(label(A),B,B,C,D,E,F) :- !,
        label(A,C,D,E,F).
b_to_i1(pragma(A),B,B,C,D,E,F) :- !,
        pragma(A,C,D,E,F).
b_to_i1(trail_bda(A),B,B,C,D,E,F) :- !,
        trail_bda(A,C,D,E,F).
b_to_i1(queue_sda(A,B),C,C,D,E,F,G) :- !,
        queue_sda(A,B,D,E,F,G).
b_to_i1(step,A,A,B,C,D,E) :- !,
        step(B,C,D,E).
b_to_i1(jump_ind(A),B,B,C,D,E,F) :- !,
        jump_ind(A,C,D,E,F).
b_to_i1(ord(A,B,C),D,D,E,F,G,H) :- !,
        ord(A,B,C,E,F,G,H).
b_to_i1(val(A,B,C),D,D,E,F,G,H) :- !,
        val(A,B,C,E,F,G,H).
b_to_i1(val(A,B,C,D),E,E,F,G,H,I) :- !,
        val(A,B,C,D,F,G,H,I).
get_denumerable_tag(A,B,C,D) :-
        'C'(C,and(B,A,15),D).
get_float_tag(A,B,C,D) :-
        'C'(C,and(B,A,7),D).
get_pointer_tag(A,B,C,D) :-
        'C'(C,and(B,A,3),D).
remove_pointer_tag(A,B,C,D) :-
        'C'(C,srl(B,A,2),E),
        'C'(E,sll(B,2),D).
b_register(r(h)) :- !.
b_register(r(b)) :- !.
b_register(r(A)) :-
        nonnegative(A),
        !.
b_register(p(A)) :- !,
        nonnegative(A).
b_register(r(A)) :-
        b_system_register_name(A).
b_system_register_name(name_hash_table).
b_system_register_name(atom_table).
b_system_register_name(atom_count).
b_system_register_name(system_heap_next).
b_system_register_name(firm_heap_next).
b_system_register_name(ref_id_hash_table).
b_system_register_name(integer_key_tree).
b_system_register_name(stream_list).
b_system_register_name(terminal_list).
b_system_register_name(current_input_stream).
b_system_register_name(current_output_stream).
b_system_register_name(clock).
b_system_register_name(call_block_free).
b_system_register_name(ref_id_hash_block_free).
b_system_register_name(clause_block_free).
b_system_register_name(record_block_free).
b_system_register_name(stream_block_free).
b_system_register_name(state_block_free).
b_system_register_name(terminal_block_free).
b_system_register_name(top_level_b).
b_system_register_name(u0).
b_system_register_name(u1).
b_system_register_name(u2).
b_system_register_name(u3).
b_ea_to_i1_register(A,B,C,D,E,F) :-
        b_ea_to_i1_operand(A,G,C,D,E,H),
        ((   i1_immediate(G),
            !,
            H=[maybe_allocate_temporary(B)|I],
            I=[li(B,G)|F],
            true
        ;   B=G,
            H=F
        )).
b_ea_to_i1_operand(tint^0,tag(tint),A,A,B,B) :- !.
b_ea_to_i1_operand(tatm^[],tag(tatm),A,A,B,B) :- !.
b_ea_to_i1_operand(0,tag(tvar),A,A,B,B) :- !.
b_ea_to_i1_operand(A,B,C,D,E,F) :-
        b_immediate_to_i1_operand(A,B,C,D,E,F),
        !.
b_ea_to_i1_operand(A,B,C,D,E,F) :-
        b_aea_to_i1_register(A,B,C,D,E,F).
b_immediate_to_i1_operand(tint^A,tint^A,B,B,C,C) :- !.
b_immediate_to_i1_operand(tint^A-tint,tint^A-tint,B,B,C,C) :- !.
b_immediate_to_i1_operand(tatm^[],tatm^[],A,A,B,B) :- !.
b_immediate_to_i1_operand(A,A,B,B,C,C) :-
        integer(A),
        !.
b_immediate_to_i1_operand(A,B,C,C,D,E) :-
        b_immediate_to_i1_immediate(A,F),
        !,
        D=[li(B,F)|G],
        G=[maybe_allocate_temporary(B)|E],
        true.
i1_immediate(A) :-
        integer(A),
        !.
i1_immediate(A) :-
        nonvar(A),
        A=tint^B,
        !.
i1_immediate(A) :-
        nonvar(A),
        A=tatm^B,
        !.
b_immediate_to_i1_immediate(A,A) :-
        integer(A),
        !.
b_immediate_to_i1_immediate(tflt^A,tflt^A) :-
        float(A),
        !.
b_immediate_to_i1_immediate(tint^A,tint^A) :-
        integer(A),
        !.
b_immediate_to_i1_immediate(tint^A-tint,tint^A-tint) :-
        integer(A),
        !.
b_immediate_to_i1_immediate(A,A) :-
        symbol(A).
b_aea_to_i1_register(A,B,C,D,E,F) :-
        b_register(A),
        !,
        b_register_to_i1_register(A,B,C,D,E,F).
b_aea_to_i1_register(A,B,C,D,E,F) :-
        b_indirect_to_i1_register(A,B,C,D,E,F).
b_register_to_i1_register(r(h),A,B,C,D,E) :- !,
        (   fetch_push_term_data(F,G,B,H),
            G>0,
            !,
            ((   A==h,
                !,
                store_push_term_data(0,0,H,C),
                D=[addu(h,word(F))|E],
                true
            ;   (D=[addu(A,h,word(F))|I],
                I=[maybe_allocate_temporary(A)|E],
                true),
                H=C
            ))
        ;   ((   (A=h,
                !),
                D=E
            ;   D=[move(A,h)|E],
                true
            )),
            B=C
        ).
b_register_to_i1_register(r(b),b,A,A,B,B) :- !.
b_register_to_i1_register(r(b),A,B,B,C,D) :- !,
        C=[move(A,b)|E],
        E=[maybe_allocate_temporary(A)|D],
        true.
b_register_to_i1_register(r(A),r(A),B,B,C,C) :-
        nonnegative(A),
        A=<7,
        !.
b_register_to_i1_register(r(A),B,C,C,D,E) :-
        nonnegative(A),
        A=<7,
        !,
        D=[move(B,r(A))|F],
        F=[maybe_allocate_temporary(B)|E],
        true.
b_register_to_i1_register(r(A),B,C,C,D,E) :-
        nonnegative(A),
        !,
        D=[lw(B,&(r(A)))|F],
        F=[maybe_allocate_temporary(B)|E],
        true.
b_register_to_i1_register(p(A),B,C,C,D,E) :- !,
        D=[lw(B,&(p(A)))|F],
        F=[maybe_allocate_temporary(B)|E],
        true.
b_register_to_i1_register(r(A),B,C,C,D,E) :-
        D=[lw(B,&(A))|F],
        F=[maybe_allocate_temporary(B)|E],
        true.
b_indirect_to_i1_register([A+B],C,D,E,F,G) :- !,
        b_register_to_i1_register(A,H,D,I,F,J),
        ((   tag_available(A,K,I,E),
            !,
            ((   B<8192,
                !,
                J=[lw(C,H+ (word(B)-K))|L],
                L=[maybe_free_temporary(H)|M],
                true
            ;   J=[addu(N,H,word(B))|O],
                O=[maybe_free_temporary(H)|P],
                P=[allocate_temporary(N)|Q],
                Q=[lw(C,N-K)|R],
                R=[free_temporary(N)|M],
                true
            ))
        ;   (remove_pointer_tag(H,S,J,T),
            (T=[maybe_free_temporary(H)|U],
            U=[allocate_temporary(S)|V],
            true),
            (   B<8192,
                !,
                V=[lw(C,S+ (word(B)-0))|W],
                W=[free_temporary(S)|M],
                true
            ;   V=[addu(X,S,word(B))|Y],
                Y=[free_temporary(S)|Z],
                Z=[allocate_temporary(X)|A1],
                A1=[lw(C,X-0)|B1],
                B1=[free_temporary(X)|M],
                true
            )),
            I=E
        )),
        M=[maybe_allocate_temporary(C)|G],
        true.
b_indirect_to_i1_register([A-B],C,D,E,F,G) :- !,
        b_register_to_i1_register(A,H,D,I,F,J),
        ((   tag_available(A,K,I,E),
            !,
            ((   B=<8192,
                !,
                J=[lw(C,H- (word(B)+K))|L],
                L=[maybe_free_temporary(H)|M],
                true
            ;   J=[subu(N,H,word(B))|O],
                O=[maybe_free_temporary(H)|P],
                P=[allocate_temporary(N)|Q],
                Q=[lw(C,N-K)|R],
                R=[free_temporary(N)|M],
                true
            ))
        ;   (remove_pointer_tag(H,S,J,T),
            (T=[maybe_free_temporary(H)|U],
            U=[allocate_temporary(S)|V],
            true),
            (   B=<8192,
                !,
                V=[lw(C,S- (word(B)+0))|W],
                W=[free_temporary(S)|M],
                true
            ;   V=[subu(X,S,word(B))|Y],
                Y=[free_temporary(S)|Z],
                Z=[allocate_temporary(X)|A1],
                A1=[lw(C,X-0)|B1],
                B1=[free_temporary(X)|M],
                true
            )),
            I=E
        )),
        M=[maybe_allocate_temporary(C)|G],
        true.
b_indirect_to_i1_register([A],B,C,D,E,F) :-
        b_register_to_i1_register(A,G,C,H,E,I),
        ((   tag_available(A,J,H,D),
            !,
            I=[lw(B,G-J)|K],
            K=[maybe_free_temporary(G)|L],
            true
        ;   (remove_pointer_tag(G,M,I,N),
            N=[maybe_free_temporary(G)|O],
            O=[allocate_temporary(M)|P],
            P=[lw(B,M-0)|Q],
            Q=[free_temporary(M)|L],
            true),
            H=D
        )),
        L=[maybe_allocate_temporary(B)|F],
        true.
i1_operand_to_b_aea(A,B,C,D,E,F) :-
        b_register(B),
        !,
        i1_operand_to_b_register(A,B,C,D,E,F).
i1_operand_to_b_aea(A,B,C,D,E,F) :-
        (   i1_immediate(A) ->
            (E=[allocate_temporary(G)|H],
            H=[li(G,A)|I],
            true),
            i1_register_to_b_indirect(G,B,C,D,I,J),
            J=[free_temporary(G)|F],
            true
        ;   i1_register_to_b_indirect(A,B,C,D,E,F)
        ).
i1_operand_to_b_register(h,r(h),A,B,C,C) :- !,
        store_push_term_data(0,0,A,B).
i1_operand_to_b_register(A,r(h),B,C,D,E) :- !,
        store_push_term_data(0,0,B,C),
        ((   i1_immediate(A) ->
            D=[li(h,A)|E],
            true
        ;   D=[move(h,A)|E],
            true
        )).
i1_operand_to_b_register(b,r(b),A,A,B,B) :- !.
i1_operand_to_b_register(A,r(b),B,B,C,D) :- !,
        (   i1_immediate(A) ->
            C=[li(b,A)|D],
            true
        ;   C=[move(b,A)|D],
            true
        ).
i1_operand_to_b_register(r(A),r(A),B,B,C,C) :-
        nonnegative(A),
        A=<7,
        !.
i1_operand_to_b_register(A,r(B),C,C,D,E) :-
        nonnegative(B),
        B=<7,
        !,
        ((   i1_immediate(A) ->
            D=[li(r(h),A)|E],
            true
        ;   D=[move(r(B),A)|E],
            true
        )).
i1_operand_to_b_register(A,r(B),C,C,D,E) :-
        nonnegative(B),
        !,
        ((   i1_immediate(A) ->
            D=[li(F,A)|G],
            G=[allocate_temporary(F)|H],
            H=[sw(F,&(r(B)))|I],
            I=[free_temporary(F)|E],
            true
        ;   D=[sw(A,&(r(B)))|E],
            true
        )).
i1_operand_to_b_register(A,p(B),C,C,D,E) :- !,
        (   i1_immediate(A) ->
            D=[li(F,A)|G],
            G=[allocate_temporary(F)|H],
            H=[sw(F,&(p(B)))|I],
            I=[free_temporary(F)|E],
            true
        ;   D=[sw(A,&(p(B)))|E],
            true
        ).
i1_operand_to_b_register(A,r(B),C,C,D,E) :-
        (   i1_immediate(A) ->
            D=[li(F,A)|G],
            G=[allocate_temporary(F)|H],
            H=[sw(F,&(B))|I],
            I=[free_temporary(F)|E],
            true
        ;   D=[sw(A,&(B))|E],
            true
        ).
i1_register_to_b_indirect(A,[B+C],D,E,F,G) :- !,
        b_register_to_i1_register(B,H,D,I,F,J),
        ((   tag_available(B,K,I,E),
            !,
            ((   C<8192,
                !,
                J=[sw(A,H+ (word(C)-K))|L],
                L=[maybe_free_temporary(H)|G],
                true
            ;   J=[addu(M,H,word(C))|N],
                N=[maybe_free_temporary(H)|O],
                O=[allocate_temporary(M)|P],
                P=[sw(A,M-K)|Q],
                Q=[free_temporary(M)|G],
                true
            ))
        ;   (remove_pointer_tag(H,R,J,S),
            (S=[maybe_free_temporary(H)|T],
            T=[allocate_temporary(R)|U],
            true),
            (   C<8192,
                !,
                U=[sw(A,R+ (word(C)-0))|V],
                V=[free_temporary(R)|G],
                true
            ;   U=[addu(W,R,word(C))|X],
                X=[free_temporary(R)|Y],
                Y=[allocate_temporary(W)|Z],
                Z=[sw(A,W-0)|A1],
                A1=[free_temporary(W)|G],
                true
            )),
            I=E
        )).
i1_register_to_b_indirect(A,[B-C],D,E,F,G) :- !,
        b_register_to_i1_register(B,H,D,I,F,J),
        ((   tag_available(B,K,I,E),
            !,
            ((   C=<8192,
                !,
                J=[sw(A,H- (word(C)+K))|L],
                L=[maybe_free_temporary(H)|G],
                true
            ;   J=[subu(M,H,word(C))|N],
                N=[maybe_free_temporary(H)|O],
                O=[allocate_temporary(M)|P],
                P=[sw(A,M-K)|Q],
                Q=[free_temporary(M)|G],
                true
            ))
        ;   (remove_pointer_tag(H,R,J,S),
            (S=[maybe_free_temporary(H)|T],
            T=[allocate_temporary(R)|U],
            true),
            (   C=<8192,
                !,
                U=[sw(A,R- (word(C)+0))|V],
                V=[free_temporary(R)|G],
                true
            ;   U=[subu(W,R,word(C))|X],
                X=[free_temporary(R)|Y],
                Y=[allocate_temporary(W)|Z],
                Z=[sw(A,W-0)|A1],
                A1=[free_temporary(W)|G],
                true
            )),
            I=E
        )).
i1_register_to_b_indirect(A,[B],C,D,E,F) :-
        b_register_to_i1_register(B,G,C,H,E,I),
        ((   tag_available(B,J,H,D),
            !,
            I=[sw(A,G-J)|K],
            K=[maybe_free_temporary(G)|F],
            true
        ;   (remove_pointer_tag(G,L,I,M),
            M=[maybe_free_temporary(G)|N],
            N=[allocate_temporary(L)|O],
            O=[sw(A,L-0)|P],
            P=[free_temporary(L)|F],
            true),
            H=D
        )).
declare_tag(A,B,C+D,E+D) :-
        insert_element(C,A-B,E).
tag_available(r(h),0,A,A) :- !.
tag_available(A,B,C+D,C+D) :-
        search_element(C,A-B).
clear_tags(A+B,[]+B).
store_push_term_data(A,B,C+D,C+[A|B]).
fetch_push_term_data(A,B,C+[A|B],C+[A|B]).
symbol(tatm^ (A/B)) :-
        atom(A),
        positive(B),
        !.
symbol(tatm^A) :-
        atom(A).
symbol(tatm^ (A/B),B) :-
        atom(A),
        positive(B),
        !.
symbol(tatm^A,0) :-
        atom(A).
pointer_tag(tvar).
pointer_tag(tlst).
pointer_tag(tstr).
denumerable_tag(tatm).
denumerable_tag(tint).
float_tag(tflt).
procedure(A,B,B,C,D) :-
        C=[procedure(A)|D],
        true.
entry(A,B,C,C,D,E) :- !,
        (D=[beq(overflow,0,F)|G],
        G=[li(t(0),B)|H],
        H=[allocate_temporary(t(0))|I],
        I=[la(tcp,F)|J],
        J=[j(handle_overflows)|K],
        K=[free_temporary(t(0))|L],
        L=[label(F)|M],
        true),
        (   etrace,
            !,
            M=[li(t(0),tatm^ (N/O))|P],
            P=[allocate_temporary(t(0))|Q],
            Q=[la(tcp,R)|S],
            S=[j(trace_procedure)|T],
            T=[free_temporary(t(0))|U],
            U=[label(R)|E],
            true
        ;   true,
            M=E
        ).
allocate(A,B,B,C,D) :-
        C=[noreorder|E],
        E=[bltu(b,e,F)|G],
        G=[move(H,e)|I],
        I=[allocate_temporary(H)|J],
        J=[reorder|K],
        K=[move(e,b)|L],
        L=[label(F)|M],
        M=[sw(H,e+ (word(A)+word(0)))|N],
        N=[free_temporary(H)|O],
        O=[sw(cp,e+ (word(A)+word(1)))|P],
        P=[addu(e,word(A)+word(2))|D],
        true.
deallocate(A,B,B,C,D) :-
        C=[lw(cp,e-word(1))|E],
        E=[lw(e,e-word(2))|D],
        true.
call(A,B,B,C,D) :-
        C=[jal(A)|D],
        true.
return(A,A,B,C) :-
        B=[j(cp)|C],
        true.
label(A,B,C,D,E) :-
        ((   fetch_push_term_data(F,G,B,H),
            G>0,
            !,
            I is G-F,
            store_push_term_data(0,I,H,C),
            D=[addu(h,word(F))|J],
            true
        ;   (true,
            B=C),
            D=J
        )),
        J=[label(A)|E],
        true.
jump(A,B,C,D,E) :-
        ((   fetch_push_term_data(F,G,B,H),
            G>0,
            !,
            I is G-F,
            store_push_term_data(0,I,H,C),
            D=[addu(h,word(F))|J],
            true
        ;   (true,
            B=C),
            D=J
        )),
        J=[j(A)|E],
        true.
jump_ind(A,B,C,D,E) :-
        b_aea_to_i1_register(A,F,B,C,D,G),
        G=[j(F)|H],
        H=[maybe_free_temporary(F)|E],
        true.
simple_procedure(A,B,B,C,D) :-
        C=[simple_procedure(A)|D],
        true.
simple_call(A,B,B,C,D) :-
        C=[la(tcp,E)|F],
        F=[j(A)|G],
        G=[label(E)|D],
        true.
simple_return(A,A,B,C) :-
        B=[j(tcp)|C],
        true.
hash(denumerable,A,B,C,D,E,F) :-
        hash_table_size(B,G),
        H is 1<< (G-2)-1,
        I is 1+2,
        b_ea_to_i1_register(A,J,C,D,E,K),
        get_denumerable_tag(J,L,K,M),
        (M=[allocate_temporary(L)|N],
        N=[beq(L,tag(tatm),O)|P],
        P=[noreorder|Q],
        Q=[j(R)|S],
        true),
        ord_register(integer,J,L,S,T),
        (T=[reorder|U],
        U=[label(O)|V],
        true),
        ord_register(atom,J,L,V,W),
        (W=[label(R)|X],
        X=[and(L,H)|Y],
        Y=[sll(L,I)|Z],
        true),
        probe_hash_table(J,L,Z,A1),
        (A1=[free_temporary(L)|B1],
        B1=[maybe_free_temporary(J)|C1],
        C1=[word(D1)|E1],
        true),
        F1 is 1<<G,
        E1=[hash_table(word(F1),B)|G1],
        G1=[label(D1)|F],
        true.
hash(float,A,B,C,D,E,F) :-
        hash_table_size(G,H),
        I is 1<< (H-2)-1,
        J is 1+2,
        b_ea_to_i1_register(A,K,C,D,E,L),
        (L=[sra(M,K,3)|N],
        N=[allocate_temporary(M)|O],
        O=[and(M,I)|P],
        P=[sll(M,J)|Q],
        true),
        probe_hash_table(K,M,Q,R),
        (R=[free_temporary(M)|S],
        S=[maybe_free_temporary(K)|T],
        T=[word(U)|V],
        true),
        W is 1<<H,
        V=[hash_table(word(W),B)|X],
        X=[label(U)|F],
        true.
hash(structure,A,B,C,D,E,F) :-
        hash_table_size(B,G),
        H is 1<< (G-2)-1,
        I is 1+2,
        b_ea_to_i1_register(A,J,C,D,E,K),
        (K=[lw(L,J-tstr)|M],
        M=[maybe_free_temporary(J)|N],
        N=[allocate_temporary(L)|O],
        true),
        ord_register(atom,L,P,O,Q),
        (Q=[allocate_temporary(P)|R],
        R=[and(P,H)|S],
        S=[sll(P,I)|T],
        true),
        probe_hash_table(L,P,T,U),
        (U=[free_temporary(P)|V],
        V=[free_temporary(L)|W],
        W=[word(X)|Y],
        true),
        Z is 1<<G,
        Y=[hash_table(word(Z),B)|A1],
        A1=[label(X)|F],
        true.
probe_hash_table(t(0),t(1),A,B) :- !,
        'C'(A,la(tcp,C),D),
        'C'(D,j(probe_hash_table),E),
        'C'(E,label(C),B).
probe_hash_table(t(0),A,B,C) :- !,
        'C'(B,move(t(1),A),D),
        'C'(D,allocate_temporary(t(1)),E),
        'C'(E,la(tcp,F),G),
        'C'(G,j(probe_hash_table),H),
        'C'(H,free_temporary(t(1)),I),
        'C'(I,label(F),C).
probe_hash_table(A,t(1),B,C) :- !,
        'C'(B,move(t(0),A),D),
        'C'(D,allocate_temporary(t(0)),E),
        'C'(E,la(tcp,F),G),
        'C'(G,j(probe_hash_table),H),
        'C'(H,free_temporary(t(0)),I),
        'C'(I,label(F),C).
probe_hash_table(A,B,C,D) :-
        'C'(C,move(t(0),A),E),
        'C'(E,allocate_temporary(t(0)),F),
        'C'(F,move(t(1),B),G),
        'C'(G,allocate_temporary(t(1)),H),
        'C'(H,la(tcp,I),J),
        'C'(J,j(probe_hash_table),K),
        'C'(K,free_temporary(t(1)),L),
        'C'(L,free_temporary(t(0)),M),
        'C'(M,label(I),D).
switch(A,B,C,D,E,F,G,H,I) :-
        denumerable_tag(A),
        !,
        b_aea_to_i1_register(B,J,F,G,H,K),
        get_denumerable_tag(J,L,K,M),
        (M=[allocate_temporary(L)|N],
        N=[noreorder|O],
        O=[beq(L,tag(A),D)|P],
        P=[free_temporary(L)|Q],
        true),
        get_pointer_tag(J,R,Q,S),
        S=[maybe_free_temporary(J)|T],
        T=[allocate_temporary(R)|U],
        U=[reorder|V],
        V=[beq(R,tag(tvar),C)|W],
        W=[free_temporary(R)|X],
        X=[j(E)|I],
        true.
switch(A,B,C,D,E,F,G,H,I) :-
        float_tag(A),
        !,
        b_aea_to_i1_register(B,J,F,G,H,K),
        get_float_tag(J,L,K,M),
        (M=[allocate_temporary(L)|N],
        N=[noreorder|O],
        O=[beq(L,tag(A),D)|P],
        P=[free_temporary(L)|Q],
        true),
        get_pointer_tag(J,R,Q,S),
        S=[maybe_free_temporary(J)|T],
        T=[allocate_temporary(R)|U],
        U=[reorder|V],
        V=[beq(R,tag(tvar),C)|W],
        W=[free_temporary(R)|X],
        X=[j(E)|I],
        true.
switch(A,B,C,D,E,F,G,H,I) :-
        b_aea_to_i1_register(B,J,F,G,H,K),
        get_pointer_tag(J,L,K,M),
        M=[maybe_free_temporary(J)|N],
        N=[allocate_temporary(L)|O],
        O=[beq(L,tag(A),D)|P],
        P=[beq(L,tag(tvar),C)|Q],
        Q=[free_temporary(L)|R],
        R=[j(E)|I],
        true.
test(A,B,C,D,E,F,G,H) :-
        denumerable_tag(B),
        !,
        b_aea_to_i1_register(C,I,E,F,G,J),
        get_denumerable_tag(I,K,J,L),
        (L=[maybe_free_temporary(I)|M],
        M=[allocate_temporary(K)|N],
        true),
        ((   A==eq,
            !,
            N=[beq(K,tag(B),D)|O],
            true
        ;   N=[bne(K,tag(B),D)|O],
            true
        )),
        O=[free_temporary(K)|H],
        true.
test(A,B,C,D,E,F,G,H) :-
        float_tag(B),
        !,
        b_aea_to_i1_register(C,I,E,F,G,J),
        get_float_tag(I,K,J,L),
        (L=[maybe_free_temporary(I)|M],
        M=[allocate_temporary(K)|N],
        true),
        ((   A==eq,
            !,
            N=[beq(K,tag(B),D)|O],
            true
        ;   N=[bne(K,tag(B),D)|O],
            true
        )),
        O=[free_temporary(K)|H],
        true.
test(A,B,C,D,E,F,G,H) :-
        b_aea_to_i1_register(C,I,E,F,G,J),
        get_pointer_tag(I,K,J,L),
        (L=[maybe_free_temporary(I)|M],
        M=[allocate_temporary(K)|N],
        true),
        ((   A==eq,
            !,
            N=[beq(K,tag(B),D)|O],
            true
        ;   N=[bne(K,tag(B),D)|O],
            true
        )),
        O=[free_temporary(K)|H],
        true.
jump(A,B,C,D,E,F,G,H,I) :-
        equality_condition(B),
        !,
        b_ea_to_i1_operand(C,J,F,K,H,L),
        b_ea_to_i1_operand(D,M,K,G,L,N),
        ((   i1_immediate(J) ->
            (   i1_immediate(M) ->
                (N=[li(O,J)|P],
                P=[allocate_temporary(O)|Q],
                true),
                ((   B==eq,
                    Q=[beq(O,M,E)|R],
                    true
                ;   B==ne,
                    Q=[bne(O,M,E)|R],
                    true
                )),
                R=[free_temporary(O)|S],
                true
            ;   B==eq,
                N=[beq(M,J,E)|S],
                true
            ;   B==ne,
                N=[bne(M,J,E)|S],
                true
            )
        ;   B==eq,
            N=[beq(J,M,E)|S],
            true
        ;   B==ne,
            N=[bne(J,M,E)|S],
            true
        )),
        !,
        S=[maybe_free_temporary(J)|T],
        T=[maybe_free_temporary(M)|I],
        true.
jump(tf,A,B,C,D,E,F,G,H) :-
        B=tflt^I,
        !,
        b_aea_to_i1_register(C,J,E,F,G,K),
        (K=[subu(L,J,tflt)|M],
        M=[maybe_free_temporary(J)|N],
        N=[allocate_temporary(L)|O],
        O=[mtc1(L,f(0))|P],
        P=[free_temporary(L)|Q],
        Q=['cvt.d.s'(f(0),f(0))|R],
        R=['li.d'(f(1),I)|S],
        true),
        ((   A==lts,
            !,
            S=['c.lt.d'(f(1),f(0))|T],
            true
        ;   A==ges,
            !,
            S=['c.le.d'(f(0),f(1))|T],
            true
        ;   A==gts,
            !,
            S=['c.lt.d'(f(0),f(1))|T],
            true
        ;   A==les,
            !,
            S=['c.le.d'(f(1),f(0))|T],
            true
        )),
        T=[bc1t(D)|H],
        true.
jump(tf,A,B,C,D,E,F,G,H) :-
        C=tflt^I,
        !,
        b_aea_to_i1_register(B,J,E,F,G,K),
        (K=[subu(L,J,tflt)|M],
        M=[maybe_free_temporary(J)|N],
        N=[allocate_temporary(L)|O],
        O=[mtc1(L,f(0))|P],
        P=[free_temporary(L)|Q],
        Q=['cvt.d.s'(f(0),f(0))|R],
        R=['li.d'(f(1),I)|S],
        true),
        ((   A==lts,
            !,
            S=['c.lt.d'(f(0),f(1))|T],
            true
        ;   A==ges,
            !,
            S=['c.le.d'(f(1),f(0))|T],
            true
        ;   A==gts,
            !,
            S=['c.lt.d'(f(1),f(0))|T],
            true
        ;   A==les,
            !,
            S=['c.le.d'(f(0),f(1))|T],
            true
        )),
        T=[bc1t(D)|H],
        true.
jump(tf,A,B,C,D,E,F,G,H) :-
        b_aea_to_i1_register(B,I,E,J,G,K),
        (K=[subu(L,I,tflt)|M],
        M=[maybe_free_temporary(I)|N],
        N=[allocate_temporary(L)|O],
        O=[mtc1(L,f(0))|P],
        P=[free_temporary(L)|Q],
        Q=['cvt.d.s'(f(0),f(0))|R],
        true),
        b_aea_to_i1_register(C,S,J,F,R,T),
        (T=[subu(U,S,tflt)|V],
        V=[maybe_free_temporary(S)|W],
        W=[allocate_temporary(U)|X],
        X=[mtc1(U,f(1))|Y],
        Y=[free_temporary(U)|Z],
        Z=['cvt.d.s'(f(1),f(1))|A1],
        true),
        ((   A==lts,
            !,
            A1=['c.lt.d'(f(0),f(1))|B1],
            true
        ;   A==ges,
            !,
            A1=['c.le.d'(f(1),f(0))|B1],
            true
        ;   A==gts,
            !,
            A1=['c.lt.d'(f(1),f(0))|B1],
            true
        ;   A==les,
            !,
            A1=['c.le.d'(f(0),f(1))|B1],
            true
        )),
        B1=[bc1t(D)|H],
        true.
jump(A,B,C,D,E,F,G,H,I) :- !,
        b_ea_to_i1_operand(C,J,F,K,H,L),
        b_ea_to_i1_operand(D,M,K,G,L,N),
        ((   i1_immediate(J) ->
            (   i1_immediate(M) ->
                (N=[li(O,J)|P],
                P=[allocate_temporary(O)|Q],
                Q=[R|S],
                S=[free_temporary(O)|T],
                true),
                U=B,
                V=O,
                W=M
            ;   (N=[R|T],
                true),
                flip_condition(B,U),
                V=M,
                W=J
            )
        ;   (N=[R|T],
            true),
            U=B,
            V=J,
            W=M
        )),
        (T=[maybe_free_temporary(J)|X],
        X=[maybe_free_temporary(M)|I],
        true),
        ((   U==eq,
            R=beq(V,W,E)
        ;   U==ne,
            R=bne(V,W,E)
        ;   U==lts,
            R=blt(V,W,E)
        ;   U==ges,
            R=bge(V,W,E)
        ;   U==gts,
            R=bgt(V,W,E)
        ;   U==les,
            R=ble(V,W,E)
        ;   U==ltu,
            R=bltu(V,W,E)
        ;   U==geu,
            R=bgeu(V,W,E)
        ;   U==gtu,
            R=bgtu(V,W,E)
        ;   U==leu,
            R=bleu(V,W,E)
        )),
        !.
flip_condition(eq,eq).
flip_condition(ne,ne).
flip_condition(lts,gts).
flip_condition(ges,les).
flip_condition(gts,lts).
flip_condition(les,ges).
flip_condition(ltu,gtu).
flip_condition(geu,leu).
flip_condition(gtu,ltu).
flip_condition(leu,geu).
cut(A,B,C,D,E) :-
        b_aea_to_i1_register(A,F,B,G,D,H),
        i1_operand_to_b_register(F,r(b),G,C,H,I),
        I=[maybe_free_temporary(F)|J],
        J=[lw(hb,b-word(6))|E],
        true.
choice(1/A,B,C,D,D,E,F) :- !,
        (E=[noreorder|G],
        G=[bltu(e,b,H)|I],
        I=[move(J,b)|K],
        K=[allocate_temporary(J)|L],
        L=[reorder|M],
        M=[move(b,e)|N],
        N=[label(H)|O],
        true),
        save_arguments(B,P,O,Q),
        R is P+8-1,
        Q=[sw(sda_queue_next,b+ (word(R)-word(7)))|S],
        S=[sw(h,b+ (word(R)-word(6)))|T],
        T=[sw(tr,b+ (word(R)-word(5)))|U],
        U=[sw(e,b+ (word(R)-word(4)))|V],
        V=[sw(cp,b+ (word(R)-word(3)))|W],
        W=[sw(J,b+ (word(R)-word(2)))|X],
        X=[free_temporary(J)|Y],
        Y=[la(Z,C)|A1],
        A1=[allocate_temporary(Z)|B1],
        B1=[sw(Z,b+ (word(R)-word(1)))|C1],
        C1=[free_temporary(Z)|D1],
        D1=[addu(b,word(R))|E1],
        E1=[move(hb,h)|F],
        true.
choice(A/B,C,D,E,E,F,G) :-
        A<B,
        !,
        restore_arguments(C,F,H),
        H=[la(I,D)|J],
        J=[allocate_temporary(I)|K],
        K=[sw(I,b-word(1))|L],
        L=[free_temporary(I)|G],
        true.
choice(A/A,B,fail,C,C,D,E) :-
        restore_arguments(B,D,F),
        F=[lw(b,b-word(2))|G],
        G=[lw(hb,b-word(6))|E],
        true.
save_arguments(A,B,C,D) :-
        save_arguments(A,0,B,C,D).
save_arguments([],A,A,B,B).
save_arguments([A|B],C,D,E,F) :-
        b_register_to_i1_register(r(A),G,H,I,E,J),
        (J=[sw(G,b+word(C))|K],
        K=[maybe_free_temporary(G)|L],
        true),
        M is C+1,
        save_arguments(B,M,D,L,F).
restore_arguments(A,B,C) :-
        length(A,D),
        E is 8+D-1,
        restore_arguments(A,E,0,B,C).
restore_arguments([],A,B,C,C).
restore_arguments([no|A],B,C,D,E) :- !,
        F is C+1,
        restore_arguments(A,B,F,D,E).
restore_arguments([A|B],C,D,E,F) :-
        (E=[lw(G,b- (word(C)-word(D)))|H],
        H=[maybe_allocate_temporary(G)|I],
        true),
        i1_operand_to_b_register(G,r(A),J,K,I,L),
        (L=[maybe_free_temporary(G)|M],
        true),
        N is D+1,
        restore_arguments(B,C,N,M,F).
fail(A,A,B,C) :-
        B=[j(fail)|C],
        true.
arithmetic_condition(eq).
arithmetic_condition(ne).
arithmetic_condition(lts).
arithmetic_condition(ges).
arithmetic_condition(gts).
arithmetic_condition(les).
equality_condition(eq).
equality_condition(ne).
deref(A,B,C,D,E,F) :-
        b_ea_to_i1_register(A,G,C,H,E,I),
        ((   (B==A,
            !,
            J=G),
            I=K
        ;   (var(G),
            !,
            J=G),
            I=K
        ;   I=[move(J,G)|L],
            L=[maybe_allocate_temporary(J)|K],
            true
        )),
        (K=[label(M)|N],
        true),
        get_pointer_tag(J,O,N,P),
        (P=[allocate_temporary(O)|Q],
        Q=[bne(O,tag(tvar),R)|S],
        S=[lw(O,J-tvar)|T],
        T=[noreorder|U],
        U=[bne(O,J,M)|V],
        V=[move(J,O)|W],
        W=[free_temporary(O)|X],
        X=[reorder|Y],
        Y=[label(R)|Z],
        true),
        i1_operand_to_b_aea(J,B,H,D,Z,A1),
        A1=[maybe_free_temporary(J)|F],
        true.
equal(A,B,C,D,E,F,G,H,I) :-
        E=D,
        b_ea_to_i1_operand(A,J,F,K,H,L),
        b_ea_to_i1_operand(B,M,K,G,L,N),
        ((   i1_immediate(J) ->
            (   i1_immediate(M) ->
                (N=[li(O,M)|P],
                P=[allocate_temporary(O)|Q],
                true),
                (Q=[bne(O,J,C)|R],
                true),
                R=[free_temporary(O)|S],
                true
            ;   N=[bne(M,J,C)|S],
                true
            )
        ;   N=[bne(J,M,C)|S],
            true
        )),
        S=[maybe_free_temporary(J)|T],
        T=[maybe_free_temporary(M)|I],
        true.
unify(A,B,C,D,fail,E,F,G,H) :-
        b_aea_to_i1_register(A,I,E,J,G,K),
        b_aea_to_i1_register(B,L,J,M,K,N),
        ((   C==nonvar,
            !,
            ((   D==nonvar,
                !,
                unify(nonvar,nonvar,I,L,M,F,N,O)
            ;   D==var,
                !,
                unify(nonvar,var,I,L,M,F,N,O)
            ;   unify(nonvar,any,I,L,M,F,N,O)
            ))
        ;   C==var,
            !,
            ((   D==nonvar,
                !,
                unify(nonvar,var,L,I,M,F,N,O)
            ;   D==var,
                !,
                unify(var,var,I,L,M,F,N,O)
            ;   unify(var,any,I,L,M,F,N,O)
            ))
        ;   D==nonvar,
            !,
            unify(nonvar,any,L,I,M,F,N,O)
        ;   D==var,
            !,
            unify(var,any,L,I,M,F,N,O)
        ;   unify(any,any,I,L,M,F,N,O)
        )),
        O=[maybe_free_temporary(L)|P],
        P=[maybe_free_temporary(I)|H],
        true.
unify(nonvar,nonvar,A,B,C,D,E,F) :- !,
        general_unify(A,B,C,D,E,F).
unify(nonvar,var,A,B,C,D,E,F) :- !,
        (E=[sw(A,B-tvar)|G],
        true),
        trail_register(B,C,D,G,H),
        H=[move(B,A)|F],
        true.
unify(nonvar,any,A,B,C,D,E,F) :- !,
        get_pointer_tag(B,G,E,H),
        (H=[allocate_temporary(G)|I],
        I=[bne(G,tag(tvar),J)|K],
        K=[free_temporary(G)|L],
        true),
        unify(nonvar,var,A,B,C,M,L,N),
        (N=[j(O)|P],
        P=[label(J)|Q],
        true),
        unify(nonvar,nonvar,A,B,M,D,Q,R),
        R=[label(O)|F],
        true.
unify(var,var,A,B,C,D,E,F) :- !,
        (E=[bgeu(A,B,G)|H],
        H=[sw(A,B-tvar)|I],
        true),
        trail_register(B,C,J,I,K),
        (K=[j(L)|M],
        M=[label(G)|N],
        N=[sw(B,A-tvar)|O],
        true),
        trail_register(A,J,D,O,P),
        P=[label(L)|F],
        true.
unify(var,any,A,B,C,D,E,F) :- !,
        get_pointer_tag(B,G,E,H),
        (H=[allocate_temporary(G)|I],
        I=[bne(G,tag(tvar),J)|K],
        K=[free_temporary(G)|L],
        true),
        unify(var,var,A,B,C,M,L,N),
        (N=[j(O)|P],
        P=[label(J)|Q],
        true),
        unify(nonvar,var,B,A,M,D,Q,R),
        R=[label(O)|F],
        true.
unify(any,any,A,B,C,D,E,F) :-
        get_pointer_tag(B,G,E,H),
        (H=[allocate_temporary(G)|I],
        I=[bne(G,tag(tvar),J)|K],
        K=[free_temporary(G)|L],
        true),
        unify(var,any,B,A,C,M,L,N),
        (N=[j(O)|P],
        P=[label(J)|Q],
        true),
        unify(nonvar,any,B,A,M,D,Q,R),
        R=[label(O)|F],
        true.
general_unify(t(0),t(1),A,A,B,C) :- !,
        B=[la(tcp,D)|E],
        E=[j(general_unify)|F],
        F=[label(D)|C],
        true.
general_unify(t(0),A,B,B,C,D) :- !,
        C=[move(t(1),A)|E],
        E=[allocate_temporary(t(1))|F],
        F=[la(tcp,G)|H],
        H=[j(general_unify)|I],
        I=[free_temporary(t(1))|J],
        J=[label(G)|D],
        true.
general_unify(A,t(1),B,B,C,D) :- !,
        C=[move(t(0),A)|E],
        E=[allocate_temporary(t(0))|F],
        F=[la(tcp,G)|H],
        H=[j(general_unify)|I],
        I=[free_temporary(t(0))|J],
        J=[label(G)|D],
        true.
general_unify(A,B,C,C,D,E) :-
        D=[move(t(0),A)|F],
        F=[allocate_temporary(t(0))|G],
        G=[move(t(1),B)|H],
        H=[allocate_temporary(t(1))|I],
        I=[la(tcp,J)|K],
        K=[j(general_unify)|L],
        L=[free_temporary(t(1))|M],
        M=[free_temporary(t(0))|N],
        N=[label(J)|E],
        true.
trail(A,B,C,D,E) :-
        b_aea_to_i1_register(A,F,B,G,D,H),
        trail_register(F,G,C,H,I),
        I=[maybe_free_temporary(F)|E],
        true.
trail_register(A,B,B,C,D) :-
        C=[bgeu(A,hb,E)|F],
        F=[sw(A,tr+word(0))|G],
        G=[sw(A,tr+word(1))|H],
        H=[addu(tr,word(2))|I],
        I=[label(E)|D],
        true.
unify_atomic(A,B,C,D,E,F,G) :-
        b_ea_to_i1_register(B,H,D,I,F,J),
        b_aea_to_i1_register(A,K,I,E,J,L),
        get_pointer_tag(K,M,L,N),
        N=[allocate_temporary(M)|O],
        O=[bne(M,tag(tvar),P)|Q],
        Q=[sw(H,K-tvar)|R],
        R=[free_temporary(M)|S],
        S=[j(T)|U],
        U=[label(P)|V],
        V=[bne(K,H,C)|W],
        W=[maybe_free_temporary(H)|X],
        X=[maybe_free_temporary(K)|Y],
        Y=[label(T)|G],
        true.
move(A^ (r(h)+B),C,D,E,F,G) :-
        pointer_tag(A),
        !,
        ((   fetch_push_term_data(H,I,D,J),
            I>0,
            !,
            F=[addu(K,h,word(H)+word(B)+A)|L],
            true
        ;   (F=[addu(K,h,word(B)+A)|L],
            true),
            D=J
        )),
        (L=[maybe_allocate_temporary(K)|M],
        true),
        i1_operand_to_b_aea(K,C,J,E,M,N),
        N=[maybe_free_temporary(K)|G],
        true.
move(A^ (B+C),D,E,F,G,H) :-
        pointer_tag(A),
        !,
        b_aea_to_i1_register(B,I,E,J,G,K),
        ((   tag_available(B,L,J,M),
            !,
            K=[addu(N,I,word(C)+A-L)|O],
            O=[maybe_free_temporary(I)|P],
            P=[maybe_allocate_temporary(N)|Q],
            true
        ;   (remove_pointer_tag(I,N,K,R),
            R=[maybe_free_temporary(I)|S],
            S=[maybe_allocate_temporary(N)|T],
            T=[addu(N,N,word(C)+A)|Q],
            true),
            J=M
        )),
        i1_operand_to_b_aea(N,D,M,F,Q,U),
        U=[maybe_free_temporary(N)|H],
        true.
move(A^r(h),B,C,D,E,F) :-
        pointer_tag(A),
        !,
        ((   fetch_push_term_data(G,H,C,I),
            H>0,
            !,
            E=[addu(J,h,word(G)+A)|K],
            true
        ;   (E=[addu(J,h,A)|K],
            true),
            C=I
        )),
        (K=[maybe_allocate_temporary(J)|L],
        true),
        i1_operand_to_b_aea(J,B,I,D,L,M),
        M=[maybe_free_temporary(J)|F],
        true.
move(A^B,C,D,E,F,G) :-
        pointer_tag(A),
        !,
        b_aea_to_i1_register(B,H,D,I,F,J),
        ((   tag_available(B,K,I,L),
            !,
            J=[addu(M,H,A-K)|N],
            N=[maybe_free_temporary(H)|O],
            O=[maybe_allocate_temporary(M)|P],
            true
        ;   (remove_pointer_tag(H,M,J,Q),
            Q=[maybe_free_temporary(H)|R],
            R=[maybe_allocate_temporary(M)|S],
            S=[addu(M,M,A)|P],
            true),
            I=L
        )),
        i1_operand_to_b_aea(M,C,L,E,P,T),
        T=[maybe_free_temporary(M)|G],
        true.
move(A,B,C,D,E,F) :-
        b_ea_to_i1_register(A,G,C,H,E,I),
        !,
        i1_operand_to_b_aea(G,B,H,D,I,J),
        J=[maybe_free_temporary(G)|F],
        true.
push(A^ (r(h)+B),C,D,E,F,G,H) :-
        pointer_tag(A),
        !,
        ((   fetch_push_term_data(I,J,E,K),
            J>0,
            !,
            G=[addu(L,h,word(I)+word(B)+A)|M],
            true
        ;   (G=[addu(L,h,word(B)+A)|M],
            true),
            E=K
        )),
        (M=[allocate_temporary(L)|N],
        true),
        push_1(L,C,D,K,F,N,O),
        O=[free_temporary(L)|H],
        true.
push(A^ (B+C),D,E,F,G,H,I) :-
        pointer_tag(A),
        !,
        b_aea_to_i1_register(B,J,F,K,H,L),
        ((   tag_available(B,M,K,N),
            !,
            L=[addu(O,J,word(C)+A-M)|P],
            P=[maybe_free_temporary(J)|Q],
            Q=[allocate_temporary(O)|R],
            true
        ;   (remove_pointer_tag(J,O,L,S),
            S=[maybe_free_temporary(J)|T],
            T=[allocate_temporary(O)|U],
            U=[addu(O,O,word(C)+A)|R],
            true),
            K=N
        )),
        push_1(O,D,E,N,G,R,V),
        V=[free_temporary(O)|I],
        true.
push(A^r(h),B,C,D,E,F,G) :-
        pointer_tag(A),
        !,
        ((   fetch_push_term_data(H,I,D,J),
            I>0,
            !,
            F=[addu(K,h,word(H)+A)|L],
            true
        ;   (F=[addu(K,h,A)|L],
            true),
            D=J
        )),
        (L=[allocate_temporary(K)|M],
        true),
        push_1(K,B,C,J,E,M,N),
        N=[free_temporary(K)|G],
        true.
push(A^B,C,D,E,F,G,H) :-
        pointer_tag(A),
        !,
        b_aea_to_i1_register(B,I,E,J,G,K),
        ((   tag_available(B,L,J,M),
            !,
            K=[addu(N,I,A-L)|O],
            O=[maybe_free_temporary(I)|P],
            P=[allocate_temporary(N)|Q],
            true
        ;   (remove_pointer_tag(I,N,K,R),
            R=[maybe_free_temporary(I)|S],
            S=[allocate_temporary(N)|T],
            T=[addu(N,N,A)|Q],
            true),
            J=M
        )),
        push_1(N,C,D,M,F,Q,U),
        U=[free_temporary(N)|H],
        true.
push(A,B,C,D,E,F,G) :-
        b_ea_to_i1_register(A,H,D,I,F,J),
        push_1(H,B,C,I,E,J,K),
        K=[maybe_free_temporary(H)|G],
        true.
push_1(A,r(h),B,C,D,E,F) :- !,
        (   fetch_push_term_data(G,H,C,I),
            H>0,
            !,
            ((   G<8192,
                !,
                (E=[sw(A,h+word(G))|J],
                true),
                K is G+B,
                ((   (K<H,
                    !,
                    store_push_term_data(K,H,I,D)),
                    J=F
                ;   store_push_term_data(0,0,I,D),
                    J=[addu(h,word(H))|F],
                    true
                ))
            ;   (E=[addu(h,word(G))|L],
                L=[sw(A,h+word(0))|M],
                true),
                N is H-G,
                ((   (B<N,
                    !,
                    store_push_term_data(B,N,I,D)),
                    M=F
                ;   store_push_term_data(0,0,I,D),
                    M=[addu(h,word(N))|F],
                    true
                ))
            ))
        ;   ((E=[sw(A,h+word(0))|O],
            true),
            O=[addu(h,word(B))|F],
            true),
            C=D
        ).
push_1(A,B,C,D,E,F,G) :-
        b_register_to_i1_register(B,H,D,I,F,J),
        ((   tag_available(B,K,I,L),
            !,
            J=[sw(A,H-K)|M],
            true
        ;   (remove_pointer_tag(H,N,J,O),
            O=[allocate_temporary(N)|P],
            P=[sw(A,N-0)|Q],
            Q=[free_temporary(N)|M],
            true),
            I=L
        )),
        (M=[addu(H,word(C))|R],
        true),
        i1_operand_to_b_register(H,B,L,E,R,S),
        S=[maybe_free_temporary(H)|G],
        true.
adda(r(h),A,r(h),B,C,D,E) :-
        integer(A),
        !,
        ((   fetch_push_term_data(F,G,B,H),
            G>0,
            !,
            I is F+A,
            ((   (I<G,
                !,
                store_push_term_data(I,G,H,C)),
                D=E
            ;   store_push_term_data(0,0,H,C),
                D=[addu(h,word(G))|E],
                true
            ))
        ;   (D=[addu(h,word(A))|E],
            true),
            B=C
        )).
adda(A,B,C,D,E,F,G) :-
        integer(B),
        !,
        b_aea_to_i1_register(A,H,D,I,F,J),
        (J=[addu(K,H,word(B))|L],
        L=[maybe_free_temporary(H)|M],
        M=[maybe_allocate_temporary(K)|N],
        true),
        i1_operand_to_b_aea(K,C,I,E,N,O),
        O=[maybe_free_temporary(K)|G],
        true.
adda(A,B,C,D,E,F,G) :-
        b_aea_to_i1_register(B,H,D,I,F,J),
        scale_displacement(H,K,J,L),
        (L=[maybe_free_temporary(H)|M],
        M=[allocate_temporary(K)|N],
        true),
        b_aea_to_i1_register(A,O,I,P,N,Q),
        (Q=[addu(R,K,O)|S],
        S=[maybe_free_temporary(O)|T],
        T=[free_temporary(K)|U],
        U=[maybe_allocate_temporary(R)|V],
        true),
        i1_operand_to_b_aea(R,C,P,E,V,W),
        W=[maybe_free_temporary(R)|G],
        true.
pad(A,B,C,D,E) :-
        (   fetch_push_term_data(F,G,B,H),
            G>0,
            !,
            I is F+A,
            ((   (I<G,
                !,
                store_push_term_data(I,G,H,C)),
                D=E
            ;   store_push_term_data(0,0,H,C),
                D=[addu(h,word(G))|E],
                true
            ))
        ;   (D=[addu(h,word(A))|E],
            true),
            B=C
        ).
pragma(push(term(A)),B,C,D,D) :- !,
        store_push_term_data(0,A,B,C).
pragma(push(A),B,B,C,C).
trail_bda(A,B,C,D,E) :-
        b_aea_to_i1_register(A,F,B,G,D,H),
        (H=[noreorder|I],
        I=[bgeu(F,hb,J)|K],
        true),
        ((   tag_available(F,L,G,C),
            !,
            K=[subu(M,F,L)|N],
            true
        ;   remove_pointer_tag(F,M,K,N),
            G=C
        )),
        N=[maybe_free_temporary(F)|O],
        O=[allocate_temporary(M)|P],
        P=[reorder|Q],
        Q=[lw(R,M-0)|S],
        S=[allocate_temporary(R)|T],
        T=[sw(M,tr+word(0))|U],
        U=[sw(R,tr+word(1))|V],
        V=[free_temporary(R)|W],
        W=[free_temporary(M)|X],
        X=[addu(tr,word(2))|Y],
        Y=[label(J)|E],
        true.
queue_sda(A,B,C,D,E,F) :-
        b_ea_to_i1_register(B,G,C,H,E,I),
        b_aea_to_i1_register(A,J,H,K,I,L),
        ((   tag_available(J,M,K,D),
            !,
            L=[subu(N,J,M)|O],
            true
        ;   remove_pointer_tag(J,N,L,O),
            K=D
        )),
        O=[maybe_free_temporary(J)|P],
        P=[allocate_temporary(N)|Q],
        Q=[sw(N,sda_queue_next+word(0))|R],
        R=[free_temporary(N)|S],
        S=[sw(G,sda_queue_next+word(1))|T],
        T=[maybe_free_temporary(G)|U],
        U=[addu(sda_queue_next,word(2))|F],
        true.
step(A,A,B,C) :-
        B=[lw(D,&(sda_queue))|E],
        E=[allocate_temporary(D)|F],
        F=[beq(D,sda_queue_next,G)|H],
        H=[label(I)|J],
        J=[lw(K,D+word(0))|L],
        L=[allocate_temporary(K)|M],
        M=[bgeu(K,hb,N)|O],
        O=[sw(K,tr+word(0))|P],
        P=[lw(Q,K-0)|R],
        R=[allocate_temporary(Q)|S],
        S=[sw(Q,tr+word(1))|T],
        T=[addu(tr,word(2))|U],
        U=[label(N)|V],
        V=[lw(Q,D+word(1))|W],
        W=[addu(D,word(2))|X],
        X=[sw(Q,K-0)|Y],
        Y=[free_temporary(Q)|Z],
        Z=[free_temporary(K)|A1],
        A1=[bne(D,sda_queue_next,I)|B1],
        B1=[free_temporary(D)|C1],
        C1=[lw(sda_queue_next,&(sda_queue))|D1],
        D1=[label(G)|C],
        true.
scale_displacement(A,B,C,D) :-
        C=[sll(B,A,2)|D],
        true.
add(ti,A,B,C,D,E,F,G) :-
        A=tint^H,
        !,
        b_ea_to_i1_register(B,I,D,J,F,K),
        (K=[addu(L,I,A-tint)|M],
        M=[maybe_free_temporary(I)|N],
        N=[maybe_allocate_temporary(L)|O],
        true),
        i1_operand_to_b_aea(L,C,J,E,O,P),
        P=[maybe_free_temporary(L)|G],
        true.
add(ti,A,B,C,D,E,F,G) :-
        B=tint^H,
        !,
        b_aea_to_i1_register(A,I,D,J,F,K),
        (K=[addu(L,I,B-tint)|M],
        M=[maybe_free_temporary(I)|N],
        N=[maybe_allocate_temporary(L)|O],
        true),
        i1_operand_to_b_aea(L,C,J,E,O,P),
        P=[maybe_free_temporary(L)|G],
        true.
add(ti,A,B,C,D,E,F,G) :-
        b_aea_to_i1_register(B,H,D,I,F,J),
        (J=[subu(K,H,tint)|L],
        L=[maybe_free_temporary(H)|M],
        M=[allocate_temporary(K)|N],
        true),
        b_aea_to_i1_register(A,O,I,P,N,Q),
        (Q=[addu(R,K,O)|S],
        S=[maybe_free_temporary(O)|T],
        T=[free_temporary(K)|U],
        U=[maybe_allocate_temporary(R)|V],
        true),
        i1_operand_to_b_aea(R,C,P,E,V,W),
        W=[maybe_free_temporary(R)|G],
        true.
add(tf,A,B,C,D,E,F,G) :-
        A=tflt^H,
        !,
        b_ea_to_i1_register(B,I,D,J,F,K),
        (K=[subu(L,I,tflt)|M],
        M=[maybe_free_temporary(I)|N],
        N=[allocate_temporary(L)|O],
        O=[mtc1(L,f(0))|P],
        P=[free_temporary(L)|Q],
        Q=['cvt.d.s'(f(0),f(0))|R],
        R=['li.d'(f(1),H)|S],
        S=['add.d'(f(2),f(0),f(1))|T],
        T=['cvt.s.d'(f(2),f(2))|U],
        U=[mfc1(V,f(2))|W],
        W=[allocate_temporary(V)|X],
        true),
        single_to_29(V,X,Y),
        (Y=[addu(Z,V,tflt)|A1],
        A1=[free_temporary(V)|B1],
        B1=[maybe_allocate_temporary(Z)|C1],
        true),
        i1_operand_to_b_aea(Z,C,J,E,C1,D1),
        D1=[maybe_free_temporary(Z)|G],
        true.
add(tf,A,B,C,D,E,F,G) :-
        B=tflt^H,
        !,
        b_aea_to_i1_register(A,I,D,J,F,K),
        (K=[subu(L,I,tflt)|M],
        M=[maybe_free_temporary(I)|N],
        N=[allocate_temporary(L)|O],
        O=[mtc1(L,f(0))|P],
        P=[free_temporary(L)|Q],
        Q=['cvt.d.s'(f(0),f(0))|R],
        R=['li.d'(f(1),H)|S],
        S=['add.d'(f(2),f(0),f(1))|T],
        T=['cvt.s.d'(f(2),f(2))|U],
        U=[mfc1(V,f(2))|W],
        W=[allocate_temporary(V)|X],
        true),
        single_to_29(V,X,Y),
        (Y=[addu(Z,V,tflt)|A1],
        A1=[free_temporary(V)|B1],
        B1=[maybe_allocate_temporary(Z)|C1],
        true),
        i1_operand_to_b_aea(Z,C,J,E,C1,D1),
        D1=[maybe_free_temporary(Z)|G],
        true.
add(tf,A,B,C,D,E,F,G) :-
        b_aea_to_i1_register(A,H,D,I,F,J),
        (J=[subu(K,H,tflt)|L],
        L=[maybe_free_temporary(H)|M],
        M=[allocate_temporary(K)|N],
        N=[mtc1(K,f(0))|O],
        O=[free_temporary(K)|P],
        P=['cvt.d.s'(f(0),f(0))|Q],
        true),
        b_aea_to_i1_register(B,R,I,S,Q,T),
        (T=[subu(U,R,tflt)|V],
        V=[maybe_free_temporary(R)|W],
        W=[allocate_temporary(U)|X],
        X=[mtc1(U,f(1))|Y],
        Y=[free_temporary(U)|Z],
        Z=['cvt.d.s'(f(1),f(1))|A1],
        A1=['add.d'(f(2),f(0),f(1))|B1],
        B1=['cvt.s.d'(f(2),f(2))|C1],
        C1=[mfc1(D1,f(2))|E1],
        E1=[allocate_temporary(D1)|F1],
        true),
        single_to_29(D1,F1,G1),
        (G1=[addu(H1,D1,tflt)|I1],
        I1=[free_temporary(D1)|J1],
        J1=[maybe_allocate_temporary(H1)|K1],
        true),
        i1_operand_to_b_aea(H1,C,S,E,K1,L1),
        L1=[maybe_free_temporary(H1)|G],
        true.
add(nt,A,B,C,D,E,F,G) :-
        b_ea_to_i1_operand(A,H,D,I,F,J),
        b_ea_to_i1_operand(B,K,I,L,J,M),
        ((   i1_immediate(H) ->
            (   i1_immediate(K) ->
                M=[li(N,H)|O],
                O=[allocate_temporary(N)|P],
                P=[addu(Q,N,K)|R],
                R=[free_temporary(N)|S],
                true
            ;   M=[addu(Q,K,H)|S],
                true
            )
        ;   M=[addu(Q,H,K)|S],
            true
        )),
        (S=[maybe_free_temporary(H)|T],
        T=[maybe_free_temporary(K)|U],
        U=[maybe_allocate_temporary(Q)|V],
        true),
        i1_operand_to_b_aea(Q,C,L,E,V,W),
        W=[maybe_free_temporary(Q)|G],
        true.
sub(ti,A,B,C,D,E,F,G) :-
        A=tint^H,
        !,
        (F=[li(I,A)|J],
        J=[allocate_temporary(I)|K],
        true),
        b_ea_to_i1_operand(B,L,D,M,K,N),
        (N=[subu(O,I,L)|P],
        P=[maybe_free_temporary(L)|Q],
        Q=[free_temporary(I)|R],
        R=[maybe_allocate_temporary(O)|S],
        S=[addu(O,tint)|T],
        true),
        i1_operand_to_b_aea(O,C,M,E,T,U),
        U=[maybe_free_temporary(O)|G],
        true.
sub(ti,A,B,C,D,E,F,G) :-
        B=tint^H,
        !,
        b_aea_to_i1_register(A,I,D,J,F,K),
        (K=[subu(L,I,B-tint)|M],
        M=[maybe_free_temporary(I)|N],
        N=[maybe_allocate_temporary(L)|O],
        true),
        i1_operand_to_b_aea(L,C,J,E,O,P),
        P=[maybe_free_temporary(L)|G],
        true.
sub(ti,A,B,C,D,E,F,G) :-
        b_aea_to_i1_register(A,H,D,I,F,J),
        b_aea_to_i1_register(B,K,I,L,J,M),
        (M=[subu(N,H,K)|O],
        O=[maybe_free_temporary(K)|P],
        P=[maybe_free_temporary(H)|Q],
        Q=[maybe_allocate_temporary(N)|R],
        R=[addu(N,tint)|S],
        true),
        i1_operand_to_b_aea(N,C,L,E,S,T),
        T=[maybe_free_temporary(N)|G],
        true.
sub(tf,A,B,C,D,E,F,G) :-
        A=tflt^H,
        !,
        b_ea_to_i1_register(B,I,D,J,F,K),
        (K=[subu(L,I,tflt)|M],
        M=[maybe_free_temporary(I)|N],
        N=[allocate_temporary(L)|O],
        O=[mtc1(L,f(0))|P],
        P=[free_temporary(L)|Q],
        Q=['cvt.d.s'(f(0),f(0))|R],
        R=['li.d'(f(1),H)|S],
        S=['sub.d'(f(2),f(1),f(0))|T],
        T=['cvt.s.d'(f(2),f(2))|U],
        U=[mfc1(V,f(2))|W],
        W=[allocate_temporary(V)|X],
        true),
        single_to_29(V,X,Y),
        (Y=[addu(Z,V,tflt)|A1],
        A1=[free_temporary(V)|B1],
        B1=[maybe_allocate_temporary(Z)|C1],
        true),
        i1_operand_to_b_aea(Z,C,J,E,C1,D1),
        D1=[maybe_free_temporary(Z)|G],
        true.
sub(tf,A,B,C,D,E,F,G) :-
        B=tflt^H,
        !,
        b_aea_to_i1_register(A,I,D,J,F,K),
        (K=[subu(L,I,tflt)|M],
        M=[maybe_free_temporary(I)|N],
        N=[allocate_temporary(L)|O],
        O=[mtc1(L,f(0))|P],
        P=[free_temporary(L)|Q],
        Q=['cvt.d.s'(f(0),f(0))|R],
        R=['li.d'(f(1),H)|S],
        S=['sub.d'(f(2),f(0),f(1))|T],
        T=['cvt.s.d'(f(2),f(2))|U],
        U=[mfc1(V,f(2))|W],
        W=[allocate_temporary(V)|X],
        true),
        single_to_29(V,X,Y),
        (Y=[addu(Z,V,tflt)|A1],
        A1=[free_temporary(V)|B1],
        B1=[maybe_allocate_temporary(Z)|C1],
        true),
        i1_operand_to_b_aea(Z,C,J,E,C1,D1),
        D1=[maybe_free_temporary(Z)|G],
        true.
sub(tf,A,B,C,D,E,F,G) :-
        b_aea_to_i1_register(A,H,D,I,F,J),
        (J=[subu(K,H,tflt)|L],
        L=[maybe_free_temporary(H)|M],
        M=[allocate_temporary(K)|N],
        N=[mtc1(K,f(0))|O],
        O=[free_temporary(K)|P],
        P=['cvt.d.s'(f(0),f(0))|Q],
        true),
        b_aea_to_i1_register(B,R,I,S,Q,T),
        (T=[subu(U,R,tflt)|V],
        V=[maybe_free_temporary(R)|W],
        W=[allocate_temporary(U)|X],
        X=[mtc1(U,f(1))|Y],
        Y=[free_temporary(U)|Z],
        Z=['cvt.d.s'(f(1),f(1))|A1],
        A1=['sub.d'(f(2),f(0),f(1))|B1],
        B1=['cvt.s.d'(f(2),f(2))|C1],
        C1=[mfc1(D1,f(2))|E1],
        E1=[allocate_temporary(D1)|F1],
        true),
        single_to_29(D1,F1,G1),
        (G1=[addu(H1,D1,tflt)|I1],
        I1=[free_temporary(D1)|J1],
        J1=[maybe_allocate_temporary(H1)|K1],
        true),
        i1_operand_to_b_aea(H1,C,S,E,K1,L1),
        L1=[maybe_free_temporary(H1)|G],
        true.
sub(nt,A,B,C,D,E,F,G) :-
        integer(B),
        !,
        b_ea_to_i1_register(A,H,D,I,F,J),
        (J=[subu(K,H,B)|L],
        L=[maybe_free_temporary(H)|M],
        M=[maybe_allocate_temporary(K)|N],
        true),
        i1_operand_to_b_aea(K,C,I,E,N,O),
        O=[maybe_free_temporary(K)|G],
        true.
sub(nt,A,B,C,D,E,F,G) :-
        b_ea_to_i1_register(A,H,D,I,F,J),
        b_ea_to_i1_register(B,K,I,L,J,M),
        (M=[subu(N,H,K)|O],
        O=[maybe_free_temporary(K)|P],
        P=[maybe_free_temporary(H)|Q],
        Q=[maybe_allocate_temporary(N)|R],
        true),
        i1_operand_to_b_aea(N,C,L,E,R,S),
        S=[maybe_free_temporary(N)|G],
        true.
mul(ti,A,B,C,D,E,F,G) :-
        A=tint^H,
        !,
        b_ea_to_i1_register(B,I,D,J,F,K),
        ord_register(integer,I,L,K,M),
        (M=[maybe_free_temporary(I)|N],
        N=[maybe_allocate_temporary(L)|O],
        O=[mul(L,H)|P],
        true),
        val_register(tint,L,L,P,Q),
        i1_operand_to_b_aea(L,C,J,E,Q,R),
        R=[maybe_free_temporary(L)|G],
        true.
mul(ti,A,B,C,D,E,F,G) :-
        B=tint^H,
        !,
        b_ea_to_i1_register(A,I,D,J,F,K),
        ord_register(integer,I,L,K,M),
        (M=[maybe_free_temporary(I)|N],
        N=[maybe_allocate_temporary(L)|O],
        O=[mul(L,H)|P],
        true),
        val_register(tint,L,L,P,Q),
        i1_operand_to_b_aea(L,C,J,E,Q,R),
        R=[maybe_free_temporary(L)|G],
        true.
mul(ti,A,B,C,D,E,F,G) :-
        b_aea_to_i1_register(A,H,D,I,F,J),
        ord_register(integer,H,K,J,L),
        (L=[maybe_free_temporary(H)|M],
        M=[allocate_temporary(K)|N],
        true),
        b_aea_to_i1_register(B,O,I,P,N,Q),
        ord_register(integer,O,R,Q,S),
        (S=[maybe_free_temporary(O)|T],
        T=[allocate_temporary(R)|U],
        U=[mul(V,K,R)|W],
        W=[free_temporary(R)|X],
        X=[free_temporary(K)|Y],
        Y=[maybe_allocate_temporary(V)|Z],
        true),
        val_register(tint,V,V,Z,A1),
        i1_operand_to_b_aea(V,C,P,E,A1,B1),
        B1=[maybe_free_temporary(V)|G],
        true.
mul(tf,A,B,C,D,E,F,G) :-
        A=tflt^H,
        !,
        b_ea_to_i1_register(B,I,D,J,F,K),
        (K=[subu(L,I,tflt)|M],
        M=[maybe_free_temporary(I)|N],
        N=[allocate_temporary(L)|O],
        O=[mtc1(L,f(0))|P],
        P=[free_temporary(L)|Q],
        Q=['cvt.d.s'(f(0),f(0))|R],
        R=['li.d'(f(1),H)|S],
        S=['mul.d'(f(2),f(1),f(0))|T],
        T=['cvt.s.d'(f(2),f(2))|U],
        U=[mfc1(V,f(2))|W],
        W=[allocate_temporary(V)|X],
        true),
        single_to_29(V,X,Y),
        (Y=[addu(Z,V,tflt)|A1],
        A1=[free_temporary(V)|B1],
        B1=[maybe_allocate_temporary(Z)|C1],
        true),
        i1_operand_to_b_aea(Z,C,J,E,C1,D1),
        D1=[maybe_free_temporary(Z)|G],
        true.
mul(tf,A,B,C,D,E,F,G) :-
        B=tflt^H,
        !,
        b_ea_to_i1_register(A,I,D,J,F,K),
        (K=[subu(L,I,tflt)|M],
        M=[maybe_free_temporary(I)|N],
        N=[allocate_temporary(L)|O],
        O=[mtc1(L,f(0))|P],
        P=[free_temporary(L)|Q],
        Q=['cvt.d.s'(f(0),f(0))|R],
        R=['li.d'(f(1),H)|S],
        S=['mul.d'(f(2),f(0),f(1))|T],
        T=['cvt.s.d'(f(2),f(2))|U],
        U=[mfc1(V,f(2))|W],
        W=[allocate_temporary(V)|X],
        true),
        single_to_29(V,X,Y),
        (Y=[addu(Z,V,tflt)|A1],
        A1=[free_temporary(V)|B1],
        B1=[maybe_allocate_temporary(Z)|C1],
        true),
        i1_operand_to_b_aea(Z,C,J,E,C1,D1),
        D1=[maybe_free_temporary(Z)|G],
        true.
mul(tf,A,B,C,D,E,F,G) :-
        b_aea_to_i1_register(A,H,D,I,F,J),
        (J=[subu(K,H,tflt)|L],
        L=[maybe_free_temporary(H)|M],
        M=[allocate_temporary(K)|N],
        N=[mtc1(K,f(0))|O],
        O=[free_temporary(K)|P],
        P=['cvt.d.s'(f(0),f(0))|Q],
        true),
        b_aea_to_i1_register(B,R,I,S,Q,T),
        (T=[subu(U,R,tflt)|V],
        V=[maybe_free_temporary(R)|W],
        W=[allocate_temporary(U)|X],
        X=[mtc1(U,f(1))|Y],
        Y=[free_temporary(U)|Z],
        Z=['cvt.d.s'(f(1),f(1))|A1],
        A1=['mul.d'(f(2),f(0),f(1))|B1],
        B1=['cvt.s.d'(f(2),f(2))|C1],
        C1=[mfc1(D1,f(2))|E1],
        E1=[allocate_temporary(D1)|F1],
        true),
        single_to_29(D1,F1,G1),
        (G1=[addu(H1,D1,tflt)|I1],
        I1=[free_temporary(D1)|J1],
        J1=[maybe_allocate_temporary(H1)|K1],
        true),
        i1_operand_to_b_aea(H1,C,S,E,K1,L1),
        L1=[maybe_free_temporary(H1)|G],
        true.
mul(nt,A,B,C,D,E,F,G) :-
        integer(A),
        !,
        b_ea_to_i1_register(B,H,D,I,F,J),
        (J=[move(K,H)|L],
        L=[maybe_free_temporary(H)|M],
        M=[maybe_allocate_temporary(K)|N],
        N=[mul(K,A)|O],
        true),
        i1_operand_to_b_aea(K,C,I,E,O,P),
        P=[maybe_free_temporary(K)|G],
        true.
mul(nt,A,B,C,D,E,F,G) :-
        integer(B),
        !,
        b_ea_to_i1_register(A,H,D,I,F,J),
        (J=[move(K,H)|L],
        L=[maybe_free_temporary(H)|M],
        M=[maybe_allocate_temporary(K)|N],
        N=[mul(K,B)|O],
        true),
        i1_operand_to_b_aea(K,C,I,E,O,P),
        P=[maybe_free_temporary(K)|G],
        true.
mul(nt,A,B,C,D,E,F,G) :-
        b_aea_to_i1_register(A,H,D,I,F,J),
        b_aea_to_i1_register(B,K,I,L,J,M),
        (M=[mul(N,H,K)|O],
        O=[maybe_free_temporary(K)|P],
        P=[maybe_free_temporary(H)|Q],
        Q=[maybe_allocate_temporary(N)|R],
        true),
        i1_operand_to_b_aea(N,C,L,E,R,S),
        S=[maybe_free_temporary(N)|G],
        true.
div(ti,A,B,C,D,E,F,G) :-
        A=tint^H,
        !,
        b_ea_to_i1_register(B,I,D,J,F,K),
        ord_register(integer,I,L,K,M),
        (M=[maybe_free_temporary(I)|N],
        N=[maybe_allocate_temporary(L)|O],
        O=[div(L,H)|P],
        true),
        val_register(tint,L,L,P,Q),
        i1_operand_to_b_aea(L,C,J,E,Q,R),
        R=[maybe_free_temporary(L)|G],
        true.
div(ti,A,B,C,D,E,F,G) :-
        B=tint^H,
        !,
        b_ea_to_i1_register(A,I,D,J,F,K),
        ord_register(integer,I,L,K,M),
        (M=[maybe_free_temporary(I)|N],
        N=[maybe_allocate_temporary(L)|O],
        O=[div(L,H)|P],
        true),
        val_register(tint,L,L,P,Q),
        i1_operand_to_b_aea(L,C,J,E,Q,R),
        R=[maybe_free_temporary(L)|G],
        true.
div(ti,A,B,C,D,E,F,G) :-
        b_aea_to_i1_register(A,H,D,I,F,J),
        ord_register(integer,H,K,J,L),
        (L=[maybe_free_temporary(H)|M],
        M=[allocate_temporary(K)|N],
        true),
        b_aea_to_i1_register(B,O,I,P,N,Q),
        ord_register(integer,O,R,Q,S),
        (S=[maybe_free_temporary(O)|T],
        T=[allocate_temporary(R)|U],
        U=[div(V,K,R)|W],
        W=[free_temporary(R)|X],
        X=[free_temporary(K)|Y],
        Y=[maybe_allocate_temporary(V)|Z],
        true),
        val_register(tint,V,V,Z,A1),
        i1_operand_to_b_aea(V,C,P,E,A1,B1),
        B1=[maybe_free_temporary(V)|G],
        true.
div(tf,A,B,C,D,E,F,G) :-
        A=tflt^H,
        !,
        b_ea_to_i1_register(B,I,D,J,F,K),
        (K=[subu(L,I,tflt)|M],
        M=[maybe_free_temporary(I)|N],
        N=[allocate_temporary(L)|O],
        O=[mtc1(L,f(0))|P],
        P=[free_temporary(L)|Q],
        Q=['cvt.d.s'(f(0),f(0))|R],
        R=['li.d'(f(1),H)|S],
        S=['div.d'(f(2),f(1),f(0))|T],
        T=['cvt.s.d'(f(2),f(2))|U],
        U=[mfc1(V,f(2))|W],
        W=[allocate_temporary(V)|X],
        true),
        single_to_29(V,X,Y),
        (Y=[addu(Z,V,tflt)|A1],
        A1=[free_temporary(V)|B1],
        B1=[maybe_allocate_temporary(Z)|C1],
        true),
        i1_operand_to_b_aea(Z,C,J,E,C1,D1),
        D1=[maybe_free_temporary(Z)|G],
        true.
div(tf,A,B,C,D,E,F,G) :-
        B=tflt^H,
        !,
        b_ea_to_i1_register(A,I,D,J,F,K),
        (K=[subu(L,I,tflt)|M],
        M=[maybe_free_temporary(I)|N],
        N=[allocate_temporary(L)|O],
        O=[mtc1(L,f(0))|P],
        P=[free_temporary(L)|Q],
        Q=['cvt.d.s'(f(0),f(0))|R],
        R=['li.d'(f(1),H)|S],
        S=['div.d'(f(2),f(0),f(1))|T],
        T=['cvt.s.d'(f(2),f(2))|U],
        U=[mfc1(V,f(2))|W],
        W=[allocate_temporary(V)|X],
        true),
        single_to_29(V,X,Y),
        (Y=[addu(Z,V,tflt)|A1],
        A1=[free_temporary(V)|B1],
        B1=[maybe_allocate_temporary(Z)|C1],
        true),
        i1_operand_to_b_aea(Z,C,J,E,C1,D1),
        D1=[maybe_free_temporary(Z)|G],
        true.
div(tf,A,B,C,D,E,F,G) :-
        b_aea_to_i1_register(A,H,D,I,F,J),
        (J=[subu(K,H,tflt)|L],
        L=[maybe_free_temporary(H)|M],
        M=[allocate_temporary(K)|N],
        N=[mtc1(K,f(0))|O],
        O=[free_temporary(K)|P],
        P=['cvt.d.s'(f(0),f(0))|Q],
        true),
        b_aea_to_i1_register(B,R,I,S,Q,T),
        (T=[subu(U,R,tflt)|V],
        V=[maybe_free_temporary(R)|W],
        W=[allocate_temporary(U)|X],
        X=[mtc1(U,f(1))|Y],
        Y=[free_temporary(U)|Z],
        Z=['cvt.d.s'(f(1),f(1))|A1],
        A1=['div.d'(f(2),f(0),f(1))|B1],
        B1=['cvt.s.d'(f(2),f(2))|C1],
        C1=[mfc1(D1,f(2))|E1],
        E1=[allocate_temporary(D1)|F1],
        true),
        single_to_29(D1,F1,G1),
        (G1=[addu(H1,D1,tflt)|I1],
        I1=[free_temporary(D1)|J1],
        J1=[maybe_allocate_temporary(H1)|K1],
        true),
        i1_operand_to_b_aea(H1,C,S,E,K1,L1),
        L1=[maybe_free_temporary(H1)|G],
        true.
div(nt,A,B,C,D,E,F,G) :-
        integer(A),
        !,
        b_ea_to_i1_register(B,H,D,I,F,J),
        (J=[move(K,H)|L],
        L=[maybe_free_temporary(H)|M],
        M=[maybe_allocate_temporary(K)|N],
        N=[div(K,A)|O],
        true),
        i1_operand_to_b_aea(K,C,I,E,O,P),
        P=[maybe_free_temporary(K)|G],
        true.
div(nt,A,B,C,D,E,F,G) :-
        integer(B),
        !,
        b_ea_to_i1_register(A,H,D,I,F,J),
        (J=[move(K,H)|L],
        L=[maybe_free_temporary(H)|M],
        M=[maybe_allocate_temporary(K)|N],
        N=[div(K,B)|O],
        true),
        i1_operand_to_b_aea(K,C,I,E,O,P),
        P=[maybe_free_temporary(K)|G],
        true.
div(nt,A,B,C,D,E,F,G) :-
        b_aea_to_i1_register(A,H,D,I,F,J),
        b_aea_to_i1_register(B,K,I,L,J,M),
        (M=[div(N,H,K)|O],
        O=[maybe_free_temporary(K)|P],
        P=[maybe_free_temporary(H)|Q],
        Q=[maybe_allocate_temporary(N)|R],
        true),
        i1_operand_to_b_aea(N,C,L,E,R,S),
        S=[maybe_free_temporary(N)|G],
        true.
mod(ti,A,B,C,D,E,F,G) :-
        A=tint^H,
        !,
        (F=[li(I,H)|J],
        J=[allocate_temporary(I)|K],
        true),
        b_ea_to_i1_register(B,L,D,M,K,N),
        ord_register(integer,L,O,N,P),
        (P=[maybe_free_temporary(L)|Q],
        Q=[allocate_temporary(O)|R],
        R=[rem(S,I,O)|T],
        T=[free_temporary(O)|U],
        U=[free_temporary(I)|V],
        V=[maybe_allocate_temporary(S)|W],
        true),
        val_register(tint,S,S,W,X),
        i1_operand_to_b_aea(S,C,M,E,X,Y),
        Y=[maybe_free_temporary(S)|G],
        true.
mod(ti,A,B,C,D,E,F,G) :-
        B=tint^H,
        !,
        b_ea_to_i1_register(A,I,D,J,F,K),
        ord_register(integer,I,L,K,M),
        (M=[maybe_free_temporary(I)|N],
        N=[maybe_allocate_temporary(L)|O],
        O=[rem(L,H)|P],
        true),
        val_register(tint,L,L,P,Q),
        i1_operand_to_b_aea(L,C,J,E,Q,R),
        R=[maybe_free_temporary(L)|G],
        true.
mod(ti,A,B,C,D,E,F,G) :-
        b_aea_to_i1_register(A,H,D,I,F,J),
        ord_register(integer,H,K,J,L),
        (L=[maybe_free_temporary(H)|M],
        M=[allocate_temporary(K)|N],
        true),
        b_aea_to_i1_register(B,O,I,P,N,Q),
        ord_register(integer,O,R,Q,S),
        (S=[maybe_free_temporary(O)|T],
        T=[allocate_temporary(R)|U],
        U=[rem(V,K,R)|W],
        W=[free_temporary(R)|X],
        X=[free_temporary(K)|Y],
        Y=[maybe_allocate_temporary(V)|Z],
        true),
        val_register(tint,V,V,Z,A1),
        i1_operand_to_b_aea(V,C,P,E,A1,B1),
        B1=[maybe_free_temporary(V)|G],
        true.
mod(nt,A,B,C,D,E,F,G) :-
        b_ea_to_i1_register(A,H,D,I,F,J),
        b_ea_to_i1_register(B,K,I,L,J,M),
        (M=[rem(N,H,K)|O],
        O=[maybe_free_temporary(H)|P],
        P=[maybe_free_temporary(K)|Q],
        Q=[maybe_allocate_temporary(N)|R],
        true),
        i1_operand_to_b_aea(N,C,L,E,R,S),
        S=[maybe_free_temporary(N)|G],
        true.
sll(ti,A,B,C,D,E,F,G) :-
        A=tint^H,
        !,
        (F=[li(I,H)|J],
        J=[allocate_temporary(I)|K],
        true),
        b_ea_to_i1_register(B,L,D,M,K,N),
        ord_register(integer,L,O,N,P),
        (P=[maybe_free_temporary(L)|Q],
        Q=[allocate_temporary(O)|R],
        R=[blt(O,0,S)|T],
        T=[noreorder|U],
        U=[j(V)|W],
        W=[sll(X,I,O)|Y],
        Y=[reorder|Z],
        Z=[label(S)|A1],
        A1=[neg(O)|B1],
        B1=[srl(X,I,O)|C1],
        C1=[free_temporary(O)|D1],
        D1=[free_temporary(I)|E1],
        E1=[maybe_allocate_temporary(X)|F1],
        F1=[label(V)|G1],
        true),
        val_register(tint,X,X,G1,H1),
        i1_operand_to_b_aea(X,C,M,E,H1,I1),
        I1=[maybe_free_temporary(X)|G],
        true.
sll(ti,A,B,C,D,E,F,G) :-
        B=tint^H,
        !,
        b_aea_to_i1_register(A,I,D,J,F,K),
        ord_register(integer,I,L,K,M),
        (M=[maybe_free_temporary(I)|N],
        N=[maybe_allocate_temporary(L)|O],
        true),
        ((   H>=0,
            !,
            O=[sll(L,H)|P],
            true
        ;   Q is-H,
            O=[srl(L,Q)|P],
            true
        )),
        val_register(tint,L,L,P,R),
        i1_operand_to_b_aea(L,C,J,E,R,S),
        S=[maybe_free_temporary(L)|G],
        true.
sll(ti,A,B,C,D,E,F,G) :-
        b_aea_to_i1_register(A,H,D,I,F,J),
        ord_register(integer,H,K,J,L),
        (L=[maybe_free_temporary(H)|M],
        M=[allocate_temporary(K)|N],
        true),
        b_aea_to_i1_register(B,O,I,P,N,Q),
        ord_register(integer,O,R,Q,S),
        (S=[maybe_free_temporary(O)|T],
        T=[allocate_temporary(R)|U],
        U=[blt(R,0,V)|W],
        W=[noreorder|X],
        X=[j(Y)|Z],
        Z=[sll(A1,K,R)|B1],
        B1=[reorder|C1],
        C1=[label(V)|D1],
        D1=[neg(R)|E1],
        E1=[srl(A1,K,R)|F1],
        F1=[free_temporary(R)|G1],
        G1=[free_temporary(K)|H1],
        H1=[maybe_allocate_temporary(A1)|I1],
        I1=[label(Y)|J1],
        true),
        val_register(tint,A1,A1,J1,K1),
        i1_operand_to_b_aea(A1,C,P,E,K1,L1),
        L1=[maybe_free_temporary(A1)|G],
        true.
sll(nt,A,B,C,D,E,F,G) :-
        integer(A),
        !,
        (F=[li(H,A)|I],
        I=[allocate_temporary(H)|J],
        true),
        b_ea_to_i1_register(B,K,D,L,J,M),
        (M=[movl(K,N)|O],
        O=[maybe_free_temporary(K)|P],
        P=[allocate_temporary(N)|Q],
        Q=[blt(N,0,R)|S],
        S=[noreorder|T],
        T=[j(U)|V],
        V=[sll(W,H,N)|X],
        X=[reorder|Y],
        Y=[label(R)|Z],
        Z=[neg(N)|A1],
        A1=[srl(W,H,N)|B1],
        B1=[free_temporary(N)|C1],
        C1=[free_temporary(H)|D1],
        D1=[maybe_allocate_temporary(W)|E1],
        E1=[label(U)|F1],
        true),
        i1_operand_to_b_aea(W,C,L,E,F1,G1),
        G1=[maybe_free_temporary(W)|G],
        true.
sll(nt,A,B,C,D,E,F,G) :-
        integer(B),
        !,
        b_ea_to_i1_register(A,H,D,I,F,J),
        (J=[move(K,H)|L],
        L=[maybe_free_temporary(H)|M],
        M=[maybe_allocate_temporary(K)|N],
        true),
        ((   B>=0,
            !,
            N=[sll(K,B)|O],
            true
        ;   P is-B,
            N=[srl(K,P)|O],
            true
        )),
        i1_operand_to_b_aea(K,C,I,E,O,Q),
        Q=[maybe_free_temporary(K)|G],
        true.
sll(nt,A,B,C,D,E,F,G) :-
        b_aea_to_i1_register(A,H,D,I,F,J),
        (J=[move(K,H)|L],
        L=[maybe_free_temporary(H)|M],
        M=[allocate_temporary(K)|N],
        true),
        b_aea_to_i1_register(B,O,I,P,N,Q),
        (Q=[move(R,O)|S],
        S=[maybe_free_temporary(O)|T],
        T=[allocate_temporary(R)|U],
        U=[blt(R,0,V)|W],
        W=[noreorder|X],
        X=[j(Y)|Z],
        Z=[sll(A1,K,R)|B1],
        B1=[reorder|C1],
        C1=[label(V)|D1],
        D1=[neg(R)|E1],
        E1=[srl(A1,K,R)|F1],
        F1=[free_temporary(R)|G1],
        G1=[free_temporary(K)|H1],
        H1=[maybe_allocate_temporary(A1)|I1],
        I1=[label(Y)|J1],
        true),
        i1_operand_to_b_aea(A1,C,P,E,J1,K1),
        K1=[maybe_free_temporary(A1)|G],
        true.
sra(ti,A,B,C,D,E,F,G) :-
        A=tint^H,
        !,
        (F=[li(I,H)|J],
        J=[allocate_temporary(I)|K],
        true),
        b_ea_to_i1_register(B,L,D,M,K,N),
        ord_register(integer,L,O,N,P),
        (P=[maybe_free_temporary(L)|Q],
        Q=[allocate_temporary(O)|R],
        R=[blt(O,0,S)|T],
        T=[noreorder|U],
        U=[j(V)|W],
        W=[sra(X,I,O)|Y],
        Y=[reorder|Z],
        Z=[label(S)|A1],
        A1=[neg(O)|B1],
        B1=[sll(X,I,O)|C1],
        C1=[free_temporary(O)|D1],
        D1=[free_temporary(I)|E1],
        E1=[maybe_allocate_temporary(X)|F1],
        F1=[label(V)|G1],
        true),
        val_register(tint,X,X,G1,H1),
        i1_operand_to_b_aea(X,C,M,E,H1,I1),
        I1=[maybe_free_temporary(X)|G],
        true.
sra(ti,A,B,C,D,E,F,G) :-
        B=tint^H,
        !,
        b_aea_to_i1_register(A,I,D,J,F,K),
        ord_register(integer,I,L,K,M),
        (M=[maybe_free_temporary(I)|N],
        N=[maybe_allocate_temporary(L)|O],
        true),
        ((   H>=0,
            !,
            O=[sra(L,H)|P],
            true
        ;   Q is-H,
            O=[sll(L,Q)|P],
            true
        )),
        val_register(tint,L,L,P,R),
        i1_operand_to_b_aea(L,C,J,E,R,S),
        S=[maybe_free_temporary(L)|G],
        true.
sra(ti,A,B,C,D,E,F,G) :-
        b_aea_to_i1_register(A,H,D,I,F,J),
        ord_register(integer,H,K,J,L),
        (L=[maybe_free_temporary(H)|M],
        M=[allocate_temporary(K)|N],
        true),
        b_aea_to_i1_register(B,O,I,P,N,Q),
        ord_register(integer,O,R,Q,S),
        (S=[maybe_free_temporary(O)|T],
        T=[allocate_temporary(R)|U],
        U=[blt(R,0,V)|W],
        W=[noreorder|X],
        X=[j(Y)|Z],
        Z=[sra(A1,K,R)|B1],
        B1=[reorder|C1],
        C1=[label(V)|D1],
        D1=[neg(R)|E1],
        E1=[sll(A1,K,R)|F1],
        F1=[free_temporary(R)|G1],
        G1=[free_temporary(K)|H1],
        H1=[maybe_allocate_temporary(A1)|I1],
        I1=[label(Y)|J1],
        true),
        val_register(tint,A1,A1,J1,K1),
        i1_operand_to_b_aea(A1,C,P,E,K1,L1),
        L1=[maybe_free_temporary(A1)|G],
        true.
sra(nt,A,B,C,D,E,F,G) :-
        integer(A),
        !,
        (F=[li(H,A)|I],
        I=[allocate_temporary(H)|J],
        true),
        b_ea_to_i1_register(B,K,D,L,J,M),
        (M=[move(N,K)|O],
        O=[maybe_free_temporary(K)|P],
        P=[allocate_temporary(N)|Q],
        Q=[blt(N,0,R)|S],
        S=[noreorder|T],
        T=[j(U)|V],
        V=[sra(W,H,N)|X],
        X=[reorder|Y],
        Y=[label(R)|Z],
        Z=[neg(N)|A1],
        A1=[sll(W,H,N)|B1],
        B1=[free_temporary(N)|C1],
        C1=[free_temporary(H)|D1],
        D1=[maybe_allocate_temporary(W)|E1],
        E1=[label(U)|F1],
        true),
        i1_operand_to_b_aea(W,C,L,E,F1,G1),
        G1=[maybe_free_temporary(W)|G],
        true.
sra(nt,A,B,C,D,E,F,G) :-
        integer(B),
        !,
        b_ea_to_i1_register(A,H,D,I,F,J),
        (J=[move(K,H)|L],
        L=[maybe_free_temporary(H)|M],
        M=[maybe_allocate_temporary(K)|N],
        true),
        ((   B>=0,
            !,
            N=[sra(K,B)|O],
            true
        ;   P is-B,
            N=[sll(K,P)|O],
            true
        )),
        i1_operand_to_b_aea(K,C,I,E,O,Q),
        Q=[maybe_free_temporary(K)|G],
        true.
sra(nt,A,B,C,D,E,F,G) :-
        b_aea_to_i1_register(A,H,D,I,F,J),
        (J=[move(K,H)|L],
        L=[maybe_free_temporary(H)|M],
        M=[allocate_temporary(K)|N],
        true),
        b_aea_to_i1_register(B,O,I,P,N,Q),
        (Q=[move(R,O)|S],
        S=[maybe_free_temporary(O)|T],
        T=[allocate_temporary(R)|U],
        U=[blt(R,0,V)|W],
        W=[noreorder|X],
        X=[j(Y)|Z],
        Z=[sra(A1,K,R)|B1],
        B1=[reorder|C1],
        C1=[label(V)|D1],
        D1=[neg(R)|E1],
        E1=[sll(A1,K,R)|F1],
        F1=[free_temporary(R)|G1],
        G1=[free_temporary(K)|H1],
        H1=[maybe_allocate_temporary(A1)|I1],
        I1=[label(Y)|J1],
        true),
        i1_operand_to_b_aea(A1,C,P,E,J1,K1),
        K1=[maybe_free_temporary(A1)|G],
        true.
and(A,B,C,D,E,F,G,H) :-
        b_ea_to_i1_operand(B,I,E,J,G,K),
        b_ea_to_i1_operand(C,L,J,M,K,N),
        ((   i1_immediate(I) ->
            (   i1_immediate(L) ->
                N=[move(O,L)|P],
                P=[allocateTemporary(O)|Q],
                Q=[and(R,S,L)|T],
                T=[free_temporary(O)|U],
                true
            ;   N=[and(R,L,I)|U],
                true
            )
        ;   N=[and(R,I,L)|U],
            true
        )),
        (U=[maybe_free_temporary(I)|V],
        V=[maybe_free_temporary(L)|W],
        W=[maybe_allocate_temporary(R)|X],
        true),
        i1_operand_to_b_aea(R,D,M,F,X,Y),
        Y=[maybe_free_temporary(R)|H],
        true.
or(A,B,C,D,E,F,G,H) :-
        b_ea_to_i1_operand(B,I,E,J,G,K),
        b_ea_to_i1_operand(C,L,J,M,K,N),
        ((   i1_immediate(I) ->
            (   i1_immediate(L) ->
                N=[move(O,L)|P],
                P=[allocateTemporary(O)|Q],
                Q=[or(R,S,L)|T],
                T=[free_temporary(O)|U],
                true
            ;   N=[or(R,L,I)|U],
                true
            )
        ;   N=[or(R,I,L)|U],
            true
        )),
        (U=[maybe_free_temporary(I)|V],
        V=[maybe_free_temporary(L)|W],
        W=[maybe_allocate_temporary(R)|X],
        true),
        i1_operand_to_b_aea(R,D,M,F,X,Y),
        Y=[maybe_free_temporary(R)|H],
        true.
xor(ti,A,B,C,D,E,F,G) :-
        A=tint^H,
        !,
        b_ea_to_i1_register(B,I,D,J,F,K),
        (K=[xor(L,I,A-tint)|M],
        M=[maybe_free_temporary(I)|N],
        N=[maybe_allocate_temporary(L)|O],
        true),
        i1_operand_to_b_aea(L,C,J,E,O,P),
        P=[maybe_free_temporary(L)|G],
        true.
xor(ti,A,B,C,D,E,F,G) :-
        B=tint^H,
        !,
        b_ea_to_i1_register(A,I,D,J,F,K),
        (K=[xor(L,I,B-tint)|M],
        M=[maybe_free_temporary(I)|N],
        N=[maybe_allocate_temporary(L)|O],
        true),
        i1_operand_to_b_aea(L,C,J,E,O,P),
        P=[maybe_free_temporary(L)|G],
        true.
xor(ti,A,B,C,D,E,F,G) :-
        b_aea_to_i1_register(A,H,D,I,F,J),
        b_aea_to_i1_register(B,K,I,L,J,M),
        (M=[xor(N,H,K)|O],
        O=[maybe_free_temporary(K)|P],
        P=[maybe_free_temporary(H)|Q],
        Q=[maybe_allocate_temporary(N)|R],
        R=[addu(N,tint)|S],
        true),
        i1_operand_to_b_aea(N,C,L,E,S,T),
        T=[maybe_free_temporary(N)|G],
        true.
xor(nt,A,B,C,D,E,F,G) :-
        b_ea_to_i1_operand(A,H,D,I,F,J),
        b_ea_to_i1_operand(B,K,I,L,J,M),
        ((   i1_immediate(H) ->
            (   i1_immediate(K) ->
                M=[move(N,K)|O],
                O=[allocateTemporary(N)|P],
                P=[xor(Q,R,K)|S],
                S=[free_temporary(N)|T],
                true
            ;   M=[xor(Q,K,H)|T],
                true
            )
        ;   M=[xor(Q,H,K)|T],
            true
        )),
        (T=[maybe_free_temporary(H)|U],
        U=[maybe_free_temporary(K)|V],
        V=[maybe_allocate_temporary(Q)|W],
        true),
        i1_operand_to_b_aea(Q,C,L,E,W,X),
        X=[maybe_free_temporary(Q)|G],
        true.
not(ti,A,B,C,D,E,F) :-
        G is-1<<4,
        b_ea_to_i1_register(A,H,C,I,E,J),
        (J=[xor(K,H,G)|L],
        L=[maybe_free_temporary(H)|M],
        M=[maybe_allocate_temporary(K)|N],
        true),
        i1_operand_to_b_aea(K,B,I,D,N,O),
        O=[maybe_free_temporary(K)|F],
        true.
not(nt,A,B,C,D,E,F) :-
        b_ea_to_i1_register(A,G,C,H,E,I),
        (I=[xor(J,G,-1)|K],
        K=[maybe_free_temporary(G)|L],
        L=[maybe_allocate_temporary(J)|M],
        true),
        i1_operand_to_b_aea(J,B,H,D,M,N),
        N=[maybe_free_temporary(J)|F],
        true.
i2f(A,B,C,D,E,F) :-
        b_ea_to_i1_operand(A,G,C,H,E,I),
        ord_register(integer,G,J,I,K),
        (K=[maybe_free_temporary(G)|L],
        L=[allocate_temporary(J)|M],
        M=[mtc1(J,f(0))|N],
        N=[free_temporary(J)|O],
        O=['cvt.s.w'(f(1),f(0))|P],
        P=[mfc1(Q,f(1))|R],
        R=[allocate_temporary(Q)|S],
        true),
        single_to_29(Q,S,T),
        (T=[addu(U,Q,tflt)|V],
        V=[free_temporary(Q)|W],
        W=[maybe_allocate_temporary(U)|X],
        true),
        i1_operand_to_b_aea(U,B,H,D,X,Y),
        Y=[maybe_free_temporary(U)|F],
        true.
f2i(A,B,C,D,E,F) :-
        ((   A=tflt^G ->
            b_ea_to_i1_register(A-tflt,H,C,I,E,J)
        ;   b_aea_to_i1_register(A,K,C,I,E,L),
            L=[xor(H,K,tflt)|M],
            M=[maybe_free_temporary(K)|N],
            N=[allocate_temporary(H)|J],
            true
        )),
        (J=[mtc1(H,f(0))|O],
        O=['trunc.w.s'(f(1),f(0),H)|P],
        P=[maybe_free_temporary(H)|Q],
        Q=[mfc1(R,f(1))|S],
        S=[maybe_allocate_temporary(R)|T],
        true),
        val_register(tint,R,R,T,U),
        i1_operand_to_b_aea(R,B,I,D,U,V),
        V=[maybe_free_temporary(R)|F],
        true.
ord(integer,A,B,C,D,E,F) :-
        A=tint^G,
        !,
        (E=[li(H,G)|I],
        I=[maybe_allocate_temporary(H)|J],
        true),
        i1_operand_to_b_aea(H,B,C,D,J,K),
        K=[maybe_free_temporary(H)|F],
        true.
ord(atom,A,B,C,D,E,F) :-
        symbol(A),
        !,
        (E=[li(G,ord(atom,A))|H],
        H=[maybe_allocate_temporary(G)|I],
        true),
        i1_operand_to_b_aea(G,B,C,D,I,J),
        J=[maybe_free_temporary(G)|F],
        true.
ord(arity,A,B,C,D,E,F) :-
        symbol(A,G),
        !,
        i1_operand_to_b_aea(G,B,C,D,E,F).
ord(A,B,C,D,E,F,G) :-
        b_aea_to_i1_register(B,H,D,I,F,J),
        ord_register(A,H,K,J,L),
        (L=[maybe_free_temporary(H)|M],
        M=[maybe_allocate_temporary(K)|N],
        true),
        i1_operand_to_b_aea(K,C,I,E,N,O),
        O=[maybe_free_temporary(K)|G],
        true.
val(tint,A,B,C,D,E,F) :-
        integer(A),
        !,
        b_ea_to_i1_operand(tint^A,G,C,H,E,I),
        i1_operand_to_b_aea(G,B,H,D,I,F).
val(tint,A,B,C,D,E,F) :-
        b_aea_to_i1_register(A,G,C,H,E,I),
        val_register(tint,G,J,I,K),
        (K=[maybe_free_temporary(G)|L],
        L=[maybe_allocate_temporary(J)|M],
        true),
        i1_operand_to_b_aea(J,B,H,D,M,N),
        N=[maybe_free_temporary(J)|F],
        true.
val(tatm,A,B,C,D,E,F,G) :-
        integer(A),
        integer(B),
        !,
        (F=[li(H,val(tatm,A,B))|I],
        I=[maybe_allocate_temporary(H)|J],
        true),
        i1_operand_to_b_aea(H,C,D,E,J,K),
        K=[maybe_free_temporary(H)|G],
        true.
val(tatm,A,B,C,D,E,F,G) :-
        integer(A),
        !,
        H is A<<8,
        b_aea_to_i1_register(B,I,D,J,F,K),
        (K=[addu(L,I,H)|M],
        M=[maybe_free_temporary(I)|N],
        N=[maybe_allocate_temporary(L)|O],
        O=[sll(L,4)|P],
        P=[addu(L,tatm)|Q],
        true),
        i1_operand_to_b_aea(L,C,J,E,Q,R),
        R=[maybe_free_temporary(L)|G],
        true.
val(tatm,A,B,C,D,E,F,G) :-
        integer(B),
        !,
        b_aea_to_i1_register(A,H,D,I,F,J),
        (J=[sll(K,H,8)|L],
        L=[maybe_free_temporary(H)|M],
        M=[maybe_allocate_temporary(K)|N],
        N=[addu(K,B)|O],
        O=[sll(K,4)|P],
        P=[addu(K,tatm)|Q],
        true),
        i1_operand_to_b_aea(K,C,I,E,Q,R),
        R=[maybe_free_temporary(K)|G],
        true.
val(tatm,A,B,C,D,E,F,G) :-
        b_aea_to_i1_register(A,H,D,I,F,J),
        (J=[sll(K,H,8)|L],
        L=[maybe_free_temporary(H)|M],
        M=[allocate_temporary(K)|N],
        true),
        b_aea_to_i1_register(B,O,I,P,N,Q),
        (Q=[addu(R,K,O)|S],
        S=[maybe_free_temporary(O)|T],
        T=[free_temporary(K)|U],
        U=[maybe_allocate_temporary(R)|V],
        V=[sll(R,4)|W],
        W=[addu(R,tatm)|X],
        true),
        i1_operand_to_b_aea(R,C,P,E,X,Y),
        Y=[maybe_free_temporary(R)|G],
        true.
ord_register(integer,A,B,C,D) :- !,
        C=[sra(B,A,4)|D],
        true.
ord_register(atom,A,B,C,D) :- !,
        E is 8+4,
        C=[srl(B,A,E)|D],
        true.
ord_register(arity,A,B,C,D) :-
        C=[and(B,A,4080)|E],
        E=[srl(B,4)|D],
        true.
val_register(tint,A,B,C,D) :-
        C=[sll(B,A,4)|E],
        E=[addu(B,tint)|D],
        true.
single_to_29(t(0),A,B) :- !,
        A=[la(tcp,C)|D],
        D=[j(single_to_29)|E],
        E=[label(C)|B],
        true.
single_to_29(A,B,C) :-
        B=[move(t(0),A)|D],
        D=[allocate_temporary(t(0))|E],
        E=[la(tcp,F)|G],
        G=[j(single_to_29)|H],
        H=[label(F)|I],
        I=[move(A,t(0))|J],
        J=[free_temporary(t(0))|C],
        true.
i1_to_i2(A,B) :-
        i1_to_i2(A,[0,1,2]+[unknown|1],B,[]).
i1_to_i2([],A,B,C) :-
        C=B.
i1_to_i2([label(i(A,B)),label(i(A,B))|C],D,E,F) :- !,
        i1_to_i2([label(i(A,B))|C],D,E,F).
i1_to_i2([j(A),label(i(B,C)),j(i(B,C))|D],E,F,G) :- !,
        'C'(F,j(A),H),
        i1_to_i2(D,E,H,G).
i1_to_i2([A|B],C,D,E) :-
        i1_to_i2(A,C,F,D,G),
        i1_to_i2(B,F,G,E).
i1_to_i2(allocate_temporary(A),B,C,D,E) :-
        (!,
        allocate_temporary(A,B,C)),
        E=D.
i1_to_i2(free_temporary(A),B,C,D,E) :-
        (!,
        free_temporary(A,B,C)),
        E=D.
i1_to_i2(maybe_allocate_temporary(A),B,C,D,E) :-
        (!,
        maybe_allocate_temporary(A,B,C)),
        E=D.
i1_to_i2(maybe_free_temporary(A),B,C,D,E) :-
        (!,
        maybe_free_temporary(A,B,C)),
        E=D.
i1_to_i2(label(i(A,B)),C,D,E,F) :- !,
        (fetch_label_data(C,A,B),
        G is B+1,
        store_label_data(A,G,C,D)),
        'C'(E,label(i(A,B)),F).
i1_to_i2(procedure(A),B,C,D,E) :- !,
        store_label_data(A,1,B,C),
        'C'(D,procedure(A),E).
i1_to_i2(simple_procedure(A),B,C,D,E) :- !,
        store_label_data(A,1,B,C),
        'C'(D,simple_procedure(A),E).
i1_to_i2(A,B,B,C,D) :-
        'C'(C,A,D).
allocate_temporary(t(A),B+C,D+C) :-
        (   remove_element(B,A,D) ->
            true
        ;   nonvar(A) ->
            D=B
        ;   fatal('cannot allocate temporary')
        ).
free_temporary(t(A),B+C,D+C) :-
        insert_element(B,A,D).
maybe_allocate_temporary(t(A),B+C,D+C) :- !,
        (   remove_element(B,A,D) ->
            true
        ;   nonvar(A) ->
            D=B
        ;   fatal('cannot allocate temporary')
        ).
maybe_allocate_temporary(A,B,B).
maybe_free_temporary(t(A),B+C,D+C) :- !,
        insert_element(B,A,D).
maybe_free_temporary(A,B,B).
store_label_data(A,B,C+D,C+[A|B]).
fetch_label_data(A+[B|C],B,C).
i2_to_i3(A,B) :-
        i2_to_i3(A,B,[]).
i2_to_i3([],A,B) :-
        B=A.
i2_to_i3([sw(A,B),lw(A,B)|C],D,E) :- !,
        'C'(D,sw(A,B),F),
        i2_to_i3(C,F,E).
i2_to_i3([sw(A,B),lw(C,B)|D],E,F) :- !,
        ('C'(E,sw(A,B),G),
        'C'(G,move(C,A),H)),
        i2_to_i3(D,H,F).
i2_to_i3([addu(A,A,B)|C],D,E) :- !,
        'C'(D,addu(A,B),F),
        i2_to_i3(C,F,E).
i2_to_i3([subu(A,A,B)|C],D,E) :- !,
        'C'(D,subu(A,B),F),
        i2_to_i3(C,F,E).
i2_to_i3([and(A,A,B)|C],D,E) :- !,
        'C'(D,and(A,B),F),
        i2_to_i3(C,F,E).
i2_to_i3([div(A,A,B)|C],D,E) :- !,
        'C'(D,div(A,B),F),
        i2_to_i3(C,F,E).
i2_to_i3([xor(A,A,B)|C],D,E) :- !,
        'C'(D,xor(A,B),F),
        i2_to_i3(C,F,E).
i2_to_i3([mul(A,A,B)|C],D,E) :- !,
        'C'(D,mul(A,B),F),
        i2_to_i3(C,F,E).
i2_to_i3([or(A,A,B)|C],D,E) :- !,
        'C'(D,or(A,B),F),
        i2_to_i3(C,F,E).
i2_to_i3([rem(A,A,B)|C],D,E) :- !,
        'C'(D,rem(A,B),F),
        i2_to_i3(C,F,E).
i2_to_i3([sll(A,A,B)|C],D,E) :- !,
        'C'(D,sll(A,B),F),
        i2_to_i3(C,F,E).
i2_to_i3([sra(A,A,B)|C],D,E) :- !,
        'C'(D,sra(A,B),F),
        i2_to_i3(C,F,E).
i2_to_i3([srl(A,A,B)|C],D,E) :- !,
        'C'(D,srl(A,B),F),
        i2_to_i3(C,F,E).
i2_to_i3([A|B],C,D) :-
        'C'(C,A,E),
        i2_to_i3(B,E,D).
i3_to_i4(A,B,C,D,E) :-
        i3_to_i4_0(A,C,D,E,B,[]),
        ((   var(E) ->
            E=unknown
        ;   true
        )).
i3_to_i4_0([],A,A,B,C,C) :- !.
i3_to_i4_0([(:-intermediate_input)|A],B,C,D,E,F) :- !,
        i3_to_i4_0(A,B,C,D,E,F).
i3_to_i4_0([(:-macro((A:-B)))|C],D,E,F,G,H) :- !,
        retractall(macro(A,I)),
        assert(macro(A,B)),
        i3_to_i4_0(C,D,E,F,G,H).
i3_to_i4_0([(:-noexpand)|A],B,C,D,E,F) :- !,
        ((   noexpand,
            !
        ;   assert(noexpand)
        )),
        i3_to_i4_0(A,B,C,D,E,F).
i3_to_i4_0([(:-expand)|A],B,C,D,E,F) :- !,
        retractall(noexpand),
        i3_to_i4_0(A,B,C,D,E,F).
i3_to_i4_0([A|B],C,D,E,F,G) :-
        \+noexpand,
        macro(A,H),
        !,
        insert_conjunction(H,B,I),
        i3_to_i4_0(I,C,D,E,F,G).
i3_to_i4_0([A|B],C,D,E,F,G) :-
        ((   i3_to_i4(A,C,H,E,F,I),
            !
        ;   (error('invalid i3 item',A),
            F=[invalid(i3,A)|I],
            true),
            C=H
        )),
        i3_to_i4_0(B,H,D,E,I,G).
insert_conjunction((A ',' B),C,D) :- !,
        insert_conjunction(A,E,D),
        insert_conjunction(B,C,E).
insert_conjunction(A,B,[A|B]).
i3_to_i4(beq(A,B,C),D,E,F,G,H) :-
        normalize_immediate(B,I,D,E),
        !,
        G=[beq(A,I,C)|H],
        true.
i3_to_i4(bne(A,B,C),D,E,F,G,H) :-
        normalize_immediate(B,I,D,E),
        !,
        G=[bne(A,I,C)|H],
        true.
i3_to_i4(blt(A,B,C),D,D,E,F,G) :-
        normalize_tagged_integer_expression(B,H),
        !,
        F=[blt(A,H,C)|G],
        true.
i3_to_i4(bge(A,B,C),D,D,E,F,G) :-
        normalize_tagged_integer_expression(B,H),
        !,
        F=[bge(A,H,C)|G],
        true.
i3_to_i4(bgt(A,B,C),D,D,E,F,G) :-
        normalize_tagged_integer_expression(B,H),
        !,
        F=[bgt(A,H,C)|G],
        true.
i3_to_i4(ble(A,B,C),D,D,E,F,G) :-
        normalize_tagged_integer_expression(B,H),
        !,
        F=[ble(A,H,C)|G],
        true.
i3_to_i4(li(A,val(tatm,B,C)),D,D,E,F,G) :- !,
        H is 8+4,
        I is B>> (16-H),
        J is(B/\ (1<< (16-H)-1))<<H+C<<4+15,
        F=[li(A,immediate(I,J))|G],
        true.
i3_to_i4(li(A,ord(atom,B)),C,D,E,F,G) :- !,
        symbol_to_ordinals(B,H,I,C,D),
        F=[li(A,H)|G],
        true.
i3_to_i4(li(A,B),C,D,E,F,G) :-
        normalize_immediate(B,H,C,D),
        !,
        F=[li(A,H)|G],
        true.
i3_to_i4(li(A,B),C,C,D,E,F) :-
        normalize_displacement_expression(B,G),
        !,
        E=[li(A,G)|F],
        true.
i3_to_i4(lw(A,B),C,C,D,E,F) :- !,
        normalize_address(B,G),
        E=[lw(A,G)|F],
        true.
i3_to_i4(lb(A,B),C,C,D,E,F) :- !,
        normalize_address(B,G),
        E=[lb(A,G)|F],
        true.
i3_to_i4(sw(A,B),C,C,D,E,F) :- !,
        normalize_address(B,G),
        E=[sw(A,G)|F],
        true.
i3_to_i4(sb(A,B),C,C,D,E,F) :- !,
        normalize_address(B,G),
        E=[sb(A,G)|F],
        true.
i3_to_i4(addu(A,B,tatm),C,C,D,E,F) :- !,
        E=[addu(A,B,immediate(0,15))|F],
        true.
i3_to_i4(addu(A,B,tint),C,C,D,E,F) :- !,
        E=[addu(A,B,immediate(0,7))|F],
        true.
i3_to_i4(addu(A,B,tflt),C,C,D,E,F) :- !,
        E=[addu(A,B,immediate(0,3))|F],
        true.
i3_to_i4(addu(A,B,C),D,D,E,F,G) :-
        normalize_displacement_expression(C,H),
        !,
        F=[addu(A,B,H)|G],
        true.
i3_to_i4(addu(A,B,C),D,D,E,F,G) :-
        normalize_tagged_integer_expression(C,H),
        !,
        F=[addu(A,B,H)|G],
        true.
i3_to_i4(addu(A,tatm),B,B,C,D,E) :- !,
        D=[addu(A,immediate(0,15))|E],
        true.
i3_to_i4(addu(A,tint),B,B,C,D,E) :- !,
        D=[addu(A,immediate(0,7))|E],
        true.
i3_to_i4(addu(A,tflt),B,B,C,D,E) :- !,
        D=[addu(A,immediate(0,3))|E],
        true.
i3_to_i4(addu(A,B),C,C,D,E,F) :-
        normalize_displacement_expression(B,G),
        !,
        E=[addu(A,G)|F],
        true.
i3_to_i4(addu(A,B),C,C,D,E,F) :-
        normalize_tagged_integer_expression(B,G),
        !,
        E=[addu(A,G)|F],
        true.
i3_to_i4(subu(A,B,tint),C,C,D,E,F) :- !,
        E=[subu(A,B,immediate(0,7))|F],
        true.
i3_to_i4(subu(A,B,tflt),C,C,D,E,F) :- !,
        E=[subu(A,B,immediate(0,3))|F],
        true.
i3_to_i4(subu(A,B,C),D,D,E,F,G) :-
        normalize_displacement_expression(C,H),
        !,
        F=[subu(A,B,H)|G],
        true.
i3_to_i4(subu(A,B,C),D,D,E,F,G) :-
        normalize_tagged_integer_expression(C,H),
        !,
        F=[subu(A,B,H)|G],
        true.
i3_to_i4(subu(A,tint),B,B,C,D,E) :- !,
        D=[subu(A,immediate(0,7))|E],
        true.
i3_to_i4(subu(A,tflt),B,B,C,D,E) :- !,
        D=[subu(A,immediate(0,3))|E],
        true.
i3_to_i4(subu(A,B),C,C,D,E,F) :-
        normalize_displacement_expression(B,G),
        !,
        E=[subu(A,G)|F],
        true.
i3_to_i4(subu(A,B),C,C,D,E,F) :-
        normalize_tagged_integer_expression(B,G),
        !,
        E=[subu(A,G)|F],
        true.
i3_to_i4(and(A,B,C),D,D,E,F,G) :-
        normalize_tagged_integer_expression(C,H),
        !,
        F=[and(A,B,H)|G],
        true.
i3_to_i4(and(A,B),C,C,D,E,F) :-
        normalize_tagged_integer_expression(B,G),
        !,
        E=[and(A,G)|F],
        true.
i3_to_i4(or(A,B,C),D,D,E,F,G) :-
        normalize_tagged_integer_expression(C,H),
        !,
        F=[or(A,B,H)|G],
        true.
i3_to_i4(or(A,B),C,C,D,E,F) :-
        normalize_tagged_integer_expression(B,G),
        !,
        E=[or(A,G)|F],
        true.
i3_to_i4(xor(A,B,C),D,D,E,F,G) :-
        normalize_tag(C,H),
        !,
        F=[xor(A,B,H)|G],
        true.
i3_to_i4(xor(A,B,C),D,D,E,F,G) :-
        normalize_tagged_integer_expression(C,H),
        !,
        F=[xor(A,B,H)|G],
        true.
i3_to_i4(xor(A,B),C,C,D,E,F) :-
        normalize_tag(B,G),
        !,
        E=[xor(A,G)|F],
        true.
i3_to_i4(xor(A,B),C,C,D,E,F) :-
        normalize_tagged_integer_expression(B,G),
        !,
        E=[xor(A,G)|F],
        true.
i3_to_i4(procedure(A),B,C,D,E,F) :- !,
        true,
        ((   var(D),
            !,
            D=A
        ;   true
        )),
        ((   is_initializer(A),
            !,
            declare_initializer(A,B,G)
        ;   true,
            B=G
        )),
        declare_compiled(A,G,C),
        E=[procedure(A)|F],
        true.
i3_to_i4(simple_procedure(A),B,C,D,E,F) :- !,
        true,
        ((   var(D),
            !,
            D=A
        ;   true
        )),
        ((   is_initializer(A),
            !,
            declare_initializer(A,B,G)
        ;   true,
            B=G
        )),
        declare_compiled(A,G,C),
        E=[simple_procedure(A)|F],
        true.
i3_to_i4((:-declare_foreign(A,B)),C,D,E,F,F) :- !,
        declare_foreign(A,B,C,D).
i3_to_i4(hash_table(word(A),B),C,D,E,F,G) :- !,
        make_hash_table(A,B,C,D,F,G).
i3_to_i4(A,B,B,C,D,E) :-
        D=[A|E],
        true.
normalize_immediate(A,immediate(0,A),B,B) :-
        integer(A),
        !.
normalize_immediate(A,B,C,C) :-
        normalize_tag(A,B),
        !.
normalize_immediate(A,B,C,C) :-
        normalize_tagged_float(A,B),
        !.
normalize_immediate(A,B,C,C) :-
        normalize_tagged_integer_expression(A,B),
        !.
normalize_immediate(A,B,C,D) :-
        normalize_symbol(A,B,C,D).
normalize_tag(tvar,immediate(0,0)).
normalize_tag(tlst,immediate(0,1)).
normalize_tag(tstr,immediate(0,2)).
normalize_tag(tflt,immediate(0,3)).
normalize_tag(tint,immediate(0,7)).
normalize_tag(tatm,immediate(0,15)).
normalize_tagged_float(tflt^A,immediate(B,C)) :-
        float_mantissa_exponent(A,D,E),
        mantissa_constant(F),
        ((   D=:=0.0 ->
            G=0,
            H=0,
            I=0
        ;   D>0.0 ->
            G=0,
            H is E+127,
            I is integer((D-1)*F)
        ;   G=1,
            H is E+127,
            I is integer((-D-1)*F)
        )),
        B is G<<15+H<<7+I>>13,
        C is(I/\8191)<<3+3.
normalize_float(A,immediate(B,C)) :-
        float_mantissa_exponent(A,D,E),
        mantissa_constant(F),
        ((   D=:=0.0 ->
            G=0,
            H=0,
            I=0
        ;   D>0.0 ->
            G=0,
            H is E+127,
            I is integer((D-1)*F)
        ;   G=1,
            H is E+127,
            I is integer((-D-1)*F)
        )),
        B is G<<15+H<<7+I>>13,
        C is(I/\8191)<<3.
mantissa_constant(1048576).
float_mantissa_exponent(0.0,0.0,0) :- !.
float_mantissa_exponent(A,B,C) :-
        A>0.0,
        !,
        float_mantissa_exponent_1(A,B,C).
float_mantissa_exponent(A,B,C) :-
        D is-A,
        float_mantissa_exponent_1(D,E,C),
        B is-E.
float_mantissa_exponent_1(A,B,C) :-
        A<1.0,
        !,
        lt_1_mantissa_exponent(A,B,0,C).
float_mantissa_exponent_1(A,B,C) :-
        A>=2.0,
        !,
        ge_2_mantissa_exponent(A,B,0,C).
float_mantissa_exponent_1(A,A,0).
lt_1_mantissa_exponent(A,A,B,B) :-
        A>=1.0,
        !.
lt_1_mantissa_exponent(A,B,C,D) :-
        E is A*2.0,
        F is C-1,
        lt_1_mantissa_exponent(E,B,F,D).
ge_2_mantissa_exponent(A,A,B,B) :-
        A<2.0,
        !.
ge_2_mantissa_exponent(A,B,C,D) :-
        E is A/2.0,
        F is C+1,
        ge_2_mantissa_exponent(E,B,F,D).
normalize_tagged_integer_expression(tint^A-tint,immediate(B,C)) :- !,
        B is A>> (16-4)/\65535,
        C is(A/\ (1<< (16-4)-1))<<4.
normalize_tagged_integer_expression(tint-tint^A,immediate(B,C)) :- !,
        D is-A,
        B is D>> (16-4)/\65535,
        C is(D/\ (1<< (16-4)-1))<<4.
normalize_tagged_integer_expression(tint^A,immediate(B,C)) :-
        B is A>> (16-4)/\65535,
        C is(A/\ (1<< (16-4)-1))<<4+7.
normalize_symbol(A,immediate(B,C),D,E) :-
        symbol_to_ordinals(A,F,G,D,E),
        H is 8+4,
        B is F>> (16-H),
        C is(F/\ (1<< (16-H)-1))<<H+G<<4+15.
symbol_to_ordinals(tatm^ (A/B),C,B,D+E+F,G+E+F) :- !,
        symbol_table(A,B,(C ',' H),E),
        ((   var(C) ->
            symbol_table(A,0,(C ',' I),E),
            ((   var(C) ->
                C=D,
                G is D+1
            ;   G=D
            ))
        ;   G=D
        )).
symbol_to_ordinals(tatm^A,B,0,C+D+E,F+D+E) :-
        symbol_table(A,0,(B ',' G),D),
        ((   var(B) ->
            B=C,
            F is C+1
        ;   F=C
        )).
normalize_displacement_expression(A,A) :-
        integer(A),
        !.
normalize_displacement_expression(A+B,C) :- !,
        normalize_displacement_expression(A,D),
        normalize_displacement_expression(B,E),
        C is D+E.
normalize_displacement_expression(A-B,C) :- !,
        normalize_displacement_expression(A,D),
        normalize_displacement_expression(B,E),
        C is D-E.
normalize_displacement_expression(word(A),B) :- !,
        B is A<<2.
normalize_displacement_expression(A,B) :-
        normalize_pointer_tag(A,B).
normalize_pointer_tag(tvar,0).
normalize_pointer_tag(tlst,1).
normalize_pointer_tag(tstr,2).
normalize_address(&(A),B) :- !,
        offboard_register_address(A,B).
normalize_address(A+B,A+C) :- !,
        normalize_displacement_expression(B,C).
normalize_address(A-B,A-C) :- !,
        normalize_displacement_expression(B,C).
normalize_address(A,A).
offboard_register_address(r(A),offboard_registers+B) :- !,
        B is(64+A)<<2.
offboard_register_address(p(A),e-B) :- !,
        B is(3+A)<<2.
offboard_register_address(A,offboard_registers+B) :-
        system_register_offset(A,C),
        B is C<<2.
system_register_offset(name_hash_table,0).
system_register_offset(atom_table,1).
system_register_offset(atom_count,2).
system_register_offset(system_heap_next,3).
system_register_offset(firm_heap_next,4).
system_register_offset(ref_id_hash_table,5).
system_register_offset(integer_key_tree,6).
system_register_offset(stream_list,7).
system_register_offset(terminal_list,8).
system_register_offset(current_input_stream,9).
system_register_offset(current_output_stream,10).
system_register_offset(clock,11).
system_register_offset(call_block_free,12).
system_register_offset(ref_id_hash_block_free,13).
system_register_offset(clause_block_free,14).
system_register_offset(record_block_free,15).
system_register_offset(stream_block_free,16).
system_register_offset(state_block_free,17).
system_register_offset(terminal_block_free,18).
system_register_offset(top_level_b,19).
system_register_offset(u0,28).
system_register_offset(u1,29).
system_register_offset(u2,30).
system_register_offset(u3,31).
system_register_offset(hb,32).
system_register_offset(h,33).
system_register_offset(sda_queue,41).
system_register_offset(sda_queue_next,42).
system_register_offset(tr,34).
system_register_offset(e,35).
system_register_offset(b,36).
system_register_offset(cp,37).
system_register_offset(tcp,38).
system_register_offset(prolog_context,39).
system_register_offset(initial_stack_pointer,40).
system_register_offset(overflow,43).
is_initializer(A/B) :-
        atom_chars(A,C),
        is_prefix([36,32,105,110,105,116,95],C).
is_prefix([],A) :- !.
is_prefix(A,[]) :- !,
        fail.
is_prefix([A|B],[A|C]) :-
        is_prefix(B,C).
declare_initializer(A,B+C+D,B+C+D) :-
        member(A,D).
declare_compiled(A/B,C+D+E,F+D+E) :- !,
        symbol_table(A,B,(G ',' compiled),D),
        ((   var(G) ->
            (   B=:=0 ->
                G=C,
                F is C+1
            ;   symbol_table(A,0,(G ',' H),D),
                ((   var(G) ->
                    G=C,
                    F is C+1
                ;   F=C
                ))
            )
        ;   F=C
        )).
declare_compiled(A,B,B).
declare_foreign(A/B,C,D+E+F,G+E+F) :-
        symbol_table(A,B,(H ',' foreign ',' C),E),
        ((   var(H) ->
            (   B=:=0 ->
                H=D,
                G is D+1
            ;   symbol_table(A,0,(H ',' I),E),
                ((   var(H) ->
                    H=D,
                    G is D+1
                ;   G=D
                ))
            )
        ;   G=D
        )).
symbol_table(A,B,C,D) :-
        atom_chars(A,E),
        hash_name(E,1023,0,F),
        G is F>>5+1,
        H is F/\31+1,
        functor(D,tree_32,32),
        arg(G,D,I),
        functor(I,tree_32,32),
        arg(H,I,J),
        symbol_table_1(J,A,B,C).
symbol_table_1([A-[B|C]|D],A,0,B) :- !.
symbol_table_1([A-B|C],A,0,D) :- !,
        fail.
symbol_table_1([A-[B|C]|D],A,E,F) :- !,
        symbol_table_2(C,E,F).
symbol_table_1([A|B],C,D,E) :-
        symbol_table_1(B,C,D,E).
symbol_table_2(tree_2(A-B,C,D),A,B) :- !.
symbol_table_2(tree_2(A-B,C,D),A,E) :- !,
        fail.
symbol_table_2(tree_2(A-B,C,D),E,F) :-
        E<A,
        !,
        symbol_table_2(C,E,F).
symbol_table_2(tree_2(A,B,C),D,E) :-
        symbol_table_2(C,D,E).
hash_name([],A,B,B).
hash_name([A|B],C,D,E) :-
        F is D<<3+D+A/\C,
        hash_name(B,C,F,E).
make_hash_table(A,B,C,D,E,F) :-
        G is A>>2-1,
        make_template(B,G,H,C,D),
        make_hash_table_0(A,H,E,F).
make_template([],A,B,C,C) :- !.
make_template([A|B],C,D,E,F) :-
        hash_pair(A,C,G,H,E,I),
        make_template_0(H,G,D),
        make_template(B,C,D,I,F).
hash_pair(A-B,C,pair(D,B),E,F,G) :-
        normalize_immediate(A,D,F,G),
        hash(D,C,E).
hash(immediate(A,B),C,D) :-
        B/\7=:=3,
        !,
        D is A<< (16-3)+B>>3/\C.
hash(immediate(A,B),C,D) :-
        B/\15=:=7,
        !,
        D is A<< (16-4)+B>>4/\C.
hash(immediate(A,B),C,D) :-
        E is 8+4,
        D is A<< (16-E)+B>>E/\C.
make_template_0(0,A,B) :- !,
        make_template(A,B).
make_template_0(A,B,[C|D]) :-
        E is A-1,
        make_template_0(E,B,D).
make_template(A,[A|B]) :- !.
make_template(A,[B|C]) :-
        make_template(A,C).
make_hash_table_0(0,A,B,B) :- !.
make_hash_table_0(A,[B|C],D,E) :-
        make_pair(B,D,F),
        G is A-2,
        make_hash_table_0(G,C,F,E).
make_pair(A,B,C) :-
        var(A),
        !,
        B=[word(0)|D],
        D=[word(0)|C],
        true.
make_pair(pair(A,B),C,D) :-
        C=[word(A)|E],
        E=[word(B)|D],
        true.
i4_to_i5(A,B) :-
        arithmetics(A,C,[]),
        branches(no,C,B).
arithmetics([],A,B) :-
        B=A.
arithmetics([addu(A,B,0)|C],D,E) :- !,
        'C'(D,move(A,B),F),
        arithmetics(C,F,E).
arithmetics([addu(A,B,immediate(0,0))|C],D,E) :- !,
        'C'(D,move(A,B),F),
        arithmetics(C,F,E).
arithmetics([subu(A,B,0)|C],D,E) :- !,
        'C'(D,move(A,B),F),
        arithmetics(C,F,E).
arithmetics([subu(A,B,immediate(0,0))|C],D,E) :- !,
        'C'(D,move(A,B),F),
        arithmetics(C,F,E).
arithmetics([sll(A,B,0)|C],D,E) :- !,
        'C'(D,move(A,B),F),
        arithmetics(C,F,E).
arithmetics([sra(A,B,0)|C],D,E) :- !,
        'C'(D,move(A,B),F),
        arithmetics(C,F,E).
arithmetics([srl(A,B,0)|C],D,E) :- !,
        'C'(D,move(A,B),F),
        arithmetics(C,F,E).
arithmetics([addu(A,0)|B],C,D) :- !,
        arithmetics(B,C,D).
arithmetics([addu(A,immediate(0,0))|B],C,D) :- !,
        arithmetics(B,C,D).
arithmetics([subu(A,0)|B],C,D) :- !,
        arithmetics(B,C,D).
arithmetics([subu(A,immediate(0,0))|B],C,D) :- !,
        arithmetics(B,C,D).
arithmetics([sll(A,0)|B],C,D) :- !,
        arithmetics(B,C,D).
arithmetics([sra(A,0)|B],C,D) :- !,
        arithmetics(B,C,D).
arithmetics([srl(A,0)|B],C,D) :- !,
        arithmetics(B,C,D).
arithmetics([A|B],C,D) :-
        'C'(C,A,E),
        arithmetics(B,E,D).
branches(yes,A,A) :- !.
branches(A,B,C) :-
        tabulate_addresses(B,0,D),
        branches(B,0,D,[unknown|1]+no+E+F,G,[]),
        branches(F,G,C).
tabulate_addresses([],A,B).
tabulate_addresses([procedure(A)|B],C,D) :- !,
        tabulate_address(A,C,D),
        tabulate_addresses(B,C,D).
tabulate_addresses([simple_procedure(A)|B],C,D) :- !,
        tabulate_address(A,C,D),
        tabulate_addresses(B,C,D).
tabulate_addresses([label(A)|B],C,D) :- !,
        tabulate_address(A,C,D),
        tabulate_addresses(B,C,D).
tabulate_addresses([lcomm(A,B)|C],D,E) :- !,
        tabulate_addresses(C,D,E).
tabulate_addresses([data|A],B,C) :- !,
        skip_to_text(A,D),
        tabulate_addresses(D,B,C).
tabulate_addresses([text|A],B,C) :- !,
        tabulate_addresses(A,B,C).
tabulate_addresses([reorder|A],B,C) :- !,
        tabulate_addresses(A,B,C).
tabulate_addresses([noreorder|A],B,C) :- !,
        tabulate_addresses(A,B,C).
tabulate_addresses([at|A],B,C) :- !,
        tabulate_addresses(A,B,C).
tabulate_addresses([noat|A],B,C) :- !,
        tabulate_addresses(A,B,C).
tabulate_addresses([verbose(A)|B],C,D) :- !,
        tabulate_addresses(B,C,D).
tabulate_addresses([invalid(A,B)|C],D,E) :- !,
        tabulate_addresses(C,D,E).
tabulate_addresses([A|B],C,D) :-
        E is C+1,
        tabulate_addresses(B,E,D).
skip_to_text([],[]).
skip_to_text([text|A],A) :- !.
skip_to_text([A|B],C) :-
        skip_to_text(B,C).
tabulate_address(A,B,C) :-
        positive(A),
        !.
tabulate_address(A,B,C) :-
        address_table(A,B,C).
branches([],A,B,C,D,E) :-
        E=D.
branches([beq(A,B,C)|D],E,F,G,H,I) :- !,
        (maybe_hop(C,E,F,J,G,K),
        L is E+1),
        'C'(H,beq(A,B,J),M),
        branches(D,L,F,K,M,I).
branches([bne(A,B,C)|D],E,F,G,H,I) :- !,
        (maybe_hop(C,E,F,J,G,K),
        L is E+1),
        'C'(H,bne(A,B,J),M),
        branches(D,L,F,K,M,I).
branches([blt(A,B,C)|D],E,F,G,H,I) :- !,
        (maybe_hop(C,E,F,J,G,K),
        L is E+1),
        'C'(H,blt(A,B,J),M),
        branches(D,L,F,K,M,I).
branches([bge(A,B,C)|D],E,F,G,H,I) :- !,
        (maybe_hop(C,E,F,J,G,K),
        L is E+1),
        'C'(H,bge(A,B,J),M),
        branches(D,L,F,K,M,I).
branches([bgt(A,B,C)|D],E,F,G,H,I) :- !,
        (maybe_hop(C,E,F,J,G,K),
        L is E+1),
        'C'(H,bgt(A,B,J),M),
        branches(D,L,F,K,M,I).
branches([ble(A,B,C)|D],E,F,G,H,I) :- !,
        (maybe_hop(C,E,F,J,G,K),
        L is E+1),
        'C'(H,ble(A,B,J),M),
        branches(D,L,F,K,M,I).
branches([bltu(A,B,C)|D],E,F,G,H,I) :- !,
        (maybe_hop(C,E,F,J,G,K),
        L is E+1),
        'C'(H,bltu(A,B,J),M),
        branches(D,L,F,K,M,I).
branches([bgeu(A,B,C)|D],E,F,G,H,I) :- !,
        (maybe_hop(C,E,F,J,G,K),
        L is E+1),
        'C'(H,bgeu(A,B,J),M),
        branches(D,L,F,K,M,I).
branches([bgtu(A,B,C)|D],E,F,G,H,I) :- !,
        (maybe_hop(C,E,F,J,G,K),
        L is E+1),
        'C'(H,bgtu(A,B,J),M),
        branches(D,L,F,K,M,I).
branches([bleu(A,B,C)|D],E,F,G,H,I) :- !,
        (maybe_hop(C,E,F,J,G,K),
        L is E+1),
        'C'(H,bleu(A,B,J),M),
        branches(D,L,F,K,M,I).
branches([bc1t(A)|B],C,D,E,F,G) :- !,
        (maybe_hop(A,C,D,H,E,I),
        J is C+1),
        'C'(F,bc1t(H),K),
        branches(B,J,D,I,K,G).
branches([j(A)|B],C,D,E,F,G) :- !,
        H is C+1,
        'C'(F,j(A),I),
        ((   (in_noreorder_sequence(E),
            !,
            J=H,
            K=E),
            L=I
        ;   insert_hops(H,J,E,K,I,L)
        )),
        branches(B,J,D,K,L,G).
branches([procedure(A)|B],C,D,E,F,G) :- !,
        reinitialize_label_data(A,E,H),
        'C'(F,procedure(A),I),
        branches(B,C,D,H,I,G).
branches([simple_procedure(A)|B],C,D,E,F,G) :- !,
        reinitialize_label_data(A,E,H),
        'C'(F,simple_procedure(A),I),
        branches(B,C,D,H,I,G).
branches([label(A)|B],C,D,E,F,G) :- !,
        'C'(F,label(A),H),
        branches(B,C,D,E,H,G).
branches([lcomm(A,B)|C],D,E,F,G,H) :- !,
        'C'(G,lcomm(A,B),I),
        branches(C,D,E,F,I,H).
branches([data|A],B,C,D,E,F) :- !,
        'C'(E,data,G),
        branches(A,B,C,D,G,F).
branches([text|A],B,C,D,E,F) :- !,
        'C'(E,text,G),
        branches(A,B,C,D,G,F).
branches([reorder|A],B,C,D,E,F) :- !,
        end_noreorder_sequence(D,G),
        'C'(E,reorder,H),
        branches(A,B,C,G,H,F).
branches([noreorder|A],B,C,D,E,F) :- !,
        begin_noreorder_sequence(D,G),
        'C'(E,noreorder,H),
        branches(A,B,C,G,H,F).
branches([at|A],B,C,D,E,F) :- !,
        'C'(E,at,G),
        branches(A,B,C,D,G,F).
branches([noat|A],B,C,D,E,F) :- !,
        'C'(E,noat,G),
        branches(A,B,C,D,G,F).
branches([verbose(A)|B],C,D,E,F,G) :- !,
        'C'(F,verbose(A),H),
        branches(B,C,D,E,H,G).
branches([invalid(A,B)|C],D,E,F,G,H) :- !,
        'C'(G,invalid(A,B),I),
        branches(C,D,E,F,I,H).
branches([A|B],C,D,E,F,G) :-
        H is C+1,
        'C'(F,A,I),
        branches(B,H,D,E,I,G).
maybe_hop(A/b,B,C,A/b,D,D) :- !.
maybe_hop(A/f,B,C,A/f,D,D) :- !.
maybe_hop(e(A),B,C,e(A),D,D) :-
        address_table(A,E,C),
        nonvar(E),
        ((   E<B ->
            B-E<4095
        ;   E-B<4095
        )),
        !.
maybe_hop(e(A),B,C,D,E,F) :- !,
        declare_hop(e(A),D,E,F).
maybe_hop(A,B,C,A,D,D) :-
        address_table(A,E,C),
        nonvar(E),
        ((   E<B ->
            B-E<4095
        ;   E-B<4095
        )),
        !.
maybe_hop(A,B,C,D,E,F) :-
        declare_hop(A,D,E,F).
address_table(A,B,C) :-
        hash_term(A,1023,0,D),
        E is D>>5+1,
        F is D/\31+1,
        functor(C,tree_32,32),
        arg(E,C,G),
        functor(G,tree_32,32),
        arg(F,G,H),
        address_table_1(H,A,B).
address_table_1([A-B|C],A,B) :- !.
address_table_1([A-B|C],A,D) :- !,
        fail.
address_table_1([A|B],C,D) :-
        address_table_1(B,C,D).
hash_term(A,B,C,D) :-
        number(A),
        !,
        D is C+integer(A)/\B.
hash_term(A,B,C,D) :-
        atom(A),
        !,
        atom_chars(A,E),
        hash_name(E,B,C,D).
hash_term(A,B,C,D) :-
        functor(A,E,F),
        atom_chars(E,G),
        hash_name(G,B,C,H),
        hash_args(F,A,B,H,D).
hash_args(0,A,B,C,C) :- !.
hash_args(A,B,C,D,E) :-
        arg(A,B,F),
        hash_term(F,C,D,G),
        H is A-1,
        hash_args(H,B,C,G,E).
declare_hop(A,B,C+D+E+F,C+D+E+no) :-
        member(A-B,E).
insert_hops(A,B,[C|D]+E+F+G,[C|H]+E+I+G,J,K) :-
        insert_hops(F,C,D,H,A,B,J,K).
insert_hops([],A,B,B,C,C,D,E) :- !,
        E=D.
insert_hops([A-B|C],D,E,F,G,H,I,J) :-
        (B=s(D,E),
        K is E+1,
        L is G+1),
        ('C'(I,label(B),M),
        'C'(M,j(A),N)),
        insert_hops(C,D,K,F,L,H,N,J).
begin_noreorder_sequence(A+B+C+D,A+E+C+D).
end_noreorder_sequence(A+B+C+D,A+no+C+D).
in_noreorder_sequence(A+yes+B+C).
reinitialize_label_data(A,B+C+D+E,[A|1]+C+D+E).
i5_to_i6(A,A).
output_assembly(A) :-
        o(B),
        set_output(B),
        output_assembly(A,unknown).
output_assembly([],A) :-
        end_procedure(A).
output_assembly([A|B],C) :-
        (   output_assembly(A,C,D),
            !,
            output_assembly(B,D)
        ;   error('invalid assembly item',A),
            output_assembly([invalid(assembly,A)|B],C)
        ).
output_assembly(procedure(A),B,C) :- !,
        ((   dbx ->
            procedure_data(D,A,B,C),
            ((   D\==unknown ->
                format([9,46,101,110,100,9],[]),
                output_procedure(D),
                nl
            ;   true
            ))
        ;   C=B
        )),
        output_split,
        format([9,46,103,108,111,98,108,9],[]),
        output_procedure(A),
        nl,
        ((   dbx ->
            format([9,46,101,110,116,9],[]),
            output_procedure(A),
            nl
        ;   true
        )),
        output_procedure(A),
        format([58,10],[]).
output_assembly(simple_procedure(A),B,C) :- !,
        ((   dbx ->
            procedure_data(D,A,B,C),
            ((   D\==unknown ->
                format([9,46,101,110,100,9],[]),
                output_procedure(D),
                nl
            ;   true
            ))
        ;   C=B
        )),
        output_split,
        format([9,46,103,108,111,98,108,9],[]),
        output_procedure(A),
        nl,
        ((   dbx ->
            format([9,46,101,110,116,9],[]),
            output_procedure(A),
            nl
        ;   true
        )),
        output_procedure(A),
        format([58,10],[]).
output_assembly(label(A),B,B) :-
        procedure(A),
        !,
        output_procedure(A),
        format([58,10],[]).
output_assembly(label(A),B,B) :-
        output_local_label(A),
        !,
        format([58,10],[]).
output_assembly(label(A),B,B) :- !,
        output_numeric_label(A),
        format([58,10],[]).
output_assembly(lcomm(A,B),C,C) :- !,
        atom_chars(A,D),
        E is B<<2,
        format([9,46,108,99,111,109,109,9],[]),
        output_chars(D),
        format([44,126,100,10],E).
output_assembly(verbose(A),B,B) :- !,
        format([32,35,32,126,113,10],A).
output_assembly(invalid(A,B),C,C) :- !,
        format([32,35,32,69,82,82,79,82,58,32,105,110,118,97,108,105,100,32,126,113,32,105,116,101,109,58,32,126,113,10],[A,B]).
output_assembly(A,B,B) :-
        functor(A,C,D),
        output_functor(C,D),
        ((   D>0 ->
            output_args(1,D,A)
        ;   true
        )),
        nl.
end_procedure(A) :-
        (   dbx ->
            procedure_data(B,C,A,D),
            ((   B\==unknown ->
                format([9,46,101,110,100,9],[]),
                output_procedure(B),
                nl
            ;   true
            ))
        ;   true
        ).
output_functor(word,A) :- !,
        format([9,46,119,111,114,100,9],[]).
output_functor(data,A) :- !,
        format([9,46,100,97,116,97],[]).
output_functor(text,A) :- !,
        format([9,46,116,101,120,116],[]).
output_functor(reorder,A) :- !,
        format([9,46,115,101,116,9,114,101,111,114,100,101,114],[]).
output_functor(noreorder,A) :- !,
        format([9,46,115,101,116,9,110,111,114,101,111,114,100,101,114],[]).
output_functor(at,A) :- !,
        format([9,46,115,101,116,9,97,116],[]).
output_functor(noat,A) :- !,
        format([9,46,115,101,116,9,110,111,97,116],[]).
output_functor(A,0) :- !,
        format([9,126,97],A).
output_functor(A,B) :-
        format([9,126,97,9],A).
output_args(A,B,C) :-
        A=:=B,
        !,
        arg(A,C,D),
        output_arg(D).
output_args(A,B,C) :-
        A=\=B,
        arg(A,C,D),
        output_arg(D),
        format([44],[]),
        E is A+1,
        output_args(E,B,C).
output_arg(A) :-
        float(A),
        !,
        format([126,101],A).
output_arg(A) :-
        integer(A),
        !,
        format([126,100],A).
output_arg(immediate(A,B)) :- !,
        (   A>0 ->
            format([48,120,126,49,54,114],A),
            ((   B<16 ->
                format([48,48,48,126,49,54,114],B)
            ;   B<256 ->
                format([48,48,126,49,54,114],B)
            ;   B<4096 ->
                format([48,126,49,54,114],B)
            ;   format([126,49,54,114],B)
            ))
        ;   format([48,120,126,49,54,114],B)
        ).
output_arg(A+B) :- !,
        normalize_register(A,C),
        format([126,100,40,126,97,41],[B,C]).
output_arg(A-B) :- !,
        normalize_register(A,C),
        ((   B>0 ->
            format([45,126,100,40,126,97,41],[B,C])
        ;   D is-B,
            format([126,100,40,126,97,41],[D,C])
        )).
output_arg(A) :-
        normalize_register(A,B),
        !,
        format([126,97],B).
output_arg(A) :-
        output_label_expression(A).
normalize_register(h,'$18').
normalize_register(b,'$21').
normalize_register(r(0),'$10').
normalize_register(r(1),'$11').
normalize_register(r(2),'$12').
normalize_register(r(3),'$13').
normalize_register(r(4),'$14').
normalize_register(r(5),'$15').
normalize_register(r(6),'$24').
normalize_register(r(7),'$25').
normalize_register(hb,'$17').
normalize_register(sda_queue_next,'$19').
normalize_register(tr,'$20').
normalize_register(e,'$30').
normalize_register(cp,'$31').
normalize_register(tcp,'$22').
normalize_register(overflow,'$23').
normalize_register(offboard_registers,'$16').
normalize_register(tag(tvar),'$0').
normalize_register(tag(tlst),'$4').
normalize_register(tag(tstr),'$5').
normalize_register(tag(tflt),'$6').
normalize_register(tag(tint),'$7').
normalize_register(tag(tatm),'$9').
normalize_register(t(0),'$2').
normalize_register(t(1),'$3').
normalize_register(t(2),'$8').
normalize_register(at,'$at').
normalize_register(sp,'$sp').
normalize_register(f(0),'$f0').
normalize_register(f(1),'$f2').
normalize_register(f(2),'$f4').
normalize_register(f(3),'$f6').
normalize_register(f(4),'$f8').
normalize_register(f(5),'$f10').
normalize_register(f(6),'$f12').
normalize_register(f(7),'$f14').
normalize_register(f(8),'$f16').
normalize_register(f(9),'$f18').
normalize_register(f(10),'$f20').
normalize_register(f(11),'$f22').
normalize_register(f(12),'$f24').
normalize_register(f(13),'$f26').
normalize_register(f(14),'$f28').
normalize_register(f(15),'$f30').
output_label_expression(A) :-
        procedure(A),
        !,
        output_procedure(A).
output_label_expression(A) :-
        output_local_label(A),
        !.
output_label_expression(A/f) :- !,
        output_numeric_label(A),
        format([102],[]).
output_label_expression(A/b) :-
        output_numeric_label(A),
        format([98],[]).
procedure(A/B) :-
        atom(A),
        nonnegative(B),
        !.
procedure(A) :-
        atom(A).
output_procedure(A/B) :- !,
        atom_chars(A,C),
        output_chars(C),
        format([95,126,100],B).
output_procedure(A) :-
        atom_chars(A,B),
        output_chars(B).
output_local_label(l(A,B)) :-
        write('Ll_'),
        output_procedure(A),
        format([95,126,100],B).
output_local_label(i(A,B)) :-
        write('Li_'),
        output_procedure(A),
        format([95,126,100],B).
output_local_label(s(A,B)) :-
        write('Ls_'),
        output_procedure(A),
        format([95,126,100],B).
output_numeric_label(A) :-
        format([126,100],A).
output_chars([]).
output_chars([90|A]) :- !,
        put(90),
        put(90),
        output_chars(A).
output_chars([88|A]) :- !,
        put(88),
        put(88),
        output_chars(A).
output_chars([A|B]) :-
        A>=48,
        A=<57,
        !,
        put(A),
        output_chars(B).
output_chars([A|B]) :-
        A>=65,
        A=<87,
        !,
        put(A),
        output_chars(B).
output_chars([89|A]) :- !,
        put(89),
        output_chars(A).
output_chars([A|B]) :-
        A>=97,
        A=<122,
        !,
        put(A),
        output_chars(B).
output_chars([95|A]) :- !,
        put(95),
        output_chars(A).
output_chars([35|A]) :- !,
        put(90),
        put(66),
        output_chars(A).
output_chars([36|A]) :- !,
        put(90),
        put(67),
        output_chars(A).
output_chars([38|A]) :- !,
        put(90),
        put(68),
        output_chars(A).
output_chars([42|A]) :- !,
        put(90),
        put(70),
        output_chars(A).
output_chars([43|A]) :- !,
        put(90),
        put(71),
        output_chars(A).
output_chars([45|A]) :- !,
        put(90),
        put(72),
        output_chars(A).
output_chars([46|A]) :- !,
        put(90),
        put(74),
        output_chars(A).
output_chars([47|A]) :- !,
        put(90),
        put(75),
        output_chars(A).
output_chars([58|A]) :- !,
        put(90),
        put(76),
        output_chars(A).
output_chars([60|A]) :- !,
        put(90),
        put(77),
        output_chars(A).
output_chars([61|A]) :- !,
        put(90),
        put(78),
        output_chars(A).
output_chars([62|A]) :- !,
        put(90),
        put(80),
        output_chars(A).
output_chars([63|A]) :- !,
        put(90),
        put(81),
        output_chars(A).
output_chars([64|A]) :- !,
        put(90),
        put(82),
        output_chars(A).
output_chars([92|A]) :- !,
        put(90),
        put(83),
        output_chars(A).
output_chars([94|A]) :- !,
        put(90),
        put(84),
        output_chars(A).
output_chars([96|A]) :- !,
        put(90),
        put(86),
        output_chars(A).
output_chars([126|A]) :- !,
        put(90),
        put(87),
        output_chars(A).
output_chars([40|A]) :- !,
        put(88),
        put(66),
        output_chars(A).
output_chars([41|A]) :- !,
        put(88),
        put(67),
        output_chars(A).
output_chars([44|A]) :- !,
        put(88),
        put(68),
        output_chars(A).
output_chars([91|A]) :- !,
        put(88),
        put(70),
        output_chars(A).
output_chars([93|A]) :- !,
        put(88),
        put(71),
        output_chars(A).
output_chars([123|A]) :- !,
        put(88),
        put(72),
        output_chars(A).
output_chars([124|A]) :- !,
        put(88),
        put(74),
        output_chars(A).
output_chars([125|A]) :- !,
        put(88),
        put(75),
        output_chars(A).
output_chars([34|A]) :- !,
        put(88),
        put(76),
        output_chars(A).
output_chars([39|A]) :- !,
        put(88),
        put(77),
        output_chars(A).
output_chars([59|A]) :- !,
        put(88),
        put(78),
        output_chars(A).
output_chars([33|A]) :- !,
        put(88),
        put(80),
        output_chars(A).
output_chars([A|B]) :-
        put(88),
        put(81),
        output_chars(B).
procedure_data(A,B,A,B).
encode_chain(A+B+C,D) :-
        o(E),
        set_output(E),
        output_initialize(C,D),
        encode_name_hash_table(B,F),
        encode_initial_atom_table(A),
        encode_initial_system_heap(F,G),
        encode_initial_firm_heap(G),
        encode_offboard_registers.
output_initialize(A,B) :-
        normalize_register(t(0),C),
        normalize_register(b,D),
        normalize_register(e,E),
        normalize_register(cp,F),
        output_split,
        format([9,46,103,108,111,98,108,9,105,110,105,116,105,97,108,105,122,101,10],[]),
        ((   dbx ->
            format([9,46,101,110,116,9,105,110,105,116,105,97,108,105,122,101,10],[])
        ;   true
        )),
        format([105,110,105,116,105,97,108,105,122,101,58,10],[]),
        format([9,46,115,101,116,9,110,111,114,101,111,114,100,101,114,10],[]),
        format([9,98,108,116,117,9,126,97,44,126,97,44,49,102,10],[D,E]),
        format([9,109,111,118,101,9,126,97,44,126,97,10],[C,E]),
        format([9,46,115,101,116,9,114,101,111,114,100,101,114,10],[]),
        format([9,109,111,118,101,9,126,97,44,126,97,10],[E,D]),
        format([49,58,10],[]),
        format([9,115,119,9,126,97,44,48,40,126,97,41,10],[C,E]),
        format([9,115,119,9,126,97,44,52,40,126,97,41,10],[F,E]),
        format([9,97,100,100,117,9,126,97,44,56,10],E),
        output_initializer_calls(A),
        format([9,108,119,9,126,97,44,45,52,40,126,97,41,10],[F,E]),
        format([9,108,119,9,126,97,44,45,56,40,126,97,41,10],[E,E]),
        format([9,106,9],[]),
        output_procedure(B),
        nl,
        ((   dbx ->
            format([9,46,101,110,100,9,105,110,105,116,105,97,108,105,122,101,10],[])
        ;   true
        )).
output_initializer_calls([]) :- !.
output_initializer_calls([A|B]) :-
        format([9,106,97,108,9],[]),
        output_procedure(A),
        nl,
        output_initializer_calls(B).
encode_name_hash_table(A,B) :-
        output_table_header('NameHashTable'),
        functor(A,tree_32,32),
        encode_name_hash_table(0,A,B,[]).
encode_name_hash_table(32,A,B,C) :- !,
        C=B.
encode_name_hash_table(A,B,C,D) :-
        (E is A+1,
        arg(E,B,F),
        functor(F,tree_32,32)),
        encode_name_hash_table_1(0,F,C,G),
        encode_name_hash_table(E,B,G,D).
encode_name_hash_table_1(32,A,B,C) :- !,
        C=B.
encode_name_hash_table_1(A,B,C,D) :-
        (E is A+1,
        arg(E,B,F)),
        encode_bucket(F,C,G),
        encode_name_hash_table_1(E,B,G,D).
encode_bucket(A,B,C) :-
        (var(A),
        !,
        output_word_integer(0)),
        'C'(B,0,C).
encode_bucket(A,B,C) :-
        (A=[D-[(E ',' F)|G]|H],
        output_word_atom_block_label(E)),
        'C'(B,A,C).
encode_initial_atom_table(A) :-
        output_table_header('InitialAtomTable'),
        encode_initial_atom_table(0,A),
        output_table_trailer('InitialAtomTableNext').
encode_initial_atom_table(A,A) :- !.
encode_initial_atom_table(A,B) :-
        output_word_atom_block_label(A),
        C is A+1,
        encode_initial_atom_table(C,B).
encode_initial_system_heap(A,B) :-
        output_table_header('InitialSystemHeap'),
        encode_initial_system_heap(A,B,[]),
        output_table_trailer('InitialSystemHeapNext').
encode_initial_system_heap([],A,B) :-
        B=A.
encode_initial_system_heap([0|A],B,C) :- !,
        encode_initial_system_heap(A,B,C).
encode_initial_system_heap([A|B],C,D) :-
        encode_bucket(A,E,C,F),
        encode_initial_system_heap(B,F,D).
encode_bucket([A-[(B ',' C)]],B,D,E) :- !,
        'C'(D,B-A,E),
        encode_atom(B,A,C,F,G).
encode_bucket([A-[(B ',' C)|D]],B,E,F) :- !,
        'C'(E,B-A,F),
        encode_functors(D,A,G,H),
        encode_atom(B,A,C,I,H).
encode_bucket([A-[(B ',' C)]|D],B,E,F) :- !,
        'C'(E,B-A,G),
        encode_bucket(D,H,G,F),
        encode_atom(B,A,C,H,I).
encode_bucket([A-[(B ',' C)|D]|E],B,F,G) :-
        'C'(F,B-A,H),
        encode_bucket(E,I,H,G),
        encode_functors(D,A,J,K),
        encode_atom(B,A,C,I,K).
encode_functors(tree_2(A- (B ',' C),0,0),D,E,A) :- !,
        encode_functor(B,A,C,D,E).
encode_functors(tree_2(A- (B ',' C),0,D),E,F,A) :- !,
        encode_functors(D,E,F,G),
        encode_functor(B,A,C,E,G).
encode_functors(tree_2(A- (B ',' C),D,0),E,F,G) :- !,
        encode_functor(B,A,C,E,F),
        encode_functors(D,E,A,G).
encode_functors(tree_2(A- (B ',' C),D,E),F,G,H) :-
        encode_functors(E,F,G,I),
        encode_functor(B,A,C,F,I),
        encode_functors(D,F,A,H).
encode_atom(A,B,C,D,E) :-
        output_atom_block_label(A),
        output_word_atom(A),
        ((   B\=='' ->
            output_word_name_label(A)
        ;   output_word_atom(0)
        )),
        ((   nonvar(C) ->
            output_word_databases_block_label(A,0)
        ;   output_word_integer(0)
        )),
        output_word_integer(0),
        ((   nonvar(D) ->
            output_word_atom_block_label(D)
        ;   output_word_integer(0)
        )),
        ((   nonvar(E) ->
            output_word_functor_block_label(A,E)
        ;   output_word_integer(0)
        )),
        (   nonvar(C) ->
            output_databases_block_label(A,0),
            ((   C=compiled ->
                output_word_integer(2),
                output_word_procedure(B/0),
                output_word_integer(0)
            ;   C= (foreign ',' F) ->
                output_word_integer(3),
                output_word_procedure(F),
                output_word_integer(0)
            ))
        ;   true
        ).
encode_functor(A,B,C,D,E) :-
        output_functor_block_label(A,B),
        output_word_integer(B),
        ((   nonvar(C) ->
            output_word_databases_block_label(A,B)
        ;   output_word_integer(0)
        )),
        ((   nonvar(E) ->
            output_word_functor_block_label(A,E)
        ;   output_word_integer(0)
        )),
        (   nonvar(C) ->
            output_databases_block_label(A,B),
            ((   C=compiled ->
                output_word_integer(2),
                output_word_procedure(D/B),
                output_word_integer(0)
            ;   C= (foreign ',' F) ->
                output_word_integer(3),
                output_word_procedure(F),
                output_word_integer(0)
            ))
        ;   true
        ).
encode_initial_firm_heap(A) :-
        output_table_header('InitialFirmHeap'),
        encode_initial_firm_heap_1(A),
        output_table_trailer('InitialFirmHeapNext').
encode_initial_firm_heap_1([]).
encode_initial_firm_heap_1([A-''|B]) :- !,
        encode_initial_firm_heap_1(B).
encode_initial_firm_heap_1([A-B|C]) :-
        atom_chars(B,D),
        output_name_label(A),
        format([9,46,97,115,99,105,105,9,34],[]),
        encode_name(D),
        format([92,88,48,48,34,10],[]),
        encode_initial_firm_heap_1(C).
encode_name([]) :- !.
encode_name([A|B]) :-
        encode_name_char(A),
        encode_name(B).
encode_name_char(34) :- !,
        put(92),
        put(34).
encode_name_char(92) :- !,
        put(92),
        put(92).
encode_name_char(A) :-
        A<16,
        !,
        format([92,88,48,126,49,54,114],[A]).
encode_name_char(A) :-
        A<32,
        !,
        format([92,88,126,49,54,114],[A]).
encode_name_char(A) :-
        put(A).
encode_offboard_registers :-
        output_table_header('OffboardRegisters'),
        output_word_integer(0),
        output_word_integer(0),
        output_word_integer(0),
        output_word_integer(0),
        output_word_integer(0),
        output_word_integer(0),
        output_word_integer(0),
        output_word_integer(0),
        output_word_integer(0),
        output_word_integer(0),
        output_word_integer(0),
        output_word_integer(0),
        output_word_integer(0),
        output_word_integer(0),
        output_word_integer(0),
        output_word_integer(0),
        output_word_integer(0),
        output_word_integer(0),
        output_word_integer(0),
        output_word_integer(0),
        output_skip(300).
output_word_integer(A) :-
        B is A>> (16-4)/\65535,
        C is(A/\ (1<< (16-4)-1))<<4+7,
        format([9,46,119,111,114,100,9],[]),
        output_arg(immediate(B,C)),
        nl.
output_word_atom(A) :-
        B is 8+4,
        C is A>> (16-B),
        D is(A/\ (1<< (16-B)-1))<<B+15,
        format([9,46,119,111,114,100,9],[]),
        output_arg(immediate(C,D)),
        nl.
output_atom_block_label(A) :-
        output_global_label(atomBlock,A).
output_global_label(A,B) :-
        format([9,46,103,108,111,98,108,9,126,97,126,49,54,114,10],[A,B]),
        format([126,97,126,49,54,114,58,10],[A,B]).
output_word_atom_block_label(A) :-
        output_word_label(atomBlock,A).
output_word_label(A,B) :-
        format([9,46,119,111,114,100,9,126,97,126,49,54,114,10],[A,B]).
output_functor_block_label(A,B) :-
        (   B<16 ->
            format([9,46,103,108,111,98,108,9,102,117,110,99,116,111,114,66,108,111,99,107,126,49,54,114,48,126,49,54,114,10],[A,B]),
            format([102,117,110,99,116,111,114,66,108,111,99,107,126,49,54,114,48,126,49,54,114,58,10],[A,B])
        ;   B<256 ->
            format([9,46,103,108,111,98,108,9,102,117,110,99,116,111,114,66,108,111,99,107,126,49,54,114,126,49,54,114,10],[A,B]),
            format([102,117,110,99,116,111,114,66,108,111,99,107,126,49,54,114,126,49,54,114,58,10],[A,B])
        ;   format([9,46,103,108,111,98,108,9,102,117,110,99,116,111,114,66,108,111,99,107,126,49,54,114,95,126,49,54,114,95,10],[A,B]),
            format([102,117,110,99,116,111,114,66,108,111,99,107,126,49,54,114,95,126,49,54,114,95,58,10],[A,B])
        ).
output_word_functor_block_label(A,B) :-
        (   B<16 ->
            format([9,46,119,111,114,100,9,102,117,110,99,116,111,114,66,108,111,99,107,126,49,54,114,48,126,49,54,114,10],[A,B])
        ;   B<256 ->
            format([9,46,119,111,114,100,9,102,117,110,99,116,111,114,66,108,111,99,107,126,49,54,114,126,49,54,114,10],[A,B])
        ;   format([9,46,119,111,114,100,9,102,117,110,99,116,111,114,66,108,111,99,107,126,49,54,114,95,126,49,54,114,95,10],[A,B])
        ).
output_databases_block_label(A,B) :-
        (   B<16 ->
            format([100,97,116,97,98,97,115,101,115,66,108,111,99,107,126,49,54,114,48,126,49,54,114,58,10],[A,B])
        ;   B<256 ->
            format([100,97,116,97,98,97,115,101,115,66,108,111,99,107,126,49,54,114,126,49,54,114,58,10],[A,B])
        ;   format([100,97,116,97,98,97,115,101,115,66,108,111,99,107,126,49,54,114,95,126,49,54,114,95,58,10],[A,B])
        ).
output_word_databases_block_label(A,B) :-
        (   B<16 ->
            format([9,46,119,111,114,100,9,100,97,116,97,98,97,115,101,115,66,108,111,99,107,126,49,54,114,48,126,49,54,114,10],[A,B])
        ;   B<256 ->
            format([9,46,119,111,114,100,9,100,97,116,97,98,97,115,101,115,66,108,111,99,107,126,49,54,114,126,49,54,114,10],[A,B])
        ;   format([9,46,119,111,114,100,9,100,97,116,97,98,97,115,101,115,66,108,111,99,107,126,49,54,114,95,126,49,54,114,95,10],[A,B])
        ).
output_word_procedure(A) :-
        format([9,46,119,111,114,100,9],[]),
        output_procedure(A),
        nl.
output_name_label(A) :-
        format([9,46,97,108,105,103,110,9,52,10],[]),
        format([9,46,103,108,111,98,108,9,110,97,109,101,126,49,54,114,10],A),
        format([110,97,109,101,126,49,54,114,58,10],A).
output_word_name_label(A) :-
        format([9,46,119,111,114,100,9,110,97,109,101,126,49,54,114,10],[A]).
output_skip(A) :-
        B is A<<2,
        format([9,46,115,112,97,99,101,9,126,100,10],B).
output_table_header(A) :-
        output_split,
        format([9,46,100,97,116,97,10],[]),
        format([9,46,97,108,105,103,110,9,50,10],[]),
        output_C_global(A).
output_table_trailer(A) :-
        output_C_global(A).
output_C_global(A) :-
        format([9,46,103,108,111,98,108,9,126,97,10],[A]),
        format([126,97,58,10],[A]).
output_split :-
        format([32,35,32,115,112,108,105,116,10,9,46,115,101,116,9,110,111,98,111,112,116,10],[]).
output_intermediate(A) :-
        o(B),
        set_output(B),
        output_intermediate_1(A).
output_intermediate_1([]).
output_intermediate_1([procedure(A)|B]) :- !,
        format([112,114,111,99,101,100,117,114,101,40,126,113,41,46,10],A),
        output_intermediate_1(B).
output_intermediate_1([simple_procedure(A)|B]) :- !,
        format([115,105,109,112,108,101,95,112,114,111,99,101,100,117,114,101,40,126,113,41,46,10],A),
        output_intermediate_1(B).
output_intermediate_1([label(A)|B]) :- !,
        format([108,97,98,101,108,40,126,113,41,46,10],A),
        output_intermediate_1(B).
output_intermediate_1([verbose(A)|B]) :- !,
        format([37,32,126,113,10],A),
        output_intermediate_1(B).
output_intermediate_1([invalid(A,B)|C]) :- !,
        format([37,32,69,82,82,79,82,58,32,105,110,118,97,108,105,100,32,126,113,32,105,116,101,109,58,32,126,113,10],[A,B]),
        output_intermediate_1(C).
output_intermediate_1([A|B]) :-
        format([9,126,113,46,10],A),
        output_intermediate_1(B).
macro(call_c(A,B),(C ',' D ',' E ',' F)) :-
        save_registers(C),
        call(A,B,D),
        F= (li(t(0),1)',' sw(t(0),&(prolog_context))',' lw(overflow,&(overflow))),
        restore_registers(E).
macro(call_c(A,B,C),(D ',' E ',' F ',' move(C,t(0))',' G)) :-
        save_registers(D),
        call(A,B,E),
        restore_registers(F),
        G= (li(t(0),1)',' sw(t(0),&(prolog_context))',' lw(overflow,&(overflow))),
        ((   C=t(0) ->
            fatal('return value from C cannot be t(0) in macro call_c/3')
        ;   true
        )).
save_registers((sw(r(0),&(r(0)))',' sw(r(1),&(r(1)))',' sw(r(2),&(r(2)))',' sw(r(3),&(r(3)))',' sw(r(4),&(r(4)))',' sw(r(5),&(r(5)))',' sw(r(6),&(r(6)))',' sw(r(7),&(r(7)))',' sw(cp,&(cp)))).
call(A,[],(B ',' subu(sp,word(4))',' jal(A)',' addu(sp,word(4)))) :- !,
        B= (li(tag(tlst),0)',' sw(tag(tlst),&(prolog_context))).
call(A,B,(C ',' subu(sp,word(4))',' D ',' jal(A)',' addu(sp,word(4)))) :-
        C= (li(tag(tlst),0)',' sw(tag(tlst),&(prolog_context))),
        handle_args(0,B,D).
handle_args(A,B,C) :-
        A>3,
        !,
        fatal('too many arguments to C in macro call_c/[2,3]').
handle_args(A,[B],move(C,B)) :- !,
        arg_register(A,C),
        ((   B=tag(tlst) ->
            fatal('argument to C cannot be tag(tlst) in macro call_c/[2,3]')
        ;   B=tag(tstr) ->
            fatal('argument to C cannot be tag(tstr) in macro call_c/[2,3]')
        ;   B=tag(tflt) ->
            fatal('argument to C cannot be tag(tflt) in macro call_c/[2,3]')
        ;   B=tag(tint) ->
            fatal('argument to C cannot be tag(tint) in macro call_c/[2,3]')
        ;   true
        )).
handle_args(A,[B|C],(move(D,B)',' E)) :-
        arg_register(A,D),
        ((   B=tag(tlst) ->
            fatal('argument to C cannot be tag(tlst) in macro call_c/[2,3]')
        ;   B=tag(tstr) ->
            fatal('argument to C cannot be tag(tstr) in macro call_c/[2,3]')
        ;   B=tag(tflt) ->
            fatal('argument to C cannot be tag(tflt) in macro call_c/[2,3]')
        ;   B=tag(tint) ->
            fatal('argument to C cannot be tag(tint) in macro call_c/[2,3]')
        ;   true
        )),
        F is A+1,
        handle_args(F,C,E).
restore_registers((li(tag(tlst),tlst)',' li(tag(tstr),tstr)',' li(tag(tflt),tflt)',' li(tag(tint),tint)',' li(tag(tatm),tatm)',' lw(r(0),&(r(0)))',' lw(r(1),&(r(1)))',' lw(r(2),&(r(2)))',' lw(r(3),&(r(3)))',' lw(r(4),&(r(4)))',' lw(r(5),&(r(5)))',' lw(r(6),&(r(6)))',' lw(r(7),&(r(7)))',' lw(cp,&(cp)))).
arg_register(0,tag(tlst)).
arg_register(1,tag(tstr)).
arg_register(2,tag(tflt)).
arg_register(3,tag(tint)).
