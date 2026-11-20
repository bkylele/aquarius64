# top_level/sources/misc/Makefile.m4 is part of Aquarius Prolog.
#
# Copyright (C) 1992-3 Ralph Clarke Haygood, Thomas W. Getzinger.

# Use this description file to make the Aquarius top level.


###############################################################################
# Root targets:
#
# engine	Make the current version of the Aquarius top level to run on
#		the current engine.  Make it using the current engine.
#
# target	Make assembly files for the current version of the Aquarius
#		top level to run on the current target.  Make it using the
#		current engine.
#
# check		Report what commands will be executed to bring the current
#		version of the top level for the current target up to date.
#		This is similar to "make -n", but works better (because
#		"make -n" doesn't work the way we have the makefile set up).
#
# release	Release the files for the current version of the Aquarius
#		top level for the current target to the released directory.
#
# install	Install the files for the current version of the Aquarius
#		top level for the current target/engine.  The target and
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
# to make the top level.
###############################################################################

include(`include/Makefile.m4')


###############################################################################
# Define the top-level targets for this makefile, as described above.
###############################################################################

iftarget(
target: ${AQ_TARGET_VERSION}/top_level.${TARGETP}.s.Z,
engine: ${AQ_TARGET_VERSION}/top_level.${TARGETP}

target:
	make -f Makefile.target)

make_source()
include_source( misc,   Makefile.m4)
include_source( Prolog, top_level.cpp)
end_make_source()

release:
	rm -f released/top_level.${TARGETP}*.o.Z
	cp ${AQ_TARGET_VERSION}/top_level.${TARGETP}*.o \
		released
	compress released/top_level.${TARGETP}*.o

install:
	rm -f installed/top_level.${TARGETP}
	cp ${AQ_TARGET_VERSION}/top_level.${TARGETP} \
		installed

first_install:
	rm -f installed/top_level.${TARGETP}*.o
	cp released/top_level.${TARGETP}*.o.Z \
		installed
	uncompress installed/top_level.${TARGETP}*.o.Z
	${APC} -o installed/top_level.${TARGETP} \
	         installed/top_level.${TARGETP}*.o
	rm -f installed/top_level.${TARGETP}*.o

clean:
	echo "Error: That target is not implemented yet"


###############################################################################
# Now for the various rules and dependencies used to make the above.
###############################################################################

${AQ_TARGET_VERSION}/top_level.${TARGET},AQUARIUS: \
		${AQ_TARGET_VERSION}/top_level.${TARGETP}.o \
		${AQ_ROOT_DIR}/library/${TARGETV}/*.o \
		${AQ_ROOT_DIR}/manager/${TARGETV}/*.o
	if test -f ${APC0} ; then \
	  ${APC} -vr ${AQ_TARGET_VERSION} \
		-o ${AQ_TARGET_VERSION}/top_level.${TARGETP} \
		${AQ_TARGET_VERSION}/top_level.${TARGETP}*.o ; \
	else \
	  echo "Please execute make in apc directory first" ; \
	fi

changequote([,])

${AQ_TARGET_VERSION}/top_level.${TARGET},QUINTUS2 \
${AQ_TARGET_VERSION}/top_level.${TARGET},QUINTUS3:
	if test -x "`which prolog`" ; then \
	  ln -s `which prolog` ${AQ_TARGET_VERSION}/top_level.${TARGETP} ; \
	else \
	  echo "Unable to locate Quintus Prolog top-level" ; \
	fi

changequote()

${AQ_TARGET_VERSION}/top_level.${TARGETP}.o: \
		${AQ_TARGET_VERSION}/top_level.${TARGETP}.s.Z
	if test -f ${APC0} ; then \
	  rm -f ${AQ_TARGET_VERSION}/top_level.${TARGETP}*.o ; \
	  cd ${AQ_TARGET_VERSION} ; \
	  zcat top_level.${TARGETP}.s.Z > top_level.${TARGETP}.s ; \
	  ${APC} -vr ${AQ_ENGINE_VERSION} -to top_level.${TARGETP}.s ; \
	  rm -f top_level.${TARGETP}.s ; \
	else \
	  echo "Please execute make in apc directory first" ; \
	fi

${AQ_TARGET_VERSION}/top_level.${TARGET},QUINTUS2.s.Z \
${AQ_TARGET_VERSION}/top_level.${TARGET},QUINTUS3.s.Z:

${AQ_TARGET_VERSION}/top_level.${TARGET},AQUARIUS.s.Z: \
		${AQ_TARGET_VERSION}/top_level.${TARGETP}.b \
		${AQ_ROOT_DIR}/library/${TARGETV}/library.x
	if test -f ${APC0} ; then \
	  cd ${AQ_TARGET_VERSION} ; \
	  ${APC} -vr ${AQ_ENGINE_VERSION} -ts \
		-x ${AQ_ROOT_DIR}/library/${TARGETV}/library.x \
		top_level.${TARGETP}.b ; \
	  compress -f top_level.${TARGETP}.s ; \
	else \
	  echo "Please execute make in apc directory first" ; \
	fi

${AQ_TARGET_VERSION}/top_level.${TARGETP}.b: \
		${AQ_TARGET_VERSION}/top_level.${TARGETP}.pl
	if test -f ${APC0} ; then \
	  cd ${AQ_TARGET_VERSION} ; \
	  ${APC} -vr ${AQ_ENGINE_VERSION} -tb top_level.${TARGETP}.pl ; \
	else \
	  echo "Please execute make in apc directory first" ; \
	fi

${AQ_TARGET_VERSION}/top_level.${TARGETP}.pl: \
		${AQ_TARGET_VERSION}/top_level.${TARGETP}.pl.stamp ;
${AQ_TARGET_VERSION}/top_level.${TARGETP}.pl.stamp: \
		sources/Prolog/top_level.cpp
	-cd ${AQ_TARGET_VERSION} ; \
	${CPP} -DVERSION_${AQ_TARGET_VERSION} \
		-D${AQ_TARGET_PROC} -D${AQ_TARGET_OS} \
		-I${AQ_ROOT_DIR}/include \
		../sources/Prolog/top_level.cpp \
		top_level.${TARGETP}.pl.temp ; \
	simplify(top_level.${TARGETP}.pl.temp,\
		top_level.${TARGETP}.pl.temp2) ; \
	rm -f top_level.${TARGETP}.pl.temp ; \
	${UPDATE} \
		top_level.${TARGETP}.pl.temp2 \
		top_level.${TARGETP}.pl
	touch ${AQ_TARGET_VERSION}/top_level.${TARGETP}.pl.stamp
