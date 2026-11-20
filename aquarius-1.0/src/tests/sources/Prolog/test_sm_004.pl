
main :- X = [a|A], Y = [B|b], A = B, q(X,Y).

q([a|c], [c|b]) :- write(ok), nl.
q(_, _) :- write(wrong), nl.
