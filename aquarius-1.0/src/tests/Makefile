# tests/Makefile is part of Aquarius Prolog.
#
# Copyright (C) 1992 Thomas W. Getzinger.

# Use this description file to make the Aquarius test scripts.


###############################################################################
# Root targets:
#
# tests		Make the test scripts.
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
# to make the compiler.
###############################################################################

.SUFFIXES:

SHELL = /bin/sh

ENGINE  = ${AQ_ENGINE_PROC},${AQ_ENGINE_OS}
ENGINEP = ${ENGINE},${AQ_ENGINE_PROLOG}
TARGET  = ${AQ_TARGET_PROC},${AQ_TARGET_OS}
TARGETP = ${TARGET},${AQ_TARGET_PROLOG}

CPP =   if test ${AQ_ENGINE_OS} = HPUX ; then \
	  CPP_FLAGS="-A" ; \
	elif test ${AQ_ENGINE_PROC} = MIPS ; then \
	  CPP_FLAGS="-Uunix -Umips" ; \
	else \
	  CPP_FLAGS="-undef" ; \
	fi ; \
	/lib/cpp -P $$CPP_FLAGS -DLANGUAGE_PROLOG

APC = ../apc/${AQ_ENGINE_VERSION}/${TARGET}/apc.${ENGINEP}

TOP_LEVEL = ../top_level/${AQ_ENGINE_VERSION}/top_level.${ENGINEP}

PREPROC = ../preprocessor/${AQ_ENGINE_VERSION}/preprocessor.${ENGINEP}

CC = cc

UPDATE = ../apc/move-if-change

###############################################################################
# Define the top-level targets for this makefile, as described above.
###############################################################################

tests: \
	check_engine \
	make_expected_output

release:

install:

first_install:

clean:
	echo "Error: That target is not implemented yet"


###############################################################################
# Now for the various rules and dependencies used to make the above.
###############################################################################

check_engine: sources/misc/check_engine.cpp \
		sources/misc/aqtest_setup.cpp
	${CPP}	-DFIRST_LINE="#! /bin/csh -f" -DCWD=`pwd` \
		sources/misc/check_engine.cpp check_engine
	chmod a+x check_engine

make_expected_output: sources/misc/make_expected_output.cpp \
		sources/misc/aqtest_setup.cpp
	${CPP} -DFIRST_LINE="#! /bin/csh -f" -DCWD=`pwd` \
		sources/misc/make_expected_output.cpp make_expected_output
	chmod a+x make_expected_output
