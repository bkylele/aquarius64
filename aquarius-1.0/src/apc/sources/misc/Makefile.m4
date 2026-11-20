# apc/sources/misc/Makefile.m4 is part of Aquarius Prolog.
#
# Copyright (C) 1992-3 Ralph Clarke Haygood, Thomas W. Getzinger.

# Use this description file to make the Aquarius apc scripts.


###############################################################################
# Root targets:
#
# version	Make the current version of the apc scripts for the
#		current target, on the current engine.  If the target and
#		engine are the same, this goes all the way to object files.
#		Otherwise, it stops at assembly source files.
#
# check		Report what commands will be executed to bring the current
#		version of the apc scripts for the current target up to date.
#		This is similar to "make -n", but works better (because
#		"make -n" doesn't work the way we have the makefile set up).
#
# release	Release the files for the current version of the apc
#		scripts for the current target to the released directory.
#
# install	Install the files for the current version of the apc
#		scripts for the current target/engine.  The target and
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

version: \
	${TARGETV}/apc.${ENGINE},${AQ_TARGET_PROLOG} \
	${AQ_TARGET_VERSION}/split_input.${ENGINE} \
	${AQ_TARGET_VERSION}/bam_input \
	${AQ_TARGET_VERSION}/intermediate_input \
	${AQ_TARGET_VERSION}/init_directives

make_source()
include_source( misc, Makefile.m4)
include_source( misc, apc.cpp)
include_source( misc, bam_input)
include_source( misc, init_directives)
include_source( misc, intermediate_input)
include_source( C,    split_input.c)
end_make_source()

release:
	rm -f released/${TARGET}/apc.cpp.Z
	cp sources/misc/apc.cpp \
		released/${TARGET}/apc.cpp
	compress released/${TARGET}/apc.cpp
	rm -f released/split_input.c.Z
	cp sources/C/split_input.c \
		released/split_input.c
	compress released/split_input.c
	rm -f released/bam_input
	cp ${AQ_TARGET_VERSION}/bam_input \
		released/bam_input
	rm -f released/intermediate_input
	cp ${AQ_TARGET_VERSION}/intermediate_input \
		released/intermediate_input
	rm -f released/init_directives
	cp ${AQ_TARGET_VERSION}/init_directives \
		released/init_directives

install:
	rm -f installed/${TARGET}/apc.${ENGINE},${AQ_TARGET_PROLOG}
	cp ${TARGETV}/apc.${ENGINE},${AQ_TARGET_PROLOG} \
		installed/${TARGET}
	rm -f installed/split_input.${ENGINE}
	cp ${AQ_TARGET_VERSION}/split_input.${ENGINE} \
		installed/split_input.${ENGINE}
	rm -f installed/bam_input
	cp ${AQ_TARGET_VERSION}/bam_input \
		installed/bam_input
	rm -f installed/intermediate_input
	cp ${AQ_TARGET_VERSION}/intermediate_input \
		installed/intermediate_input
	rm -f installed/init_directives
	cp ${AQ_TARGET_VERSION}/init_directives \
		installed/init_directives

changequote([,])

first_install:
	rm -f installed/${TARGET}/apc.${ENGINE},${AQ_TARGET_PROLOG}
	zcat released/${TARGET}/apc.cpp.Z | \
	${CPP}	-DFIRST_LINE="#! /bin/csh -f" \
		-DENGINE=${ENGINE} -DPROLOG=${AQ_TARGET_PROLOG} \
		-DENGINE_IS_${AQ_ENGINE_PROC}_${AQ_ENGINE_OS} \
		-DTARGET=${TARGET} \
		-DTARGET_IS_${AQ_TARGET_PROC}_${AQ_TARGET_OS} \
		-DCWD=`pwd` \
	> installed/${TARGETV/apc.${ENGINE},${AQ_TARGET_PROLOG} ; \
	chmod a+x installed/${TARGET}/apc.${ENGINE},${AQ_TARGET_PROLOG}
	rm -f installed/split_input.${ENGINE}
	cp released/split_input.c.Z \
		installed/split_input.${ENGINE}.c.Z
	uncompress installed/split_input.${ENGINE}.c.Z
	${CC} -DVERSION_${AQ_TARGET_VERSION} \
		-D${AQ_ENGINE_PROC} -D${AQ_ENGINE_OS} \
		-o installed/split_input.${ENGINE} \
		installed/split_input.${ENGINE}.c
	rm -f installed/split_input.${ENGINE}.c
	rm -f installed/bam_input
	cp released/bam_input \
		installed/bam_input
	rm -f installed/intermediate_input
	cp released/intermediate_input \
		installed/intermediate_input
	rm -f installed/init_directives
	cp released/init_directives \
		installed/init_directives

changequote()

clean:
	echo "Error: That target is not implemented yet"


###############################################################################
# Now for the various rules and dependencies used to make the above.
###############################################################################

changequote([,])

${TARGETV}/apc.${ENGINE},${AQ_TARGET_PROLOG}: \
		sources/misc/apc.cpp
	${CPP}	-DFIRST_LINE="#! /bin/csh -f" \
		-DENGINE=${ENGINE} -DPROLOG=${AQ_TARGET_PROLOG} \
		-DENGINE_IS_${AQ_ENGINE_PROC}_${AQ_ENGINE_OS} \
		-DTARGET=${TARGET} \
		-DTARGET_IS_${AQ_TARGET_PROC}_${AQ_TARGET_OS} \
		-DCWD=`pwd` \
		sources/misc/apc.cpp \
		${TARGETV}/apc.${ENGINE},${AQ_TARGET_PROLOG} ; \
	chmod a+x ${TARGETV}/apc.${ENGINE},${AQ_TARGET_PROLOG}

changequote()

${AQ_TARGET_VERSION}/split_input.${ENGINE}: sources/C/split_input.c
	cd ${AQ_TARGET_VERSION} ; \
	${CC} -DVERSION_${AQ_TARGET_VERSION} \
		-D${AQ_ENGINE_PROC} -D${AQ_ENGINE_OS} \
		-I${AQ_ROOT_DIR}/include \
		-o split_input.${ENGINE} \
		../sources/C/split_input.c

${AQ_TARGET_VERSION}/bam_input: \
		sources/misc/bam_input
	cp sources/misc/bam_input \
		${AQ_TARGET_VERSION}/bam_input

${AQ_TARGET_VERSION}/intermediate_input: \
		sources/misc/intermediate_input
	cp sources/misc/intermediate_input \
		${AQ_TARGET_VERSION}/intermediate_input

${AQ_TARGET_VERSION}/init_directives: \
		sources/misc/init_directives
	cp sources/misc/init_directives \
		${AQ_TARGET_VERSION}/init_directives

end_make()

