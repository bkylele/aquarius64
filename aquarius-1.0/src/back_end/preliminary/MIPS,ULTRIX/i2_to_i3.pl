i2_to_i3(I2_items, I3_items) :-
	i2_to_i3(I2_items, I3_items, []).
i2_to_i3([]) -->
	{true}.
i2_to_i3([sw(X, Y), lw(X, Y)|Items]) --> !,
	[sw(X, Y)],
	i2_to_i3(Items).
i2_to_i3([sw(X, Y), lw(Z, Y)|Items]) --> !,
	[sw(X, Y),
	 move(Z, X)],
	i2_to_i3(Items).
i2_to_i3([addu(X, X, Y)|Items]) --> !,
	[addu(X, Y)],
	i2_to_i3(Items).
i2_to_i3([subu(X, X, Y)|Items]) --> !,
	[subu(X, Y)],
	i2_to_i3(Items).
i2_to_i3([and(X, X, Y)|Items]) --> !,
	[and(X, Y)],
	i2_to_i3(Items).
i2_to_i3([div(X, X, Y)|Items]) --> !,
	[div(X, Y)],
	i2_to_i3(Items).
i2_to_i3([xor(X, X, Y)|Items]) --> !,
	[xor(X, Y)],
	i2_to_i3(Items).
i2_to_i3([mul(X, X, Y)|Items]) --> !,
	[mul(X, Y)],
	i2_to_i3(Items).
i2_to_i3([or(X, X, Y)|Items]) --> !,
	[or(X, Y)],
	i2_to_i3(Items).
i2_to_i3([rem(X, X, Y)|Items]) --> !,
	[rem(X, Y)],
	i2_to_i3(Items).
i2_to_i3([sll(X, X, Y)|Items]) --> !,
	[sll(X, Y)],
	i2_to_i3(Items).
i2_to_i3([sra(X, X, Y)|Items]) --> !,
	[sra(X, Y)],
	i2_to_i3(Items).
i2_to_i3([srl(X, X, Y)|Items]) --> !,
	[srl(X, Y)],
	i2_to_i3(Items).
i2_to_i3([Item|Items]) -->
	[Item],
	i2_to_i3(Items).
