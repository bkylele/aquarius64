/***********************************************************************/

/* Copyright (C) 1987 by Peter Van Roy 				*/
/* on behalf of the Regents of the University of California.	*/

/***********************************************************************/

/***********************************************************************/
/* Piped compiler: (Quintus only) */

:- option(analyze).

:- entry((intersectv(_,_,_) :- true)).
% Note: removed calls to gc(_) for Aquarius run.

main :- /* op(999,xfy,[&]), op(100,fx,[#]), */
	q,
	prompt(_,''),
	set(2,[]),
	read_expand(FirstClause),
	compileall(FirstClause), halt.
main :- halt.

query :-
	q,
	prompt(_,''),
	set(2,[]),
	read_expand(FirstClause),
	compileall(FirstClause).

:- dynamic(save_clause/1).
save_clause(none).

:- dynamic(label_number/1).
label_number(0).

runtime_entry(start) :-
	set(2,[]),
        read_expand(FirstClause),
        compileall(FirstClause).
runtime_entry(start).
 
compileall(end_of_file) :- !.
compileall(FirstCl) :-
	skip_directives(FirstCl, Cl),
        getname(Cl, NameAr),
        Clauses=[Cl|Cls],
        read_clauses(Cls, NameAr, NextCl),
	add_orpar(NameAr),
          % gc(compileproc(NameAr, Clauses, Code-[])),
          compileproc(NameAr, Clauses, Code-[]),
          write_plm(NameAr, Code),
	remove_options([orpar]),
        asserta(save_clause(NextCl)), fail.
compileall(_) :-
        retract(save_clause(NextCl)),
        compileall(NextCl), !.

read_clauses(Cls, NameAr, NextCl) :-
        read_expand(Clause),
	getname(Clause, NA),
        (NA=NameAr ->
                Cls=[Clause|Rest],
                read_clauses(Rest,NameAr,NextCl);
         Cls=[],
         NextCl=Clause), !.

skip_directives(InCl, OutCl) :-
	(InCl=(:-(Directive)) ->
		handle_directive(Directive),
		/* write('*** Options: '),access(2,O),write(O),nl, */
		read_expand(Clause),
		skip_directives(Clause, OutCl);
	 OutCl=InCl).

handle_directive(D) :- nonvar(D), D=..[DN|DA], handle_directive(DN, DA).
handle_directive(D) :- var(D), write('/*** Directive is a variable ***/'),nl.

handle_directive(clearoption, []) :- set(2, []), !.
handle_directive(clearoptions, []) :- set(2, []), !.
handle_directive(notoption, OptList) :- remove_options(OptList), !.
handle_directive(notoptions, OptList) :- remove_options(OptList), !.
handle_directive(option, OptList) :- add_options(OptList), !.
handle_directive(options, OptList) :- add_options(OptList), !.
handle_directive(help,      []) :- pipehelp, !.
handle_directive(help, [_,_|_]) :- pipehelp, !.
handle_directive(help,     [A]) :- pipehelp(A), !.
handle_directive(printoption, []) :- access(2,Opt),
	write('opt = '),write(Opt),nl, !.
handle_directive(printoptions, []) :- access(2,Opt),
	write('opt = '),write(Opt),nl, !.
handle_directive(DN, DA) :-
	write('/*** Non-existent directive '),
	D=..[DN|DA], write(D), write(' ***/'),nl.

remove_options([OptList]) :-
	full_list(OptList), !,
	sort(OptList,SortOpt),
	access(2,Options),
	diffv(Options,SortOpt,NewOptions),
	set(2,NewOptions), !.
remove_options(OptList) :-
	sort(OptList,SortOpt),
	access(2,Options),
	diffv(Options,SortOpt,NewOptions),
	set(2,NewOptions), !.

add_orpar(_) :-
	compile_options(orpar), !.
add_orpar(NameAr) :-
	compile_options(OrPar),
	get_list(orpar,OrPar,List),
	memberv(NameAr, List),
	add_options([orpar]), !.
add_orpar(_).

get_list(Name, Opt, List) :-
	Opt=..[Name,L|R],
	(R=[], full_list(L) -> List=L; List=[L|R]).

% Handle grammar rules:
read_expand(Clause) :- read(Cl), expand_term(Cl, Clause).

/***********************************************************************/

/***********************************************************************/

% Compile all procedures on a file:
% Uses procedure 'compileclause' from lower level.

% This version uses set and access, which are defined in util.garbcoll
% Set/access codes:
%	1: garbage collect
%	2: compiler options
%	3: temporary variable allocation
%	4: Prolog version

bim :- set(4, bimprolog).
c   :- set(4, cprolog).
q   :- set(4, quintusprolog).

% Compile 'FileName' and put results in 'Filename.w':
% Default: no special options.
plm(FileName) :- !, plm(FileName, []).
plm(FileName, One) :- atomic(One), \+(One=[]), !, plm(FileName, [One]).
plm(FileName, One) :- \+(list(One)), \+(One=[]), !, plm(FileName, [One]).
plm(FileName, OptionList) :-
	q, 	% Default is Quintus Prolog
	access(4, cprolog), 
	% Handle options:
	options(FileName, OptionList),
	% Read input file:
	see(FileName), read_clauses(CI), seen,
 	write('Finished reading '), write(FileName),nl,
	name(FileName, NL),
	name('.w', DOTW),
	concat(NL, DOTW, OF),
	name(OutFile, OF),
	% Compile & write output file:
	tell(OutFile),
	% Start is cputime,
	Start is 0,
	compileallprocs(CI),
	% Time is cputime-Start,
	Time is 0-Start,
	told,
	write('Total cputime is '),write(Time),nl,
	fail.
plm(FileName, OptionList) :-
	access(4, bimprolog),
	% Handle options:
	options(FileName, OptionList),
	% Read input file:
	see(FileName), read_clauses(CI), seen,
 	write('Finished reading '), write(FileName),nl,
	name(FileName, NL),
	name('.w', DOTW),
	concat(NL, DOTW, OF),
	name(OutFile, OF),
	% Compile & write output file:
	tell(OutFile),
	% cputime(Start),
	Start is 0,
	compileallprocs(CI),
	% cputime(Stop), Time is Stop-Start,
	Stop is 0, Time is Stop-Start,
	told,
	write('Total cputime is '),write(Time),nl,
	fail.
plm(FileName, OptionList) :-
	access(4, quintusprolog),
	% Handle options:
	options(FileName, OptionList),
	% Read input file:
	see(FileName), read_clauses(CI), seen,
 	write('Finished reading '), write(FileName),nl,
	name(FileName, NL),
	name('.w', DOTW),
	concat(NL, DOTW, OF),
	name(OutFile, OF),
	% Compile & write output file:
	% statistics,
	write('*** Statistics come here ***'), nl,
	tell(OutFile),
	compileallprocs(CI),
	told,
	% statistics,
	write('*** Statistics come here ***'), nl,
	fail.
% Clean up all heap space used.
plm(_, _).

% Add options to data base:
options(FileName, OptionList) :-
	set(2,[]),
	atom(FileName),full_list(OptionList), add_options(OptionList), !.
options(FileName, OptionList) :-
	write('First param is name of source file (atom)'),nl,
	write('Second param is one option or a list of options (ground terms)'),
	nl,abort, !.

compile_options(X) :- access(2,OptionList), !, member(X, OptionList).

add_options([OptList]) :-
	full_list(OptList), !,
	sort(OptList, SortOpt),
	access(2, Options),
	unionv(Options, SortOpt, NewOptions),
	set(2, NewOptions), !.
add_options(OptList) :-
	sort(OptList, SortOpt),
	access(2, Options),
	unionv(Options, SortOpt, NewOptions),
	set(2, NewOptions), !.

read_clauses(ClauseInfo) :-
	access(4, cprolog),
	c_read_clauses(ClauseInfo), !.
read_clauses(ClauseInfo) :-
	access(4, quintusprolog),
	c_read_clauses(ClauseInfo), !.
read_clauses(ClauseInfo) :-
	access(4, bimprolog),
	b_read_clauses(ClauseInfo), !.

c_read_clauses(ClauseInfo) :- !,
	read(Clause),
	(Clause=end_of_file -> ClauseInfo=[];
		getname(Clause, NameAr),
		ClauseInfo=[source(NameAr,Clause)|Rest],
		c_read_clauses(Rest)), !.

b_read_clauses(ClauseInfo) :-
        read(Clause),
        getname(Clause, NameAr),
        ClauseInfo=[source(NameAr,Clause)|Rest],
        b_read_clauses(Rest), !.
b_read_clauses([]).



getname(Clause, Name/Arity) :- !,
	(Clause=(Head:-Body); Clause=Head),
	Head=..[Name|Args],
	my_length(Args, Arity), !.

% Generate and write code for all procedures in ClauseInfo:
compileallprocs([]) :-
	alloc_option,
	list_option, !.
compileallprocs(ClauseInfo) :-
	filteroneproc(ClauseInfo, NextCI, NameAr, OneProc),
	% gc(compileproc(NameAr, OneProc, Code-[])),
	compileproc(NameAr, OneProc, Code-[]),
	write_plm(NameAr, Code),
	compileallprocs(NextCI), !.

	% Take care of old-new allocate option:
	alloc_option :-
		compile_options(a),
		\+(compile_options(s)),
		write_plm(allocate_dummy/0, [proceed]), !.
	alloc_option.

	% Procedure's end:
	list_option :- compile_options(l), !.
	list_option :- write(end), nl, nl, !.

filteroneproc([], [], _, []) :- !.
filteroneproc([source(NameAr,C)|Rest], NextCI, NameAr, [C|OneProc]) :-
	filteroneproc(Rest, NextCI, NameAr, OneProc), !.
filteroneproc([source(N,C)|Rest], [source(N,C)|NextCI], NameAr, OneProc) :-
	filteroneproc(Rest, NextCI, NameAr, OneProc), !.

/***********************************************************************/


% Compile one procedure.
% Input is a list of clauses in unaltered form.
% Output is complete code for the procedure.
% The labels remain uninstantiated.
% The special compilation for lists, constants, structures
% is not needed if:
%   1. Arity=0, no first arguments.
%   2. procedure consists of just one clause.
%   3. all first arguments are variables.
% Also recognized are the cases where all first arguments are either
% variables or one other kind.

compileproc(_/Arity, Clauses, Code-Link) :-
	compileclauses(Clauses, CompC),
	var_block(CompC, VarLbl, VCode-VLink),
	cp(Arity, CompC, VarLbl, VCode, VLink, Code, Link), !.

% Easy optimizations 
cp(Arity, _, _, VCode, VLink, VCode, VLink) :- Arity=0, !.
cp(_, CompC, _, VCode, VLink, VCode, VLink) :- my_length(CompC,1), !.
cp(_, CompC, _, VCode, VLink, VCode, VLink) :- all_var(CompC), !.

% Only variables and one other kind present:
cp(_, CompC, VarLbl, VCode, VLink, Code, Link) :-
	same_or_var(CompC, Kind), !,
	filterv(CompC, VarC),
	try_block(VarC, TryLbl, VLink-TLink),
	cp_sub(Kind, CompC, TryLbl, VarLbl, TLink, Link, CLS),
	Switch=..[switch_on_term|CLS],
	Code=[Switch|VCode].

% General case: code for list, constant, and structure
cp(_, CompC, _, VCode, VLink, Code, Link) :-
	filterlcs(CompC, ListC, ConstC, StrucC),
	try_block(ListC, ListLbl, VLink-LLink),
	cs_block(ConstC, ConstLbl, LLink-CLink, _),
	cs_block(StrucC, StrucLbl, CLink-Link, _),
	Code=[switch_on_term(ConstLbl,ListLbl,StrucLbl)|VCode].

% Part of var & one other kind optimization:
cp_sub(list, _, TryLbl, VarLbl, TLink, TLink, CLS) :- !,
	CLS=[TryLbl, VarLbl, TryLbl], !.
cp_sub(Kind, CompC, TryLbl, VarLbl, TLink, Link, CLS) :-
	\+(Kind=list), !,
	cs_block(CompC, BlkLbl, BlkCode-BlkLink, Hashed),
	cp_hash(Hashed,CSLbl,TLink,VarLbl,Link,BlkLbl,BlkCode,BlkLink),
	cp_const_struc(Kind, CLS, CSLbl, TryLbl).

	cp_hash(no_hash, VarLbl, Link,    VarLbl, Link, _, _, _).
	cp_hash(yes_hash,BlkLbl, BlkCode, _,      Link, BlkLbl, BlkCode, Link).

	cp_const_struc(constant, [CSLbl,TryLbl,TryLbl], CSLbl, TryLbl).
	cp_const_struc(structure,[TryLbl,TryLbl,CSLbl], CSLbl, TryLbl).

% Succeeds if first arguments are all variable and one other kind:
same_or_var([clause(FArg,_,_)|Rest], Kind) :-
	kind(FArg, K),
	(K=variable; K=Kind),
	same_or_var(Rest, Kind).
same_or_var([], _).

% Succeeds if first arguments are all variables:
all_var(CompC) :- same_or_var(CompC, variable).


compileclauses([C|Clauses], [clause(FArg,Lbl,[label(Lbl)|Code]-Link)|Rest]) :-
	% !! getfirstarg must come before compileclause, since
	% compileclause instantiates variables in the head to registers.
	getfirstarg(C, FArg),
	% gc(compileclause(C, Code, Link)), % garbage collect it.
	compileclause(C, Code, Link),
	compileclauses(Clauses, Rest).
compileclauses([], []).

getfirstarg(Clause, FArg) :-
	(Clause=(Head:-Body); Clause=Head),
	Head=..[Name|HArgs],
	(HArgs=[Arg1|_]; true),
	gfa(Arg1, FArg).

gfa(Arg1, FArg) :- var(Arg1), !.
gfa(Arg1, Arg1) :- atomic(Arg1), !.
gfa(Arg1, Struc/Arity) :-
	Arg1=..[Struc|Args],
	my_length(Args, Arity).

%******************************************************************************

% Generate code for the four blocks:

% First block: 
% Link the clauses together with try_elses.
% Jumped to if the calling argument is a variable.
% Correctly handles cases of 1, 2, or more clauses.

var_block([clause(_,Lbl,Code-Link)], Lbl, Code-Link).
var_block(Clauses, Lbl, Code-Link) :-
	var_block(try, Clauses, Lbl, Code-Link).

var_block(_, [clause(_,_,C-L)], Lbl, [label(Lbl),trust(else,fail)|C]-L).
var_block(Type, [clause(_,_,C-L)|Clauses], PrevLbl, 
	        [label(PrevLbl),Instr|C]-Link) :-
	Instr=..[Type,else,NextLbl],
	var_block(retry, Clauses, NextLbl, L-Link).


% Filter out clauses which could match with a list, const, or struc
% as first argument.  Note that a variable as first argument matches
% with all of them.

filterlcs([], [], [], []).
filterlcs([X|Rest], [X|ListLbls], [X|ConstLbls], [X|StrucLbls]) :-
	X=clause(FArg, _, _),
	var(FArg), !,
	filterlcs(Rest, ListLbls, ConstLbls, StrucLbls).
filterlcs([X|Rest], [X|ListLbls], ConstLbls, StrucLbls) :-
	X=clause('.'/2, _, _),
	filterlcs(Rest, ListLbls, ConstLbls, StrucLbls).
filterlcs([X|Rest], ListLbls, [X|ConstLbls], StrucLbls) :-
	X=clause(FArg, _, _),
	atomic(FArg), !,
	filterlcs(Rest, ListLbls, ConstLbls, StrucLbls).
filterlcs([X|Rest], ListLbls, ConstLbls, [X|StrucLbls]) :-
	filterlcs(Rest, ListLbls, ConstLbls, StrucLbls).

% Filter out clauses with variables as first argument:

filterv([], []).
filterv([X|Rest], [X|VarLbls]) :-
	X=clause(FArg, _, _),
	var(FArg), !,
	filterv(Rest, VarLbls).
filterv([_|Rest], VarLbls) :-
	filterv(Rest, VarLbls).


% Try block: Generate a generic try-block to try
% all clauses in the given list.
% Optimizes code if only 0 or 1 clauses are given.

try_block([], fail, Link-Link).
try_block([clause(_,Lbl,_)], Lbl, Link-Link).
try_block([clause(_,Lbl,_)|Clauses], Label, 
	   [label(Label),try(Lbl)|LCode]-Link) :- 
	try_block(Clauses, LCode-Link).

try_block([clause(_,Lbl,_)], [trust(Lbl)|Link]-Link) :- !.
try_block([clause(_,Lbl,_)|Clauses], [retry(Lbl)|LCode]-Link) :-
	try_block(Clauses, LCode-Link).


% Const and Struc block: First argument is a constant or a structure.
% This routine works for both constants and structures.
% Difference with try_block: generates hash tables if needed.
% Variable Hashed indicates if hash tables were generated.
% It is either no_hash or yes_hash.

cs_block([], fail, Link-Link, no_hash).
cs_block([clause(_,Lbl,_)], Lbl, Link-Link, no_hash).
cs_block(Clauses, Lbl, [label(Lbl)|Code]-Link, Hashed) :-
	cs_gather(Clauses, [], Gather-[], Hashed),
	set_hashed(Hashed),
	cs_link(try, Gather, Code-Link).

	% Instantiate argument:
	set_hashed(no_hash) :- !.
	set_hashed(yes_hash).

% Gather contiguous arguments which are not variables together.
% The other arguments are left separate.

cs_gather([X|Rest], Collect, Gather-Link, H) :-
	X=clause(FArg, Lbl, _),
	var(FArg), !,
	dump(Collect, Gather-G, H),
	G=[X|G2],
	cs_gather(Rest, [], G2-Link, H).
cs_gather([X|Rest], Collect, Gather-Link, H) :-
	X=clause(FArg, Lbl, _),
	member(clause(FArg,_,_), Collect), !,
	dump(Collect, Gather-G, H),
	cs_gather(Rest, [X], G-Link, H).
cs_gather([X|Rest], Collect, Gather-Link, H) :-
	cs_gather(Rest, [X|Collect], Gather-Link, H).
cs_gather([], Collect, Gather-Link, H) :-
	dump(Collect, Gather-Link, H).

% Convert a collection of clause(s) to a member of Gather:
% If Collect is longer than one, it (as list) is a member.
% Else just its element clause is member.
dump([], L-L, _).
dump([X], [X|L]-L, _) :- X=clause(_, _, _).
dump(Collect, [Collect|L]-L, yes_hash).

% Link all elements of Gather together with try, retry, trust:

cs_link(Type, [Gr], Code-Link) :-
	cs_endlink(Gr, Type, Code, Link).
cs_link(Type, [Gr|Rest], Code-Link) :-
	cs_midlink(Gr, Type, Code, L),
	cs_link(retry, Rest, L-Link).

	% Middle hash table or (re)try instruction:
	cs_midlink(clause(_,Lbl,_), Type, [Instr|L], L) :- !,
		Instr=..[Type,Lbl].
	cs_midlink(Gr, Type, [Instr|Hash], L) :-
		hash(Gr, Hash-HLink),
		Instr=..[Type,else,ElseLbl],
		HLink=[label(ElseLbl)|L].

	% Last hash table or trust instruction:
	cs_endlink(clause(_,Lbl,_), _, [trust(Lbl)|Link], Link) :- !.
	cs_endlink(Gr, Type, Code, Link) :-
		hash(Gr, Hash-Link),
		cs_addtrust(Type, Code, Hash).

	% Add a trust if necessary:
	cs_addtrust(try, Hash, Hash) :- !.
	cs_addtrust(_, [trust(else,fail)|Hash], Hash).

% Generate hash table with switch instruction:
% This routine is mainly cosmetic.
hash(Gr, Code-Link) :-
	hash_table(Gr, HashTbl-Link, 0, HashLen),
	Mask is 2*HashLen-1,
	cs_kind(Gr, Kind),
	Code=[switch(Kind,Mask,Label),label(Label)|HashTbl].

% See if Gr is a bunch of constants or structures:
% No parameter needs to be passed to cs_block for this.
cs_kind([clause(FArg,_,_)|_], Kind) :- kind(FArg, Kind).

% Construct hash table.
% Dummy code here:

% put final pair on end, pad with fail instructions
hash_table([clause(FArg,Lbl,_)], [cdrpair(FArg,Lbl)|FailList]-Link,SoFar,Len) :-
	SoFar1 is SoFar + 1,
	ceil_2(SoFar1,Len),	% hash table length must be power of 2.
	PadLen is Len - SoFar1,
	failpad(FailList,PadLen,Link).
hash_table([clause(FArg,Lbl,_)|Rest], [pair(FArg,Lbl)|Hash]-Link, SoFar, Len) :-
	SoFar1 is SoFar + 1,
	hash_table(Rest, Hash-Link, SoFar1, Len).

% General utility: Returns kind of argument, can be
% 'variable', 'list', 'constant', 'structure'.
% Argument is in form struc/arity for lists and structures.
kind(Arg, variable) :- var(Arg), !.
kind(Arg, constant) :- atomic(Arg), !.
kind('.'/2, list) :- !.
kind(_, structure).

% Pad end of hash table with pairs of fails.
failpad(Link,0,Link).
failpad([cdrpair(fail,fail)|Rest],More,Link) :-
	M1 is More - 1, failpad(Rest,M1,Link).

% Find smallest power of two larger than given value.
ceil_2(In,Out) :- ceil_2(In,Out,1).
ceil_2(In,Power,Power) :- In =< Power, !.
ceil_2(In,Out,Power) :- Power2 is Power*2, ceil_2(In,Out,Power2).

/***********************************************************************/

% Compile a Clause:

compileclause(Cl, Finalcode, Link) :- 
	and_annotate(Cl, Clause, JT),
	pretrans(Clause, Pretrans),
	Pretrans=[Head|Body], colvars(Head, HeadVars),
		permvars(Pretrans, Vars, Perms),
	unravel(Pretrans, Unravel, Perms),
	partobj(Unravel, PartObj, Perms),
		permalloc(Perms),
	valvar(PartObj, HeadVars),
			varlist(Unravel, VarList),
			lifetime(VarList, LifeList, Forward, Backward),
	varinit(Forward, Backward, PartObj, Newobj),
			tempalloc(VarList, LifeList),
	objcode(Newobj, ObjCode),
	excess(ObjCode,ObjCode2),
	envsize(ObjCode2, MaxSize),
	voidalloc(ObjCode2, VCode),
	assn_elim(VCode, ACode),
	peephole(ACode, Finalcode, JLink, MaxSize, JT), 
	add_jt(JT, JLink, Link),
	!.

% add_jt(empty) --> [].
add_jt(empty,L,L).
add_jt(jumptable(JLbl,_,JT)) --> [label(JLbl)], linkify(JT).

/***********************************************************************/

% Set utilities used in the PLM compiler.
% "v" at the end of a name means no unification done.


in(X, L) :- memberv(X, L).
notin(X, L) :- memberv(X, L), !, fail.
notin(X, L).

unionv(S1, S2, S1) :- S1==S2.
unionv([X|S1], S2, Res) :-
	memberv(X, S2), !,
	unionv(S1, S2, Res).
unionv([X|S1], S2, [X|Res]) :-
	unionv(S1, S2, Res).
unionv([], S, S).

diffv([X|S1], S2, Res) :-
	memberv(X, S2), !,
	diffv(S1, S2, Res).
diffv([X|S1], S2, [X|Res]) :-
	diffv(S1, S2, Res).
diffv([], _, []).

intersectv([X|Set1], Set2, Res) :-
	(in(X, Set1); notin(X, Set2)), !,
	intersectv(Set1, Set2, Res).
intersectv([X|Set1], Set2, [X|Res]) :-
	intersectv(Set1, Set2, Res).
intersectv([], _, []).

includev(X, S1, S1) :- in(X, S1), !.
includev(X, S1, [X|S1]).

/***********************************************************************/

% List processing utilities used in the PLM compiler.
% These are a subset of a much larger collection.

%    list(L) succeeds if and only if L is a list.
%    nonlist(S) succeeds if and only if S is not a list.
%    No unification is done.

list(Term) :- nonvar(Term), Term=[_|_].

nonlist(Term) :- list(Term), !, fail.
nonlist(_).

%    full_list(L) succeeds if and only if L is a complete list (all
%    the cdrs are also lists) or [].
%    No unification is done.

full_list(L) :- var(L), !, fail.
full_list([]) :- !.
full_list([_|L]) :- full_list(L).


%   concat(Part1, Part2, Combined) and
%   append(Part1, Part2, Combined)
%   are true when all three arguments are lists, and the members of Combined
%   are the members of Part1 followed by the members of Part2.  It may be
%   used to form Combined from a given Part1 and Part2, or to take a given
%   Combined apart.  E.g. we could define member/2 (from SetUtl.Pl) as
%	member(X, L) :- append(_, [X|_], L).

concat([], L, L).
concat([H|L1], L2, [H|Res]) :- concat(L1, L2, Res).

% append(A, B, C) :- concat(A, B, C).


%   concat(Part1, Part2, Part3, Combined)
%   concat(Part1, Part2, Part3, Part4, Combined)
%   concat(Part1, Part2, Part3, Part4, Part5, Combined)
%   are extensions of concat for three, four, and five sublists respectively.
%   Concat can also be used to decompose lists into all combinations of 
%   three, four, and five parts.

concat([], L2, L3, Res) :- concat(L2, L3, Res).
concat([H|L1], L2, L3, [H|Res]) :- concat(L1, L2, L3, Res).

concat([], L2, L3, L4, Res) :- concat(L2, L3, L4, Res).
concat([H|L1], L2, L3, L4, [H|Res]) :- concat(L1, L2, L3, L4, Res).

concat([], L2, L3, L4, L5, Res) :- concat(L2, L3, L4, L5, Res).
concat([H|L1], L2, L3, L4, L5, [H|Res]) :- concat(L1, L2, L3, L4, L5, Res).

concat([],L2,L3,L4,L5,L6,Res) :- concat(L2,L3,L4,L5,L6,Res).
concat([H|L1],L2,L3,L4,L5,L6,[H|Res]) :- concat(L1,L2,L3,L4,L5,L6,Res).

% length of a list

my_length([], 0).
my_length([_|L], N) :- my_length(L, N1), N is N1+1 .

%   last(List, Last)
%   is true when List is a list and Last is its last element.  This could
%   be defined as last(L,X) :- append(_, [X], L).

last([Last], Last) :- !.
last([_|List], Last) :- last(List, Last).


%   member(Elem, List)
%   is true if Elem is a member of List.  This can be used as a checker, as a
%   generator of elements, or as a generator of lists.

member(X, [X|_]).
member(X, [_|L]) :- member(X, L).


%   memberchk(Elem, List)
%   same as member, but used only to test membership.   This is faster and uses
%   less memory than the more general version.
%   memberv does not use unification to test for membership.

memberchk(X, [X|_]) :- !.
memberchk(X, [_|L]) :- memberchk(X, L).

memberv(X, [Y|_]) :- X==Y, !.
memberv(X, [_|L]) :- memberv(X, L).


%   reverse(List, Reversed)
%   is true when List and Reversed are lists with the same elements
%   but in opposite orders.  rev/2 is a synonym for reverse/2.

rev(List, Reversed) :- reverse(List, [], Reversed).

reverse(List, Reversed) :- reverse(List, [], Reversed).

reverse([], Reversed, Reversed).
reverse([Head|Tail], Sofar, Reversed) :-
	reverse(Tail, [Head|Sofar], Reversed).



%   flatten(List, FlatList-Link)
%   flattens a list by removing all nesting.  FlatList consists of all atoms
%   nested to any depth in List, but all on one level.

flatten([], Link-Link).
flatten([A|L], [A|F]-Link) :- 
	(atomic(A);var(A)), !, flatten(L, F-Link).
flatten([A|L], F-Link) :- 
	flatten(A, F-FL), flatten(L, FL-Link). 


%   mapcar(Structure, List1, List2) 
%   Calls the goal Structure+elem of List1+elem of List2 for each pair
%   of elements of List1 and List2.
%   generalization of the Lisp function mapcar.

mapcar(Call, List1, List2) :- !,
	Call=..[Func|Args],
	xmapcar(Func, Args, List1, List2).

xmapcar(Func, Args, [A|L1], [B|L2]) :- !,
	concat(Args, [A,B], GoalArgs),
	Goal=..[Func|GoalArgs],
	call(Goal), !,
	xmapcar(Func, Args, L1, L2).
xmapcar(_, _, [], []).

%   mapcar(Functor, List1, List2, List3)
%   same as Lisp's mapcar, except has three arguments.

mapcar(Func, [A|L1], [B|L2], [C|L3]) :- !,
	Term=..[Func, A, B, C],
	call(Term), !,
	mapcar(Func, L1, L2, L3).
mapcar(_, [], [], []).

mapcar_unionv([A|L1], [B|L2], [C|L3]) :- !,
	unionv(A,B,C), !,
	mapcar_unionv(L1, L2, L3).
mapcar_unionv([], [], []).

mapcar_listify([A|L1], [B|L2]) :- !,
	listify(A,B), !,
	mapcar_listify(L1, L2).
mapcar_listify([], []).

mapcar_expr_nolist([A|L1], [B|L2]) :- !,
	expr_nolist(A,B), !,
	mapcar_expr_nolist(L1, L2).
mapcar_expr_nolist([], []).

%   listify(Structure, ListForm)
%   converts a general structure to a Lisp-like list form.

listify(X, X) :- (atomic(X); var(X)), !.
listify(Structure, [Func|LArgs]) :-
	Structure=..[Func|Args],
	mapcar_listify(Args, LArgs).


%   linkify(List, DiffList, Link)
%   converts a list into a difference list.

% linkify([]) --> [].
linkify([],L,L).
linkify([A|L]) --> [A], linkify(L).

/***********************************************************************/

% Special utilities used by the clause compiler:

% Built-in procedures which do not destroy any
% argument registers:
% Includes arity so user can define routines with same
% name but different arity.
escape_builtin(Goal) :-
	Goal=..[Name|Args],
	my_length(Args, Arity),
	escape_builtin(Name, Arity).

escape_builtin(!, 0) :- !.
escape_builtin('->',0) :- !. 	% For correct compilation of if-then-else.
escape_builtin(true, 0) :- !.
escape_builtin(fail, 0) :- !.
escape_builtin('=', 2) :- !.
escape_builtin('$een_inferentie_stap', 0) :- !.  % For counting inferences.
escape_builtin(Name, Arity) :- user_call(Name, Arity), !, fail.
escape_builtin(Name, Arity) :- table_builtin(Name, Arity), !.
escape_builtin(Name, Arity) :- user_escape(Name, Arity), !.

% Optional predicates NOT to be considered as escape builtins:
user_call(Name, Arity) :- compile_options(NB),
	get_list(nb,NB,L),
	member(Name/Arity, L), !.

% Optional predicates to be considered as EXTRA escape builtins:
user_escape(Name, Arity) :- compile_options(B),
	get_list(b,B,L),
	member(Name/Arity, L), !.

% Note: The table_builtins not,\=,\+ are done in pretrans.
% The unify operator '=' is part & parcel of the compiler.
% However, all four must be listed here for correct compilation.

% 12/4 - added table_builtin routines to handle global variables, set and access.
% - Wayne

% Some of the table_builtins are implemented with existing instructions:
table_builtin(nl, 0).
table_builtin(repeat, 0).
table_builtin('\+', 1).
table_builtin('not', 1).
table_builtin(var, 1).
table_builtin(atom, 1).
table_builtin(list, 1).
table_builtin(write, 1).
table_builtin(writeq, 1).
table_builtin(nonvar, 1).
table_builtin(atomic, 1).
table_builtin(number, 1).
table_builtin(integer, 1).
table_builtin(nonlist, 1).
table_builtin(structure, 1).
table_builtin('<', 2).
table_builtin('>', 2).
table_builtin('==', 2).
table_builtin('\=', 2).
table_builtin('<=', 2).
table_builtin('=<', 2).
table_builtin('>=', 2).
table_builtin('\==', 2).
table_builtin('=..', 2).
table_builtin(set,2).		% for global variables
table_builtin(access,2).	% for global variables
table_builtin('is', 2).
% table_builtin('+', 3).	Because of VLSI PLM instructions
% table_builtin('-', 3).
% table_builtin('/\', 3).
% table_builtin('\/', 3).
table_builtin('is', 4).
table_builtin(functor, 3).	% Added 11/15/86.
table_builtin(arg, 3).	% Added 1/15/87.
table_builtin(name,2).
table_builtin(system,1).
table_builtin(consult,1).
table_builtin(reconsult,1).

% additional built-ins not in original list.
table_builtin('=\=',2).
table_builtin('<>',2).
table_builtin(abolish,2).
table_builtin(assert,1).
% table_builtin(call,1). Because call/1 kills temporaries.  11/16/86.
table_builtin(length,2).
table_builtin(put,1).
table_builtin(get,1).
table_builtin(get0,1).
table_builtin(read,1).
table_builtin(retract,1).
table_builtin(see,1).
table_builtin(seen,0).
table_builtin(tab,1).
table_builtin(tell,1).
table_builtin(told,0).

% Source instructions and library routines for VLSI PLM:
vlsi_instr(+, add).
vlsi_instr(-, sub).
vlsi_instr(*, mult).
vlsi_instr((/\), and).
vlsi_instr((\/), or).
vlsi_instr(add, add).
vlsi_instr(sub, sub).
vlsi_instr(mult, mult).
vlsi_instr(and, and).
vlsi_instr(or, or).
vlsi_instr(eor, eor).

% Get type and argument of an instruction:
type_arg(get(T,R,X), T, R).
type_arg(put(T,R,X), T, R).
type_arg(unify(T,R), T, R).

% Maximum:
max(A, B, A) :- A>=B, !.
max(A, B, B) :- A=<B, !.

% Collect variables in a structure.
colvars(S, Vars) :-
	S=..[_|SL],
	split_avs(SL, Vars).
split_avs([A|Args], Vars) :-
	atomic(A), !,
	split_avs(Args, Vars).
split_avs([V|Args], Vars) :-
	var(V), !,
	split_avs(Args, VL),
	includev(V, VL, Vars).
split_avs([S|Args], Vars) :-
	S=..[_|SA],
	split_avs(SA, VL1),
	split_avs(Args, VL2),
	unionv(VL1, VL2, Vars).
split_avs([], []).

% Extract all variable terms from input list
% and put them in a difference list:
getvars(V, [V|Link]-Link) :- var(V), !.
getvars(V, Link-Link) :- nonlist(V), !.
getvars([V|List], Out) :-
	var(V), !,
	Out=[V|Vars]-Link, % Changed for bug in v2.1 BIM-Prolog
	getvars(List, Vars-Link).
getvars([X|List], Vars-Link) :-
	nonvar(X), !,
	getvars(List, Vars-Link).
getvars([], Link-Link).


% Mapping utilities for G.P. traversing of
% clause code.

% 1. Map over a clause (no dependencies):
% Result has same structure as input.
% Call may be a structure with one argument.
mapclause(Call, [X|XRest], [Y|YRest]) :-
	X=(_;_), !,
	mapdis(Call, X, Y),
	mapclause(Call, XRest, YRest).
mapclause(Call, [X|XRest], [Y|YRest]) :-
	Call=..List, 
	concat(List, [X,Y], GoalList),
	G=..GoalList,
	call(G),
	mapclause(Call, XRest, YRest).
mapclause(_, [], []).

mapdis(Call, (X;XRest), (Y;YRest)) :-
	mapclause(Call, X, Y),
	mapdis(Call, XRest, YRest).
mapdis(Call, X, Y) :-
	mapclause(Call, X, Y).


% 2. Mapclause with three inputs:
mapclause(Call, [X|XRest], [Y|YRest], [Z|ZRest]) :-
	X=(_;_), !,
	mapdis(Call, X, Y, Z),
	mapclause(Call, XRest, YRest, ZRest).
mapclause(Call, [X|XRest], [Y|YRest], [Z|ZRest]) :-
	Call=..[A], 
	G=..[A,X,Y,Z],
	call(G),
	mapclause(Call, XRest, YRest, ZRest).
mapclause(_, [], [], []).

mapdis(Call, (X;XRest), (Y;YRest), (Z;ZRest)) :-
	mapclause(Call, X, Y, Z),
	mapdis(Call, XRest, YRest, ZRest).
mapdis(Call, X, Y, Z) :-
	mapclause(Call, X, Y, Z).


% Repeat loop in Prolog.
% by Warren.
% range(10,I,30) succeeds with I=10, 11, ..., 30, and then fails.
% range(L,L,L) :- !.
% range(L,I,H) :-
%    K is (H+L)//2,
%    range(L,I,K).
% range(L,I,H) :-
%    K is 1+(H+L)//2,
%    range(K,I,H).

range(L,L,H).
range(L,I,H) :- L<H, L1 is L+1, range(L1,I,H).

/***********************************************************************/

% Memory management: cleaning up of the heap.

gc(Call) :-
%	access(4, cprolog),
	c_gc(Call).
% Can use same trick on bimprolog
%gc(Call) :-
%	access(4, bimprolog),
%	call(Call).

% C-Prolog version:
c_gc(Call) :- one_call(Call), set(1,Call), fail.
c_gc(Call) :- access(1,Call).

% Definition of call to avoid 'real' call:
% Any further arguments of gc/1 must be added here:

one_call(compileproc(A,B,C)) :- compileproc(A,B,C), !.
one_call(compileclause(A,B,C)) :- compileclause(A,B,C), !.
one_call(Call) :- call(Call), !.


% Definitions of set and access:
% (Not necessary when running on the PLM)

:- dynamic('$set_access'/2).
'$set_access'(nothing,nothing).	% Needed for correct operation under Quintus.

set(N,C) :- (retract('$set_access'(N,_)); true), assert('$set_access'(N,C)), !.

access(N,C) :- '$set_access'(N,C), !.

/***********************************************************************/

% IO Package

% Arity of the compiled code never goes above 7, but the actual arity
% of the predicate is output here in order to distinguish predicates
% with arities>7.

write_plm(NameArity, List) :-
	compile_options(l), !,
	write('[procedure('), writeq(NameArity), write('),'), nl,
	write_plm_list(List),
	write('].'), nl, nl, !.
write_plm(Name/Arity, List) :-
	\+(compile_options(l)), !,
	write('procedure  '), write(Name),write('/'),write(Arity), nl, nl,
	write_plm_nice(List), nl, nl, !.

% Write the procedure code in human-readable form:
write_plm_nice([I|List]) :-
	winstr(I),
	write_plm_nice(List), !.
write_plm_nice([]).

% Write the procedure code in list-form, able to be read by read/1:
write_plm_list([I]) :-
	winstr_l(I).
write_plm_list([I|List]) :-
	winstr_l(I), comma, nl,
	write_plm_list(List).
write_plm_list([]).

winstr_l(call(EncodedName,M)) :-
	split_call_p(EncodedName, F, Name, Group, Rank), !,
	((F="+";F="*") -> write(call_p(Name,Rank,Group)); write(call(Name,M))),
	((F="*";F="#") -> comma,nl,write((wait(Group))); true).
% Clause selection with possible or-parallel annotation:
winstr_l(try(L))        :- write(try),  orpar,lpar,write(L),rpar.
winstr_l(retry(L))      :- write(retry),orpar,lpar,write(L),rpar.
winstr_l(trust(L))      :- write(trust),orpar,lpar,write(L),rpar.
winstr_l(try(else,L))   :- write(try),  orpar,lpar,write('else,'),write(L),rpar.
winstr_l(retry(else,L)) :- write(retry),orpar,lpar,write('else,'),write(L),rpar.
winstr_l(trust(else,L)) :- write(trust),orpar,lpar,write('else,'),write(L),rpar.
% Disjunctions never get parallel annotations:
winstr_l(try(disj,L))   :- write(try(else,L)).
winstr_l(retry(disj,L)) :- write(retry(else,L)).
winstr_l(trust(disj,L)) :- write(trust(else,L)).
winstr_l(I) :- writeq(I).


% Write arguments separated by commas:
wcomma([A]) :- warg(A), nl.
wcomma([A|L]) :- warg(A), comma, wcomma(L).
wcomma([]) :- nl.

% Write a label or constant label:
wlbl(L) :- var(L), compile_options(a(A)), atomic(A), !, write_label(L), und, write(A).
wlbl(L) :- var(L), !, write_label(L).
wlbl(X) :- write_label(X).

write_label(L) :- var(L), !,
	label_number(N), L = l(N),
	write('L'), write(N), N1 is N + 1,
	retract(label_number(_)), assertz(label_number(N1)).
write_label(l(N)) :- !,
	write('L'), write(N).
write_label(X) :- write(X).

% Write an argument:
warg(Lbl) :- var(Lbl), wlbl(Lbl). % var/1 needed here.
warg(l(N)) :- !, wlbl(l(N)).
warg(x(I)) :- write('X'), write(I), !.
warg(y(I)) :- write('Y'), write(I), !.
warg(N) :- number(N), write('&'), write(N), !.
warg(C) :- compile_options(q), write(''''),write(C),write(''''), !.
warg(A/B) :- write(A),write('/'),write(B), !.
warg(C) :- \+(compile_options(q)), writeq(C), !.

% Write a single instruction on a line:
winstr(X) :- atomic(X), wtabln(X).
winstr(fail/0) :- wtabln(fail).
winstr(label(L)) :- wlbl(L), wln(':').
winstr(execute(L)) :- wtab(execute), space, wlbl(L), nl.
winstr(cutd(L)) :- wtab(cutd), space, wlbl(L), nl.
winstr(pair(A,B)) :- tab1, warg(A), nl, tab1, wlbl(B), nl.
winstr(cdrpair(A,B)) :- A==fail,B==fail, wtab(fail), wtabln(tcdr), wtabln(fail).
winstr(cdrpair(A,B)) :- tab1, warg(A), wtabln(tcdr), tab1, wlbl(B), nl.
winstr(switch_on_term(A,B,C)) :-
	wtab(switch_on_term), space, wcomma([A,B,C]).
winstr(switch(Kind,Mask,Lbl)) :-
	wtab(switch_on_), write(Kind), space,
	write(Mask),comma,wlbl(Lbl),nl.
% To handle i_allocate:
winstr(i_allocate(C,BLbl,JLbl,M)) :-
	wtab(i_allocate), space,
	write(C),comma,wlbl(BLbl),comma,wlbl(JLbl),comma,wln(M).
winstr(unify(void,N)) :- wtab(unify_void), space, wln(N).
% Instructions for VLSI PLM:
% winstr(Instr) :-
% 	Instr=..[Name|Args],
% 	vlsi_instr(_, Name),
% 	wtab(Name), space,
% 	wcomma(Args).
% winstr(deref(Arg)) :-
% 	wtab(deref),space, warg(Arg), nl.
winstr(Instr) :-
	Instr=..[Name,Type|Args],
	(Name=unify; Name=get; Name=put),
	wtab(Name), und, write(Type), space,
	wcomma(Args).
% Clause selection with possible or-parallel annotation:
winstr(try(L)) :- wtab(try), orpar, space, wlbl(L), nl.
winstr(retry(L)) :- wtab(retry), orpar, space, wlbl(L), nl.
winstr(trust(L)) :- wtab(trust), orpar, space, wlbl(L), nl.
winstr(try(else,L)) :- wtab(try_me_else), orpar, space, wlbl(L), nl.
winstr(retry(else,L)) :- wtab(retry_me_else), orpar, space, wlbl(L), nl.
winstr(trust(else,L)) :- wtab(trust_me_else), orpar, space, wlbl(L), nl.
% Disjunctions never get parallel annotations:
winstr(try(disj,L)) :- wtab(try_me_else), space, wlbl(L), nl.
winstr(retry(disj,L)) :- wtab(retry_me_else), space, wlbl(L), nl.
winstr(trust(disj,L)) :- wtab(trust_me_else), space, wlbl(L), nl.
winstr(Instr) :-
	Instr=..[Name,Arg],
	(Name=get_nil; Name=put_nil; Name=get_list; Name=put_list),
	wtab(Name), space, warg(Arg), nl.
winstr(Instr) :-
	Instr=..[Name,Arg],
	wtab(Name), space, wln(Arg).
% To handle call_p:
winstr(call(EncodedName,N)) :-
	split_call_p(EncodedName, F, Name, Group, Rank), !,
	((F="+";F="*") ->
	 wtab(call_p),space,write(Name),comma,write(Rank),comma,wln(Group);
	 wtab(call),space,wname(Name),comma,wln(N)),
	((F="*";F="#") -> wtab((wait)), space, wln(Group), nl; true).
winstr(call(Name,N)) :-
	wtab(call),space,wname(Name),comma,wln(N).
winstr(Name/Arity) :-
	wtab(escape), space, wname(Name/Arity), nl.

wname(N/A) :- !, write(N), write('/'), write(A).
wname(N) :- write(N).

% Write a space, comma, or underline character:
space :- write('  ').
comma :- write(',').
und :- write('_').
lpar :- write('(').
rpar :- write(')').

% Tab before or newline after:
wtab(X) :- tab1, write(X).
wln(X) :- write(X), nl.
wtabln(X) :- tab1, write(X), nl.
tab1 :- put(9).


w(Expr) :- X is Expr, write(X).

wl([A|Rest]) :- write(A), nl, wl(Rest).
wl([]) :- nl.

orpar :-
	(compile_options(par), compile_options(orpar)
	  -> write('_p'); true).

split_call_p(EncodedName, F, Name, Group, Rank) :-
	atom(EncodedName),
	compile_options(par),
	name(EncodedName, NL),
	F=[X],
	concat(F,R,"-",G,"-",N,NL),
	member(X, "+*#"),
	name(Rank, R), integer(Rank),
	name(Group, G), integer(Group),
	name(Name, N).

/***********************************************************************/

% Annotate And-parallel groups in a clause:
% And-parallel groups must be a sequence of simple goals, not nested.

% This predicate does the following:
% 1. The Jump Table contents are returned if compile_option(par) exists.
% 2. Convert all conjunctions of the form A&B to A,B.
% 3. If the compile_option(par) exists, then the names of
%    the and-parallel goals are changed by prepending the and-group
%    number and the rank of the goal within the group to the name:
%	name  -> +group-rank-name	
%	name  -> *group-rank-name	
%	name  -> #group-rank-name
%    The last goal in a group has '*' or '#' prepended, the others have a '+'.
%    If the last goal is annotated with '#', then call_p optimization is done.
%    These changes allow write_plm to easily generate the code for
%    and-parallelism.  In particular, the wait instruction is generated
%    directly after a goal with name *g-m-n or #g-m-n.
%    This technique of 'hiding' information from an existing program
%    is a generally useful one.

% Errors:
% 1. If an and-parallel goal has main functor in {, ; & ->} then signal an
%    error.  The goal is compiled as if it does exist, though.
% 2. If an and-parallel goal is a builtin, then a warning is signaled, but
%    code is produced as if it were not a builtin.
% 3. The annotation '#' is ignored in any goal except the last one of an
%    and-parallel group.

% Notes on correct compilation:
% 1. and-parallel calls always destroy register contents.  This is automatically
%    taken care of by the name change.
% 2. i_allocate must be the first goal in a clause because it uses the heap.
%    See peephole.

% '&' should have a slightly tighter binding than ',':
:- op(999, xfy, [&]).

% '#' should have very tight binding:
:- op(100, fx, [#]).

and_annotate(Cl, NCl, JumpTable) :-
	(Cl=(H:-B) -> NCl=(H:-NB), and_annotate(B, NB, 0, G, JT, [0]);
		      NCl=Cl, G=0),
	(G=\=0, compile_options(par) -> JumpTable=jumptable(_,G,JT);
					JumpTable=empty), !.

and_annotate((A;B), (NA;NB), InGroup, OutGroup) -->
	and_annotate(A, NA, InGroup, MidGroup),
	and_annotate(B, NB, MidGroup, OutGroup).
and_annotate((G,B), (NG,NB), InGroup, OutGroup) -->
	and_annotate(G, NG, InGroup, MidGroup),
	and_annotate(B, NB, MidGroup, OutGroup).
and_annotate((G & B), (NG,NB), InGroup, OutGroup) -->
	{OutGroup is InGroup+1},
	and_group((G & B), (NG,NB), 1, OutGroup).
and_annotate((A -> B), (NA -> NB), InGroup, OutGroup) -->
	and_annotate(A, NA, InGroup, MidGroup),
	and_annotate(B, NB, MidGroup, OutGroup).
and_annotate(#(AG), NG, InGroup, OutGroup) -->
	{last_and_warn(#(AG), G)},
	and_annotate(G, NG, InGroup, OutGroup).
and_annotate(G, G, Group, Group) -->
	{\+combiner(G)}.

and_group((AG & B), (NG,NB), Rank, Group) -->
	{last_and_warn(AG, G),
	and_error(G),
	and_par_name(G, NG, Rank, Group, "+"),
	Rank1 is Rank+1},
	and_group(B, NB, Rank1, Group).
and_group(#(AAG & AB), (NG,NB), Rank, Group) -->
	{last_and_warn(#(AAG & AB), (AG & B)),
	last_and_warn(AG, G),
	and_error(G),
	and_par_name(G, NG, Rank, Group, "+"),
	Rank1 is Rank+1},
	and_group(B, NB, Rank1, Group).
and_group(#(G), NG, Rank, Group) --> [R1],
	{and_error(G),
	R1 is Rank-1,
	and_par_name(G, NG, Rank, Group, "#")}.
and_group(G, NG, Rank, Group) --> [Rank],
	{\+G=(_&_), \+G=(#_),
	and_error(G),
	and_par_name(G, NG, Rank, Group, "*")}.

last_and_warn(#(G), G) :-
	write('/*** Warning: Optimization annotation on '),
	write(G), write(' is ignored ***/'), nl.
last_and_warn(G, G) :- \+(G=(#_)).

and_error(G) :-
	combiner(G),
	write('/*** Error: And-parallel group containing '),
	write(G), write(' is nested ***/'), nl.
and_error(G) :-
	escape_builtin(G),
	write('/*** Warning: And-parallel goal '),
	write(G), write(' is a builtin ***/'), nl.
and_error(G) :-
	\+combiner(G), \+escape_builtin(G).

combiner((_,_)).
combiner((_&_)).
combiner((_;_)).
combiner((_->_)).

and_par_name(G, NG, Rank, Group, Flag) :-
	compile_options(par),
	G=..[Name|Args],
	name(Rank, RL),
	name(Group, GL),
	name(Name, NL),
	concat(Flag, RL,"-",GL,"-",NL,NNL),
	name(NewName, NNL),
	NG=..[NewName|Args].
and_par_name(G, G, _, _, _) :-
	\+compile_options(par).

/***********************************************************************/

% Pretransformations:  Recognize source forms
% and transform to forms which can be compiled.
% Also transform conjunction into list form.

pretrans((Head:-Body), [PH|PB]) :-
	% Transform head according to change of 12/20 (below).
	correct_name(Head, PH),
	pretrans(Body, PB, []), !.
pretrans(Head, [PH]) :- correct_name(Head, PH).

% Addition - 4/16
% Transform list form of consult and reconsult into explicit calls to consult
% and reconsult.

% Transform a disjunction:
disjpretrans(Disj, (PX;PB)) :- 
	disjtest(Disj, A, B),
	nonvar(A), A=(X -> Y), !,
	pretrans(X, PX, ['->'|PY]),
	pretrans(Y, PY, []),
	disjpretrans(B, PB).
disjpretrans(Disj, (PA;PB)) :- 
	disjtest(Disj, A, B), !,
	pretrans(A, PA, []),
	disjpretrans(B, PB).
disjpretrans(Last, (PX;[fail])) :-
	nonvar(Last), Last=(X->Y), !,
	pretrans(X, PX, ['->'|PY]),
	pretrans(Y, PY, []).
disjpretrans(Last, PL) :-
	pretrans(Last, PL, []).
	
disjtest(Disj, A, B) :- nonvar(Disj), Disj=(A;B).

% Bug fix - 11/29/84
% Transform goal consisting of single variable to call.
% not sure if this is really semantically correct, but goals
% of this form are not handled elsewhere and C-Prolog handles
% them this way. - Wayne
pretrans(X, [CallX|Link], Link) :- var(X), !,
	correct_name(call(X), CallX).

pretrans(call(X), PX, Link) :-
	pretrans(X, PX, Link).
pretrans(not(A), [(PA;[true])|Link], Link) :-
	pretrans(A, PA, ['->',fail]).
pretrans(\+(A),  [(PA;[true])|Link], Link) :-
	pretrans(A, PA, ['->',fail]).
% Lone (X->Y) not in a disjunction:
pretrans((X -> Y), [(PX;[fail])|Link], Link) :-
	pretrans(X, PX, ['->'|PY]),
	pretrans(Y, PY, []).
pretrans((Goal,Body), PG, Link) :-
	pretrans(Goal, PG, PB),
	pretrans(Body, PB, Link).
pretrans(Disj, [PD|Link], Link) :-
	Disj=(_;_),
	disjpretrans(Disj, PD).
% Transform is/2 into is/4 if not using option 'u'.
pretrans((V is Exp), Is4, Link) :-
	expr_nolist(Exp, NExp),
	top_expression(NExp, V, Is4, Link).
% Add dummy pred. for counting inferences if using option 'i'.
pretrans(X=Y) --> inf, [X=Y].
pretrans('\='(X,Y)) --> inf, [([X=Y,'->',fail];[true])].

% transform list form of re/consult to explicit call
pretrans(List, Consult, Link) :-
	full_list(List),
	expand_consult(List, Consult, Link).

% Transform subgoal according to change of 12/20.
pretrans(Goal, [PG|Link], Link) :- correct_name(Goal, PG).

% March 14, 1989:
% For correctly counting inferences:
inf --> {compile_options(i)}, !, ['$een_inferentie_stap'].
inf --> {\+compile_options(i)}, !.

	% Transform an expression of the form X is Expr
	% into a series of is/4 calls.
	% Recognizes unary minus and converts all binary operators.
	% Unrecognized forms are kept in is/2.

	% Bug fix Jan. 15, 1987: does 'V is W' correctly, where V & W are vars.

	% Top level call recognizes special cases of top level.
	top_expression(Expr, X, [fail|Link], Link) :- 
		nonvar(X), \+(number(X)), !.  % X is atom or struc or list.
	top_expression(Expr, X, [(X = Expr)|Link], Link) :-
		number(Expr), !.
	top_expression(Expr, X, [(XisExpr)|Link], Link) :-
		(var(Expr); atomic(Expr)), !,
		correct_name((X is Expr), XisExpr).
	top_expression(Expr, X, Code, Link) :-
		\+(compile_options(u)), !,
		expression(Expr, X, Code, Link).
	top_expression(Expr, X, [(XisExpr)|Link], Link) :-
		compile_options(u), !,
		correct_name((X is Expr), XisExpr).

	expression(IExpr, IExpr, Link, Link) :-	var(IExpr), !.
	expression(IExpr, IExpr, Link, Link) :-	number(IExpr), !.
	expression(-(E1), OExpr, Code, Link) :- !,
		correct_name('is'(OExpr,0,'-',A1), Is4),
		expression(E1, A1, Code, [Is4|Link]).
	expression(IExpr, OExpr, Code, Link) :-
		compile_options(s),
		IExpr=..[Op, E1, E2],
		vlsi_instr(Op, LibName), !,
		Pred=..[LibName, A1, A2, OExpr],
		correct_name(Pred, CorrPred),
		expression(E1, A1, Code, L1),
		expression(E2, A2, L1, [CorrPred|Link]).
	expression(IExpr, OExpr, Code, Link) :-
		IExpr=..[Op, E1, E2], !,
		expression(E1, A1, Code, L1),
		correct_name('is'(OExpr,A1,Op,A2), Is4),
		expression(E2, A2, L1, [Is4|Link]).
	expression(IExpr, OExpr, [Is2|Link], Link) :-
		correct_name((OExpr is IExpr), Is2).

	% Bug fix May 17, 1987: recognizes [expr] correctly in expressions.

	% Transform [expr] to expr recursively:
	% This makes is/2 compatible with C-Prolog:
	expr_nolist(IExpr, IExpr) :- var(IExpr), !.
	expr_nolist(IExpr, IExpr) :- number(IExpr), !.
	expr_nolist(IExpr, IExpr) :- atomic(IExpr), !.
	expr_nolist([IExpr], OExpr) :-
		expr_nolist(IExpr, OExpr), !.
	expr_nolist(IExpr, OExpr) :-
		IExpr=..[Op|IArgs],
		mapcar_expr_nolist(IArgs,OArgs),
		OExpr=..[Op|OArgs].
	
	% Expand consult shorthand into explicit calls to re/consult:
	% Ignore nonatomic items in the consult list.
	expand_consult([], Link, Link).
	expand_consult([File|List], [consult(File)|Consult], Link) :-
		(var(File);atom(File)), !,
		expand_consult(List, Consult, Link).
	expand_consult([-File|List], [reconsult(File)|Consult], Link) :-
		(var(File);atom(File)), !,
		expand_consult(List, Consult, Link).
	expand_consult([Other|List], Consult, Link) :-
		expand_consult(List, Consult, Link).

% Addition - 12/20
% If > 7 arguments to a call, force all arguments after the first six into
% a structure passed as the seventh argument.  Must be done for heads and
% subgoals in body. - Wayne
% Also embeds arity in the functor name if necessary.
correct_name(Pred, PH) :-
	functor(Pred, Functor, Arity), Arity >= 8, !,
	Pred =.. [Functor, A1, A2, A3, A4, A5, A6 | Rest],
	RestArgs =.. [dummy | Rest],
	rename_goal(Functor, Arity, NewFunctor),
	PH =.. [NewFunctor, A1, A2, A3, A4, A5, A6, RestArgs].
correct_name(Pred, NewPred) :-
	functor(Pred, Functor, Arity),
	rename_goal(Functor, Arity, NewFunctor),
	Pred=..[Functor|Args],
	NewPred=..[NewFunctor|Args].

% Embed arity into the functor name:
% Only done for nonbuiltins.
rename_goal(Functor, Arity, Functor) :-
	escape_builtin(Functor, Arity), !.
rename_goal(Functor, Arity, NewFunctor) :-
	name(Functor, FList),
	name(Arity, AList),
	concat(FList, "/", AList, NFList),
	name(NewFunctor, NFList).

% Convert an integer into a string:
% to_string(N, [D|Link], Link) :-
% 	N<10, !,
% 	D is N+"0".
% to_string(N, String, Link) :-
% 	D is (N mod 10) + "0",
% 	N1 is (N // 10),
% 	to_string(N1, String, [D|Link]).

/***********************************************************************/

% All structures are unraveled into unify goals.
% All unify goals are of the form Var1=(Var2 or Atom or Struc),
% where Var1 is temporary or permanent and
% where Struc has only variables and atoms as arguments.
% If Var1 is permanent then so is Var2.
% Preexisting unify goals are transformed into this type.
% The structure of disjunctions remains the same (i.e.
% the operator ';' remains).  Only the content is unraveled.

% Bug fix - 7/31/85:
%   Handle case where the null list is an element of a list or a structure.
%	- Wayne

unravel([Head|Body], [NewHead|Ravel], Perms) :-
	spread(Head, NewHead, Ravel-L),
	xunravel(Body, L-[], Perms), !.

xunravel([Dis|Rest], [DRavel|Ravel]-Link, Perms) :-
	Dis=(_;_),
	disunravel(Dis, DRavel, Perms),
	xunravel(Rest, Ravel-Link, Perms).
xunravel([Goal|Rest], Ravel-Link, Perms) :-
	Goal=(_=_),
	varunify(Goal, Ravel-L, Perms),
	xunravel(Rest, L-Link, Perms).
xunravel([Goal|Rest], Ravel-Link, Perms) :-
	spread(Goal, NewGoal, Ravel-L),
	L=[NewGoal|L2],
	xunravel(Rest, L2-Link, Perms).
xunravel([], Link-Link, _).

disunravel((A;B), (ARavel;BRavel), Perms) :- !,
	xunravel(A, ARavel-[], Perms),
	disunravel(B, BRavel, Perms).
disunravel(A, ARavel, Perms) :-
	xunravel(A, ARavel-[], Perms).


% Unification optimization.
% Turn the general goal 'X=Y' into a sequence
% of simpler unifications of the form
% Var1=(Var2 or Atom or Struc),
% where Var1 is a temporary or permanent variable, and
% where Struc has only atoms and variables as arguments.
varunify(X=Y, Code-Link, Perms) :-
	(xvarunify(X=Y, Code-Link, Perms); Code=[fail|Link]).

% One argument is a temporary variable:
xvarunify(A=B, [A=NewB|L]-Link, Perms) :-
	var(A), notin(A,Perms), !,
	spread(B, NewB, L-Link).
xvarunify(A=B, [B=NewA|L]-Link, Perms) :-
	var(B), notin(B,Perms), !,
	spread(A, NewA, L-Link).
% One argument is a permanent variable:
xvarunify(A=B, [A=NewB|L]-Link, Perms) :-
	in(A,Perms), !,
	spread(B, NewB, L-Link).
xvarunify(A=B, [B=NewA|L]-Link, Perms) :-
	in(B,Perms), !,
	spread(A, NewA, L-Link).
% Both arguments are nonvariables:
xvarunify(A=B, Link-Link, Perms) :-
	atomic(A), !, atomic(B), A=B.
xvarunify(A=B, Code-Link, Perms) :-
	atomic(B), !, fail.
xvarunify(A=B, Code-Link, Perms) :- % A&B are structures
	A=..[Func|ArgsA],
	B=..[Func|ArgsB],
	lvarunify(ArgsA, ArgsB, Code-Link, Perms).

lvarunify([A|ArgsA], [B|ArgsB], Code-Link, Perms) :-
	xvarunify(A=B, Code-L, Perms), !,
	lvarunify(ArgsA, ArgsB, L-Link, Perms).
lvarunify([], [], Link-Link, Perms).


% Take a (possibly nested) structure apart into
% (1) a simple structure, and (2) a series of unify goals. 
% A list is considered as a structure with variable arity.
% Its cdr field is given a separate unify goal to
% accommodate the unify_cdr instruction.
spread(Var, Var, Link-Link) :- var(Var), !.
spread(Atomic, Atomic, Link-Link) :- atomic(Atomic), !.
spread(List, SimpleList, Rest-Link) :-
	\+compile_options(w),
	list(List), !,
	argspread(CdrUnify, List, SimpleList, Ravel-Link),
	check_cdr(CdrUnify, Ravel, Rest).
spread(Struc, SimpleStruc, Rest-Link) :-
	Struc=..[Name|Args],
	argspread(_, Args, VArgs, Rest-Link),
	SimpleStruc=..[Name|VArgs].

	check_cdr(none, Ravel, Ravel) :- !.
	check_cdr(CdrUnify, Ravel, [CdrUnify|Ravel]).

argspread(none, Cdr, Cdr, Link-Link) :-
	(var(Cdr);Cdr==[]), !.
argspread(T=SimpleCdr, Cdr, T, Ravel-Link) :-
	nonlist(Cdr), !,
	spread(Cdr, SimpleCdr, Ravel-Link).
% arg is null list
argspread(CdrUnify, [S|Args], [T|VArgs], [T=[]|L]-Link) :-
	nonvar(S), S = [], !,
	argspread(CdrUnify, Args, VArgs, L-Link).
argspread(CdrUnify, [A|Args], [A|VArgs], Ravel-Link) :-
	(atomic(A); var(A)), !,
	argspread(CdrUnify, Args, VArgs, Ravel-Link).
argspread(CdrUnify, [S|Args], [T|VArgs], Ravel-Link) :-
	Ravel=[T=V|L],
	spread(S, V, L-L2),
	argspread(CdrUnify, Args, VArgs, L2-Link).

/***********************************************************************/

% Convert unraveled code into partial object code:

partobj([Head|BodyGoals], [HeadObj|BodyObj], Perms) :-
	Head=..[_|Args],
	getputblock(get, Args, HeadObj, 1),
	xpartobj(BodyGoals, Perms, BodyObj, yes), !.


xpartobj([], _, [], _).
xpartobj([Dis|Rest], Perms, Result, Flag) :-
	Dis=(_;_), !,
	% Initialize permanent variables just before first disjunction:
	initperms(Flag, Perms, Result, [DisCode|RestCode]),
	dispartobj(Dis, Perms, DisCode),
	xpartobj(Rest, Perms, RestCode, no).
xpartobj([Goal|Rest], Perms, [GoalCode|RestCode], Flag) :-
	goalpartobj(Goal, Perms, GoalCode),
	xpartobj(Rest, Perms, RestCode, Flag).

	initperms(yes, Perms, [PermInit|R], R) :- !,
		initblock(Perms, PermInit).
	initperms(_, _, R, R).

dispartobj((A;B), Perms, (ACode;BCode)) :-
	xpartobj(A, Perms, ACode, no),
	dispartobj(B, Perms, BCode).
dispartobj(A, Perms, ACode) :-
	xpartobj(A, Perms, ACode, no). 


% Convert goals into their object code:
% Recognizes !, true, unify goals, and calls with simple arguments:

% Convert '!' into cut instruction:
goalpartobj(!, _, [cut|Link]-Link).
% Cut in a disjunction is handled for objcode:
goalpartobj('->', _, cutd). % Note: not a list, so objcode is signaled.
% 'true' needs no code:
goalpartobj(true, _, Link-Link).
% translation of unify goals:
goalpartobj(V=W, Perms, [put(_,V,Temp)|Code]-Link) :-
	unify_temp(V, Perms, Temp),
	unify_2ndpart(W, Temp, Code-Link).
% Added clause for VLSI PLM:
% goalpartobj(is(Out,A,Op,B), _, Code-Link) :-
% 	compile_options(s),
% 	vlsi_instr(Op, Opcode), !,
% 	Instr=..[Opcode,x(N),x(M)],
% 	Code=[put(T1,A,x(N)),
% 	      put(T2,B,x(M)),
% 	      deref(x(N)),
% 	      deref(x(M)),
% 	      Instr,
% 	      put(constant, xF3FFFFFF, x(1)),
% 	      and(x(1),x(M)),
% 	      get(T3,Out,x(M))|Link],
% 	simple_type(A,T1),
% 	simple_type(B,T2),
% 	simple_type(Out,T3).
% translation of other goals:
goalpartobj(Goal, _, Code-Link) :-
	Goal=..[Name|Args],
	my_length(Args, Arity),
	getputblock(put, Args, Code-L, 1),
	goal_call(Name, Arity, L, Link).

	% Get the temporary variable for unify goals:
	unify_temp(V, Perms, x(8)) :- in(V, Perms), !.
	unify_temp(V, Perms, V).

	% Create the call:
	goal_call(Name, Arity, [Name/Arity|L], L) :-
		escape_builtin(Name,Arity), !.
	goal_call(Name, Arity, [call(Name,_)|L], L).

	% Get type annotation of simple argument:
	simple_type(A, constant) :- atomic(A), !.
	simple_type(V, _) :- var(V), !.

% Code for second argument of '=' predicate:
unify_2ndpart(W, Temp, [get(_,W,Temp)|Link]-Link) :-
	var(W), !.
unify_2ndpart(W, Temp, [get(constant,W,Temp)|Link]-Link) :-
	atomic(W), !.
unify_2ndpart(W, Temp, [get(structure,'.'/2,Temp)|L]-Link) :-
	\+compile_options(w),
	list(W), !,
	unifyblock(list, W, L-Link).
unify_2ndpart(W, Temp, [get(structure,Name/Arity,Temp)|L]-Link) :- !,
	W=..[Name|Args], my_length(Args, Arity),
	unifyblock(nonlist, Args, L-Link).

% Initialization of variables:
% Uses register 8 as a holder.
initblock([], Link-Link).
initblock([V|Vars], [put(_,V,x(8))|Rest]-Link) :-
	initblock(Vars, Rest-Link).

% Get or put of all head arguments:
% (If Type is get or put).
getputblock(Type, [A|Args], [X|Rest]-Link, N) :-
	X=..[Type,T,A,x(N)],
	(atomic(A) -> T=constant; true),
	N1 is N+1,
	getputblock(Type, Args, Rest-Link, N1).
getputblock(_, [], Link-Link, _).

% Block of unify instructions to unify structures or lists:
unifyblock(nonlist, [], Link-Link) :- compile_options(w).
unifyblock(nonlist, [], [unify_nil|Link]-Link) :- \+compile_options(w).
unifyblock(list, V, [unify(cdr,x(8)),get(_,V,x(8))|Link]-Link) :- var(V), !.
unifyblock(list, [], [unify_nil|Link]-Link) :- !.
unifyblock(Type, [A|Args], [unify(T,A)|Rest]-Link) :-
	(atomic(A) -> T=constant; true),
	unifyblock(Type, Args, Rest-Link).

/***********************************************************************/

% Adding initialization instructions
% in disjunctions to variables which need it.
% Result is a modified PartObj.
% Traverses code once; passes over everything without
% a passing glance except disjunctions.

% Must be used before tempalloc.

varinit(Forward, Backward, Partobj, Newobj) :-
	xvarinit(Forward, Backward, Partobj, Newobj-[]), !.

xvarinit([_], _, X, R-L) :- linkify(X, R, L), !.

% The first two clauses traverse Forward, Backward, and PartObj
% until a disjunction is found:
xvarinit([_,FIn|Forward], [_,BIn|Backward], PartObj, NewObj) :-
	'\+'(FIn=(_;_)), !, % Note: since Forward and Backward have identical
		        % structure, only one must be tested.
	xvarinit([FIn|Forward], [BIn|Backward], PartObj, NewObj), !.
xvarinit(Forward, Backward, [G|PartObj], [G|NewObj]-Link) :-
	'\+'(G=(_;_)), !,
	xvarinit(Forward, Backward, PartObj, NewObj-Link), !.

% At this stage all three arguments have disjunctions:
xvarinit([FLeft,(FA;FB),FRight|Forward],
	 [BLeft,(BA;BB),BRight|Backward], 
	 [(A;B)|PartObj], [(NA;NB)|NewObj]-Link) :- !,
	diffv(FRight, FLeft, T),
	intersectv(T, BRight, V),
	dis_varinit(V, (FA;FB), (BA;BB), (A;B), (NA;NB)),
	xvarinit([FRight|Forward], [BRight|Backward], PartObj, NewObj-Link), !.

dis_varinit(V, (FA;FB), (BA;BB), (A;B), (NA;NB)) :-
	one_choice(V, FA, BA, A, NA),
	dis_varinit(V, FB, BB, B, NB).
dis_varinit(V, FA, BA, A, NA) :-
	one_choice(V, FA, BA, A, NA).

one_choice(V, FA, BA, A, NA) :-
	xvarinit(FA, BA, A, NA-Link),
	last(FA, FLast),
	diffv(V, FLast, InitVars),
	add_init_list(InitVars, Link).

	add_init_list([], []) :- !.
	add_init_list(InitVars, [InitInstr]) :- init_list(InitVars, InitInstr).

init_list([V|Vars], [put(variable,V,V)|Rest]-Link) :-
	init_list(Vars, Rest-Link).
init_list([], Link-Link).

/***********************************************************************/

% Turn partial object code, which still contains the
% hierarchy of goals and disjunctions, into a uniform list.
% The control instructions for disjunctions are compiled and
% the labels for the cut instructions are instantiated.
objcode(PartObj, ObjCode) :-
	xobjcode(PartObj, ObjCode-[], proc, _), !.

xobjcode([], Link-Link, _, _).
xobjcode([cutd|RestCode], [cutd(CutLbl)|C]-Link, CutLbl, yes) :-
	xobjcode(RestCode, C-Link, CutLbl, _).
xobjcode([Code-L|RestCode], Code-Link, CutLbl, IsCut) :-
	xobjcode(RestCode, L-Link, CutLbl, IsCut).
xobjcode([(X;Choices)|RestCode], [try(disj,L1)|ChCode]-Link, CutLbl, IsCut) :-
	xobjcode(X, ChCode-ChLink, L1, _),
	ChLink=[execute(EndLbl),label(L1)|C3],
	xdiscode(Choices, C3-L, EndLbl),
	xobjcode(RestCode, L-Link, CutLbl, IsCut).

xdiscode((X;Choices), [retry(disj,L2)|ChCode]-Link, EndLbl) :-
	xobjcode(X, ChCode-ChLink, L2, _),
	ChLink=[execute(EndLbl),label(L2)|C3],
	xdiscode(Choices, C3-Link, EndLbl).
xdiscode(LastChoice, Code-Link, EndLbl) :-
	xobjcode(LastChoice, ChCode-ChLink, CutLbl, IsCut),
	lastchoice(IsCut,CutLbl,EndLbl,Code,ChCode,ChLink,L),
	L=[label(EndLbl)|Link].

	% Handle case of cut in last choice:
	lastchoice(IsCut,CutLbl,EndLbl,Code,ChCode,ChLink,L) :-
	    IsCut==yes, !,
	    Code=[retry(disj,CutLbl)|ChCode],
	    ChLink=[execute(EndLbl),label(CutLbl),trust(disj,fail),fail/0|L].
	lastchoice(IsCut,CutLbl,EndLbl,Code,ChCode,ChLink,L) :-
	    Code=[trust(disj,fail)|ChCode],
	    ChLink=L.

/***********************************************************************/

% Value-variable annotation:
% Assumes that initializations of variables
% that needed it have been added to the code.
% Assumes that code still contains disjunction structure.

% Pass 1: First occurrences of all variables are
%	  marked 'variable'.  All variables occurring
%	  first in a 'put' are marked unsafe.  Later,
%	  'excess' will only allow permanents to keep
%	  the unsafe annotation.
% Pass 2: Do a reverse pass.  First encounters of
%	  unsafe variables are marked 'unsafe_value',
%	  unless they are already marked 'variable'.
%	  All other encounters with variables are marked
%	  'value'.

% Must be done before temporary variable allocation and
% after calculation of permanent variables.

% Variables encountered so far are kept in the set SoFar
% in both passes.  This set is passed in parallel across
% disjunctions, and the different SoFar's are united upon
% exiting disjunctions.

% Top level:
valvar(PartObj, HeadVars) :-
	valvar1(PartObj, [], PossUnSafe, [], _), !,
	diffv(PossUnSafe, HeadVars, UnSafe),
	valvar2(PartObj, UnSafe, [], _), !.

% Pass 1:
valvar1(V, UnSafe, UnSafe, SF, SF) :- (var(V);V=[]).

valvar1([(A;B)|RestCode], InUS, OutUS, SoFar, OutSF) :-
	disvalvar1((A;B), InUS, US1, SoFar, NewSF),
	valvar1(RestCode, US1, OutUS, NewSF, OutSF).
valvar1([G-L|RestCode], InUS, OutUS, SoFar, OutSF) :-
	valvar1(G, InUS, US1, SoFar, NewSF),
	valvar1(RestCode, US1, OutUS, NewSF, OutSF).
valvar1([I|RestInstr], InUS, OutUS, SoFar, OutSF) :-
	type_arg(I, T, X), !,
	(notin(X, SoFar) , T=variable; true),
	new_us(I, X, SoFar, InUS, US1),
	unionv([X], SoFar, NewSF),
	valvar1(RestInstr, US1, OutUS, NewSF, OutSF).
valvar1([_|RestInstr], InUS, OutUS, SoFar, OutSF) :-
	valvar1(RestInstr, InUS, OutUS, SoFar, OutSF).

	new_us(I, X, SoFar, InUS, US1) :-
		I=put(_,_,_), notin(X, SoFar), !, 
		unionv([X], InUS, US1).
	new_us(I, X, SoFar, InUS, InUS).

disvalvar1((A;B), InUS, OutUS, SoFar, OutSF) :-
	valvar1(A, InUS, US1, SoFar, Out1),
	disvalvar1(B, US1, OutUS, SoFar, Out2),
	unionv(Out1, Out2, OutSF).
disvalvar1(B, InUS, OutUS, SoFar, OutSF) :-
	valvar1(B, InUS, OutUS, SoFar, OutSF).

% Pass 2:
valvar2(V, _, SF, SF) :- (var(V); V=[]).

valvar2([(A;B)|RestCode], UnSafe, SoFar, OutSF) :-
	valvar2(RestCode, UnSafe, SoFar, NewSF),
	disvalvar2((A;B), UnSafe, NewSF, OutSF).
valvar2([G-L|RestCode], UnSafe, SoFar, OutSF) :-
	valvar2(RestCode, UnSafe, SoFar, NewSF),
	valvar2(G, UnSafe, NewSF, OutSF).
valvar2([I|RestInstr], UnSafe, SoFar, OutSF) :-
	type_arg(I, T, X), !,
	valvar2(RestInstr, UnSafe, SoFar, NewSF),
	choose_annotation(X, UnSafe, NewSF, T),
	unionv([X], NewSF, OutSF).
valvar2([_|RestInstr], UnSafe, SoFar, OutSF) :-
	valvar2(RestInstr, UnSafe, SoFar, OutSF).

	choose_annotation(X, UnSafe, NewSF, T) :-
		in(X, UnSafe), notin(X, NewSF), !,
		make_unsafe_value(T).
	choose_annotation(X, UnSafe, NewSF, T) :-
		make_value(T).

disvalvar2((A;B), UnSafe, SoFar, OutSF) :-
	valvar2(A, UnSafe, SoFar, Out1),
	disvalvar2(B, UnSafe, SoFar, Out2),
	unionv(Out1, Out2, OutSF).
disvalvar2(B, UnSafe, SoFar, OutSF) :-
	valvar2(B, UnSafe, SoFar, OutSF).

% Make unsafe_value if possible
make_unsafe_value(unsafe_value) :- !.
make_unsafe_value(_) :- !.

% Make value if possible
make_value(value) :- !.
make_value(_) :- !.

/***********************************************************************/

% Find all permanent variables
permvars([Head|Body], Vars, Perms) :-
	colvars(Head, HeadVars),
	xpermvars(Body, [HeadVars,[],[]], [Vars,Half,Perms]), !.

xpermvars([], AllVars, AllVars).

% Disjunction:
xpermvars([Dis|Rest], SoFar, Out) :-
	Dis=(_;_), !,
	disxpermvars(Dis, SoFar, NewSoFar),
	xpermvars(Rest, NewSoFar, Out).

% Conjunction:
xpermvars([A|Rest], SoFar, Out) :-
	SoFar=[Vars, Half, Perms],
	colvars(A, AVars),
	intersectv(AVars, Half, P),
	unionv(Perms, P, NewPerms), % Fresh variables at end of NewPerms.
	unionv(AVars, Vars, NewVars),
	newhalf(A, Half, NewVars, NewHalf),
	NewSoFar=[NewVars, NewHalf, NewPerms],
	xpermvars(Rest, NewSoFar, Out).

	% calculate new Half permanent set:
	newhalf(A, Half, NewVars, Half) :-
		escape_builtin(A), !.
	newhalf(A, Half, NewVars, NewHalf) :-
		unionv(NewVars, Half, NewHalf).

	disxpermvars((A;B), SoFar, Out) :- !,
		xpermvars(A, SoFar, OutA),
		disxpermvars(B, SoFar, OutB),
		mapcar_unionv(OutA, OutB, Out). % Fresh vars at end of Perms.
	disxpermvars(B, SoFar, Out) :-
		xpermvars(B, SoFar, Out).

/***********************************************************************/

% Trivial permalloc
% Variables at end of list are numbered lowest.

permalloc(PermVars) :-
	permalloc(PermVars, _).

permalloc([y(I)|Vars], I) :-
	permalloc(Vars, I1),
	I is I1+1 .
permalloc([], 0).

/***********************************************************************/

% Calculate from the unraveled source code
% the varlist used for calculating lifetimes.
% All goal arguments (variables & atoms) are simply listed.
% For unify goals only the variables are listed.
% Goal arguments are delimited by one or both of arity(Arity) and fence(Name).
% This is determined as follows: 
% 	1. arity(Arity) allows tempalloc to do more optimal allocation.
%	   It comes before the arguments.
%	   It is generated for all goals, even built-ins (except unify,
%	   or goals with arity zero).
% 	2. fence(Name) is used in lifetime to kill temporaries.
%	   It comes after the arguments.
% 	   It is not generated for built-ins or the head of the clause.
%
% 11/15/84:
% Correction - last line of item 1 used to be:
%
%	   or goals with arity zero, or if all arguments are nonvariable).
%
% This is incorrect because even nonvariable arguments will use registers,
% so tempalloc will have to be made aware of them.
% Fourth line of goalsvars used to be
%	((Arity=0;getvars(Args, []-[])) -> Vars=L; 

varlist([Head|RestCode], [arity(Arity)|Vars]) :-
	Head=..[Name|Args],
	my_length(Args, Arity),
	linkify(Args, Vars, L),
	xvarlist(RestCode, L-[]), !.

xvarlist([X|RestCode], [Dis|Vars]-Link) :-
	X=(_;_),
	dislist(X, Dis),
	xvarlist(RestCode, Vars-Link).
xvarlist([Goal|RestCode], Vars-Link) :-
	goalsvars(Goal, Vars-L),
	xvarlist(RestCode, L-Link).
xvarlist([], Link-Link).

dislist((A;B), (AVars;BVars)) :-
	xvarlist(A, AVars-[]),
	dislist(B, BVars).
dislist(B, BVars) :-
	xvarlist(B, BVars-[]).

goalsvars(A=S, Vars_Link) :-
	var(S), !,
	getvars([A,S], Vars_Link).
goalsvars(A=S, Vars_Link) :-
	list(S), !,
	getvars([A|S], Vars_Link).
goalsvars(A=S, Vars_Link) :-
	atom(S), !,
	getvars([A], Vars_Link).
goalsvars(A=S, Vars_Link) :-
	S=..[_|SVars],
	getvars([A|SVars], Vars_Link).
goalsvars(Goal, Link-Link) :-
	atom(Goal), escape_builtin(Goal,0), !.
goalsvars(Goal, [fence(Name)|Link]-Link) :-
	atom(Goal), !.
% Added clause for VLSI PLM:
% goalsvars(is(Out,A,Op,B), [arity(1)|Vars]-Link) :-
% 	compile_options(s),
% 	vlsi_instr(Op,_), !,
% 	getvars([A,B,Out], Vars-Link).
goalsvars(Goal, [arity(Arity)|V]-Link) :-
	Goal=..[Name|Args],
	my_length(Args,Arity),
	escape_builtin(Name,Arity), !,
	linkify(Args, V, Link).
goalsvars(Goal, [arity(Arity)|V]-Link) :-
	Goal=..[Name|Args],
	my_length(Args,Arity),
	linkify(Args, V, [fence(Name)|Link]).

/***********************************************************************/

% Calculate lifetimes of all temporary
% variables using the varlist.
% (Permanents must be allocated beforehand)
% Uses fence(_) to forget temporaries.
% Two passes needed: Down & back up.
% Lots of verbose superfluous code used.

lifetime(VarList, LifeList, ForwList, BackList) :-
	ForwList=[[]|_],
	forward(VarList, ForwList, _),
	backward(VarList, BackList, []),
	mapclause(intersectv, ForwList, BackList, LifeList), !.


% Forward Pass:
% Watch out for data flow!
% FLast is an output, FLeft is given.
forward([X|Rest], [FLeft,FRight|FRest], FLast) :-
	var(X), !,
	unionv([X], FLeft, FRight),
	forward(Rest, [FRight|FRest], FLast).
forward([fence(_)|Rest], [_,[]|FRest], FLast) :-
	forward(Rest, [[]|FRest], FLast).
forward([Dis|Rest], [FLeft,FIn,FRight|FRest], FLast) :-
	Dis=(_;_),
	forwdis(Dis, [FLeft,FIn], FRight),
	forward(Rest, [FRight|FRest], FLast).
forward([_|Rest], [FLeft,FLeft|FRest], FLast) :-
	forward(Rest, [FLeft|FRest], FLast).
forward([], [FLast], FLast).

% Given: FLeft.
% To be calculated: AIn,BIn,FRight.
forwdis((A;B), [FLeft,(AIn;BIn)], FRight) :-
	AIn=[FLeft|_],
	forward(A, AIn, ARight),
	forwdis(B, [FLeft,BIn], BRight),
	unionv(ARight, BRight, FRight).
forwdis(B, [FLeft,BIn], FRight) :-
	BIn=[FLeft|_],
	forward(B, BIn, FRight).


% Backward Pass:
% Watch out for convoluted data flow!
% BLast is an input, others (BLeft, BRight) are outputs.
backward([X|Rest], [BLeft,BRight|BRest], BLast) :-
	var(X), !,
	backward(Rest, [BRight|BRest], BLast),
	unionv([X], BRight, BLeft).
backward([fence(_)|Rest], [[],L|BRest], BLast) :-
	backward(Rest, [L|BRest], BLast).
backward([Dis|Rest], [BLeft,BIn,BRight|BRest], BLast) :-
	Dis=(_;_),
	backward(Rest, [BRight|BRest], BLast),
	backdis(Dis, [BLeft,BIn,BRight]).
backward([_|Rest], [BLeft,BLeft|BRest], BLast) :-
	backward(Rest, [BLeft|BRest], BLast).
backward([], [BLast], BLast).

% Given: BRight.
% To be calculated: XIn,YIn,BLeft.
backdis((X;Y), [BLeft,(XIn;YIn),BRight]) :-
	XIn=[XLeft|_],
	backward(X, XIn, BRight),
	backdis(Y, [YLeft,YIn,BRight]),
	unionv(XLeft,YLeft,BLeft).
backdis(Y, [BLeft,YIn,BRight]) :-
	YIn=[BLeft|_],
	backward(Y, YIn, BRight).

/***********************************************************************/


% A new & possibly correct temporary allocation routine:

% Uses the variable list created by varlist
% and the lifetime list created by lifetime.
% Takes the overlap of registers caused by calls into account.
% The Life list does not have to contain any instantiated entries.

% Optimization - 11/16/84:
% Modified tempa so that it will identify temporaries which are not 
% arguments in the head and aren't 
% arguments of a call, by allocating them outside of the registers being
% currently used for arguments, thereby leaving them available for other
% allocation.  This allows a more efficient allocation and solves the
% 'determinate concat' optimization.

% Optimization - 12/4/84:
% Modified tempa so that if a variable first occurs between the head and the
% first clause, it will attempt to allocate into the next call's argument
% registers.  Modification done at statement (1) below.
% Similar modification can probably be done for calls after first call.

% bug fix - 3/27/86:
% cut inserted in alloc procedure so that retract will succeed only once.
% This was not a problem in 1.2, where retract only succeeded once,
% no matter how many unifiable clauses were available.
% Peter's algorithm took advantage of this bug.  
% This bug doesn't exist in 1.5.  
% In order to simulate the bug, the cut has been inserted.

% bug fix - 1/15/87:
% alloc/3 fixed.  Old version would generate a choice point for each recursive
% call, whereas correct version generates only one choice point per allocation.
% This bug sometimes led to an enormous increase in allocation time.

tempalloc([arity(HeadArity)|Vars], [_|Life]) :-
	set(3, none),
	tempa(Vars, Life, 1, HeadArity, [], head), !.


% Fail if there is a conflict:
tempa(Vars, [Live|R], N, Arity, OK, Place) :-
	conflict_interval(Place, N, Arity, Interval),
	conflict(Live, Interval, I),
	notin(I,OK),
	set(3, I),
	!, fail.

tempa([], _, _, _, _, _) :- !.

% Try to allocate to an argument:
tempa([X|Vars], [Left,Right|LifeList], N, Arity, OK, Place) :-
	var(X), in(X, Right), !,
	alloc_start_reg(Place, X, Vars, N, Arity, StartReg),
	alloc(X, Right, StartReg),
	update_params(X, N, Arity, OK, NewN, NewArity, NewOK),
	tempa(Vars, [Right|LifeList], NewN, NewArity, NewOK, Place). 
			% failure of tempa backtracks to alloc
		        % which redoes the allocation causing the conflict.
tempa([X|Vars], [_|LifeList], _, _, _, Place) :-
	nonvar(X), X=arity(Arity), !,
	tempa(Vars, LifeList, 1, Arity, [], body).
tempa([X|Vars], [Left,In,Right|LifeList], _, _, _, Place) :-
	nonvar(X), X=(_;_), In=(_;_), !,
	distempa(X, In),
	tempa(Vars, [Right|LifeList], 1, 0, [], body).
tempa([X|Vars], [_|LifeList], N, Arity, OK, Place) :-
	update_params(X, N, Arity, OK, NewN, NewArity, NewOK),
	tempa(Vars, LifeList, NewN, NewArity, NewOK, Place).

% Handle disjunctions:
distempa((A;B), (ALife;BLife)) :- !, % cut necessary for correct conflict detect
	tempa(A, ALife, 1, 0, [], body),
	distempa(B, BLife).
distempa(B, BLife) :-
	tempa(B, BLife, 1, 0, [], body).

% Calculate conflict interval.
% Depends on place in a call sequence
conflict_interval(body, 1, _, empty) :- !.
conflict_interval(body, N, _, int(1,N1)) :- !, N1 is N-1 .
conflict_interval(head, N, Arity, empty) :- N>Arity, !.
conflict_interval(head, N, Arity, int(N,Arity)) :- !.

% Update parameters of tempa.
update_params(X, N, Arity, OK, NewN, NewArity, NewOK) :-
	N=<Arity, !,
	NewN is N+1,
	NewArity=Arity,
	newok(X, N, OK, NewOK).
update_params(_, _, _, _, 1, 0, []) :- !.

	% New value of OK list
	newok(X, N, OK, [N|OK]) :-
		nonvar(X), X=x(N), !.
	newok(X, N, OK, OK) :- !.

% Calculate register to start allocation with.

% If in head, avoid using arg. reg. of next call
alloc_start_reg(head, X, Vars, N, Arity, StartReg) :-
	N>Arity, notinnextcall(X, Vars, NextArity), !,
	StartReg is NextArity+1 .
alloc_start_reg(head, _, _,    N, Arity, StartReg) :-
	N=<Arity, !,
	StartReg = N.
% Default starting value is register 1
alloc_start_reg(head, _, _,    _,     _,        1) :- !.
alloc_start_reg(body, _, _,    N,     _,        N) :- !.

% Succeeds iff there is a register conflict:
% The interval [L, L+1, ..., H] is also considered as live registers.
% It is represented as int(L,H) or as the atom `empty'.
conflict(Live, int(L,H), I) :-
	L=<H,
	range(L, I, H),
	in(x(I), Live).
conflict(Live, R, I) :-
	conflict(Live, I).

conflict([V|Live], I) :-
	nonvar(V), V=x(I),
	in(V, Live).
conflict([R|Live], I) :-
	conflict(Live, I).

% Allocate a register.
% When there is a conflict, 
% supports sophisticated backtracking to the cause.
% Don't allocate X8.

% Bug fix Jan. 15: every recursive call generated a choice point,
% whereas only one choice point per allocation mey be generated.
alloc(X, Alive, N) :- '\+'(N=8), notin(x(N),Alive), X=x(N).
alloc(X, Alive, N) :-
	access(3, none), !, % <- Bug fix: this cut is essential.
	N1 is N+1,
	alloc(X, Alive, N1).
alloc(X, Alive, N) :-
	access(3, N), set(3, none),
	N1 is N+1,
	alloc(X, Alive, N1).

% Find next call and return arity.
% Fails if no next call or if X is not an argument of it.
notinnextcall(X,Vars,NextArity) :-
	isnextcall(Vars,Call,NextArity),!,
	notin(X, Call).

isnextcall([V|RestVars],RestVars,NextArity) :-
	nonvar(V),
	V = arity(NextArity),!.
isnextcall([_|RestVars],Call,NextArity) :-
	isnextcall(RestVars,Call,NextArity).


/***********************************************************************/

% Fix code containing illegal (excess) temporary variables,
% those temporaries numbered X9 or higher.

% Excess phase contains three passes:
%	1.  Backwards pass to reallocate permanents and excess temporaries
% 	    as permanents.  As in permalloc, variables whose last use
%	    is later in the program get lower numbered locations.
%	2.  Forward pass to fix up all get and put instructions whose
%	    second operand is now a permanent.
%	3.  Forward pass to change the 'unsafe_value' annotation to a
%	    'value' annotation for all temporaries.  This finishes the
%	    work started by valvar.

excess(Objcode,Objcode4) :-
   excess(Objcode,Objcode2,_,_),
   cleanup(Objcode2,Objcode3),
   temp_value(Objcode3,Objcode4).

% Pass 1.

excess([I|Rest],[NI|NR],NewPerm,NewMap) :-
   excess(Rest,NR,NextPerm,Map),
   fix_excess(I,NI,NextPerm,NewPerm,Map,NewMap).

excess([],[],1,[]).

fix_excess(get(Ann,A,B),get(Ann,NA,NB),NextPerm,NewPerm,Map,NewMap) :-
   fix_temp(A,NA,NextPerm,NextPerm2,Map,NextMap),
   fix_temp(B,NB,NextPerm2,NewPerm,NextMap,NewMap).

fix_excess(put(Ann,A,B),put(Ann,NA,NB),NextPerm,NewPerm,Map,NewMap) :-
   fix_temp(A,NA,NextPerm,NextPerm2,Map,NextMap),
   fix_temp(B,NB,NextPerm2,NewPerm,NextMap,NewMap).

fix_excess(unify(Ann,A),unify(Ann,NA),NextPerm,NewPerm,Map,NewMap) :-
   fix_temp(A,NA,NextPerm,NewPerm,Map,NewMap).

fix_excess(I,I,NextPerm,NextPerm,Map,Map).

% allocate a new permanent in place of old permanent or excess temporary.

fix_temp(A,NA,NextPerm,NewPerm,Map,NewMap) :-
   nonvar(A), A=x(I), nonvar(I), I>8, !, 
   add_perm(A,NA,NextPerm,NewPerm,Map,NewMap).

fix_temp(A,NA,NextPerm,NewPerm,Map,NewMap) :-
   nonvar(A), A=y(_), !, 
   add_perm(A,NA,NextPerm,NewPerm,Map,NewMap).

fix_temp(A,A,NextPerm,NextPerm,Map,Map).

	add_perm(A,NA,NextPerm,NewPerm,Map,NewMap) :-
		inmap(A,Map,NA), !,
		NewMap = Map, NewPerm = NextPerm.
	add_perm(A,NA,NextPerm,NewPerm,Map,NewMap) :-
		NA = y(NextPerm),
		NewPerm is NextPerm+1,
		NewMap = [pair(A,NA)|Map].

% check whether variable has been reallocated yet, and if so, what it has been
% reallocated to.

inmap(A,[pair(A,NA)|_],NA) :- !.
inmap(A,[_|Rest],NA) :- inmap(A,Rest,NA), !.

% Pass 2.

cleanup([put(Ann,A,B),get(structure,S,C)|Rest],
	[put(Ann,A,x(8)),get(structure,S,x(8))|NRest]) :-
   nonvar(A), nonvar(B), nonvar(C), A = y(_), A = B, B = C, !,
   cleanup(Rest,NRest).

cleanup([put(Ann,A,B)|Rest],
	[put(value,B,x(8)),put(structure,A,x(8))|NRest]) :-
   nonvar(Ann), Ann = structure, nonvar(B), B = y(_), !, 
   cleanup(Rest,NRest).

cleanup([put(Ann,A,B)|Rest],
	[put(Ann,A,x(8)),get(variable,B,x(8))|NRest]) :-
   nonvar(B), B = y(_), !, 
   cleanup(Rest,NRest).

cleanup([get(Ann,A,B)|Rest],
	[put(value,B,x(8)),get(Ann,A,x(8))|NRest]) :-
   nonvar(B), B = y(_), !, 
   cleanup(Rest,NRest).

cleanup([I|Rest],[I|NRest]) :- cleanup(Rest,NRest).

cleanup([],[]).

% Pass 3.

temp_value([I|Rest], [NI|NRest]) :-
	I=..[N,unsafe_value,X|RI],
	nonvar(X), X=x(_), !,
	NI=..[N,value,X|RI],
	temp_value(Rest, NRest).
temp_value([I|Rest], [I|NRest]) :-
	temp_value(Rest, NRest).
temp_value([], []).

/***********************************************************************/

% Calculate environment sizes in all call instructions:
% Returns maximum environment size.

envsize([], 0) :- !.
envsize([call(_,EnvSize)|Code], EnvSize) :-
	envsize(Code, EnvSize), !.
envsize([I|Code], EnvSize) :-
	type_arg(I, T, R),
	nonvar(R), R=y(N1),
	envsize(Code, N2),
	max(N1, N2, EnvSize), !.
envsize([_|Code], EnvSize) :- 
	envsize(Code, EnvSize).

/***********************************************************************/

% Take care of void variables:
% 	(1) Remove gets
%	(2) Instantiate unallocated variables
%	(3) Collect unifys

% Bug fix Jan. 15, 1987: old version left some unallocated
% voids uninstantiated.  Two fixes were considered:
% source code transformation & simple use of x(8).
% For simplicity the latter was done here.

% Remove superfluous gets of voids:
voidalloc([get(_,A,_)|Code], VCode) :-
	var(A), !,
	voidalloc(Code, VCode).

% Collect unifies of voids and replace by unify_void N:
voidalloc(Code, [unify(void,N)|VCode]) :-
	collect_voids(Code, Rest, N), N>0, !,
	voidalloc(Rest, VCode).

% Instantiate puts of voids to registers:
voidalloc([X|Code], [X|VCode]) :-
	inst_void(X), !,
	voidalloc(Code, VCode).

% Default clause:
voidalloc([I|Code], [I|VCode]) :- !,
	voidalloc(Code, VCode).
voidalloc([], []).

	
	collect_voids([unify(_,Arg)|Code], Rest, N) :-
		var(Arg), !,
		collect_voids(Code, Rest, N1),
		N is N1+1 .
	collect_voids(Code, Rest, 0) :- Rest=Code.

% Bug fix Jan. 15: added this predicate.
% Instantiate variables left unallocated to x(8):

inst_void(unify(cdr,x(8))) :- !.
inst_void(put(variable,x(8),x(8))) :- !.
inst_void(put(variable,R,R)) :- !.
inst_void(get(structure,_,x(8))) :- !.
inst_void(put(structure,_,x(8))) :- !.

/***********************************************************************/

% eliminate redundant assignments
% We can remove a put_value Yj,Xi when:
%   1) it's before the first call, and
%   2) Yj was initialized by a get_variable, and
%   3) between the get_variable and the put_value, there's no get, put, or
%	unify instruction which references Xi.  (This is probably overkill,
%	but it is correct.)
% The purpose of this optimization is to fix code for clauses like:
%	a(X) :- b(X), x(X).
% which generates:
%	get_variable Y1,X1
%	put_value Y1,X1		< redundant instruction >
%	call b/1
%		-- Wayne (1/28)

assn_elim(Code, ACode) :-
	assn_elim(Code, ACode,live(no,no,no,no,no,no,no)).

assn_elim([I|Rest], [I|Rest],_) :- 
	I = call(_,_), !.
assn_elim([], [], _) :- !.
assn_elim([get(variable,Y,R)|Rest], 
	  [get(variable,Y,R)|NewRest],
	  Live) :-
	nonvar(Y), 
	Y=y(J),  
	R=x(I), nonvar(I), I\==8, !,
	make_live(Live,I,J,NewLive),
	assn_elim(Rest,NewRest,NewLive).
assn_elim([put(value,Y,R)|Rest],
	  NewRest,
	  Live) :-
	nonvar(Y), Y=y(J), R=x(I), nonvar(I), is_live(Live,I,J), !,
	assn_elim(Rest,NewRest,Live).
assn_elim([I|Rest], [I|NewRest], Live) :-
	(I=put(A,X,Y); I=get(A,X,Y); I=unify(A,X)),
	(nonvar(X), X=x(K), nonvar(K) ->
		make_dead(Live,K,NewLive);
		NewLive = Live),
	(nonvar(Y), Y=x(J), nonvar(J) ->
		make_dead(NewLive,J,NewLive2);
		NewLive2=NewLive), !,
	assn_elim(Rest,NewRest,NewLive2).
assn_elim([I|Rest], [I|NewRest], Live) :-
	assn_elim(Rest,NewRest,Live).

% Live structure has exactly seven elements.
make_live(live(A1,A2,A3,A4,A5,A6,A7),1,J,
	  live(J,A2,A3,A4,A5,A6,A7)).

make_live(live(A1,A2,A3,A4,A5,A6,A7),2,J,
	  live(A1,J,A3,A4,A5,A6,A7)).

make_live(live(A1,A2,A3,A4,A5,A6,A7),3,J,
	  live(A1,A2,J,A4,A5,A6,A7)).

make_live(live(A1,A2,A3,A4,A5,A6,A7),4,J,
	  live(A1,A2,A3,J,A5,A6,A7)).

make_live(live(A1,A2,A3,A4,A5,A6,A7),5,J,
	  live(A1,A2,A3,A4,J,A6,A7)).

make_live(live(A1,A2,A3,A4,A5,A6,A7),6,J,
	  live(A1,A2,A3,A4,A5,J,A7)).

make_live(live(A1,A2,A3,A4,A5,A6,A7),7,J,
	  live(A1,A2,A3,A4,A5,A6,J)).

make_dead(live(A1,A2,A3,A4,A5,A6,A7),1,
	  live(no,A2,A3,A4,A5,A6,A7)).

make_dead(live(A1,A2,A3,A4,A5,A6,A7),2,
	  live(A1,no,A3,A4,A5,A6,A7)).

make_dead(live(A1,A2,A3,A4,A5,A6,A7),3,
	  live(A1,A2,no,A4,A5,A6,A7)).

make_dead(live(A1,A2,A3,A4,A5,A6,A7),4,
	  live(A1,A2,A3,no,A5,A6,A7)).

make_dead(live(A1,A2,A3,A4,A5,A6,A7),5,
	  live(A1,A2,A3,A4,no,A6,A7)).

make_dead(live(A1,A2,A3,A4,A5,A6,A7),6,
	  live(A1,A2,A3,A4,A5,no,A7)).

make_dead(live(A1,A2,A3,A4,A5,A6,A7),7,
	  live(A1,A2,A3,A4,A5,A6,no)).

is_live(Live,I,J) :- arg(I,Live,J).

/***********************************************************************/

% Do peephole optimization of several kinds:
% 	     (1) many special instruction sequences.
%	     (2) code generation for some built-ins.
%	     (3) allocate & deallocate instructions.
%	     (4) last instruction (proceed or execute).
%	     (5) customization of instructions.

peephole(Code, PCode, Link, MaxSize, empty) :- 
	peephole(Code, PCode, Link, no_alloc, MaxSize, no_dummy), !.
peephole(Code, [IA|PCode], Link, MaxSize, jumptable(JLbl,G,JT)) :-
	maxlist(JT, NumProc),
	IA=i_allocate(NumProc,JLbl,JLbl,MaxSize),
	peephole(Code, PCode, Link, yes_alloc, MaxSize, no_dummy), !.

maxlist([N], N).
maxlist([N|L], M) :- maxlist(L, M1), max(N, M1, M).

% The call/1 predicate must be an escape:
peephole([call(call/1,_)|Code], PCode, Link, Alloc, M, D) :- !,
	peephole([call/1|Code], PCode, Link, Alloc, M, D).

% Insert the allocate and deallocate instructions
% and take care of the last instruction.
% Doesn't optimize last call for and-parallel goals.
peephole([call(G,0)], LastCode, Link, Alloc, M, D) :-
	\+split_call_p(G,_,_,_,_), !,
	lastcode(Alloc, LastCode, [execute(G)|Link]).
peephole([], LastCode, Link, Alloc, M, D) :- !,
	lastcode(Alloc, LastCode, [proceed|Link]).

% Insert the correct allocate instruction:
peephole([I|Code], PCode, Link, no_alloc, M, D) :-
	alloc_needed(I), !,
	alloc_instruction(M, PCode, C1),
	peephole([I|Code], C1, Link, yes_alloc, M, D).

% Insert call to dummy procedure if using old allocate instruction:
% Must be done if 'try' or call/1 occurs as first call.
% This is needed to initialize the N register.
peephole([I|Code], PCode, Link, yes_alloc, M, D) :-
	D=no_dummy,
	compile_options(a),
	\+(compile_options(s)),
	(I=..[try|_]; I=call/1), !,
	load_nregister(M, PCode, [I|C1]),
	peephole(Code, C1, Link, yes_alloc, M, yes_dummy).

% Recognize and eliminate superfluous jumps:
peephole([label(Lbl),execute(Lbl)|Code], 
	 [execute(Lbl)|PCode], Link, Alloc, M, D) :- !,
	peephole(Code, PCode, Link, Alloc, M, D).

% Remove all code after a fail/0 until reaching a
% label, retry, or trust:
% (calls to peephole and f_remove must be in this order for best working!)
peephole([fail/0|Code], [fail/0|PCode], Link, Alloc, M, D) :- !,
	peephole(Code, MCode, Link, Alloc, M, D),
	f_remove(MCode, PCode).

% Finishing touches for VLSI PLM arithmetic instructions:
% peephole(Code, PCode, Link, Alloc, M, D) :-
% 	Code=[put(T1,X,x(I)),put(T2,Y,x(J)),Instr,get(T3,Z,x(J))|C1],
% 	(var(I); var(J)),
% 	Instr=..[Opcode|_], vlsi_instr(_, Opcode),
% 	% (Z=x(J); true),
% 	(Y=x(J); true),
% 	(X=x(I); true),
% 	(I=8; true),
% 	(J=8; true), I\==J,
% 	peephole(Code, PCode, Link, Alloc, M, D).

% Optimize unify goals:
% First case: one variable is temporary or void:
peephole([put(variable,R,R),get(A,X,R)|Code], PCode, Link, Alloc, M, D) :-
	R=x(I),
	integer(I), !,
	peephole([put(A,X,R)|Code], PCode, Link, Alloc, M, D).
% Second case: both variables are permanent:
% What if X==Y???
peephole([put(A,X,x(8)),get(B,Y,x(8))|Code], PCode, Link, Alloc, M, D) :-
	X\==Y, X=y(N1), Y=y(N2), !,
	update_unsafe(A, B, NewA, NewB),
	PCode=[put(NewA,X,x(8)),get(NewB,Y,x(8))|MCode],
	peephole(Code, MCode, Link, Alloc, M, D).

% Optimize unify_cdr:
peephole([unify(cdr,x(8)),get(variable,X,x(8))|Code], PCode, Link, Alloc, M, D) :- !,
	peephole([unify(cdr,X)|Code], PCode, Link, Alloc, M, D).
peephole([unify(cdr,x(8)),get(unsafe_value,X,x(8))|Code],
	 [unify(cdr,x(8)),get(value,X,x(8))|PCode], Link, Alloc, M, D) :- !,
	peephole(Code, PCode, Link, Alloc, M, D).

% Remove superfluous initializations of permanent variables:
peephole([put(value,y(_),x(8)),I|Code], PCode, Link, Alloc, M, D) :-
	I=..[Name|_], Name\==get, !,
	peephole([I|Code], PCode, Link, Alloc, M, D).

% Remove no-op register transfers:
peephole([I|Code], PCode, Link, Alloc, M, D) :-
	(I=get(variable,R,R); I=put(value,R,R); I=get(value,R,R)),
	R=x(_), !,
	peephole(Code, PCode, Link, Alloc, M, D).

% Remove remaining unsafe_values
peephole([get(unsafe_value,A,B)|Code], [get(value,A,B)|PCode], Link, Alloc, M, D) :- !,
	peephole(Code, PCode, Link, Alloc, M, D).

% Post-transformation: 
% Generates code for some built-ins in terms of 
% existing instructions.
peephole([Name/Arity|Code], PCode, Link, Alloc, M, D) :-
	post_trans(Name, Arity, TCode, Code), !,
	peephole(TCode, PCode, Link, Alloc, M, D).

% Customization of instructions:
peephole([I|Code], [CI|PCode], Link, Alloc, M, D) :-
	customize(I, CI), !,
	peephole(Code, PCode, Link, Alloc, M, D).

% Default:
peephole([I|Code], [I|PCode], Link, Alloc, M, D) :-
	peephole(Code, PCode, Link, Alloc, M, D).

% Update unsafe_value annotations of put-get sequence:
update_unsafe(A, unsafe_value, A, value) :- !.
update_unsafe(unsafe_value, B, value, B) :- !.
update_unsafe(A, B, A, B) :- !.

% Remove code until encountering a
% label, retry, or trust:
f_remove(V, V) :- var(V).
f_remove([Instr|Code], [Instr|Code]) :-
	Instr=..[N|_],
	(N=label; N=retry; N=trust), !.
f_remove([_|Code], RCode) :-
	f_remove(Code, RCode).

% Table of builtins with code:
post_trans('$een_inferentie_stap', 0) --> ii.  % Created in pretrans.
post_trans(var, 1) --> ii, [switch_on_term(fail,fail,fail)].
post_trans(nonvar, 1) --> ii, [switch_on_term(Lbl,Lbl,Lbl),fail/0,label(Lbl)].
post_trans(atomic, 1) --> ii, [switch_on_term(Lbl,fail,fail),fail/0,label(Lbl)].
post_trans(nonatomic, 1) --> ii, [switch_on_term(fail,Lbl,Lbl),label(Lbl)].
post_trans(list, 1) --> ii, [switch_on_term(fail,Lbl,fail),fail/0,label(Lbl)].
post_trans(nonlist, 1) --> ii, [switch_on_term(Lbl,fail,Lbl),label(Lbl)].
post_trans(structure,1)--> ii,[switch_on_term(fail,fail,Lbl),fail/0,label(Lbl)].
post_trans(composite,1)--> ii,[switch_on_term(fail,Lbl,Lbl),fail/0,label(Lbl)].
post_trans(simple, 1) --> ii, [switch_on_term(Lbl,fail,fail),label(Lbl)].
post_trans(repeat, 0) --> [try(Lbl),label(Lbl)], ii.

% March 13, 1989:
% Modifications to correctly count inferences.   See small changes
% in pretrans and util.special and peephole.
% Insert inference pseudo-instruction if option is valid:
ii --> {compile_options(i)}, !, [inference].
ii --> {\+compile_options(i)}, !.

% Customize one instruction:
customize(get(structure,'.'/2,B), get_list(B)).
customize(put(structure,'.'/2,B), put_list(B)).
customize(put(constant,[],A), put_nil(A)).
customize(get(constant,[],A), get_nil(A)).

% Succeeds if an allocate instruction is needed
% before instruction I:
alloc_needed(I) :-
	I=..[Name|_],
	(Name=call;Name=try;Name=cut).
alloc_needed(I) :-
	(I=get(_,V,_);I=put(_,V,_);I=unify(_,V)),
	nonvar(V), V=y(_).

% Deallocate at last code:
lastcode(yes_alloc, [deallocate|L], L).
lastcode(no_alloc,  L, L).

% The allocate instruction:
alloc_instruction(M, [allocate,loadn(M)|Link], Link) :-
	compile_options(s), !.
alloc_instruction(M, [allocate|Link], Link) :-
	compile_options(a), !.
alloc_instruction(M, [allocate(M)|Link], Link).

% Loading the N register:
load_nregister(M, [call(allocate_dummy/0,M)|Link], Link).

/***********************************************************************/

% Help information.
% Invoked by the command plmhelp or plmhelp(option).

plmhelp :-
	nl,
	write('The compiler is called as plm(filename) or plm(filename,optionlist).'),nl,
	write('The options in optionlist must be a subset of:'),nl,
	put(9),help_optionlist(OptList),
	write(OptList), nl,
	write('Call plmhelp(an_option) for further information on an option.'),nl.

pipehelp :-
	nl,
	write('The possible compiler options are:'),nl,
	put(9),help_optionlist(OptList),
	write(OptList), nl,
	write('Enter the directive :-help(an_option). for further information on an option.'),nl.

pipehelp(A) :- plmhelp(A).

plmhelp(Option) :-
	nl,
	nonvar(Option),
	help_info(Option, String), 
	put(9),write(String), nl,
	fail.
plmhelp(Option) :-
	help_optionlist(OptList),
	(\+(help_member(Option,OptList)); var(Option)),
	put(9),write('The option '''),write(Option),write(''' is unknown.'),nl,
	put(9),write('The known options are in the set '),nl,
	put(9),put(9),write(OptList), write('.'),nl.
plmhelp(_).

help_optionlist([a,l,s,u,q,w,par,orpar,a(_),b(_),nb(_),orpar(_)]).

help_info(a, 'Compile an allocate instruction without arguments.').
help_info(a, 'The default is to use a single-argument allocate with the').
help_info(a, 'environment size as argument.').
help_info(l, 'Write the output in Prolog-readable list form.').
help_info(l, 'The default is to write the output in human-readable form.').
help_info(u, 'Do not expand calls of is/2 into calls of is/4.').
help_info(u, 'The default is to expand is/2 into is/4 whenever it is possible.').
help_info(u, 'Option u overrides option s.').
help_info(q, 'When output is in human-readable form, quote all atoms.').
help_info(q, 'The default is to quote only those atoms that need it.').
help_info(q, 'Option q has no effect when option l (Prolog-readable form) is used.').
help_info(a(X), 'The parameter of a(_) (which must be atomic) is appended to all').
help_info(a(X), 'labels in the human-readable code.  The default is to append nothing.').
help_info(s, 'Compile the operators +, -, \/, /\ in an expression as builtins,').
help_info(s, 'and all the others with is/4.  The default is to compile all').
help_info(s, 'operators with is/4.').
help_info(s, 'Option s has no effect when option u (unexpanded expression) is used.').
help_info(b(_), 'The argument is a list L.  Consider all predicates name/arity').
help_info(b(_), 'in the list L as built-ins.  The default uses an internal table.').
help_info(nb(_), 'The argument is a list L.  Consider all predicates name/arity').
help_info(nb(_), 'in the list L as non-built-ins.  The default uses an internal table.').
help_info(par, 'Enable the generation of AND- and OR-parallel code.  The default').
help_info(par, 'is to generate sequential code.').
help_info(orpar(_), 'The argument is a list L.  Consider all predicates name/arity').
help_info(orpar(_), 'in the list L as candidates for OR-parallel code.  The default').
help_info(orpar(_), 'is to generate sequential code.').
help_info(orpar, 'Consider the next predicate as a candidate for OR-parallel code.').
help_info(w, 'Compile lists and structures in the same way as the original WAM.').
help_info(w, 'Lists are unified as car-cdr pairs, with no unify_cdr instructions.').
help_info(w, 'Structures are not terminated with unify_nil.').
help_info(w, 'Instruction size is increased, but no cdr-bit is necessary.').

help_member(X, [X|_]).
help_member(X, [_|L]) :- help_member(X, L).
