:- module(bam_config, [parameter/2, word_type/1, word_bytes/1, float_type/1]).
:- set_prolog_flag(double_quotes, string).
:- use_module(library(readutil)).
:- dynamic parameter/2.

% Read only literal AQ_ definitions; derived widths come from these parameters.
load_parameters :-
    source_file(bam_config:load_parameters, File),
    file_directory_name(File, Dir),
    forall(member(Name0,['representation.h','natives.h']),
      ( directory_file_path(Dir, '../runtime/include', Include),
        directory_file_path(Include, Name0, Header),
        read_file_to_string(Header, Text, []),
        split_string(Text, "\n", "", Lines),
        forall((member(Line, Lines), split_string(Line, " \t", " \t", Parts),
                Parts = ["#define", Name, Value], sub_string(Name,0,3,_,"AQ_"),
                catch(number_string(N, Value), _, fail)),
               (atom_string(Key, Name), assertz(parameter(Key,N)))) )).
:- initialization(load_parameters).

word_type(Type) :- parameter('AQ_WORD_BITS', Bits), format(atom(Type), 'i~d', [Bits]).
float_type(double) :- parameter('AQ_WORD_BITS',64),!.
float_type(float) :- parameter('AQ_WORD_BITS',32).
word_bytes(Bytes) :-
    parameter('AQ_WORD_BITS', Bits), parameter('AQ_BYTE_BITS', ByteBits),
    Bytes is Bits // ByteBits.
