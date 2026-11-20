% Loader for the Aquarius Prolog compiler (thesis Appendix G sources)
% under SWI-Prolog.  The files in ../Compiler are kept verbatim; all
% adaptation to SWI-Prolog lives in this directory.
%
% Run SWI-Prolog with --traditional so that lists are '.'/2 and [] is
% an atom, as the 1990 sources expect.

:- set_prolog_flag(double_quotes, codes).
:- set_prolog_flag(character_escapes, false).

% 1990 coding style: silence purely stylistic warnings.
:- style_check(-singleton).
:- style_check(-discontiguous).

:- prolog_load_context(directory, Dir),
   atom_concat(Dir, '/../Compiler', C0),
   absolute_file_name(C0, C, [file_type(directory)]),
   asserta(user:aquarius_source_dir(C)).

:- ensure_loaded(compat).

% Load order: the extended DCG preprocessor first (it defines the
% term_expansion/2 for -->>), then the top level (operator
% declarations), then the remaining files.
aquarius_file(accumulator).
aquarius_file(compiler).
aquarius_file(analyze).
aquarius_file(clause_code).
aquarius_file(conditions).
aquarius_file(expression).
aquarius_file(factor).
aquarius_file(flatten).
aquarius_file(inline).
aquarius_file(mutex).
aquarius_file(peephole).
aquarius_file(preamble).
aquarius_file(proc_code).
aquarius_file(regalloc).
aquarius_file(segment).
aquarius_file(selection).
aquarius_file(standard).
aquarius_file(synonym).
aquarius_file(tables).
aquarius_file(testset).
aquarius_file(transform_cut).
aquarius_file(unify).
aquarius_file(utility).

% The hidden-parameter declarations of the preprocessor are local to
% each source file.  Under Quintus this was done by accumulator_cleanup.pl
% (abolish/1 on a list, then multifile); here the same effect is
% obtained by emptying the declarations before each file is loaded.
hidden_decl(pred_info/3).
hidden_decl(acc_info/5).
hidden_decl(acc_info/7).
hidden_decl(pass_info/1).
hidden_decl(pass_info/2).

reset_hidden_decls :-
   forall(hidden_decl(N/A),
          ( functor(H, N, A),
            ( predicate_property(user:H, defined) -> abolish(user:N/A) ; true ),
            dynamic(user:N/A) )).

load_aquarius :-
   aquarius_source_dir(Dir),
   forall(aquarius_file(F),
          ( reset_hidden_decls,
            atomic_list_concat([Dir, '/', F, '.pl'], Path),
            load_files(user:Path, [if(true)]) )),
   reset_hidden_decls.

% new_head/4 is defined identically in segment.pl and utility.pl; the
% second definition replaces the first, as it did under Quintus.  Keep
% that one expected warning quiet; any other redefinition is reported.
:- multifile user:message_hook/3.
user:message_hook(redefined_procedure(static, new_head/4), warning, _).

:- load_aquarius.
