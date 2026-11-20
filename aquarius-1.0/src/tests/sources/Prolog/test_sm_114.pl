
% Test of arithmetic and keysort without tail recursion:
% Answer is: 1296504738
main :- random_permute([0,1,2,3,4,5,6,7,8,9], L),
	write_list(L), nl.

% Pseudo-random permutation of a list in O(n log n) time:
random_permute(List, Perm) :-
        ran_keys(List, 23141, RanKeys),
        keysort(RanKeys, KeyList),
        key_to_list(KeyList, Perm).

ran_keys([], _, []).
ran_keys([I|List], K, X) :-
        random_step(K, Kp),
	X=[Y|Ran],
        ran_keys(List, Kp, Ran),
	Y=(K-I).

random_step(K, Kp) :- Kp is (K*1237+2116) mod 44449.
% These numbers are too big for C-Prolog:
% random_step(K, Kp) :- Kp is (K*123456+66390) mod 314159.

key_to_list([], []) :- !.
key_to_list([_-X|KeyList], Q) :-
	key_to_list(KeyList, List),
	Q=[X|List].

write_list([]).
write_list([X|L]) :- write(X), write_list(L).
