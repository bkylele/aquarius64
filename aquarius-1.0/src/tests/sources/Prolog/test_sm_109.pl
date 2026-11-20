
% Tests determinism extraction with if-then-else:
% See if_then_else.bug

main :-    p(A,B),q(C,D),t1(A,B,C,D),w(A),w(B),w(C),w(D),sp,fail.
main :- nl,p(A,B),q(C,D),t2(A,B,C,D),w(A),w(B),w(C),w(D),sp,fail.
main :- nl,p(A,B),q(C,D),t3(A,B,C,D),w(A),w(B),w(C),w(D),sp,fail.
main :- nl,p(A,B),q(C,D),t4(A,B,C,D),w(A),w(B),w(C),w(D),sp,fail.
main :- nl,p(A,B),q(C,D),t5(A,B,C,D),w(A),w(B),w(C),w(D),sp,fail.
main :- nl,p(A,B),q(C,D),t6(A,B,C,D),w(A),w(B),w(C),w(D),sp,fail.
main :- nl,p(A,B),q(C,D),t7(A,B,C,D),w(A),w(B),w(C),w(D),sp,fail.
main :- nl,p(A,B),q(C,D),t8(A,B,C,D),w(A),w(B),w(C),w(D),sp,fail.
main :- nl,p(A,B),q(C,D),t9(A,B,C,D),w(A),w(B),w(C),w(D),sp,fail.
main :- nl,p(A,B),q(C,D),ta(A,B,C,D),w(A),w(B),w(C),w(D),sp,fail.
main :- nl,p(A,B),q(C,D),tb(A,B,C,D),w(A),w(B),w(C),w(D),sp,fail.
main :- nl,p(A,B),q(C,D),tc(A,B,C,D),w(A),w(B),w(C),w(D),sp,fail.
main :- nl,p(A,B),q(C,D),td(A,B,C,D),w(A),w(B),w(C),w(D),sp,fail.
main :- nl.

w(X) :- write(X).
sp :- write(' ').

t1(A,B,C,D) :- ( A>B -> C<D ; A<B -> C>D ; true ).

t2(A,B,C,D) :- ( A>B -> C=D ; A<B -> C>D ; C>=D ).
t3(A,B,C,D) :- ( A=B -> C<D ; A<B -> C>D ; true ).
t4(A,B,C,D) :- ( A>B -> C<D ; A=B -> C>D ; true ).
t5(A,B,C,D) :- ( A>B -> C<D ; A<B -> C=D ; C>=D ).

t6(A,B,C,D) :- ( A>B -> C=3 ; A<B -> C>D ; C>=D ).
t7(A,B,C,D) :- ( A=3 -> C<D ; A<B -> C>D ; true ).
t8(A,B,C,D) :- ( A>B -> C<D ; A=3 -> C>D ; C>=D ).
t9(A,B,C,D) :- ( A>B -> C<D ; A<B -> C=3 ; true ).

ta(A,B,C,D) :- ( A<B -> C=D ; A>B -> C=D ; true ).
tb(A,B,C,D) :- ( A<B -> C=3 ; A>B -> C=D ; true ).
tc(A,B,C,D) :- ( A<B -> C=D ; A>B -> C=3 ; true ).
td(A,B,C,D) :- ( A<B -> C=3 ; A>B -> C=3 ; true ).

p(1,5).
p(3,3).
p(5,1).

q(2,4).
q(3,3).
q(4,2).
