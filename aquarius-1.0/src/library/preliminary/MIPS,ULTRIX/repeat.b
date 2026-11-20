:- bam_input.
procedure('# repeat'/0).
	entry('# repeat'/0,0).
	choice(1/2,[],l('# repeat'/0,1)).
label(l('# repeat'/0,1)).
	return.
