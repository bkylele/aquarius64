%% The semigroup benchmark.
%% Using associativity.
%%
%% Written by Mats Carlsson.
%% Received from Peter Van Roy on Jan 17, 1992.
%% He claims it is a heavy user of arg/3.

main :- solution(Answer), write(Answer), nl.

%% A compiler hack.
% :- op(700,xfx,:=).
% X := X.

%% Multiplication table.
mm(m(m(1,1,1,1,1),
     m(1,2,1,4,1),
     m(1,1,3,1,5),
     m(1,1,4,1,2),
     m(1,5,1,3,1))).

%% Initial generators.
g1(*(1,1,1,1,1,2,2,2,2,2,3,3,3,3,3,4,4,4,4,4,5,5,5,5,5)).
g2(*(1,2,3,4,5,1,2,3,4,5,1,2,3,4,5,1,2,3,4,5,1,2,3,4,5)).
g3(*(1,1,1,1,1,2,2,2,2,2,3,3,3,3,3,5,5,5,5,5,4,4,4,4,4)).
g4(*(1,2,3,5,4,1,2,3,5,4,1,2,3,5,4,1,2,3,5,4,1,2,3,5,4)).

%% Compiled generators.
g1(*( _, _, _, _, _,Xf, _,Xh,Xi,Xj,Xk,Xl, _,Xn,Xo,
     Xp,Xq,Xr,Xs,Xt,Xu,Xv,Xw,Xx,Xy), Prod,
   m( _,R2,R3,R4,R5)) :-
    arg(Xf,R2,Yf),                arg(Xh,R2,Yh), arg(Xi,R2,Yi), arg(Xj,R2,Yj), 
    arg(Xk,R3,Yk), arg(Xl,R3,Yl),                arg(Xn,R3,Yn), arg(Xo,R3,Yo), 
    arg(Xp,R4,Yp), arg(Xq,R4,Yq), arg(Xr,R4,Yr), arg(Xs,R4,Ys), arg(Xt,R4,Yt), 
    arg(Xu,R5,Yu), arg(Xv,R5,Yv), arg(Xw,R5,Yw), arg(Xx,R5,Yx), arg(Xy,R5,Yy),
    Prod = *( 1, 1, 1, 1, 1,Yf, 2,Yh,Yi,Yj,Yk,Yl, 3,Yn,Yo, % :=
              Yp,Yq,Yr,Ys,Yt,Yu,Yv,Yw,Yx,Yy).


g2(*( _,Xb,Xc,Xd,Xe, _, _,Xh,Xi,Xj, _,Xl, _,Xn,Xo,
      _,Xq,Xr,Xs,Xt, _,Xv,Xw,Xx,Xy), Prod,
   m( _,R2,R3,R4,R5)) :-
    arg(Xb,R2,Yb),                arg(Xl,R2,Yl), arg(Xq,R2,Yq), arg(Xv,R2,Yv), 
    arg(Xc,R3,Yc), arg(Xh,R3,Yh),                arg(Xr,R3,Yr), arg(Xw,R3,Yw), 
    arg(Xd,R4,Yd), arg(Xi,R4,Yi), arg(Xn,R4,Yn), arg(Xs,R4,Ys), arg(Xx,R4,Yx), 
    arg(Xe,R5,Ye), arg(Xj,R5,Yj), arg(Xo,R5,Yo), arg(Xt,R5,Yt), arg(Xy,R5,Yy),
    Prod = *( 1,Yb,Yc,Yd,Ye, 1, 2,Yh,Yi,Yj, 1,Yl, 3,Yn,Yo, % :=
               1,Yq,Yr,Ys,Yt, 1,Yv,Yw,Yx,Yy).


g3(*( _, _, _, _, _,Xf, _,Xh,Xi,Xj,Xk,Xl, _,Xn,Xo,
     Xp,Xq,Xr,Xs,Xt,Xu,Xv,Xw,Xx,Xy), Prod,
   m( _,R2,R3,R4,R5)) :-
    arg(Xf,R2,Yf),                arg(Xh,R2,Yh), arg(Xi,R2,Yi), arg(Xj,R2,Yj), 
    arg(Xk,R3,Yk), arg(Xl,R3,Yl),                arg(Xn,R3,Yn), arg(Xo,R3,Yo), 
    arg(Xu,R4,Yu), arg(Xv,R4,Yv), arg(Xw,R4,Yw), arg(Xx,R4,Yx), arg(Xy,R4,Yy),
    arg(Xp,R5,Yp), arg(Xq,R5,Yq), arg(Xr,R5,Yr), arg(Xs,R5,Ys), arg(Xt,R5,Yt),
    Prod = *( 1, 1, 1, 1, 1,Yf, 2,Yh,Yi,Yj,Yk,Yl, 3,Yn,Yo, % :=
              Yp,Yq,Yr,Ys,Yt,Yu,Yv,Yw,Yx,Yy).


g4(*( _,Xb,Xc,Xd,Xe, _, _,Xh,Xi,Xj, _,Xl, _,Xn,Xo,
      _,Xq,Xr,Xs,Xt, _,Xv,Xw,Xx,Xy), Prod,
   m( _,R2,R3,R4,R5)) :-
    arg(Xb,R2,Yb),                arg(Xl,R2,Yl), arg(Xq,R2,Yq), arg(Xv,R2,Yv), 
    arg(Xc,R3,Yc), arg(Xh,R3,Yh),                arg(Xr,R3,Yr), arg(Xw,R3,Yw), 
    arg(Xe,R4,Ye), arg(Xj,R4,Yj), arg(Xo,R4,Yo), arg(Xt,R4,Yt), arg(Xy,R4,Yy),
    arg(Xd,R5,Yd), arg(Xi,R5,Yi), arg(Xn,R5,Yn), arg(Xs,R5,Ys), arg(Xx,R5,Yx),
    Prod = *( 1,Yb,Yc,Yd,Ye, 1, 2,Yh,Yi,Yj, 1,Yl, 3,Yn,Yo, % :=
               1,Yq,Yr,Ys,Yt, 1,Yv,Yw,Yx,Yy).

solution(Answer) :-
	g1(X),
	g2(Y),
	g3(Z),
	g4(W),
	sort([X,Y,Z,W], Set),
	mm(Table),
	solution(Set, Set, Table, Answer).

solution([], State, _, State).
solution([N|New0], State0, Table, Sol) :-
	g1(N,N1,Table),
	g2(N,N2,Table),
	g3(N,N3,Table),
	g4(N,N4,Table),
	all_products(New0, Table, Ps0, []),
	sort([N1,N2,N3,N4|Ps0], Ps),
	merge_new(State0, Ps, State, New),
	solution(New, State, Table, Sol).

all_products([], _) --> [].
all_products([X|Xs], Table) --> [X1,X2,X3,X4],
	{g1(X,X1,Table),
	 g2(X,X2,Table),
	 g3(X,X3,Table),
	 g4(X,X4,Table)},
	all_products(Xs, Table).

/* merge_new(A, B, union(A,B), set_diff(B,A)). */

merge_new([], Set, Set, Set) :- !.
merge_new(Set, [], Set, []) :- !.
merge_new([O|Os], [N|Ns], Set, New) :-
	compare(C, O, N), 
	merge_new(C, O, Os, N, Ns, Set, New).
	
merge_new(<, O, [], N, Ns, [O, N|Ns], [N|Ns]) :- !.
merge_new(<, O1, [O|Os], N, Ns, [O1|Set], New) :-
	compare(C, O, N), 
	merge_new(C, O, Os, N, Ns, Set, New).
merge_new(=, _, Os, N, Ns, [N|Set], New) :-
	merge_new(Os, Ns, Set, New).
merge_new(>, O, Os, N, [], [N, O|Os], [N]) :- !.
merge_new(>, O, Os, N1, [N|Ns], [N1|Set], [N1|New]) :-
	compare(C, O, N), 
	merge_new(C, O, Os, N, Ns, Set, New).


