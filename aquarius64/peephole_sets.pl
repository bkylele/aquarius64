% Dead-code peephole pass of the hosted 1.0 compiler with set lookups.
% Equivalent replacement for compiler/sources/Prolog/peephole.cpp
% peep_dead/3,4, gather_closure/2,3, gather_end_closure/4, gather_labels/3,
% next_code/4 and to_next_label/4 (Copyright (C) 1989-92 Peter Van Roy).
% The original tests label membership with member/2 on growing lists, which
% is quadratic in procedure size (test_lg_006 without analysis: hours). These
% predicates run after inst_labl/3 has bound every variable of the code, so
% the code is ground and membership tests are exact; the same labels are
% gathered (the set is sorted, as in the original) and the same code is
% removed. Loaded into module user by aquarius64/compiler.pl in place of the
% original clauses.
:- use_module(library(assoc)).

peep_dead(Changed, Code, DCode) :-
	gather_closure(Code, Lbls),
	aq_label_set(Lbls, Set),
	peep_dead(Code, Changed, Set, DCode).
peep_dead([], _, _, []).
peep_dead([Instr|Code], Chg, Lbls, [Instr|DCode]) :- distant_branch(Instr), !,
	to_next_label(Code, Chg, Lbls, MCode),
	peep_dead(MCode, Chg, Lbls, DCode).
peep_dead([Instr|Code], Chg, Lbls, [Instr|DCode]) :-
	peep_dead(Code, Chg, Lbls, DCode).

gather_closure(Code, Lbls) :- gather_closure(Code, [], Lbls).
gather_closure(Code, InL, OutL) :-
	aq_label_set(InL, InSet),
	gather_labels(Code, InL-InSet, MidL-_),
	sort(MidL, SetL),
	gather_end_closure(Code, InL, SetL, OutL).
gather_end_closure(_Code, InL, MidL, OutL) :- InL=MidL, !, OutL=MidL.
gather_end_closure(Code, _InL, MidL, OutL) :- gather_closure(Code, MidL, OutL).

% Labels are carried as List-Assoc: the list as in the original, the assoc
% for membership.
gather_labels([], L, L).
gather_labels([Instr|Code], InL-InSet, OutL) :- branch(Instr, New, []), !,
	append(New, InL, MidL), aq_add_labels(New, InSet, MidSet),
	next_code(Instr, Code, NCode, MidSet),
	gather_labels(NCode, MidL-MidSet, OutL).
gather_labels([_|Code], InL, OutL) :-
	gather_labels(Code, InL, OutL).
next_code(Instr, Code, NCode, LblSF) :- distant_branch(Instr), !,
	to_next_label(Code, _, LblSF, NCode).
next_code(_, Code, Code, _).
to_next_label([], _, _, []).
to_next_label([Instr|Code], Chg, LblSF, DCode) :-
	(Instr=label(L), get_assoc(L, LblSF, _)
	-> DCode=[Instr|Code]
	;  Chg=yes, to_next_label(Code, _, LblSF, DCode)
	).

aq_label_set(Labels, Set) :- empty_assoc(E), aq_add_labels(Labels, E, Set).
aq_add_labels([], S, S).
aq_add_labels([L|Ls], S0, S) :- put_assoc(L, S0, x, S1), aq_add_labels(Ls, S1, S).
