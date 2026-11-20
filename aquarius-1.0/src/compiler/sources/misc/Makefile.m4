# compiler/sources/misc/Makefile.m4 is part of Aquarius Prolog.
#
# Copyright (C) 1992-3 Ralph Clarke Haygood, Thomas W. Getzinger.

# Use this description file to make the Aquarius compiler.


###############################################################################
# Root targets:
#
# source	Make the source files current with respect to the RCS versions.
#
# engine	Make the current version of the Aquarius compiler to run on
#		the current engine, generating code for the current target.
#		Make it using the current engine.
#
# target	Make assembly files for the current version of the Aquarius
#		compiler to run on the current target, generating code for
#		the current target.  Make it using the current engine.
#
# check		Report what commands will be executed to bring the current
#		version of the compiler for the current target up to date.
#		This is similar to "make -n", but works better (because
#		"make -n" doesn't work the way we have the makefile set up).
#
# release	Release the files for the current version of the Aquarius
#		compiler for the current target to the released directory.
#
# install	Install the files for the current version of the Aquarius
#		compiler for the current target/engine.  The target and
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
# to make the compiler.
###############################################################################

include(`include/Makefile.m4')


###############################################################################
# Define the top-level targets for this makefile, as described above.
###############################################################################

iftarget(
target: ${TARGETV}/compiler.${TARGETP}.s.Z,
`engine: ${TARGETV}/compiler.${ENGINE},${AQ_TARGET_PROLOG}'

target:
	make -f Makefile.target)

ifcheck(,check:
	make -f Makefile.check ${TARGETV}/*.stamp
	make -n -f Makefile.check \
		${TARGETV}/back_end.${TARGETP})

make_source()
include_source( misc,   Makefile.m4)
include_source( misc,   compile.compiler.QUINTUS2)
include_source( misc,   compile.compiler.QUINTUS3)
include_source( Prolog, AQUARIUS_comp_head.pl)
include_source( Prolog, QUINTUS2_comp_head.pl)
include_source( Prolog, QUINTUS3_comp_head.pl)
include_source( Prolog, absdom_aliasing.cpp)
include_source( Prolog, absdom_aquarius.cpp)
include_source( Prolog, absdom_mode.cpp)
include_source( Prolog, absdom_product.cpp)
include_source( Prolog, aiutil.cpp)
include_source( Prolog, analyze.cpp)
include_source( Prolog, clause_code.cpp)
include_source( Prolog, compile.cpp)
include_source( Prolog, compile_options.h)
include_source( Prolog, con_check.cpp)
include_source( Prolog, conditions.cpp)
include_source( Prolog, copyright.pl)
include_source( Prolog, expression.cpp)
include_source( Prolog, factor.cpp)
include_source( Prolog, fail.cpp)
include_source( Prolog, flatten.cpp)
include_source( Prolog, inline.cpp)
include_source( Prolog, multiple.cpp)
include_source( Prolog, mutex.cpp)
include_source( Prolog, peephole.cpp)
include_source( Prolog, preamble.cpp)
include_source( Prolog, proc_code.cpp)
include_source( Prolog, regalloc.cpp)
include_source( Prolog, segment.cpp)
include_source( Prolog, selection.cpp)
include_source( Prolog, standard.cpp)
include_source( Prolog, synonym.cpp)
include_source( Prolog, tables.cpp)
include_source( Prolog, testset.cpp)
include_source( Prolog, transform_cut.cpp)
include_source( Prolog, unify.cpp)
include_source( Prolog, utility.cpp)
include_source( Prolog, version.pl)
end_make_source()

release:
	rm -f released/${TARGET}/compiler.${TARGETP}*.o.Z
	cp ${TARGETV}/compiler.${TARGETP}*.o \
		released/${TARGET}
	compress released/${TARGET}/compiler.${TARGETP}*.o

install:
	rm -f installed/${TARGET}/compiler.${ENGINE},${AQ_TARGET_PROLOG}
	cp ${TARGETV}/compiler.${ENGINE},${AQ_TARGET_PROLOG} \
		installed/${TARGET}

first_install:
	rm -f installed/${TARGET}/compiler.${TARGETP}
	cp released/${TARGET}/compiler.${TARGETP}*.o.Z \
		installed/${TARGET}
	cd installed/${TARGET} ; \
	uncompress compiler.${TARGETP}*.o.Z ; \
	${APC} -o compiler.${TARGETP} \
		compiler.${TARGETP}*.o ; \
	rm -f compiler.${TARGETP}*.o

clean:
	echo "Error: That target is not implemented yet"


###############################################################################
# Now for the various rules and dependencies used to make the above.
###############################################################################

${TARGETV}/compiler.${ENGINE},AQUARIUS: \
		${TARGETV}/compiler.${ENGINE},${AQ_TARGET_PROLOG}.o \
		${AQ_ROOT_DIR}/library/${AQ_TARGET_VERSION}/${ENGINE}/*.o \
		${AQ_ROOT_DIR}/manager/${AQ_TARGET_VERSION}/${TARGET}/*.o
	if test -f ${APC0} ; then \
	  cd ${TARGETV} ; \
	  ${APC} -vr ${AQ_TARGET_VERSION} \
		-o compiler.${ENGINE},${AQ_TARGET_PROLOG} \
		compiler.${ENGINE},${AQ_TARGET_PROLOG}*.o ; \
	else \
	  echo "Please execute make in apc directory first" ; \
	fi

${TARGETV}/compiler.${ENGINE},QUINTUS2 \
${TARGETV}/compiler.${ENGINE},QUINTUS3: \
		sources/Prolog/${AQ_ENGINE_PROLOG}_comp_head.pl \
		${TARGETV}/compiler.pl \
		sources/misc/compile.compiler.${AQ_ENGINE_PROLOG}
	if test -f ${TOP_LEVEL} ; then \
	  cd ${TARGETV} ; \
	  cat ../../sources/Prolog/${AQ_ENGINE_PROLOG}_comp_head.pl \
		compiler.pl \
		> tmp.com.${ENGINE},${AQ_ENGINE_PROLOG}.pl ; \
	  ${TOP_LEVEL} \
		tmp.com.${ENGINE},${AQ_ENGINE_PROLOG}.pl \
	        compiler.${ENGINE},${AQ_ENGINE_PROLOG} \
		< ../../sources/misc/compile.compiler.${AQ_ENGINE_PROLOG} ; \
	  rm -f tmp.com.${ENGINE},${AQ_ENGINE_PROLOG}.pl ; \
	else \
	  echo "Please execute make in top_level first" ; \
	fi

${TARGETV}/compiler.${ENGINE},${AQ_TARGET_PROLOG}.o: \
		${TARGETV}/compiler.${ENGINE},${AQ_TARGET_PROLOG}.s.Z
	if test -f ${APC0} ; then \
	  rm -f ${TARGETV}/compiler.${ENGINE},${AQ_TARGET_PROLOG}*.o ; \
	  cd ${TARGETV} ; \
	  zcat compiler.${ENGINE},${AQ_TARGET_PROLOG}.s.Z > \
		compiler.${ENGINE},${AQ_TARGET_PROLOG}.s ; \
	  ${APC} -vr ${AQ_ENGINE_VERSION} \
		-to compiler.${ENGINE},${AQ_TARGET_PROLOG}.s ; \
	  rm -f compiler.${ENGINE},${AQ_TARGET_PROLOG}.s ; \
	else \
	  echo "Please execute make in apc directory first" ; \
	fi

${TARGETV}/compiler.${TARGET},QUINTUS2.s.Z \
${TARGETV}/compiler.${TARGET},QUINTUS3.s.Z:

${TARGETV}/compiler.${TARGET},AQUARIUS.s.Z: \
		${TARGETV}/compiler.back_end_host(),${AQ_TARGET_PROLOG}.b.Z \
		${AQ_ROOT_DIR}/library/${TARGETV}/library.x
	if test -f ${APC0} ; then \
	  cd ${TARGETV} ; \
	  zcat compiler.back_end_host(),${AQ_TARGET_PROLOG}.b.Z > \
		compiler.back_end_host(),${AQ_TARGET_PROLOG}.b ; \
	  ${APC} -vr ${AQ_ENGINE_VERSION} \
		-x ${AQ_ROOT_DIR}/library/${TARGETV}/library.x \
		-ts compiler.back_end_host(),${AQ_TARGET_PROLOG}.b ; \
	  rm -f compiler.back_end_host(),${AQ_TARGET_PROLOG}.b ; \
	  compress -f compiler.back_end_host(),${AQ_TARGET_PROLOG}.s ; \
	else \
	  echo "Please execute make in apc directory first" ; \
	fi

${TARGETV}/compiler.back_end_host(),${AQ_TARGET_PROLOG}.b.Z: \
		sources/Prolog/${AQ_TARGET_PROLOG}_comp_head.pl \
		${TARGETV}/compiler.pl
	if test -f ${APC0} ; then \
	  cd ${TARGETV} ; \
	  cat ../../sources/Prolog/${AQ_TARGET_PROLOG}_comp_head.pl \
		compiler.pl \
		> tmp.com.back_end_host(),${AQ_TARGET_PROLOG}.pl ; \
	  ${APC} -vr ${AQ_ENGINE_VERSION} \
		-tb tmp.com.back_end_host(),${AQ_TARGET_PROLOG}.pl ; \
	  compress -cf tmp.com.back_end_host(),${AQ_TARGET_PROLOG}.b > \
		compiler.back_end_host(),${AQ_TARGET_PROLOG}.b.Z ; \
	  rm -f tmp.com.back_end_host(),${AQ_TARGET_PROLOG}.pl \
		tmp.com.back_end_host(),${AQ_TARGET_PROLOG}.b ; \
	else \
	  echo "Please execute make in apc directory first" ; \
	fi

COMPILER_SOURCES = \
		sources/Prolog/copyright.pl \
		sources/Prolog/version.pl \
		${TARGETV}/compile.pl \
		${TARGETV}/utility.pl \
		${TARGETV}/con_check.pl \
		${TARGETV}/tables.pl \
		${TARGETV}/mutex.pl \
		${TARGETV}/conditions.pl \
		${TARGETV}/multiple.pl \
		${TARGETV}/analyze.pl \
		${TARGETV}/fail.pl \
		${TARGETV}/absdom_aquarius.pl \
		${TARGETV}/absdom_product.pl \
		${TARGETV}/aiutil.pl \
		${TARGETV}/preamble.pl \
		${TARGETV}/expression.pl \
		${TARGETV}/transform_cut.pl \
		${TARGETV}/factor.pl \
		${TARGETV}/standard.pl \
		${TARGETV}/flatten.pl \
		${TARGETV}/inline.pl \
		${TARGETV}/segment.pl \
		${TARGETV}/selection.pl \
		${TARGETV}/peephole.pl \
		${TARGETV}/synonym.pl \
		${TARGETV}/proc_code.pl \
		${TARGETV}/testset.pl \
		${TARGETV}/clause_code.pl \
		${TARGETV}/regalloc.pl \
		${TARGETV}/unify.pl

${TARGETV}/compiler.pl: \
		${COMPILER_SOURCES}
	${PREPROCESSOR} ${COMPILER_SOURCES} > ${TARGETV}/compiler.pl

make_cpl(absdom_aquarius)
make_cpl(absdom_product,absdom_aliasing,absdom_mode)
make_cpl(aiutil)
make_cpl(analyze)
make_cpl(clause_code)
make_cpl(compile)
make_cpl(con_check)
make_cpl(conditions)
make_cpl(expression)
make_cpl(factor)
make_cpl(fail)
make_cpl(flatten)
make_cpl(inline)
make_cpl(multiple)
make_cpl(mutex)
make_cpl(peephole)
make_cpl(preamble)
make_cpl(proc_code)
make_cpl(regalloc)
make_cpl(segment)
make_cpl(selection)
make_cpl(standard)
make_cpl(synonym)
make_cpl(tables)
make_cpl(testset)
make_cpl(transform_cut)
make_cpl(unify)
make_cpl(utility)
