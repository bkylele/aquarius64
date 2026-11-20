# back_end/sources/misc/Makefile.m4 is part of Aquarius Prolog.
#
# Copyright (C) 1992-3 Ralph Clarke Haygood, Thomas W. Getzinger.

# Use this description file to make the Aquarius back-end.
#

###############################################################################
# Root targets:
#
# engine	Make the current version of the Aquarius back-end to run on
#		the current engine, generating code for the current target.
#		Make it using the current engine.
#
# target	Make assembly files for the current version of the Aquarius
#		back-end to run on the current target, generating code for
#		the current target.  Make it using the current engine.
#
# check		Report what commands will be executed to bring the current
#		version of the back-end for the current target up to date.
#		This is similar to "make -n", but works better (because
#		"make -n" doesn't work the way we have the makefile set up).
#
# release	Release the files for the current version of the Aquarius
#		back-end for the current target to the released directory.
#
# install	Install the files for the current version of the Aquarius
#		back-end for the current target/engine.  The target and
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
# to make the back-end.
###############################################################################

include(`include/Makefile.m4')


###############################################################################
# Define the top-level targets for this makefile, as described above.
###############################################################################

iftarget(
target: ${TARGETV}/back_end.${TARGET}.s.Z,
`engine: ${TARGETV}/back_end.${ENGINE},${AQ_TARGET_PROLOG}'

target:
	make -f Makefile.target)

ifcheck(,check:
	make -f Makefile.check ${TARGETV}/*.stamp
	make -n -f Makefile.check \
		${TARGETV}/back_end.${TARGETP})

make_source()
include_source( misc,   Makefile.m4)
include_source( misc,   compile.back_end.QUINTUS2)
include_source( misc,   compile.back_end.QUINTUS3)
include_source( Prolog, AQUARIUS_comp_head.pl)
include_source( Prolog, QUINTUS2_comp_head.pl)
include_source( Prolog, QUINTUS3_comp_head.pl)
include_source( Prolog, arithmetic.cpp)
include_source( Prolog, b_to_i1.cpp)
include_source( Prolog, back_end.cpp)
include_source( Prolog, back_end.h)
include_source( Prolog, conditional.cpp)
include_source( Prolog, i1_to_i2.cpp)
include_source( Prolog, i2_to_i3.cpp)
include_source( Prolog, i3_to_i4.cpp)
include_source( Prolog, i4_to_i5.cpp)
include_source( Prolog, macros.cpp)
include_source( Prolog, output.cpp)
include_source( Prolog, peephole.cpp)
include_source( Prolog, procedural.cpp)
include_source( Prolog, top.cpp)
include_source( Prolog, unification.cpp)
end_make_source()

release:
	rm -f released/${TARGET}/back_end.${TARGET}*.o.Z
	cp ${TARGETV}/back_end.${TARGET}*.o \
		released/${TARGET}
	compress released/${TARGET}/back_end.${TARGET}*.o

install:
	rm -f installed/${TARGET}/back_end.${ENGINE},${AQ_TARGET_PROLOG}
	cp ${TARGETV}/back_end.${ENGINE},${AQ_TARGET_PROLOG} \
		installed/${TARGET}

first_install:
	rm -f installed/${TARGET}/back_end.${TARGET}*.o
	cp released/${TARGET}/back_end.${TARGET}*.o.Z \
		installed/${TARGET}
	uncompress installed/${TARGET}/back_end.${TARGET}*.o.Z
	${APC} -o installed/${TARGET}/back_end.${TARGET},${AQ_TARGET_PROLOG} \
		installed/${TARGET}/back_end.${TARGET}*.o
	rm -f installed/${TARGET}/back_end.${TARGET}*.o

clean:
	echo "Error: That target is not implemented yet"


###############################################################################
# Now for the various rules and dependencies used to make the back-end.
###############################################################################

${TARGETV}/back_end.${ENGINE},AQUARIUS: \
		${TARGETV}/back_end.${ENGINE}.o \
		${AQ_ROOT_DIR}/library/${AQ_TARGET_VERSION}/${ENGINE}/*.o \
		${AQ_ROOT_DIR}/manager/${AQ_TARGET_VERSION}/${TARGET}/*.o
	if test -f ${APC0} ; then \
	  ${APC} -vr ${AQ_TARGET_VERSION} \
		-o ${TARGETV}/back_end.${ENGINE},AQUARIUS \
		${TARGETV}/back_end.${ENGINE}*.o ; \
	else \
	  echo "Please execute make in apc directory first" ; \
	fi

${TARGETV}/back_end.${ENGINE},QUINTUS2 \
${TARGETV}/back_end.${ENGINE},QUINTUS3: \
		${TARGETV}/back_end.pl \
		sources/Prolog/${AQ_ENGINE_PROLOG}_comp_head.pl \
		sources/misc/compile.back_end.${AQ_ENGINE_PROLOG}
	if test -f ${TOP_LEVEL} ; then \
	  cd ${TARGETV} ; \
	  ( cat ../../sources/Prolog/${AQ_TARGET_PROLOG}_comp_head.pl \
		back_end.pl \
	  ; echo ":- prolog_flag(character_escapes, _, off)." ) \
	  > tmp.${ENGINEP}.pl ; \
	  ${TOP_LEVEL} \
		tmp.${ENGINEP}.pl \
		back_end.${ENGINE},${AQ_ENGINE_PROLOG} \
		< ../../sources/misc/compile.back_end.${AQ_ENGINE_PROLOG} ; \
	  rm -f tmp.${ENGINEP}.pl ; \
	else \
	  echo "Please execute make in top_level first" ; \
	fi

${TARGETV}/back_end.${ENGINE}.o: \
		${TARGETV}/back_end.${ENGINE}.s.Z
	cd ${TARGETV} ; \
	rm -f back_end.${ENGINE}*.o ; \
	zcat back_end.${ENGINE}.s.Z > back_end.${ENGINE}.s ; \
	${APC} -vr ${AQ_ENGINE_VERSION} \
		-to back_end.${ENGINE}.s ; \
	rm -f back_end.${ENGINE}.s

${TARGETV}/back_end.back_end_host().s.Z: \
		${TARGETV}/back_end.back_end_host().b.Z \
		${AQ_ROOT_DIR}/library/${AQ_TARGET_VERSION}/back_end_host()/library.x
	cd ${TARGETV} ; \
	rm -f back_end.back_end_host().s ; \
	zcat back_end.back_end_host().b.Z > back_end.back_end_host().b ; \
	${APC} -vr ${AQ_ENGINE_VERSION} \
		-x ${AQ_ROOT_DIR}/library/${AQ_TARGET_VERSION}/back_end_host()/library.x \
		-ts back_end.back_end_host().b ; \
	compress -f back_end.back_end_host().s ; \
	rm -f back_end.back_end_host().b

${TARGETV}/back_end.back_end_host().b.Z: \
		${TARGETV}/back_end.pl \
		sources/Prolog/${AQ_TARGET_PROLOG}_comp_head.pl
	cd ${TARGETV} ; \
	rm -f back_end.back_end_host().pl ; \
	( cat ../../sources/Prolog/${AQ_TARGET_PROLOG}_comp_head.pl \
		back_end.pl \
	; echo ":- prolog_flag(character_escapes, _, off)." ) \
	> back_end.back_end_host().pl ; \
	${APC} -vr ${AQ_ENGINE_VERSION} \
		-tb back_end.back_end_host().pl ; \
	compress -f back_end.back_end_host().b ; \
	rm -f back_end.back_end_host().pl

BACK_END_SOURCES = \
		${TARGETV}/top.pl \
		${TARGETV}/b_to_i1.pl \
		${TARGETV}/procedural.pl \
		${TARGETV}/conditional.pl \
		${TARGETV}/unification.pl \
		${TARGETV}/arithmetic.pl \
		${TARGETV}/i1_to_i2.pl \
		${TARGETV}/i2_to_i3.pl \
		${TARGETV}/i3_to_i4.pl \
		${TARGETV}/i4_to_i5.pl \
		${TARGETV}/peephole.pl \
		${TARGETV}/output.pl \
		${TARGETV}/macros.pl

${TARGETV}/back_end.pl: \
		${BACK_END_SOURCES}
	${PREPROCESSOR} \
		${BACK_END_SOURCES} > \
		${TARGETV}/back_end.pl

make_bpl(top)
make_bpl(b_to_i1)
make_bpl(procedural)
make_bpl(conditional)
make_bpl(unification)
make_bpl(arithmetic)
make_bpl(i1_to_i2)
make_bpl(i2_to_i3)
make_bpl(i3_to_i4)
make_bpl(i4_to_i5)
make_bpl(peephole)
make_bpl(output)
make_bpl(macros)

