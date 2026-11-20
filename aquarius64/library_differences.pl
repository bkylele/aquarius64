% Every difference between the shipped MIPS library BAM
% (library/preliminary/MIPS,ULTRIX/library.b.Z) and the library compiled by
% the 1.0 compiler under SWI-Prolog with the MIPS settings
% (aquarius64/stage2.sh). aquarius64/verify.pl fails on any difference not
% listed here, and on any listed difference that no longer occurs.
% Textual differences in writeq spacing and quoting (for example
% tatm^ ((:-)/2) against tatm^((:-)/2)) are not listed: files are compared
% as Prolog terms. See docs/stage2-compiler.md.

% 1. Label numbering. peephole.cpp inst_labl/3 numbers a procedure's label
% variables in the order sort/2 gives them (utility.cpp varset/2). The
% standard order of unbound variables is implementation-defined, so Quintus
% and SWI-Prolog number some labels differently. These procedures are
% identical up to a one-to-one renaming of their own l(Procedure,N) labels.
label_renaming('$ =.. *1'/2).
label_renaming('$ =.. 1'/2).
label_renaming('$ =.._args'/3).
label_renaming('$ arg 1 *3'/3).
label_renaming('$ arg 1'/3).
label_renaming('$ call'/2).
label_renaming('$ eq'/2).
label_renaming('$ expand_goal'/6).
label_renaming('$ expand_head'/5).
label_renaming('$ format 1'/3).
label_renaming('$ functor *1 3'/3).
label_renaming('$ functor *1'/3).
label_renaming('$ functor 1 *2 *3'/3).
label_renaming('$ functor 1 *2 3'/3).
label_renaming('$ functor 1 *3'/3).
label_renaming('$ functor 1 2 *3'/3).
label_renaming('$ functor 1 2 3'/3).
label_renaming('$ functor 1 3'/3).
label_renaming('$ functor 1'/3).
label_renaming('$ ge'/2).
label_renaming('$ gt'/2).
label_renaming('$ is_1'/2).
label_renaming('$ is_legal_dynamic_head'/2).
label_renaming('$ is_legal_key'/1).
label_renaming('$ le'/2).
label_renaming('$ lt'/2).
label_renaming('$ name *2'/2).
label_renaming('$ ne'/2).
label_renaming('$ number_chars *2'/2).
label_renaming('$ setarg 1'/3).
label_renaming('$ steparg 1'/3).
label_renaming('$ write'/6).
label_renaming(current_key/2).
label_renaming(name/2).
label_renaming(number_chars/2).
label_renaming(predicate_property/2).
label_renaming(source_file/2).

% 2. Source revision. library/sources/Prolog/RCS/garbage_collect.cpp,v
% revision 1.3 (93.03.30.02.38.34, "Fixed minor format problem in
% statistics/0 (three unwanted spaces ...)") changed write('   ') to
% write(''). The shipped BAM was compiled from revision 1.2: in every copy
% of the clause it moves the atom '   ' where revision 1.3 has ''.
source_revision('$ statistics_memory'/3, '', '   ').

% 3. One shipped "% mode(...)" comment line was printed by Quintus writeq
% as B==' ('',' C==... (the quoted atom ' (' followed directly by the
% quoted comma operator), which cannot be read back. The compiled comment
% for the same procedure is written readably.
unreadable_shipped_comment('$fla_$cut_$ write_token/3_231/4_846'/1).
