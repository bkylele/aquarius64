/*
 * library/sources/Prolog/init.cpp is part of Aquarius Prolog.
 *
 * Copyright (C) 1992 Ralph Clarke Haygood.
 */

#include "config.h"

% standard streams

:- init_directive('$ see_user'/0).
:- init_directive('$ tell_user'/0).
:- init_directive('$ open_standard_stream'/1).

:- '$ see_user',
   '$ tell_user',
   '$ open_standard_stream'(user_error).



% standard operators

:- init_directive(op/3).

:- op(1200, xfx, [(:-),-->]),
   op(1200, fx, [(:-),(?-)]),
   op(1150, fx, [(dynamic),(meta_predicate),(mode),(multifile),(public)]),
   op(1100, xfy, ;),
   op(1050, xfy, ->),
   op(1000, xfy, ','),
   op(900, fy, [\+,nospy,spy]),
   op(700, xfx, [=,is,=..,==,\==,@<,@>,@=<,@>=,=:=,=\=,<,>,=<,>=]),
   op(600, xfy, :),
   op(500, yfx, [+,-,\/,/\]),
   op(500, fx, [+,-]),
   op(400, yfx, [*,/,//,<<,>>]),
   op(300, xfx, mod),
   op(200, xfy, ^).



% '$ source_file'/[1,2]

:- init_directive('$ declare_dynamic_1'/1).

:- '$ declare_dynamic_1'('$ source_file'(_)),
   '$ declare_dynamic_1'('$ source_file'(_,_)).
