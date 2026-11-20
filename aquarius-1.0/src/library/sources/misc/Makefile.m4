# library/sources/misc/Makefile.m4 is part of Aquarius Prolog.
#
# Copyright (C) 1992-3 Ralph Clarke Haygood, Thomas W. Getzinger.

# Use this description file to make the Aquarius library.
#

###############################################################################
# Root targets:
#
# engine	Make the current version of the Aquarius library to run on
#		the current engine.
#
# target	Make assembly files for the current version of the Aquarius
#		library to run on the current target.
#
# check		Report what commands will be executed to bring the current
#		version of the library for the current target up to date.
#		This is similar to "make -n", but works better (because
#		"make -n" doesn't work the way we have the makefile set up).
#
# release	Release the files for the current version of the Aquarius
#		library for the current target to the released directory.
#
# install	Install the files for the current version of the Aquarius
#		library for the current target/engine.  The target and
#		engine must be the same for this to work.
#
# clean		???????
###############################################################################

###############################################################################
# Environment variables:
#
# AQ_ENGINE_PROC	This identifies the processor type for the engine
#			(e.g., MC68020 for 68K family processors).
#
# AQ_ENGINE_OS		This identifies the engine's operating system
#			(e.g., HPUX for HP-UX, SUNOS for SunOS)
#
# AQ_ENGINE_VERSION	This identifies the version of Aquarius to use on
#			the engine (e.g., installed, preliminary).
#
# AQ_ENGINE_PROLOG	This identifies the Prolog under which the version
#			of Aquarius on the engine is running (e.g., AQUARIUS,
#			QUINTUS2).
#
# AQ_TARGET_PROC	This identifies the processor type for the target.
#
# AQ_TARGET_OS		This identifies the target's operating system.
#
# AQ_TARGET_VERSION	This identifies the version of Aquarius that is being
#			made.
###############################################################################


###############################################################################
# Define symbols for the engine and target, and for the various tools used
# to make the library.
###############################################################################

include(`include/Makefile.m4')


###############################################################################
# Define the top-level targets for this makefile, as described above.
###############################################################################

iftarget(
target:	${AQ_TARGET_VERSION}/${TARGET}/modal_entries.pl \
	${AQ_TARGET_VERSION}/${TARGET}/library.x \
	${AQ_TARGET_VERSION}/${TARGET}/library.s.Z,
engine:	${AQ_TARGET_VERSION}/${TARGET}/modal_entries.pl \
	${AQ_TARGET_VERSION}/${TARGET}/library.x \
	${AQ_TARGET_VERSION}/${TARGET}/library.o \
	${AQ_TARGET_VERSION}/${TARGET}/foreigns.o

target:
	make -f Makefile.target)

ifcheck(,check:
	make -f Makefile.check ${AQ_TARGET_VERSION}/${TARGET}/*.stamp
	make -n -f Makefile.check \
		${AQ_TARGET_VERSION}/${TARGET}/library.o \
	  	${AQ_TARGET_VERSION}/${TARGET}/foreigns.o)

make_release_etc()
release_etc(modal_entries.pl)
release_etc(library.x)
release_etc(library*.o)
release_etc(foreigns.o)
end_make_release_etc()

make_source()
include_source( misc,     Makefile.m4)
include_source( Prolog,   arithmetic.cpp)
include_source( Prolog,   choice_points_modes.pl)
include_source( Prolog,   comparison.cpp)
include_source( Prolog,   comparison_macros.cpp)
include_source( Prolog,   comparison_modal_entry.pl)
include_source( Prolog,   comparison_modes.pl)
include_source( Prolog,   control.cpp)
include_source( Prolog,   control_macros.cpp)
include_source( Prolog,   control_modes.pl)
include_source( Prolog,   copy_modes.pl)
include_source( Prolog,   databases.cpp)
include_source( Prolog,   databases_macros.cpp)
include_source( Prolog,   databases_modal_entry.pl)
include_source( Prolog,   databases_modes.pl)
include_source( Prolog,   destructive.cpp)
include_source( Prolog,   destructive_macros.cpp)
include_source( Prolog,   errors.cpp)
include_source( Prolog,   for_compiler.cpp)
include_source( Prolog,   foreign.cpp)
include_source( Prolog,   foreign_modes.pl)
include_source( Prolog,   foreigns.cpp)
include_source( Prolog,   garbage_collect.cpp)
include_source( Prolog,   garbage_collect_mode.pl)
include_source( Prolog,   grammar.cpp)
include_source( Prolog,   init.cpp)
include_source( Prolog,   input_output.cpp)
include_source( Prolog,   input_output_modal_entry.pl)
include_source( Prolog,   input_output_modes.pl)
include_source( Prolog,   is_built_in.cpp)
include_source( Prolog,   load.cpp)
include_source( Prolog,   operators.cpp)
include_source( Prolog,   operators_macros.cpp)
include_source( Prolog,   repeat_mode.pl)
include_source( Prolog,   sets.cpp)
include_source( Prolog,   sets_modal_entry.pl)
include_source( Prolog,   state.cpp)
include_source( Prolog,   streams.cpp)
include_source( Prolog,   streams_macros.cpp)
include_source( Prolog,   terms.cpp)
include_source( Prolog,   terms_macros.cpp)
include_source( Prolog,   terms_modal_entry.pl)
include_source( Prolog,   terms_modes.pl)
include_source( Prolog,   unix.cpp)
include_source( C,        foreigns.c)
include_source( Assembly, choice_points.cpp)
include_source( Assembly, comparison.cpp)
include_source( Assembly, control.cpp)
include_source( Assembly, copy.cpp)
include_source( Assembly, databases.cpp)
include_source( Assembly, foreign.cpp)
include_source( Assembly, foreigns.cpp)
include_source( Assembly, garbage_collect.cpp)
include_source( Assembly, input_output.cpp)
include_source( Assembly, repeat.cpp)
include_source( Assembly, terms.cpp)
end_make_source()

clean:
	echo "Error: That target is not implemented yet"


###############################################################################
# Now for the various rules and dependencies used to make the library.
###############################################################################

${AQ_TARGET_VERSION}/${TARGET}/modal_entries.pl: \
		sources/Prolog/comparison_modal_entry.pl \
		sources/Prolog/databases_modal_entry.pl \
		sources/Prolog/input_output_modal_entry.pl \
		sources/Prolog/sets_modal_entry.pl \
		sources/Prolog/terms_modal_entry.pl
	cat sources/Prolog/comparison_modal_entry.pl \
	    sources/Prolog/databases_modal_entry.pl \
	    sources/Prolog/input_output_modal_entry.pl \
	    sources/Prolog/sets_modal_entry.pl \
	    sources/Prolog/terms_modal_entry.pl \
	> ${AQ_TARGET_VERSION}/${TARGET}/modal_entries.pl

${AQ_TARGET_VERSION}/${TARGET}/library.o: \
		${AQ_TARGET_VERSION}/${TARGET}/library.s.Z
	if test -f ${APC0} ; then \
	  cd ${AQ_TARGET_VERSION}/${TARGET} ; \
	  rm -f library*.o ; \
	  zcat library.s.Z > library.s ; \
	  ${APC} -vr ${AQ_ENGINE_VERSION} -to library.s ; \
	  rm -f library.s ; \
	else \
	  echo "Please execute make in apc directory first" ; \
	fi

${AQ_TARGET_VERSION}/${TARGET}/library.x: \
		${AQ_TARGET_VERSION}/${TARGET}/library.x.stamp ;
${AQ_TARGET_VERSION}/${TARGET}/library.x.stamp \
make_s(library,yes,-l -nx,`	  ${UPDATE} tmp.library.x library.x ; \
	  touch library.x.stamp ; \')
include_as(choice_points)
include_as(comparison)
include_as(control)
include_as(copy)
include_as(databases)
include_as(foreign)
include_as(foreigns)
include_as(garbage_collect)
include_as(input_output)
include_as(repeat)
include_as(terms)
end_make_s()

${AQ_TARGET_VERSION}/${TARGET}/library.b.Z: \
		${AQ_TARGET_VERSION}/${TARGET}/library.pl
	if test -f ${APC0} ; then \
	  cd ${AQ_TARGET_VERSION}/${TARGET} ; \
	  ${APC} -vr ${AQ_ENGINE_VERSION} -tb library.pl ; \
	  compress -f library.b ; \
	else \
	  echo "Please execute make in apc directory first" ; \
	fi

make_pl(library)
include_source_pl(choice_points_modes)
include_source_pl(comparison_modes)
include_source_pl(control_modes)
include_source_pl(copy_modes)
include_source_pl(databases_modes)
include_source_pl(foreign_modes)
include_source_pl(garbage_collect_mode)
include_source_pl(input_output_modes)
include_source_pl(repeat_mode)
include_source_pl(terms_modes)
include_pl(comparison_macros)
include_pl(control_macros)
include_pl(databases_macros)
include_pl(destructive_macros)
include_pl(operators_macros)
include_pl(streams_macros)
include_pl(terms_macros)
include_pl(arithmetic)
include_pl(comparison)
include_pl(control)
include_pl(databases)
include_pl(destructive)
include_pl(errors)
include_pl(for_compiler)
include_pl(foreign)
include_pl(foreigns)
include_pl(garbage_collect)
include_pl(grammar)
include_pl(init)
include_pl(input_output)
include_pl(is_built_in)
include_pl(load)
include_pl(operators)
include_pl(sets)
include_pl(state)
include_pl(streams)
include_pl(terms)
include_pl(unix)
end_make_pl()

compile_c(foreigns)

end_make()
