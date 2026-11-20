divert(99)

# Setup m4 the way we want (need?) it

undefine(`unix')
undefine(`include')
define(ifsource,ifdef(`src',$1,$2))
define(ifcheck,ifdef(`check',$1,$2))
define(iftarget,ifdef(`targ',$1,$2))
define(discard,`divert(99)')
define(back_end_host,iftarget(${TARGET},${ENGINE}))

# Define some symbols for make

divert(0)
.SUFFIXES:

SHELL = /bin/sh

ENGINE  = ${AQ_ENGINE_PROC},${AQ_ENGINE_OS}
ENGINEP = ${ENGINE},${AQ_ENGINE_PROLOG}
TARGET  = ${AQ_TARGET_PROC},${AQ_TARGET_OS}
TARGETP = ${TARGET},${AQ_TARGET_PROLOG}
TARGETV = ${AQ_TARGET_VERSION}/${TARGET}

# Note: this is not used for C code.  It is for everything else.

CPP =   if test ${AQ_ENGINE_OS} = HPUX ; then \
	  CPP_FLAGS="-A" ; \
	elif test ${AQ_ENGINE_PROC} = MIPS ; then \
	  CPP_FLAGS="-Uunix -Umips" ; \
	else \
	  CPP_FLAGS="-undef" ; \
	fi ; \
	/lib/cpp -P $$CPP_FLAGS -DLANGUAGE_PROLOG

APC0 =	${AQ_ROOT_DIR}/apc/${TARGETV}/apc.${ENGINEP}

APC =	if test ${AQ_TARGET_VERSION} = profile ; then \
	  APC_FLAGS="-pf" ; \
	else \
	  APC_FLAGS="" ; \
	fi ; \
	${APC0} $$APC_FLAGS

TOP_LEVEL = ${AQ_ROOT_DIR}/top_level/${AQ_ENGINE_VERSION}/top_level.${ENGINEP}

PREPROCESSOR = ${AQ_ROOT_DIR}/preprocessor/${AQ_ENGINE_VERSION}/preprocessor.${ENGINEP}

CC =	if test ${AQ_ENGINE_OS} = HPUX ; then \
	  CC_FLAGS="-O" ; \
	elif test ${AQ_ENGINE_PROC} = MIPS ; then \
	  CC_FLAGS="-G 0 -O" ; \
	else \
	  CC_FLAGS="-O3" ; \
	fi ; \
	if test ${AQ_TARGET_VERSION} = profile ; then \
	  CC_FLAGS="$$CC_FLAGS -pf" ; \
	fi ; \
	cc $$CC_FLAGS -DLANGUAGE_C

define( simplify,grep "." < $1 | grep -v "^[ 	]*%" > $2 )

UPDATE = ifcheck(${AQ_ROOT_DIR}/apc/report-if-change,${AQ_ROOT_DIR}/apc/move-if-change)
discard()

# Define macros for making source code files current

define( make_source,`ifsource(`divert(1)source: discard()',`divert(1)source:
	make -f Makefile.source source
')')

define( include_source,`ifsource(`divert(1)\
		sources/$1/$2 divert(2)

sources/$1/$2: \
		sources/$1/RCS/$2,v
	cd sources/$1 ; \
	co -r $2',`discard()')')

define( end_make_source, `divert(3)')

# Now define macros for releasing and installing files

define( make_release_etc,`ifsource(,
`divert(1)
release:
divert(2)
install:
divert(3)
first_install:
discard')')

define( release_etc,`ifsource(,
`divert(1)	rm -f released/${TARGET}/$1.Z
	cp ${TARGETV}/$1 \
		released/${TARGET}
	compress released/${TARGET}/$1
divert(2)	rm -f installed/${TARGET}/$1
	cp ${TARGETV}/$1 \
		installed/${TARGET}
divert(3)	rm -f installed/${TARGET}/$1
	cp released/${TARGET}/$1.Z \
		installed/${TARGET}
	uncompress installed/${TARGET}/$1.Z
discard')')

define( end_make_release_etc,`ifsource(,
`divert(4)')')


# define macros for making manager targets

define( make_targets,`ifsource(,
`divert(0)
iftarget(target:,engine:) divert(1)

iftarget(,target:
	make -f Makefile.target

)release:
divert(2)
install:
divert(3)
first_install:
discard')')

# We need to include .h dependencies also

define( include_c,`ifsource(,
`divert(0)iftarget(,\
		${TARGETV}/$1.o )discard()
divert(1)	rm -f released/${TARGET}/$1.o.Z
	cp ${TARGETV}/$1.o \
		released/${TARGET}
	compress released/${TARGET}/$1.o
divert(2)	rm -f installed/${TARGET}/$1.o
	cp ${TARGETV}/$1.o \
		installed/${TARGET}
divert(3)	rm -f installed/${TARGET}/$1.o
	cp released/${TARGET}/$1.o.Z \
		installed/${TARGET}
	uncompress installed/${TARGET}/$1.o.Z
divert(4)
iftarget(,`${TARGETV}/$1.o: sources/C/$1.c \
		${AQ_ROOT_DIR}/include/config.h ifelse($2,,,`\
		${AQ_ROOT_DIR}/include/$2.h')
	cd ${TARGETV} ; \
	${CC} -c -DVERSION_${AQ_TARGET_VERSION} \
		-D${AQ_ENGINE_PROC} -D${AQ_ENGINE_OS} \
		${SET_TRACE_MODES} -I${AQ_ROOT_DIR}/include \
		-o $1.o ../../sources/C/$1.c
')discard()')')

define( include_s,`ifsource(,
`divert(0)\iftarget(`
		${TARGETV}/$1.s.Z ',`
		${TARGETV}/$1.o ')discard()
divert(1)	rm -f released/${TARGET}/$1.o.Z
	cp ${TARGETV}/$1.o \
		released/${TARGET}
	compress released/${TARGET}/$1.o
divert(2)	rm -f installed/${TARGET}/$1.o
	cp ${TARGETV}/$1.o \
		installed/${TARGET}
divert(3)	rm -f installed/${TARGET}/$1.o
	cp released/${TARGET}/$1.o.Z \
		installed/${TARGET}
	uncompress installed/${TARGET}/$1.o.Z
divert(4)
iftarget(,${TARGETV}/$1.o: \
		${TARGETV}/$1.s.Z
	if test -f ${APC0} ; then \
	  cd ${TARGETV} ; \
	  zcat $1.s.Z > $1.s ; \
	  ${APC} -vr ${AQ_ENGINE_VERSION} -to $1.s ; \
	  rm -f $1.s ; \
	else \
	  echo "Please execute make in apc directory first" ; \
	fi
)discard')')

define( end_make_targets,
`divert(4)')


# Now define macros for making a .s(.Z) file from a bunch of .b files

define( make_s,`ifsource(,
`divert(4)${TARGETV}/$1.s.Z: ifelse($2,yes,`\
		${TARGETV}/$1.b.Z') divert(5)
	if test -f ${APC0} ; then \
	  cd ${TARGETV} ; \
	  (ifelse($2,yes,zcat $1.b.Z ; \
	   ,)cat /dev/null divert(6)) > tmp.$1.b ; \
	  ${APC} -vr ${AQ_ENGINE_VERSION} $3 \
		-ts tmp.$1.b ; \
	  compress -cf tmp.$1.s > $1.s.Z ; \
	  rm -f tmp.$1.b tmp.$1.s ; \
ifelse($4,,,`$4'
)	else \
	  echo "Please execute make in apc directory first" ; \
	fi
discard()')')

define( include_as,`ifsource(,
`divert(4)\
		${TARGETV}/$1.b divert(5)\
		$1.b divert(7)
ifcheck(,${TARGETV}/$1.b: \
		${TARGETV}/$1.b.stamp ;
)${TARGETV}/$1.b.stamp: \
		sources/Assembly/$1.cpp
	-cd ${TARGETV} ; \
	${CPP} -DVERSION_${AQ_TARGET_VERSION} \
		-D${AQ_TARGET_PROC} -D${AQ_TARGET_OS} \
		-I${AQ_ROOT_DIR}/include ../../sources/Assembly/$1.cpp \
		$1.b.temp ; \
	simplify($1.b.temp,$1.b.temp2) ; \
	rm -f $1.b.temp ; \
	${UPDATE} $1.b.temp2 $1.b
ifcheck(,`	touch ${TARGETV}/$1.b.stamp
')discard()')')

define( end_make_s,
`divert(7)')


# Now define macros for making a .pl file from a bunch of
# .pl and .cpp files

define( make_pl,`ifsource(,
`divert(7)${TARGETV}/$1.pl: divert(8)
	( echo ":- option(analyze)." ; \
	  echo ":- option(float)." ; \
	  echo ":- notoption(comment)." ; \
	  echo ":- notoption(protect_builtins)." ; \divert(9)
	) > ${TARGETV}/$1.pl
discard()')')

define( include_source_pl,`ifsource(,
`divert(7)\
		sources/Prolog/$1.pl divert(8)
	  cat sources/Prolog/$1.pl ; \discard()')')

define( include_pl,`ifsource(,
`divert(7)\
		${TARGETV}/$1.pl divert(8)
	  cat ${TARGETV}/$1.pl ; \divert(9)
ifcheck(,${TARGETV}/$1.pl: \
		${TARGETV}/$1.pl.stamp ;
)${TARGETV}/$1.pl.stamp: \
		sources/Prolog/$1.cpp
	-cd ${TARGETV} ; \
	${CPP} -DVERSION_${AQ_TARGET_VERSION} \
		-D${AQ_TARGET_PROC} -D${AQ_TARGET_OS} \
		-I${AQ_ROOT_DIR}/include \
		../../sources/Prolog/$1.cpp $1.pl.temp ; \
	simplify($1.pl.temp,$1.pl.temp2) ; \
	rm -f $1.pl.temp ; \
	${UPDATE} $1.pl.temp2 $1.pl
ifcheck(,`	touch ${TARGETV}/$1.pl.stamp
')discard()')')

define( compile_c,`ifsource(,
`${TARGETV}/$1.o: \
		sources/C/$1.c
	cd ${TARGETV} ; \
	${CC} -c -DVERSION_${AQ_TARGET_VERSION} \
		-D${AQ_TARGET_PROC} -D${AQ_TARGET_OS} \
		-I${AQ_ROOT_DIR}/include \
		-o $1.o ../../sources/C/$1.c
')')

# Define rules for making a .pl from a .cpp for the compiler

define( make_cpl,`ifsource(,
`ifcheck(,${TARGETV}/$1.pl: \
		${TARGETV}/$1.pl.stamp ;
)${TARGETV}/$1.pl.stamp: \
		sources/Prolog/$1.cpp \
		${AQ_ROOT_DIR}/include/config.h \
		sources/Prolog/compile_options.h ifelse($2,,,`\
		sources/Prolog/$2.cpp') ifelse($3,,,`\
		sources/Prolog/$3.cpp')
	-cd ${TARGETV} ; \
	${CPP} -DVERSION_${AQ_TARGET_VERSION} \
		-D${AQ_TARGET_PROC} -D${AQ_TARGET_OS} \
		-I${AQ_ROOT_DIR}/include \
		../../sources/Prolog/$1.cpp $1.pl.temp ; \
	simplify($1.pl.temp,$1.pl.temp2) ; \
	rm -f $1.pl.temp ; \
	${UPDATE} $1.pl.temp2 $1.pl
ifcheck(,`	touch ${TARGETV}/$1.pl.stamp
')')')

# Define rules for making a .pl from a .cpp for the back-end

define( make_bpl,`ifsource(,
`ifcheck(,${TARGETV}/$1.pl: \
		${TARGETV}/$1.pl.stamp ;
)${TARGETV}/$1.pl.stamp: \
		sources/Prolog/$1.cpp \
		sources/Prolog/back_end.h
	-cd ${TARGETV} ; \
	${CPP} -DSOURCE -DENTRY=entry \
		-DVERSION_${AQ_TARGET_VERSION} \
		-D${AQ_TARGET_PROC} -D${AQ_TARGET_OS} \
		-I${AQ_ROOT_DIR}/include \
		../../sources/Prolog/$1.cpp $1.pl.temp ; \
	simplify($1.pl.temp,$1.pl.temp2) ; \
	rm -f $1.pl.temp ; \
	${UPDATE} $1.pl.temp2 $1.pl
ifcheck(,`	touch ${TARGETV}/$1.pl.stamp
')')')

define( end_make_pl,
`divert(9)')


# Define rules for ending the makefile

define( end_make,
`divert(0)undivert')

divert(0)
