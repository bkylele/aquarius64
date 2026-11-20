# manager/sources/misc/Makefile.m4 is part of Aquarius Prolog.
#
# Copyright (C) 1992-3 Ralph Clarke Haygood, Thomas W. Getzinger.

# Use this description file to make the Aquarius manager.


###############################################################################
# Root targets:
#
# engine	Make the current version of the Aquarius manager to run on
#		the current engine.
#
# target	Make assembly files for the current version of the Aquarius
#		manager to run on the current target.  Make it using the
#		current engine.
#
# check		Report what commands will be executed to bring the current
#		version of the manager for the current target up to date.
#		This is similar to "make -n", but works better (because
#		"make -n" doesn't work the way we have the makefile set up).
#
# release	Release the files for the current version of the Aquarius
#		manager for the current target to the released directory.
#
# install	Install the files for the current version of the Aquarius
#		manager for the current target/engine.  The target and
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
# SET_TRACE_MODES may be defined on the command line to set a trace mode or
# modes in which the manager will execute.  For example,
#
# % make SET_TRACE_MODES=-DTRACE_ALL_SECTIONS_N
#
# sets the trace mode TRACE_ALL_SECTIONS_N.  All trace modes are defined in
# manager/sources/C/trace.h
###############################################################################
SET_TRACE_MODES =


###############################################################################
# Define symbols for the engine and target, and for the various tools used
# to make the library.
###############################################################################

include(`include/Makefile.m4')


###############################################################################
# Define the top-level targets for this makefile, as described above.
###############################################################################

# The way this handles .h files from the source directory is bad!  It should
# take a list of dependent include files from the source directory and from
# the include directory for each .c file.

make_targets()
include_c(startUp,memory)
include_c(overflows,memory)
include_c(gCFirmHeap,memory)
include_c(gCHeap,memory)
include_c(gCTrail,memory)
include_c(garbageCollect,memory)
include_c(signal,memory)
include_c(overflowCheck)
include_c(allocate)
include_c(malloc)
include_c(strings)
include_c(trace)
include_s(manager)
end_make_targets()

make_source()
include_source( misc,     Makefile.m4)
include_source( C,        allocate.c)
include_source( C,        allocate.h)
include_source( C,        gCFirmHeap.c)
include_source( C,        gCHeap.c)
include_source( C,        gCTrail.c)
include_source( C,        garbageCollect.c)
include_source( C,        malloc.c)
include_source( C,        overflowCheck.c)
include_source( C,        overflows.c)
include_source( C,        signal.c)
include_source( C,        startUp.c)
include_source( C,        strings.c)
include_source( C,        strings.h)
include_source( C,        trace.c)
include_source( C,        trace.h)
include_source( Assembly, abort.cpp)
include_source( Assembly, check_for_overflows.cpp)
include_source( Assembly, globals.cpp)
include_source( Assembly, start_up.cpp)
include_source( Assembly, support.cpp)
end_make_source()

check:
	make -n

clean:
	echo "Error: That target is not implemented yet"


###############################################################################
# Now for the various rules and dependencies used to make the library.
###############################################################################

make_s(manager,no,-l -nx,`	  rm -f tmp.manager.x ; \')
include_as(abort)
include_as(check_for_overflows)
include_as(globals)
include_as(start_up)
include_as(support)
end_make_s()

end_make()
