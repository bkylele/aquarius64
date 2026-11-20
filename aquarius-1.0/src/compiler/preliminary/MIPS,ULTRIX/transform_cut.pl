cut_p('$cut_deep'(_)).
cut_p('$cut_shallow'(_)).
transform_cut_ptrees([], []).
transform_cut_ptrees([P|Ps], [TP|TPs]) :-
	transform_cut_ptree(P, TP),
	transform_cut_ptrees(Ps, TPs).
transform_cut_ptree(P, TP) :-
	P=ptree(NaAr,Cls,M,L), !,
	transform_cut_cls(Cls, CCls, DCL, _DF, AF),
	CP=ptree(NaAr,CCls,M,TL),
	transform_cut_ptrees(L, TL),
	transform_2(AF, DCL, CP, TP).
transform_cut_ptree(D, D) :-
	directive(D), !.
transform_2(false, _, P, P) :- !.
transform_2(true, DCL, P, TP) :-
	P=ptree(Name/Arity,Cls,(H:-Formula),DL),
	gensym("$cut_", Name/Arity, NewName),
	NewArity is Arity+1,
	dup_head(H, NewName, NewArity, X, MH),
	TP=ptree(Name/Arity,[(H:-'$cut_load'(X),MH)],(H:-Formula),[MP]),
	dup_head(H, NewName, NewArity, DCL, NH),
	replace_heads(Cls, NCls, NewName, NewArity, DCL),
	MP=ptree(NewName/NewArity,NCls,(NH:-Formula),DL),
	( mode_option(H,_,_,_,_) ->
	    add_mode_option(H, NH, true, true, yes)
	;   true ).
replace_heads([], [], _, _, _).
replace_heads([Cl|Cls], [(NH:-B)|NCls], NewName, NewArity, ExtraArg) :-
	split(Cl, H, B),
	dup_head(H, NewName, NewArity, ExtraArg, NH),
	replace_heads(Cls, NCls, NewName, NewArity, ExtraArg).
dup_head(Head, NewName, NewArity, LastArg, NewHead) :-
        functor(Head, _, Arity),
        functor(NewHead, NewName, NewArity),
        match_all(1, Arity, Head, NewHead),
        arg(NewArity, NewHead, LastArg).
transform_cut_cls([], [], _, false, false).
transform_cut_cls([A|Cls], [(H:-CB)|CCls], DCL, DF, AF) :-
	split(A, H, B),
	standard_conj(B, SB),
	transform_cut_conj(SB, CB, true, DCL, DF1, AF1, true, _),
	transform_cut_cls(Cls, CCls, DCL, DF2, AF2),
	or(DF1, DF2, DF),
	or(AF1, AF2, AF).
transform_cut_disj(Disj, ('$cut_load'(IfLbl),CDisj), DCLbl, DF, AF, TF) :-
	contains_if(Disj), !,
	transform_cut_disj(Disj, CDisj, DCLbl, IfLbl, DF, AF, TF).
transform_cut_disj(Disj, CDisj, DCLbl, DF, AF, TF) :-
	transform_cut_disj(Disj, CDisj, DCLbl, _,     DF, AF, TF).
transform_cut_disj(fail, fail, _, _, false, false, _).
transform_cut_disj((A->B;Disj), (CA;CDisj), DCLbl, IfLbl, DF, AF, TF) :-
	transform_cut_conj(A, CA,   CA2, DCLbl, DF1, AF1, TF, MidTF),
	insert_cut(MidTF, IfLbl, CA2, CA3),
	transform_cut_conj(B, CA3, true, DCLbl, DF2, AF2, MidTF, _),
	transform_cut_disj(Disj, CDisj, DCLbl, IfLbl, DF3, AF3, TF),
	or(DF1, DF2, DF3, DF),
	or(AF1, AF2, AF3, AF).
transform_cut_disj((A;Disj), (CA;CDisj), DCLbl, IfLbl, DF, AF, TF) :-
	transform_cut_conj(A, CA, true, DCLbl, DF1, AF1, TF, _),
	transform_cut_disj(Disj, CDisj, DCLbl, IfLbl, DF2, AF2, TF),
	or(DF1, DF2, DF),
	or(AF1, AF2, AF).
transform_cut_conj(true, L, L, _, false, false, TF, TF).
transform_cut_conj((G,Conj), (G,CConj), L, DCL, DF, AF, InTF, OutTF) :-
	test(G), !,
	transform_cut_conj(Conj, CConj, L, DCL, DF, AF, InTF, OutTF).
transform_cut_conj((G,Conj), (CG,CConj), L, DCL, DF, AF, _InTF, OutTF) :-
	disj_p(G), !,
	transform_cut_disj(G, CG, DCL, DF1, AF1, false),
	transform_cut_conj(Conj, CConj, L, DCL, DF2, AF2, false, OutTF),
	or(DF1, DF2, DF),
	or(AF1, AF2, AF).
transform_cut_conj((!,Conj), CConj, L, DCL,true,true,InTF,OutTF) :-
	insert_cut(InTF, DCL, CConj, C2),
	transform_cut_conj(Conj, C2, L, DCL, _, _, InTF, OutTF).
transform_cut_conj((G,Conj), (G,CConj), L, DCL, DF, AF, _, OutTF) :-
	\+disj_p(G), \+test(G), \+G=!,
	transform_cut_conj(Conj, CConj, L, DCL, DF, AF, false, OutTF).
insert_cut( true, Lbl, ('$cut_shallow'(Lbl),Link), Link).
insert_cut(false, Lbl,    ('$cut_deep'(Lbl),Link), Link).
contains_if(((_A->_B);_)) :- !.
contains_if((_;D)) :- contains_if(D).
