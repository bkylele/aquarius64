# Documentation/user_manual/Makefile is part of Aquarius Prolog.
#
# Copyright (C) 1992 Ralph Clarke Haygood.


# Root targets:
#
# user_manual.ps	make user manual in PostScript.


SHELL = /bin/sh


user_manual.ps: sources/initialize.troff \
		sources/title_page.troff \
		sources/preface.troff \
		sources/introduction.troff \
		sources/compiling.troff \
		sources/load.troff \
		sources/syntax.troff \
		sources/errors.troff \
		sources/control.troff \
		sources/terms.troff \
		sources/comparison.troff \
		sources/arithmetic.troff \
		sources/input_output.troff \
		sources/state.troff \
		sources/databases.troff \
		sources/clause_database.troff \
		sources/internal_database.troff \
		sources/sets.troff \
		sources/grammar.troff \
		sources/destructive.troff \
		sources/unix.troff \
		sources/memory.troff \
		sources/limits.troff \
		sources/improvements.troff \
		sources/contents.troff
	(cd sources ; \
	 cat title_page.troff \
	     preface.troff \
	     introduction.troff \
	     compiling.troff \
	     load.troff \
	     syntax.troff \
	     errors.troff \
	     control.troff \
	     terms.troff \
	     comparison.troff \
	     arithmetic.troff \
	     input_output.troff \
	     state.troff \
	     databases.troff \
	     clause_database.troff \
	     internal_database.troff \
	     sets.troff \
	     grammar.troff \
	     destructive.troff \
	     unix.troff \
	     memory.troff \
	     limits.troff \
	     improvements.troff \
	     contents.troff | \
	 groff -me - | \
	 psrev > ../user_manual.ps)

sources/compiling.troff: sources/compiling.tbl
	(cd sources ; \
	 tbl < compiling.tbl > compiling.troff)
