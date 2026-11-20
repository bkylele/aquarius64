
% This test exposed a problem due to an extra link
% created for initialized variables.
% Found by Bruce on April 4, 1990.  It was due to a
% mismatch between the analyzer & compiler: analyzer
% thought something was dereferenced & compiler didn't
% generate it that way.

main :- a([b|X]), b(X), write(ok), nl.
main :- write(wrong).

a([b]).

b([]).
