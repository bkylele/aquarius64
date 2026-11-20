# Makefile is part of Aquarius Prolog.
#
# Copyright (C) 1992 Thomas W. Getzinger.

# Use this description file to make directories and makefile used in making
# the Aquarius system.


###############################################################################
# Root targets:
#
# aquarius	This is the default.  It makes the directories and makefiles
#		needed to make a version of Aquarius to run on the current
#		engine, and generate code for the current target, and to
#		make a version which runs on the target and generates code for
#		the target.
#
# DON'T BELIEVE THE FOLLOWING TARGETS, YET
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

SHELL = /bin/sh

ENGINE  = ${AQ_ENGINE_PROC},${AQ_ENGINE_OS}
ENGINEP = ${ENGINE},${AQ_ENGINE_PROLOG}
TARGET  = ${AQ_TARGET_PROC},${AQ_TARGET_OS}
TARGETP = ${TARGET},${AQ_TARGET_PROLOG}
TARGETV = ${AQ_TARGET_VERSION}/${TARGET}

M4 = /usr/bin/m4

CC = cc

###############################################################################
# Define the top-level targets for this makefile, as described above.
###############################################################################


aquarius: \
	apc/${AQ_TARGET_VERSION} \
	apc/installed \
	apc/released \
	apc/${TARGETV} \
	apc/installed/${TARGET} \
	apc/released/${TARGET} \
	apc/Makefile \
	apc/Makefile.source \
	top_level/${AQ_TARGET_VERSION} \
	top_level/installed \
	top_level/released \
	top_level/Makefile \
	top_level/Makefile.source \
	top_level/Makefile.target \
	top_level/Makefile.check \
	preprocessor/${AQ_TARGET_VERSION} \
	preprocessor/installed \
	preprocessor/released \
	preprocessor/Makefile \
	preprocessor/Makefile.source \
	preprocessor/Makefile.target \
	preprocessor/Makefile.check \
	compiler/${AQ_TARGET_VERSION} \
	compiler/${TARGETV} \
	compiler/installed \
	compiler/released \
	compiler/installed/${TARGET} \
	compiler/released/${TARGET} \
	compiler/Makefile \
	compiler/Makefile.source \
	compiler/Makefile.target \
	compiler/Makefile.check \
	back_end/${AQ_TARGET_VERSION} \
	back_end/${TARGETV} \
	back_end/installed \
	back_end/released \
	back_end/installed/${TARGET} \
	back_end/released/${TARGET} \
	back_end/Makefile \
	back_end/Makefile.source \
	back_end/Makefile.target \
	back_end/Makefile.check \
	library/${AQ_TARGET_VERSION} \
	library/${TARGETV} \
	library/installed \
	library/installed/${TARGET} \
	library/released \
	library/released/${TARGET} \
	library/Makefile \
	library/Makefile.source \
	library/Makefile.target \
	library/Makefile.check \
	manager/${AQ_TARGET_VERSION} \
	manager/${TARGETV} \
	manager/installed \
	manager/installed/${TARGET} \
	manager/released \
	manager/released/${TARGET} \
	manager/Makefile \
	manager/Makefile.source \
	manager/Makefile.check \
	manager/Makefile.target \
	tests/temporary \
	tests/temporary/${TARGET}

clean:
	echo "Error: That target is not implemented yet"


###############################################################################
# Now for the various rules and dependencies used to make the above.
###############################################################################

apc/${AQ_TARGET_VERSION}:
	mkdir apc/${AQ_TARGET_VERSION}

apc/${TARGETV}:
	mkdir apc/${TARGETV}

apc/installed:
	mkdir apc/installed

apc/installed/${TARGET}:
	mkdir apc/installed/${TARGET}

apc/released:
	mkdir apc/released

apc/released/${TARGET}:
	mkdir apc/released/${TARGET}


apc/Makefile: apc/sources/misc/Makefile.m4 \
		include/Makefile.m4
	cat apc/sources/misc/Makefile.m4 | ${M4} > apc/Makefile

apc/Makefile.source: apc/sources/misc/Makefile.m4 \
		include/Makefile.m4
	( echo "define(src,on)" ; \
	  cat apc/sources/misc/Makefile.m4 ) | \
	${M4} > apc/Makefile.source

top_level/${AQ_TARGET_VERSION}:
	mkdir top_level/${AQ_TARGET_VERSION}

top_level/installed:
	mkdir top_level/installed

top_level/released:
	mkdir top_level/released

top_level/Makefile: top_level/sources/misc/Makefile.m4 \
		include/Makefile.m4
	cat top_level/sources/misc/Makefile.m4 | ${M4} > top_level/Makefile

top_level/Makefile.source: top_level/sources/misc/Makefile.m4 \
		include/Makefile.m4
	( echo "define(src,on)" ; \
	  cat top_level/sources/misc/Makefile.m4 ) | \
	${M4} > top_level/Makefile.source

top_level/Makefile.target: top_level/sources/misc/Makefile.m4 \
		include/Makefile.m4
	( echo "define(targ,on)" ; \
	  cat top_level/sources/misc/Makefile.m4 ) | \
	${M4} > top_level/Makefile.target

top_level/Makefile.check: top_level/sources/misc/Makefile.m4 \
		include/Makefile.m4
	( echo "define(check,on)" ; \
	  cat top_level/sources/misc/Makefile.m4 ) | \
	${M4} > top_level/Makefile.check

preprocessor/${AQ_TARGET_VERSION}:
	mkdir preprocessor/${AQ_TARGET_VERSION}

preprocessor/installed:
	mkdir preprocessor/installed

preprocessor/released:
	mkdir preprocessor/released

preprocessor/Makefile: preprocessor/sources/misc/Makefile.m4 \
		include/Makefile.m4
	cat preprocessor/sources/misc/Makefile.m4 | \
	${M4} > preprocessor/Makefile

preprocessor/Makefile.source: preprocessor/sources/misc/Makefile.m4 \
		include/Makefile.m4
	( echo "define(src,on)" ; \
	  cat preprocessor/sources/misc/Makefile.m4) | \
	${M4} > preprocessor/Makefile.source

preprocessor/Makefile.target: preprocessor/sources/misc/Makefile.m4 \
		include/Makefile.m4
	( echo "define(targ,on)" ; \
	  cat preprocessor/sources/misc/Makefile.m4 ) | \
	${M4} > preprocessor/Makefile.target

preprocessor/Makefile.check: preprocessor/sources/misc/Makefile.m4 \
		include/Makefile.m4
	( echo "define(check,on)" ; \
	  cat preprocessor/sources/misc/Makefile.m4 ) | \
	${M4} > preprocessor/Makefile.check

compiler/${AQ_TARGET_VERSION}:
	mkdir compiler/${AQ_TARGET_VERSION}

compiler/${TARGETV}:
	mkdir compiler/${TARGETV}

compiler/installed:
	mkdir compiler/installed

compiler/installed/${TARGET}:
	mkdir compiler/installed/${TARGET}

compiler/released:
	mkdir compiler/released

compiler/released/${TARGET}:
	mkdir compiler/released/${TARGET}

compiler/Makefile: compiler/sources/misc/Makefile.m4 \
		include/Makefile.m4
	cat compiler/sources/misc/Makefile.m4 | \
	${M4} > compiler/Makefile

compiler/Makefile.source: compiler/sources/misc/Makefile.m4 \
		include/Makefile.m4
	( echo "define(src,on)" ; \
	  cat compiler/sources/misc/Makefile.m4 ) | \
	${M4} > compiler/Makefile.source

compiler/Makefile.target: compiler/sources/misc/Makefile.m4 \
		include/Makefile.m4
	( echo "define(targ,on)" ; \
	  cat compiler/sources/misc/Makefile.m4 ) | \
	${M4} > compiler/Makefile.target

compiler/Makefile.check: compiler/sources/misc/Makefile.m4 \
		include/Makefile.m4
	( echo "define(check,on)" ; \
	  cat compiler/sources/misc/Makefile.m4 ) | \
	${M4} > compiler/Makefile.check

back_end/${AQ_TARGET_VERSION}:
	mkdir back_end/${AQ_TARGET_VERSION}

back_end/${TARGETV}:
	mkdir back_end/${TARGETV}

back_end/installed:
	mkdir back_end/installed

back_end/installed/${TARGET}:
	mkdir back_end/installed/${TARGET}

back_end/released:
	mkdir back_end/released

back_end/released/${TARGET}:
	mkdir back_end/released/${TARGET}

back_end/Makefile: back_end/sources/misc/Makefile.m4 \
		include/Makefile.m4
	cat back_end/sources/misc/Makefile.m4 | ${M4} > back_end/Makefile

back_end/Makefile.source: back_end/sources/misc/Makefile.m4 \
		include/Makefile.m4
	( echo "define(src,on)" ; \
	  cat back_end/sources/misc/Makefile.m4 ) | \
	${M4} > back_end/Makefile.source

back_end/Makefile.target: back_end/sources/misc/Makefile.m4 \
		include/Makefile.m4
	( echo "define(targ,on)" ; \
	  cat back_end/sources/misc/Makefile.m4 ) | \
	${M4} > back_end/Makefile.target

back_end/Makefile.check: back_end/sources/misc/Makefile.m4 \
		include/Makefile.m4
	( echo "define(check,on)" ; \
	  cat back_end/sources/misc/Makefile.m4 ) | \
	${M4} > back_end/Makefile.check

library/${AQ_TARGET_VERSION}:
	mkdir library/${AQ_TARGET_VERSION}

library/${TARGETV}:
	mkdir library/${TARGETV}

library/installed:
	mkdir library/installed

library/installed/${TARGET}:
	mkdir library/installed/${TARGET}

library/released:
	mkdir library/released

library/released/${TARGET}:
	mkdir library/released/${TARGET}

library/Makefile: library/sources/misc/Makefile.m4 \
		include/Makefile.m4
	cat library/sources/misc/Makefile.m4 | ${M4} > library/Makefile

library/Makefile.source: library/sources/misc/Makefile.m4 \
		include/Makefile.m4
	( echo "define(src,on)" ; \
	  cat library/sources/misc/Makefile.m4 ) | \
	${M4} > library/Makefile.source

library/Makefile.target: library/sources/misc/Makefile.m4 \
		include/Makefile.m4
	( echo "define(targ,on)" ; \
	  cat library/sources/misc/Makefile.m4 ) | \
	${M4} > library/Makefile.target

library/Makefile.check: library/sources/misc/Makefile.m4 \
		include/Makefile.m4
	( echo "define(check,on)" ; \
	  cat library/sources/misc/Makefile.m4 ) | \
	${M4} > library/Makefile.check

manager/${AQ_TARGET_VERSION}:
	mkdir manager/${AQ_TARGET_VERSION}

manager/${TARGETV}:
	mkdir manager/${TARGETV}

manager/installed:
	mkdir manager/installed

manager/installed/${TARGET}:
	mkdir manager/installed/${TARGET}

manager/released:
	mkdir manager/released

manager/released/${TARGET}:
	mkdir manager/released/${TARGET}

manager/Makefile: manager/sources/misc/Makefile.m4 \
		include/Makefile.m4
	cat manager/sources/misc/Makefile.m4 | ${M4} > manager/Makefile

manager/Makefile.source: manager/sources/misc/Makefile.m4 \
		include/Makefile.m4
	( echo "define(src,on)" ; \
	  cat manager/sources/misc/Makefile.m4 ) | \
	${M4} > manager/Makefile.source

manager/Makefile.check: manager/sources/misc/Makefile.m4 \
		include/Makefile.m4
	( echo "define(check,on)" ; \
	  cat manager/sources/misc/Makefile.m4 ) | \
	${M4} > manager/Makefile.check

manager/Makefile.target: manager/sources/misc/Makefile.m4 \
		include/Makefile.m4
	( echo "define(targ,on)" ; \
	  cat manager/sources/misc/Makefile.m4 ) | \
	${M4} > manager/Makefile.target

tests/temporary:
	mkdir tests/temporary

tests/temporary/${TARGET}:
	mkdir tests/temporary/${TARGET}

