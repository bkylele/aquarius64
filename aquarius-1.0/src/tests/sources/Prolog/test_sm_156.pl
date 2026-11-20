% Test program for 12.3.93 bug & its fix.
% P. Van Roy

% In correct execution, should not print out any 'bug' messages:
main :- I=[y|x], p1(I,R), write(bug1), nl, fail.
main :- I=[y|x], p2(I,R), write(bug2), nl, fail.
main :- I=[y|x], p3(I,R), write(bug3), nl, fail.
main :- I=[y|x], p4(I,R), write(bug4), nl, fail.
main :- I=[y|x], p5(I,R), write(bug5), nl, fail.
main :- I=[y|x], p6(I,R), write(bug6), nl, fail.
main :- I=[y|x], p7(I,R), write(bug7), nl, fail.
main :- I=[y|x], p8(I,R), write(bug8), nl, fail.
main :- I=[y|x], p9(I,R), write(bug9), nl, fail.
main :- I=[y|x], p10(I,R), write(bug10), nl, fail.
main :- I=[y|x], p11(I,R), write(bug11), nl, fail.

main :- I=[y|x], p1a(I,R), write(bug1a), nl, fail.
main :- I=[y|x], p2a(I,R), write(bug2a), nl, fail.
main :- I=[y|x], p3a(I,R), write(bug3a), nl, fail.
main :- I=[y|x], p4a(I,R), write(bug4a), nl, fail.
main :- I=[y|x], p5a(I,R), write(bug5a), nl, fail.
main :- I=[y|x], p6a(I,R), write(bug6a), nl, fail.
main :- I=[y|x], p7a(I,R), write(bug7a), nl, fail.
main :- I=[y|x], p8a(I,R), write(bug8a), nl, fail.
main :- I=[y|x], p9a(I,R), write(bug9a), nl, fail.
main :- I=[y|x], p10a(I,R), write(bug10a), nl, fail.
main :- I=[y|x], p11a(I,R), write(bug11a), nl, fail.

main :- I=[y|x], p1b(I,R), write(bug1b), nl, fail.
main :- I=[y|x], p2b(I,R), write(bug2b), nl, fail.
main :- I=[y|x], p3b(I,R), write(bug3b), nl, fail.
main :- I=[y|x], p4b(I,R), write(bug4b), nl, fail.
main :- I=[y|x], p5b(I,R), write(bug5b), nl, fail.
main :- I=[y|x], p6b(I,R), write(bug6b), nl, fail.
main :- I=[y|x], p7b(I,R), write(bug7b), nl, fail.
main :- I=[y|x], p8b(I,R), write(bug8b), nl, fail.
main :- I=[y|x], p9b(I,R), write(bug9b), nl, fail.
main :- I=[y|x], p10b(I,R), write(bug10b), nl, fail.
main :- I=[y|x], p11b(I,R), write(bug11b), nl, fail.

main :- write(test_complete), nl.

:- mode((p1(A,B) :- nonvar(A),uninit(B))).
p1([R|R], R).

:- mode((p1a(A,B) :- nonvar(A),uninit(B))).
p1a([S|R], R) :- R=S.

:- mode((p1b(A,B) :- nonvar(A),uninit(B))).
p1b([R|S], R) :- R=S.

:- mode((p2(A,B) :- nonvar(A),uninit(B))).
p2([R|R], S) :- S=R.

:- mode((p2a(A,B) :- nonvar(A),uninit(B))).
p2a([T|R], S) :- S=R, R=T.

:- mode((p2b(A,B) :- nonvar(A),uninit(B))).
p2b([R|T], S) :- S=R, R=T.

:- mode((p3(A,B) :- nonvar(A),rderef(A),uninit(B))).
p3([R|R], R).

:- mode((p3a(A,B) :- nonvar(A),rderef(A),uninit(B))).
p3a([S|R], R) :- R=S.

:- mode((p3b(A,B) :- nonvar(A),rderef(A),uninit(B))).
p3b([R|S], R) :- R=S.

:- mode((p4(A,B) :- nonvar(A),rderef(A),uninit(B))).
p4([R|R], S) :- S=R.

:- mode((p4a(A,B) :- nonvar(A),rderef(A),uninit(B))).
p4a([T|R], S) :- S=R, R=T.

:- mode((p4b(A,B) :- nonvar(A),rderef(A),uninit(B))).
p4b([R|T], S) :- S=R, R=T.

:- mode((p5(A,B) :- rderef(A),uninit(B))).
p5([R|R], R).

:- mode((p5a(A,B) :- rderef(A),uninit(B))).
p5a([S|R], R) :- R=S.

:- mode((p5b(A,B) :- rderef(A),uninit(B))).
p5b([R|S], R) :- R=S.

:- mode((p6(A,B) :- rderef(A),uninit(B))).
p6([R|R], S) :- S=R.

:- mode((p6a(A,B) :- rderef(A),uninit(B))).
p6a([T|R], S) :- S=R, R=T.

:- mode((p6b(A,B) :- rderef(A),uninit(B))).
p6b([R|T], S) :- S=R, R=T.

:-mode((p7(A,B):-ground(A),rderef(A),uninit(B))).
p7([R|R], R).

:-mode((p7a(A,B):-ground(A),rderef(A),uninit(B))).
p7a([S|R], R) :- S=R.

:-mode((p7b(A,B):-ground(A),rderef(A),uninit(B))).
p7b([R|S], R) :- S=R.

:-mode((p8(A,B):-ground(A),rderef(A),uninit(B))).
p8([R|R],S) :- S=R.

:-mode((p8a(A,B):-ground(A),rderef(A),uninit(B))).
p8a([T|R],S) :- S=R, R=T.

:-mode((p8b(A,B):-ground(A),rderef(A),uninit(B))).
p8b([R|T],S) :- S=R, R=T.

:-mode((p9(A,B):-ground(A),rderef(A),uninit(B))).
p9([R|S],T) :- R=T,S=T.

:-mode((p9a(A,B):-ground(A),rderef(A),uninit(B))).
p9a([R|S],T) :- S=T,R=T.

:-mode((p9b(A,B):-ground(A),rderef(A),uninit(B))).
p9b([R|S],T) :- T=R,S=R.

:-mode((p10(A,B):-ground(A),uninit(B))).
p10([R|R],R).

:-mode((p10a(A,B):-ground(A),uninit(B))).
p10a([S|R],R) :- R=S.

:-mode((p10b(A,B):-ground(A),uninit(B))).
p10b([R|S],R) :- R=S.

:-mode((p11(A,B):-ground(A),uninit(B))).
p11([R|R],S) :- R=S.

:-mode((p11a(A,B):-ground(A),uninit(B))).
p11a([T|R],S) :- R=S, R=T.

:-mode((p11b(A,B):-ground(A),uninit(B))).
p11b([R|T],S) :- R=S, R=T.

