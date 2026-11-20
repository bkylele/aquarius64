:- option(analyze).
:- option(float).

% VLSI-BAM Diagnostic Generator

% *** Diagnostic generator for Register Forwarding on Bam ***

% Written by Peter Van Roy.

% *** Paradigm for all combinations:
%    [generate src]
%    ["random" instr]		<- optional instruction in between
%    [use src into dst]
%    [accum dst into one of a set of registers]

% Generates are split into {load, arith}
% Usage is split into {load, arith, store, cmp, branch}
% Types of words are one of [i,a,b,w,w2,j,m]

% For each pair of generate instructions & usage instructions:
%   For each type of word:
%     generate a cross product:
%     (All instructions that create it) X (All instructions that need it).

% *** Notes:
% 1. Assumes align(2) is supported.
% 2. Tests las (load-and-set).
% 3. Assumes that arithmetic is 32-bit non-trapping.
% 4. Assumes that code is in segment 60 (tag 15), and variables in seg. 4.
% 5. Instruction sequences are generated using a failure driven loop.
% 6. Trapped versions of instructions do not change the opcode, and so do
%    not have to be checked explicitly.
% 7. The random seed is initialized again for each diagnostic, this ensures
%    an identical diagnostic whenever the program is re-executed.

% *** Register use:
% r10-r19 = accumulate results in these registers.
% r30-r31 = accumulate delay slot calculations in these registers.
% src = register containing value to be forwarded.
% dst = register containing result of using forwarded value.
% base = register containing address of scratch block in memory.
% intbase, addrbase, wordbase, jmprbase = registers pointing to blocks
%      containing data of a particular form.
% pbase, pintbase, paddrbase, pwordbase, pjmprbase = registers pointing to
%      blocks of pointers to the blocks mentioned above.
% i1 = positive random integer.
% i2 = negative random integer.
% i3 = a random integer.
% rv = register containing unbound variable.
% t1 = temporary, scratch register.
% zero = register containing zero.

% Generate all diagnostic files:
main :-
	telling(DefaultOutput),
	range(0, Num, 9),
	agdi(Num, DefaultOutput),
	fail.
main.

agdiset(Set) :-
	telling(DefaultOutput),
	member(Num, Set),
	agdi(Num, DefaultOutput),
	fail.
agdiset(_).

% Generate file Test of types P (for generation) and Q (for usage):
agdi(Num, _) :-
	% *** Miscellaneous bookkeeping:
	Pn is (Num // 5),
	member_count(P, [load,arith], Pn),
	Qn is (Num mod 5),
	member_count(Q, [load,arith,store,cmp,branch], Qn),
	test_name(Num, Test, File),
	w('Generating '),w(File),w(': '),w(P),w(', '),n(Q),
	r_init,
	tell(File),
	% *** Generate header and initialization:
	header(Test, P, Q),
	start(S, []),
	write_output(S),
	% *** Generate all test sequences:
	% type:
	member(X, [i,a,b,w,w2,j,m]),
	% tf set or not:
	(Y=X; Y=t(X)),
	seq(P, Q, Y, L, []),
	wo(L),
	fail.
agdi(_, DefaultOutput) :-
	% *** Generate data blocks:
	end(E, []), write_output(E),
	told,
	tell(DefaultOutput).

% Generate one test sequence:
% The instruction sequences obtained are ordered as: gen - [instr] - use - acc.
% For best backtracking behavior the control is ordered differently from the
% data:
%   1. gen after use: different src values for successive sequences.
%   2. acc after gen: accumulation is done on successive registers.
%   3. instr after gen: a different dummy instruction on successive sequences.
seq(P, Q, X, A, E) :-
	use(Q, X, Y, B, C), gen(P, X, A, B), acc(Y, C, D),
	garb(D, E).
seq(P, Q, X, A, F) :-
	use(Q, X, Y, C, D), gen(P, X, A, B), acc(Y, D, E), instr(B, C),
	garb(E, F).

% Mash src register after each test:
% (Note: garb register is modified in instr)
garb --> [add(src,garb,src)].

%-------------------------------------------------------------------------------

% gen(D, X) generates all instructions that load src register with a value.
% The type of the value depends on the value of X:
%    (i)  random integer,
%    (m)  random integer (with initialization of tf & pq for mpy/div),
%    (a)  random (even) address to unbound variable.
%    (b)  random (even) address to scratch area.
%    (j)  random pointer to a return instruction (for jmpr).
%    (w)  random full word (including random tag),
%    (w2) random full word in register src2 (instead of src).
%    (t(X)) same as X, and tf is set.

% There are three constant blocks given by
% B in {intbase, addrbase, wordbase}.
% The blocks contain integers, valid addresses, random words.

gen(D, t(X)) --> [cmp(eq,i1,i1)], gen(D, X).

% All instructions that result in an integer in src:
gen(D, i) --> generate(D, load(intbase,src)).
gen(D, i) --> generate(D, int(src)).

	% same & tf is set & pq is initialized:
	% (so usage of mpys & divs sees consistent state)
	gen(D, m) --> [wr(i1,pq),cmp(eq,i1,i1)], gen(D, i). 

% All instructions that result in a valid address in src:
% (All addresses are even and point to an unbound variable)
gen(D, a) --> generate(D, load(paddrbase,src)).
gen(D, a) --> generate(D, addr(addrbase,src)).

% All instructions that result in a valid address in src:
% (All addresses are even and in scratch area).
gen(D, b) --> generate(D, load(pbase,src)).
gen(D, b) --> generate(D, addr(base,src)).

% All instructions that result in a valid address into jmprblock:
% (They're allowed to point to a nop.)
gen(D, j) --> generate(D, load(pjmprbase,src)).
gen(D, j) --> generate(D, addr(jmprbase,src)).

% All instructions that result in a word (any word) in src: 
gen(D, w) --> generate(D, load(wordbase,src)).
gen(D, w) --> generate(D, addr(addrbase,src)).
gen(D, w) --> generate(D, int(src)).

% All instructions that result in a word (any word) in src2: 
% (This is needed for checking the stdc & pushdc instructions.)
gen(D, w2) --> generate(D, load(wordbase,src2)).
gen(D, w2) --> generate(D, addr(addrbase,src2)).
gen(D, w2) --> generate(D, int(src2)).

% Load generate:
generate(load, load(R,S)) --> [ld(R+Off,S)], r_off(Off).
generate(load, load(R,S)) --> [ldl(R+Off,S)], r_off(Off).
generate(load, load(R,S)) --> [ldd(R+E,t1/S)], r_even(E).
generate(load, load(R,S)) --> [ldd(R+E,S/t1)], r_even(E).
generate(load, load(R,S)) --> [ldx(R+zero,S)].
generate(load, load(wordbase,S)) --> [ldi(T^Int,S)], r_17(Int), r_tag(T).
generate(load, load(R,S)) --> preg_block(R, B), [ldi(B,S)].
generate(load, load(R,S)) --> [addi(R,Off,t1),pop(t1,S)], r_off(O),
	{Off is O+1}.
% Dref with one link:
generate(load, load(pbase,S)) --> [lea(1^base,S),st(S,S),dref(S)].
generate(load, load(paddrbase,S)) --> [lea(1^addrbase,S),dref(S)].
generate(load, load(B,S)) -->
	{(B=intbase; B=wordbase)},
	[sti(Sgn^Int,base),lea(1^base,S),dref(S)], r_sign(Sgn), r_17(Int).
% Dref with no link:
generate(load, load(B,S)) -->
	{(B=intbase; B=wordbase)},
	[ldi(Sgn^Int,S),dref(S)], r_sign(Sgn), r_17(Int).
generate(load, load(R,S)) -->
	[ld(R+Off,t1),wr(t1,s1),nop,nop,rd(s1,S)],
	r_off(Off).
% generate(load, load(R,S)) --> [ld(R+Off,t1),st(t1,base+Off),las(base+Off,S)],
%	r_off(Off).

% Load-effective-address generate:
generate(load, addr(R,S)) --> [lea(tvar^(R+E),S)], r_even(E).

% Integers:
generate(load, int(S)) --> [ldi(Int,S)], r_17(Int).
generate(load, int(S)) --> [lea(Sgn^(zero+Int),S)], r_sign(Sgn), r_11(Int).

% Arithmetic generates:
% (Non-trapping 32-bit arithmetic is used here.)
generate(arith, int(S)) --> [addi(i1,Int,S)], r_12(Int).
generate(arith, int(S)) --> [add(i1,i2,S)].
generate(arith, int(S)) --> [sub(i1,i2,S)].
generate(arith, int(S)) --> [andi(i1,Int,S)], r_12(Int).
generate(arith, int(S)) --> [and(i1,i2,S)].
generate(arith, int(S)) --> [ori(i1,Int,S)],  r_12(Int).
generate(arith, int(S)) --> [or(i1,i2,S)].
generate(arith, int(S)) --> [xori(i1,Int,S)], r_12(Int).
generate(arith, int(S)) --> [xor(i1,i2,S)].
generate(arith, int(S)) --> [umin(i1,i2,S)].
generate(arith, int(S)) --> [umax(i1,i2,S)].
generate(arith, int(S)) --> [sra(i1,i2,S)].
generate(arith, int(S)) --> [srl(i1,i2,S)].
generate(arith, int(S)) --> [sll(i1,i2,S)].
generate(arith, int(S)) --> [srai(i1,Int,S)], r_pos_5(Int).
generate(arith, int(S)) --> [srli(i1,Int,S)], r_pos_5(Int).
generate(arith, int(S)) --> [slli(i1,Int,S)], r_pos_5(Int).
% To ensure tf is set after mpys & divs: (so pusht will always push)
%    For mpys: if pq<0>==0 then tf is passed unchanged. (i1 is even)
%    For divs: if first arg < 0 then tf is set. (i2 is negative)
generate(arith, int(S)) --> [wr(i1,pq),nop,cmp(int,i1,i1),mpys(i1,i3,S)].
generate(arith, int(S)) --> [wr(i1,pq),nop,cmp(int,i1,i1),divs(i2,i3,S)].

% All of these instructions are moves (!):
generate(arith, addr(R,S)) --> [addi(R,0,S)].
generate(arith, addr(R,S)) --> [add(R,zero,S)].
generate(arith, addr(R,S)) --> [sub(R,zero,S)].
generate(arith, addr(R,S)) --> [andi(R,-1,S)].
generate(arith, addr(R,S)) --> [ldi(-1,t1),and(R,t1,S)].
generate(arith, addr(R,S)) --> [ori(R,0,S)].
generate(arith, addr(R,S)) --> [or(R,zero,S)].
generate(arith, addr(R,S)) --> [xori(R,0,S)].
generate(arith, addr(R,S)) --> [xor(R,zero,S)].
generate(arith, addr(R,S)) --> [umin(R,R,S)].
generate(arith, addr(R,S)) --> [umax(R,R,S)].
generate(arith, addr(R,S)) --> [sra(R,zero,S)].
generate(arith, addr(R,S)) --> [srl(R,zero,S)].
generate(arith, addr(R,S)) --> [sll(R,zero,S)].
generate(arith, addr(R,S)) --> [srai(R,0,S)].
generate(arith, addr(R,S)) --> [srli(R,0,S)].
generate(arith, addr(R,S)) --> [slli(R,0,S)].

%-------------------------------------------------------------------------------

% use(D, T, A) creates an instruction that uses the value in the src register
% and puts a new value into the dst register.
% Input T is the type of the value needed, output A is the kind of
% accumulation needed.

% All instructions that need an integer:
use(arith, i, i) --> [addi(src,Int,dst)], r_16(Int).
use(arith, i, i) --> [add(src,i2,dst)].
use(arith, i, i) --> [add(i2,src,dst)].
use(arith, i, i) --> [sub(src,i2,dst)].
use(arith, i, i) --> [sub(i2,src,dst)].
use(arith, i, i) --> [andi(src,Int,dst)], r_16(Int).
use(arith, i, i) --> [and(src,i2,dst)].
use(arith, i, i) --> [and(i2,src,dst)].
use(arith, i, i) --> [ori(src,Int,dst)],  r_16(Int).
use(arith, i, i) --> [or(src,i2,dst)].
use(arith, i, i) --> [or(i2,src,dst)].
use(arith, i, i) --> [xori(src,Int,dst)], r_16(Int).
use(arith, i, i) --> [xor(src,i2,dst)].
use(arith, i, i) --> [xor(i2,src,dst)].
use(arith, i, i) --> [umin(src,i2,dst)].
use(arith, i, i) --> [umin(i2,src,dst)].
use(arith, i, i) --> [umax(src,i2,dst)].
use(arith, i, i) --> [umax(i2,src,dst)].
use(arith, i, i) --> [sra(src,i2,dst)].
use(arith, i, i) --> [sra(i2,src,dst)].
use(arith, i, i) --> [srl(src,i2,dst)].
use(arith, i, i) --> [srl(i2,src,dst)].
use(arith, i, i) --> [sll(src,i2,dst)].
use(arith, i, i) --> [sll(i2,src,dst)].
use(arith, i, i) --> [srai(src,Int,dst)], r_pos_5(Int).
use(arith, i, i) --> [srli(src,Int,dst)], r_pos_5(Int).
use(arith, i, i) --> [slli(src,Int,dst)], r_pos_5(Int).
use(arith, m, i) --> [mpys(src,i2,dst)].
use(arith, m, i) --> [mpys(i2,src,dst)].
use(arith, m, i) --> [divs(src,i2,dst)].
use(arith, m, i) --> [divs(i2,src,dst)].

% Store data:
use(store, w, w) --> [st(src,base+Off),ld(base+Off,dst)], r_off(Off).
use(store, w, w) --> [stu(src,base+Off),ld(base+Off,dst)], r_off(Off).
use(store, w, w) --> [std(src/i1,base+E),ld(base+E,dst)],r_even(E).
use(store, w, w) --> [std(i1/src,base+E),ld(base+E1,dst)],r_even(E),{E1 is E+1}.
use(store, w, w) --> [stx(src,base+zero),ld(base,dst)].
use(store, w, w) --> [stdc(src/src2,base+E),ld(base+E,dst)], r_even(E).
use(store, w2,w) --> [stdc(src/src2,base+E),ld(base+F,dst)],r_even(E),
	{F is E+1}.
use(store, w,    w) --> [push(src,base,Off), pop(base,dst,Off)], r_off(Off).
use(store, t(w), w) --> [pusht(src,base,Off),pop(base,dst,Off)], r_off(Off).
use(store, w, w) --> [pushdc(src/src2,base,E),pop(base,dst,E)],r_even(E).
use(store, w2,w) --> [pushdc(src/src2,base,E),pop(base,dst,F),addi(base,-1,base)],
	r_even(E), {F is E-1}.
use(store, w, w) --> [pushd(src/i1,base,E),pop(base,dst,E)],   r_even(E).
use(store, w, w) --> [pushd(i1/src,base,E),pop(base,dst,F),addi(base,-1,base)],
	r_even(E), {F is E-1}.
use(store, w, w) --> [wr(src,s2),nop,nop,rd(s2,dst)].

% Store address:
use(store, b, a) --> [st(rv,src+Off), ld(src+Off,dst)], r_off(Off).
use(store, b, a) --> [stu(rv,src+Off),ld(src+Off,dst)], r_off(Off).
use(store, b, i) --> [std(i2/i1,src+E), ld(src+E,dst)], r_even(E).
use(store, b, w) --> [std(i3/rv,src+E), ld(src+E1,dst)],r_even(E),{E1 is E+1}.
use(store, b, i) --> [stdc(i2/i3,src+E),ld(src+E,dst)], r_even(E).
use(store, b, i) --> [stdc(i2/i3,src+E),ld(src+E1,dst)],r_even(E),{E1 is E+1}.
use(store, b, i) --> [stx(i1,src+zero),ld(src,dst)].
use(store, b, i) --> [stx(i2,zero+src),ld(src,dst)].
use(store, b, i) --> [sti(Int,src),ld(src,dst)], r_17(Int).
use(store, b, i) --> [stid(I,src+Off),ld(src+Off,dst)], r_off(Off), r_12(I).
use(store, b,    i) --> [push(i1,src), pop(src,dst)].
use(store, t(b), i) --> [pusht(i1,src),pop(src,dst)].
use(store, b, i) --> [pushd(i2/i1,src,E), pop(src,dst,E)], r_even(E).
use(store, b, w) --> [pushd(i3/rv,src,E), pop(src,dst,F),addi(src,-1,src)],
	r_even(E),{F is E-1}.
use(store, b, i) --> [pushdc(i2/i3,src,E),pop(src,dst,E)], r_even(E).
use(store, b, i) --> [pushdc(i2/i3,src,E),pop(src,dst,F),addi(src,-1,src)],
	r_even(E),{F is E-1}.
use(store, b,tf) --> [uni($(addrblock),src)].

% Load address:
% use(load, b, w) --> [las(src+Off,dst),st(dst,src+Off)], r_off(Off).
use(load, a, a) --> [ld(src+Off,dst)], r_off(Off).
use(load, a, a) --> [ldl(src+Off,dst)], r_off(Off).
use(load, a, a) --> [ldd(src+E,dst/t1)], r_even(E).
use(load, a, a) --> [ldd(src+E,t1/dst)], r_even(E).
use(load, a, a) --> [ldx(src+zero,dst)].
use(load, a, a) --> [ldx(zero+src,dst)].
use(load, a, a) --> [lea(0^(src+0),dst)].
use(load, a, a) --> [pop(src,dst)].
use(load, a, a) --> [dref(src),or(src,zero,dst)].

% Compare :
use(cmp, i, tf) --> [cmp(lts,src,i3)].
use(cmp, i, tf) --> [cmp(lts,i3,src)].
use(cmp, i, tf) --> [cmpi(lts,src,Int)], r_12(Int).

% Branch use:
use(branch, i, br_a) --> [btgeq(0,src,1/f)].
use(branch, i, br_a) --> [btgne(0,src,1/f)].
use(branch, w, br)   --> [swt(src,tvar=1/f,0=1/f)].
use(branch, w, br)   --> [swb(src=1/f,rv=1/f)].
use(branch, w, br)   --> [swb(rv=1/f,src=1/f)].
use(branch, j, i)    --> [jmpr(src),rd(pc,tpc)].

%-------------------------------------------------------------------------------

% Accumulate result
% (32-bit accumulation.)

acc(i) --> accum_reg(R), [add(dst,R,R)].
acc(a) --> acc(i).
acc(w) --> acc(i).

% Accumulate branch result (assumes annulling on branch): 
acc(br_a) --> [addi(R,1,R),label(1)], accum_reg(R).

% Accumulate branch result (tailored for swb and swt):
% (Add 2, 1, or 0 for the three possibilities of swb and swt.)
acc(br) --> [label(1),addi(R,1,R)], accum_reg(R).

% Accumulate tf bit:
acc(tf) --> [btan(2/f),addi(R,1,R),label(2)], accum_reg(R).

%-------------------------------------------------------------------------------

% A random instruction that fills the slot between generation and usage.
% This instruction modifies one of the unused registers, and therefore the
% values of the unused registers are used as an additional check on correctness.
% Only instructions that do not destroy information are used.
% This should not affect the answer in registers 10-19!

instr -->
	r_range(1, I, 8),
	r_reg(B), unused_reg(C),
	instr(I, B, C).

instr( 1, B, C) -->   [add(B, C, C)].
instr( 2, B, C) -->   [add(C, B, C)].
instr( 3, _, C) -->  [addi(C, B, C)], r_16(B).
instr( 4, B, C) -->   [sub(B, C, C)].
instr( 5, B, C) -->   [sub(C, B, C)].
instr( 6, B, C) -->   [xor(B, C, C)].
instr( 7, B, C) -->   [xor(C, B, C)].
instr( 8, _, C) -->  [xori(C, B, C)], r_16(B).

%-------------------------------------------------------------------------------

% Utilities:

% The many ranges of random numbers:
r_range(L, I, H) --> {r_range(L, I, H)}.
r_off(Offset)    --> {r_range(0, Offset, 8)}.
r_even(Even)     --> {r_range(0, I, 4), Even is 2*I}.
r_pos_5(Int)     --> {r_range(0, Int, 31)}.
r_8(Int)         --> {r_range(-128, Int, 127)}.
r_11(Int)        --> {r_range(-1024, Int, 1023)}.
r_pos_11(Int)    --> {r_range(0, Int, 2047)}.
r_12(Int)        --> {r_range(-2048, Int, 2047)}.
r_16(Int)        --> {r_range(-32768, Int, 32767)}.
r_poseven_16(E)  --> {r_range(1, I, 32767), E is I*2}.
r_pos_16(Int)    --> {r_range(1, Int, 65535)}.
r_neg_16(Int)    --> {r_range(-65536, Int, -1)}.
r_17(Int)        --> {r_range(-65536, Int, 65535)}.
r_pos_28(Int)    --> {r_range(0, Int, 268435455)}.
accum_reg(R)     --> {seq_integer(I), J is (I mod 10)+10, map_reg(J, R)}.
r_reg(R)         --> {r_range(0, I, 31), map_reg(I, R)}.
unused_reg(R)    --> {r_range(30, I, 31), map_reg(I, R)}.
r_sign(S)        --> {r_range(0, I, 1), S is 15*I}.
r_tag(Tag)       --> {r_range(0, Tag, 15)}.

% For Quintus only:
:- dynamic(r_seed/1).
:- dynamic(seq_seed/1).

% Initialize random number generation:
r_init :-
	abolish(r_seed, 1),
	assert(r_seed(2)),
	abolish(seq_seed, 1),
	assert(seq_seed(0)), !.

% A random integer between Low and High:
r_range(Low, I, High) :-
	retract(r_seed(Seed)),
	NewSeed is (Seed*601+66390) mod 314159,
	assert(r_seed(NewSeed)),
	% Quintus Prolog:
	I is Low+integer((High-Low)/314159.0*NewSeed+0.5), !.
	% C-Prolog:
	% I is Low+floor((High-Low)/314159.0*NewSeed+0.5), !.

% An integer that is always incremented by 1:
seq_integer(I1) :-
	retract(seq_seed(I)),
	I1 is I+1,
	assert(seq_seed(I1)), !.

% map_reg(I, R) :- name(I, NI), append1("r", NI, NR), name(R, NR).

map_reg(0, r0).
map_reg(1, r1).
map_reg(2, r2).
map_reg(3, r3).
map_reg(4, r4).
map_reg(5, r5).
map_reg(6, r6).
map_reg(7, r7).
map_reg(8, r8).
map_reg(9, r9).
map_reg(10, r10).
map_reg(11, r11).
map_reg(12, r12).
map_reg(13, r13).
map_reg(14, r14).
map_reg(15, r15).
map_reg(16, r16).
map_reg(17, r17).
map_reg(18, r18).
map_reg(19, r19).
map_reg(20, r20).
map_reg(21, r21).
map_reg(22, r22).
map_reg(23, r23).
map_reg(24, r24).
map_reg(25, r25).
map_reg(26, r26).
map_reg(27, r27).
map_reg(28, r28).
map_reg(29, r29).
map_reg(30, r30).
map_reg(31, r31).

test_name(Num, Test, File) :-
	N is Num+9100,
	name(N, NL),
%	append1("T", NL, TN), name(Test, TN),
%	append1(TN, ".b", TF), name(File, TF), !.
	append1("test_lg_001.output.", NL, TN), name(Test, TN),
	name(File, TN), !.

% Writing output:
% 1. Mark the output:
wo([]).
wo([X|L]) :- w('/*'),seq_seed(I),w(I),w('*/'), write_output([X|L]).

% 2. Don't mark the output:
write_output([]).
write_output([I|List]) :- write_output(I, List).

write_output(label(L), List) :- !,
	write(label(L)), write('.'),nl,
	write_output(List).
write_output(I, List) :-
	\+I=label(_), !,
	put(9),macro(I,E),write(E),write('.'),nl,
	write_output(List).

range(L,L,H).
range(L,I,H) :- L<H, L1 is L+1, range(L1,I,H).

member(X, [X|_]).
member(X, [_|L]) :- member(X, L).

% Also give the element number that matches X:
member_count(X, List, N) :- member_count(X, List, 0, N).

member_count(X, [X|_], N, N).
member_count(X, [_|L], I, N) :- I1 is I+1, member_count(X, L, I1, N).

/*
% Extended DCG:
member_count(X, [X|_]) -->> [].
member_count(X, [_|L]) -->> [1]:count, member(X, L, N1).
*/

append1([], L, L).
append1([X|L1], L2, [X|L3]) :- append1(L1, L2, L3).

w(X) :- write(X).
n(X) :- write(X),nl.

%-------------------------------------------------------------------------------

% Header, start, and end code for diagnostics:

header(Test, P, Q) :-
	n('/*'),
	w('	Test:		'),n(Test),
	w('	Function:	Forwarding between '),w(P),w(' and '),w(Q),n(' instructions.'),
	n('	Results:	In registers r10-r19, r30-r31.'),
	n('	Author:		Peter Van Roy'),
	n('	Creation Date:	January 29, 1990'),
	n('	Revision List:	For BAM Preliminary Rev. 0.5'),
	n('*/'),nl,
	w('procedure('),w('forward_'),w(P),w('_'),w(Q),n('/0).'),nl.

start -->
	% [seg_rd(60,r0)],
	% [seg_wr(r0,4)],
	[nop,nop,nop],
	% Dollars make sure they're labels:
	[ldi($(wordblock),wordbase)],
	[ldi($(jmprblock),jmprbase)],
	[ldi($(intblock),intbase)],
	[ldi($(addrblock),addrbase)],
	[ldi($(block),base)],
	[ldi($(pwordblock),pwordbase)],
	[ldi($(pjmprblock),pjmprbase)],
	[ldi($(pintblock),pintbase)],
	[ldi($(paddrblock),paddrbase)],
	[ldi($(pblock),pbase)],
	[ldi(1^Garb,garb)], r_pos_16(Garb),
	[ldi(Int1,i1)], r_poseven_16(Int1),
	[ldi(Int2,i2)], r_neg_16(Int2),
	[ldi(Int3,i3)], r_17(Int3),
	[ldi(0,zero)],
	[ldi(0,r10)], % r10-r19 contain the result.
	[ldi(0,r11)],
	[ldi(0,r12)],
	[ldi(0,r13)],
	[ldi(0,r14)],
	[ldi(0,r15)],
	[ldi(0,r16)],
	[ldi(0,r17)],
	[ldi(0,r18)],
	[ldi(0,r19)],
	[ldi(0,r31)], % r31 used inside dummy slots.
	[addi(addrbase,0,rv)].

end -->
	[cmp(eq,t1,t1)],
	[trap(31)],
	[nop],
	[segment(4)],
	init_baddr(wordblock, pwordblock),
	init_baddr(jmprblock, pjmprblock),
	init_baddr(intblock, pintblock),
	init_baddr(addrblock, paddrblock),
	init_baddr(block, pblock),
	init(wordblock),
	init(jmprblock),
	init(intblock),
	init(addrblock),
	init(block),
	[segment(60)].

reg_block(R, B) --> {reg_block4(R, B, _, _)}.
reg_block(R, B) --> {reg_block4(_, _, R, B)}.

addr_paddr(X, PX) --> {reg_block4(X, _, PX, _)}.
addr_paddr(X, PX) --> {reg_block4(_, X, _, PX)}.

reg_pblock(R, B) --> {reg_block4(R, _, _, B)}.

preg_block(R, B) --> {reg_block4(_, B, R, _)}.

reg_block4( wordbase,  $(wordblock), pwordbase, $(pwordblock)).
reg_block4(  intbase,   $(intblock),  pintbase,  $(pintblock)).
reg_block4( jmprbase,  $(jmprblock), pjmprbase, $(pjmprblock)).
reg_block4( addrbase,  $(addrblock), paddrbase, $(paddrblock)).
reg_block4(     base,      $(block),     pbase,     $(pblock)).

% Block of pointers to any other block:
init_baddr(Block, PBlock) -->
	[align(2)],
	[label(PBlock)],
	step_block(Block), step_block(Block), step_block(Block),
	step_block(Block), step_block(Block), step_block(Block),
	step_block(Block), step_block(Block), step_block(Block),
	step_block(Block).

init(intblock) -->
	[align(2)],
	[label(intblock)],
	step(int), step(int), step(int), step(int), step(int),
	step(int), step(int), step(int), step(int), step(int).

init(wordblock) -->
	[align(2)],
	[label(wordblock)],
	step(word), step(word), step(word), step(word), step(word),
	step(word), step(word), step(word), step(word), step(word).

init(addrblock) -->
	[align(2)],
	[label(addrblock)],
	[word(($(addrblock)+1))],
	[word(($(addrblock)+2))],
	[word(($(addrblock)+3))],
	[word(($(addrblock)+4))],
	[word(($(addrblock)+5))],
	[word(($(addrblock)+6))],
	[word(($(addrblock)+7))],
	[word(($(addrblock)+8))],
	[word(($(addrblock)+9))],
	[word(($(addrblock)+10))],
	[word(($(addrblock)+10))].

init(jmprblock) -->
	[align(2)],
	[label(jmprblock)],
	[jmpr(tpc+1),ldi(1,dst)],
	[jmpr(tpc+1),ldi(2,dst)],
	[jmpr(tpc+1),ldi(3,dst)],
	[jmpr(tpc+1),ldi(4,dst)],
	[jmpr(tpc+1),ldi(5,dst)],
	[jmpr(tpc+1),ldi(6,dst)].

init(block) -->
	[align(2)],
	[label(block)],
	[word(0)],
	[word(0)],
	[word(0)],
	[word(0)],
	[word(0)],
	[word(0)],
	[word(0)],
	[word(0)],
	[word(0)],
	[word(0)].

step_block(Block) --> [word($(Block)+E)], r_even(E).
step(int)  --> [word(Sgn^Int)], r_sign(Sgn), r_pos_28(Int).
step(word) --> [word(Tag^Word)], r_tag(Tag), r_pos_28(Word).

%-------------------------------------------------------------------------------

% Macro expansion:

macro(Term, ETerm) :-
	var(Term), !,
	Term=ETerm.
macro(Term, ETerm) :-
	nonvar(Term),
	set(Term, ETerm), !.
macro(Term, ETerm) :-
	nonvar(Term),
	\+set(Term, ETerm), !,
	functor(Term, N, A),
	functor(ETerm, N, A),
	macro(1, A, Term, ETerm).

macro(I, A, Term, ETerm) :- I>A, !.
macro(I, A, Term, ETerm) :- I=<A, !,
	arg(I, Term, Arg),
	arg(I, ETerm, EArg),
	macro(Arg, EArg),
	I1 is I+1,
	macro(I1, A, Term, ETerm).

% Tag expansion:
set(tint, 0).
set(tvar, 1).
set(tatm, 2).
set(tstr, 3).
set(tlst, 4).

% Arithmetic (for Quintus' weak stomach):
set(A+B, E-X) :- integer(B), B<0, X is -B, macro(A, E).
set(A^B, U^J) :- macro(A, T),
	integer(T), integer(B), B<0, U is 15-T, J is -B.

% Register expansion:
set(src, r0).		% Even register.
set(src2, r1).		% src and src2 are consecutive
set(wordbase, r2).
set(jmprbase, r3).
set(intbase, r4).
set(addrbase, r5).
set(base, r6).
set(i1, r7).
set(i2, r8).		% Even register.
set(i3, r9).
% Registers r10-r19 for accumulate.
set(pwordbase, r21).
set(pjmprbase, r22).
set(pintbase, r23).
set(paddrbase, r24).
set(pbase, r25).
set(rv, r20).
set(tpc, r26).		% Temp pc, for jmpr.
set(zero, r27).
set(dst, r28).
set(t1, r29).
set(garb, r30).
% Register r31 is unused.

% Instruction expansion:
set(nop, addi(r0,0,r0)).

%-------------------------------------------------------------------------------
