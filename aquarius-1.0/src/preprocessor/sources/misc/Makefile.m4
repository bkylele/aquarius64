# preprocessor/sources/misc/Makefile.m4 is part of Aquarius Prolog.
#
# Copyright (C) 1992-3 Thomas W. Getzinger.

# Use this description file to make the Aquarius EDCG preprocessor.


###############################################################################
# Root targets:
#
# engine	Make the current version of the Aquarius preprocessor to run on
#		the current engine.  Make it using the current engine.
#
# target	Make assembly files for the current version of the Aquarius
#		preprocessor to run on the current target.  Make it using the
#		current engine.
#
# check		Report what commands will be executed to bring the current
#		version of the preprocessor for the current target up to date.
#		This is similar to "make -n", but works better (because
#		"make -n" doesn't work the way we have the makefile set up).
#
# release	Release the files for the current version of the Aquarius
#		preprocessor for the current target to the released directory.
#
# install	Install the files for the current version of the Aquarius
#		preprocessor for the current target/engine.  The target and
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
# to make the preprocessor.
###############################################################################

include(`include/Makefile.m4')


###############################################################################
# Define the top-level targets for this makefile, as described above.
###############################################################################


iftarget(
target: ${AQ_TARGET_VERSION}/preprocessor.${TARGETP}.s.Z,
`engine: ${AQ_TARGET_VERSION}/preprocessor.${ENGINE},${AQ_TARGET_PROLOG}'

target:
	make -f Makefile.target)

ifcheck(,check:
	make -f Makefile.check ${TARGETV}/*.stamp
	make -n -f Makefile.check \
	     ${AQ_TARGET_VERSION}/preprocessor.${ENGINE},${AQ_TARGET_PROLOG})

make_source()
include_source( misc,   Makefile.m4)
include_source( misc,   compile.preprocessor.AQUARIUS)
include_source( misc,   compile.preprocessor.QUINTUS2)
include_source( misc,   compile.preprocessor.QUINTUS3)
include_source( Prolog, accumulator.pl)
include_source( Prolog, preprocessor.pl)
end_make_source()

release:
	rm -f released/preprocessor.${ENGINE},${AQ_TARGET_PROLOG}*.o.Z
	cp ${AQ_TARGET_VERSION}/preprocessor.${ENGINE},${AQ_TARGET_PROLOG}*.o \
		released
	compress released/preprocessor.${ENGINE},${AQ_TARGET_PROLOG}*.o

install:
	rm -f installed/preprocessor.${ENGINE},${AQ_TARGET_PROLOG}
	cp ${AQ_TARGET_VERSION}/preprocessor.${ENGINE},${AQ_TARGET_PROLOG} \
		installed

first_install:
	rm -f installed/preprocessor.${ENGINE},${AQ_TARGET_PROLOG}
	cp released/preprocessor.${ENGINE},${AQ_TARGET_PROLOG}*.o.Z \
		installed
	uncompress installed/preprocessor.${ENGINE},${AQ_TARGET_PROLOG}*.o.Z
	${APC} -o installed/preprocessor.${ENGINE},${AQ_TARGET_PROLOG} \
	         installed/preprocessor.${ENGINE},${AQ_TARGET_PROLOG}*.o
	rm -f installed/preprocessor.${ENGINE},${AQ_TARGET_PROLOG}*.o

clean:
	echo "Error: That target is not implemented yet"


###############################################################################
# Now for the various rules and dependencies used to make the above.
###############################################################################

${AQ_TARGET_VERSION}/preprocessor.${TARGET},QUINTUS2 \
${AQ_TARGET_VERSION}/preprocessor.${TARGET},QUINTUS3: \
		sources/misc/compile.preprocessor.${AQ_TARGET_PROLOG} \
		sources/Prolog/accumulator.pl \
		sources/Prolog/preprocessor.pl
	if test ${TARGET} = ${ENGINE} ; then \
	  if test -f ${TOP_LEVEL} ; then \
	    cd ${AQ_TARGET_VERSION} ; \
	    ${TOP_LEVEL} \
		../sources/Prolog/accumulator.pl \
		../sources/Prolog/preprocessor.pl \
		preprocessor.${TARGETP} \
		< ../sources/misc/compile.preprocessor.${AQ_TARGET_PROLOG} ; \
	  else \
	    echo "Please execute make in top_level first" ; \
	  fi ; \
	fi

${AQ_TARGET_VERSION}/preprocessor.${TARGET},AQUARIUS: \
		${AQ_TARGET_VERSION}/preprocessor.${TARGETP}.o \
		${AQ_ROOT_DIR}/library/${AQ_TARGET_VERSION}/${ENGINE}/*.o \
		${AQ_ROOT_DIR}/manager/${AQ_TARGET_VERSION}/${ENGINE}/*.o
	if test -f ${APC0} ; then \
	  ${APC} -vr ${AQ_TARGET_VERSION} \
		-o ${AQ_TARGET_VERSION}/preprocessor.${TARGETP} \
		${AQ_TARGET_VERSION}/preprocessor.${TARGETP}*.o ; \
	else \
	  echo "Please execute make in apc directory first" ; \
	fi

${AQ_TARGET_VERSION}/preprocessor.${TARGETP}.o: \
		${AQ_TARGET_VERSION}/preprocessor.${TARGETP}.s.Z
	if test -f ${APC0} ; then \
	  rm -f ${AQ_TARGET_VERSION}/preprocessor.${TARGETP}*.o ; \
	  cd ${AQ_TARGET_VERSION} ; \
	  zcat preprocessor.${TARGETP}.s.Z > preprocessor.${TARGETP}.s ; \
	  ${APC} -vr ${AQ_ENGINE_VERSION} \
		-to preprocessor.${TARGETP}.s ; \
	  rm -f preprocessor.${TARGETP}.s ; \
	else \
	  echo "Please execute make in apc directory first" ; \
	fi

${AQ_TARGET_VERSION}/preprocessor.${TARGET},QUINTUS2.s.Z \
${AQ_TARGET_VERSION}/preprocessor.${TARGET},QUINTUS3.s.Z:

${AQ_TARGET_VERSION}/preprocessor.${TARGET},AQUARIUS.s.Z: \
		${AQ_TARGET_VERSION}/preprocessor.${TARGETP}.b.Z \
		${AQ_ROOT_DIR}/library/${TARGETV}/library.x
	if test -f ${APC0} ; then \
	  cd ${AQ_TARGET_VERSION} ; \
	  zcat preprocessor.${TARGETP}.b.Z > preprocessor.${TARGETP}.b ; \
	  ${APC} -vr ${AQ_ENGINE_VERSION} \
		-x ${AQ_ROOT_DIR}/library/${TARGETV}/library.x \
		-ts preprocessor.${TARGETP}.b ; \
	  rm -f preprocessor.${TARGETP}.b ; \
	  compress -f preprocessor.${TARGETP}.s ; \
	else \
	  echo "Please execute make in apc directory first" ; \
	fi

${AQ_TARGET_VERSION}/preprocessor.${TARGETP}.b.Z: \
		sources/misc/compile.preprocessor.${AQ_TARGET_PROLOG} \
		sources/Prolog/preprocessor.pl \
		sources/Prolog/accumulator.pl
	if test -f ${APC0} ; then \
	  cd ${AQ_TARGET_VERSION} ; \
	  cat ../sources/misc/compile.preprocessor.${AQ_TARGET_PROLOG} \
		../sources/Prolog/preprocessor.pl \
		../sources/Prolog/accumulator.pl \
		> tmp.pre.${TARGETP}.pl ; \
	  ${APC} -vr ${AQ_ENGINE_VERSION} \
		-tb tmp.pre.${TARGETP}.pl ; \
	  compress -cf tmp.pre.${TARGETP}.b > \
		preprocessor.${TARGETP}.b.Z ; \
	  rm -f tmp.pre.${TARGETP}.pl tmp.pre.${TARGETP}.b ; \
	else \
	  echo "Please execute make in apc directory first" ; \
	fi

