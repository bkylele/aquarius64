
main :-
	int(E),
	( even(E),E>5 -> write(e) ; E<6,odd(E) -> write(o) ; write(x) ),
	write(E), put(32), fail.
main :- nl.

int(0).
int(1).
int(2).
int(3).
int(4).
int(5).
int(6).
int(7).
int(8).
int(9).

even(E) :- 0 is E /\ 1.

odd(E) :- 1 is E mod 2.
