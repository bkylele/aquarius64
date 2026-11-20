% test_sm_153.pl
% taken from chat (test_lg_000)
% tests generation (actually, non-generation) of prompt

main :- write('Enter something: '),read_in(P),format('~s~n',[P]).

read_in(P):-initread(P),!,to_nl.

initread([K1,K2|U]):-get(K1),get0(K2),readrest(K2,U).

readrest(46,[]):-!.
readrest(63,[]):-!.
readrest(33,[]):-!.
readrest(K,[K1|U]):-K=<32,!,get(K1),readrest(K1,U).
readrest(K1,[K2|U]):-get0(K2),readrest(K2,U).

to_nl :-
  skip(10).



