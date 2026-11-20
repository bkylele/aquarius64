/*
 * compiler/sources/Prolog/inline.cpp is part of Aquarius Prolog.
 *
 * Copyright (C) 1992 Peter Van Roy, Tom Getzinger.  All rights reserved.
 */

#include "config.h"
#include "compile_options.h"

#if INLINE != 0

%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%
% Copyright (C) 1992 Peter Van Roy.  All rights reserved.

% Replace in-line those predicates whose definition is a single clause
% containing no cuts or dummy predicates.  This module must come after
% transform_cut, and should come before analyze for best results.

% Replacement is done if (1) the inline predicate's definition consists
% of at most 2 calls, and (2) the caller does only tests
% before the inline predicate is called.
% For some reason, this did not work well, so inlining is disabled by default.

inline_strees(Ss, Rs) :-
	compile_option(inline), !,
	gather_single(Ss, SA),
	inline_replace_strees(Ss, Rs, SA).
inline_strees(Ss, Ss) :-
	\+compile_option(inline), !.

% *** Magic number:
% Gather into an array the non-builtin predicates defined by
% a single clause containing no cuts or dummy predicates.
% (Due to transform_cut, if the DList is empty then there are no cuts.)
gather_single([], SA) :- seal(SA).
gather_single([stree(NA,(H:-(C;fail)),_,_,[],_,_)|Ss], SA) :-
	length_test_user(C, NT, NU),
	% NT=<2, NU=<2,
	N is NT+NU, N=<2,
	\+builtin(H), !,
	get(SA, NA, X),
	enter_def(X, info((H:-C),NT,NU), NA),
	gather_single(Ss, SA).
gather_single([_|Ss], SA) :- gather_single(Ss, SA).

% Replace inline the one-clause predicates in the program:
% (Could do closure as long as an inline predicate contains another,
% but for conciseness will only do a single step now.)
inline_replace_strees([], [], _).
inline_replace_strees([stree(NA,(H:-D),M,OH,DL,SD,AR)|Ss],
		      [stree(NA,(H:-RD),M,OH,RDL,SD,AR)|RSs], SA) :-
	inline_replace_disj(D, RD, SA),
	inline_replace_strees(DL, RDL, SA),
	inline_replace_strees(Ss, RSs, SA).

inline_replace_disj(fail, fail, _).
inline_replace_disj((C;D), (FC;RD), SA) :-
	inline_replace_conj(C, RC, SA),
	flat_conj(RC, FC),
	inline_replace_disj(D, RD, SA).

% Only replace in a conjunction if it has only tests before:
inline_replace_conj(true, true, _).
inline_replace_conj((G,C), (G,RC), SA) :-
	test(G), !,
	inline_replace_conj(C, RC, SA).
inline_replace_conj((G,C), (RG,RC), SA) :-
	functor(G, N, A),
	fget(SA, N/A, info(Def,_NT,NU)), !,
	copy_term(Def, (G:-RG)), % 24.9
	(NU=:=0
	-> inline_replace_conj(C, RC, SA)
	 ; C=RC
	).
inline_replace_conj((G,C), (G,C), _SA).
	% inline_replace_conj(C, RC, SA).

%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%

#endif
