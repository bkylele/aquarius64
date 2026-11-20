FIRST_LINE

/*
 * apc/sources/apc.cpp is part of Aquarius Prolog.
 *
 * Copyright (C) 1992 Ralph Clarke Haygood, Thomas W. Getzinger.
 */

#define AQ_VERSION 1.0

if (! $#argv) then
#if TARGET_IS_MC68020_HPUX
  echo "Aquarius Prolog version 1.0 compilation script (MC68020, HP-UX)"
#endif
#if TARGET_IS_MC68020_SUNOS
  echo "Aquarius Prolog version 1.0 compilation script (MC68020, SunOS)"
#endif
#if TARGET_IS_SPARC_SUNOS
  echo "Aquarius Prolog version 1.0 compilation script (SPARC, SunOS)"
#endif
#if TARGET_IS_MIPS_RISCOS
  echo "Aquarius Prolog version 1.0 compilation script (MIPS R3000, RISC/os)"
#endif
#if TARGET_IS_MIPS_ULTRIX
  echo "Aquarius Prolog version 1.0 compilation script (MIPS R3000, ULTRIX)"
#endif
#if TARGET_IS_PARISC_HPUX
  echo "Aquarius Prolog version 1.0 compilation script (PA-RISC, HP-UX)"
#endif
#if TARGET_IS_VLSI_BAM_NO_OS
  echo "Aquarius Prolog version 1.0 compilation script (VLSI-BAM)"
#endif
  echo "usage:   apc [option(s)] file(s)"
  echo "options: -v: set verbose mode"
  echo "         -tb: process through .b files only"
  echo "         -ti: process through .i files only"
  echo "         -ts: process through .s files only"
  echo "         -to: process through .o files only"
  echo "         -sb: save .b files"
  echo "         -ss: save .s files"
  echo "         -so: save .o files"
  echo "	 -st: print timing/memory statistics for each step"
  echo "         -o output_name: use output file output_name"
  echo "         -l: set library mode"
  echo "         -p: use the preliminary version of Aquarius"
  echo "         -vr name: use the named version of Aquarius"
/*  echo "         -pf: generate profiling code" */
#if TARGET_IS_SPARC_SUNOS || TARGET_IS_VLSI_BAM_NO_OS
  echo "	 -nph: disable peephole optimization"
#endif
  echo "         -x chain_name: use chain file chain_name"
  echo "         -nx: this is the start of a chain"
  echo "         -sl limit: split assembler inputs containing more than limit"
  echo "                    lines into smaller pieces before assembling"
  echo "files:   *.pl: Prolog code to compile"
  echo "         *.b: BAM code to map"
  echo "         *.i: pseudo-assembly code to map"
  echo "         *.s: assembly code to assemble"
  echo "         *.o: object code to link"
  exit(0)
endif

set VERBOSE_MODE   = 0
set THROUGH_BFILES = 0
set THROUGH_IFILES = 0
set THROUGH_SFILES = 0
set THROUGH_OFILES = 0
set SAVE_BFILES    = 0
set SAVE_SFILES    = 0
set SAVE_OFILES    = 0
set LIBRARY_MODE   = 0
set STATISTICS     = 0
set VERSION        = installed
set BACKEND_FLAGS  = ""
set BACKEND_FLAGS2 = (-peep)
set LINKER_FLAGS   = ""

set modal_entries = ${AQ_ROOT_DIR}/library/$VERSION/TARGET/modal_entries.pl
set split_input = ${AQ_ROOT_DIR}/apc/$VERSION/split_input.ENGINE

set be_inputs_public = ()
set be_inputs_actual = ()
set be_outputs = ()

#if TARGET_IS_MC68020_HPUX
#if ENGINE_IS_MC68020_HPUX 
set AS_INPUT_MAX_LINES = 50000
set assembler = (as -O -V 2)
#else
#define NO_ASSEMBLE
#endif
#endif
#if TARGET_IS_MC68020_SUNOS
#if ENGINE_IS_MC68020_SUNOS
set AS_INPUT_MAX_LINES = 50000
set assembler = (as -O)
#else
#define NO_ASSEMBLE
#endif
#endif
#if TARGET_IS_SPARC_SUNOS
#if ENGINE_IS_SPARC_SUNOS
set AS_INPUT_MAX_LINES = 50000
set assembler = (as)
#else
#define NO_ASSEMBLE
#endif
#endif
#if TARGET_IS_MIPS_RISCOS
#if ENGINE_IS_MIPS_RISCOS
set AS_INPUT_MAX_LINES = 50000
set assembler = (as -G 0 -nocpp)
#else
#define NO_ASSEMBLE
#endif
#endif
#if TARGET_IS_MIPS_ULTRIX
#if ENGINE_IS_MIPS_ULTRIX
set AS_INPUT_MAX_LINES = 30000
set assembler = (as -G 0 -nocpp)
#else
#define NO_ASSEMBLE
#endif
#endif
#if TARGET_IS_PARISC_HPUX
#if ENGINE_IS_PARISC_HPUX
set AS_INPUT_MAX_LINES = unlimited
set assembler = (as)
#else
#define NO_ASSEMBLE
#endif
#endif
#if TARGET_IS_VLSI_BAM_NO_OS
set AS_INPUT_MAX_LINES = unlimited
set assembler bam_assembler
#endif

set before_be_outputs = ()
set after_be_outputs = ()
set as_inputs = ()

#if TARGET_IS_MC68020_HPUX
#if ENGINE_IS_MC68020_HPUX 
/* set linker = (cc -s) */
set linker = cc /* TEMPORARY */
#else
#define NO_LINK
#endif
#endif
#if TARGET_IS_MC68020_SUNOS
#if ENGINE_IS_MC68020_SUNOS
/* set linker = (cc -Qoption ld -s) */
set linker = cc /* TEMPORARY */
#else
#define NO_LINK
#endif
#endif
#if TARGET_IS_SPARC_SUNOS
#if ENGINE_IS_SPARC_SUNOS
/* set linker = (cc -Qoption ld -s) */
set linker = cc /* TEMPORARY */
#else
#define NO_LINK
#endif
#endif
#if TARGET_IS_MIPS_RISCOS
#if ENGINE_IS_MIPS_RISCOS
/* set linker = (cc -G 0 -ks) */
set linker = (cc -G 0) /* TEMPORARY */
#else
#define NO_LINK
#endif
#endif
#if TARGET_IS_MIPS_ULTRIX
#if ENGINE_IS_MIPS_ULTRIX
/* set linker = (cc -G 0 -ks) */
set linker = (cc -G 0) /* TEMPORARY */
#else
#define NO_LINK
#endif
#endif
#if TARGET_IS_PARISC_HPUX
#if ENGINE_IS_PARISC_HPUX
/* set linker = (cc -s) */
set linker = cc /* TEMPORARY */
#else
#define NO_LINK
#endif
#endif
set ld_inputs = ()

set remove = ()

while ($#argv)
  switch ($1)
    case -v:
      set VERBOSE_MODE = 1
      breaksw
    case -tb:
      set THROUGH_BFILES = 1
      set SAVE_BFILES = 1
      breaksw
    case -ti:
      set THROUGH_IFILES = 1
      breaksw
    case -ts:
      set THROUGH_SFILES = 1
      set SAVE_SFILES = 1
      breaksw
    case -to:
      set THROUGH_OFILES = 1
      set SAVE_OFILES = 1
      breaksw
    case -sb:
      set SAVE_BFILES = 1
      breaksw
    case -ss:
      set SAVE_SFILES = 1
      breaksw
    case -so:
      set SAVE_OFILES = 1
      breaksw
    case -st:
      set STATISTICS = 1
      breaksw
    case -o: 
      shift
      set OUTPUT_NAME = $1
      breaksw
    case -l:
      set LIBRARY_MODE = 1
      set SAVE_OFILES = 1
      set THROUGH_OFILES = 1
      breaksw
    case -p:
      set VERSION = preliminary
      set modal_entries = ${AQ_ROOT_DIR}/library/$VERSION/TARGET/modal_entries.pl
      set split_input = ${AQ_ROOT_DIR}/apc/$VERSION/split_input.ENGINE
      breaksw
    case -vr:
      shift
      set VERSION = $1
      set modal_entries = ${AQ_ROOT_DIR}/library/$VERSION/TARGET/modal_entries.pl
      set split_input = ${AQ_ROOT_DIR}/apc/$VERSION/split_input.ENGINE
      breaksw
    case -nph:
#if TARGET_IS_SPARC_SUNOS || TARGET_IS_VLSI_BAM_NO_OS
      set BACKEND_FLAGS2 = ()
#else
      echo "Warning: Peephole optimization is not supported for this target"
#endif
      breaksw
    case -pf:
      set LINKER_FLAGS = ($LINKER_FLAGS -p)
      set BACKEND_FLAGS = ($BACKEND_FLAGS -profile)
      breaksw
    case -pt:
      set BACKEND_FLAGS = ($BACKEND_FLAGS -trace)
      breaksw
    case -x: 
      shift
      set CHAIN_NAME = $1
      breaksw
    case -nx: 
      set CHAIN_NAME = /dev/null
      breaksw
    case -sl: 
      shift
      set AS_INPUT_MAX_LINES = $1
      breaksw
    case *.pl:
      if (-f ${AQ_ROOT_DIR}/compiler/$VERSION/TARGET/compiler.ENGINE,PROLOG) then
	if ($VERBOSE_MODE) echo "compiling $1"
	set root = $1:r
	if ($STATISTICS) set time = (0 'Compile time: User= %U System= %S Elapsed= %E Avg_Mem= %D')
	cat $modal_entries ${AQ_ROOT_DIR}/apc/$VERSION/init_directives $1 | \
	  ${AQ_ROOT_DIR}/compiler/$VERSION/TARGET/compiler.ENGINE,PROLOG -aPFHM=100000 \
	  > $root:t.b
	unset time
	if (! $SAVE_BFILES) set remove = ($remove $root:t.b)
	set be_inputs_public = ($be_inputs_public $root:t.b)
	set be_inputs_actual = ($be_inputs_actual $root:t.b)
      else
	echo "[WARNING: unable to compile $1]"
      endif
      breaksw
    case *.b:
      set be_inputs_public = ($be_inputs_public $1)
      set be_inputs_actual = ($be_inputs_actual $1)
      breaksw
    case *.i:
      set be_inputs_public = ($be_inputs_public $1)
      set be_inputs_actual = ($be_inputs_actual \
			      ${AQ_ROOT_DIR}/apc/$VERSION/intermediate_input \
			      $1 \
			      ${AQ_ROOT_DIR}/apc/$VERSION/bam_input)
      breaksw
    case *.s:
      if (! $#be_inputs_public) then
	set before_be_outputs = ($before_be_outputs $1)
      else
	set after_be_outputs = ($after_be_outputs $1)
      endif
      breaksw
    case *.o:
      if (! $#be_inputs_public) then
	set before_be_outputs = ($before_be_outputs $1)
      else
	set after_be_outputs = ($after_be_outputs $1)
      endif
      breaksw
    default:
      echo "[WARNING: $1 is unknown]"
      breaksw
  endsw
  shift
end

if (! $THROUGH_BFILES) then
  if ($#be_inputs_public) then
    if (-f ${AQ_ROOT_DIR}/back_end/$VERSION/TARGET/back_end.ENGINE,PROLOG) then
      if ($LIBRARY_MODE) then
        if ($VERBOSE_MODE) echo "mapping (library mode) $be_inputs_public"
      else
	if ($VERBOSE_MODE) echo "mapping $be_inputs_public"
      endif
      set root = $be_inputs_public[1]:r
      if ($STATISTICS) set time = (0 'Map time: User= %U System= %S Elapsed= %E Avg_Mem= %D')
      if ($?OUTPUT_NAME) then
	set BACKEND_OUTPUT = $OUTPUT_NAME:t
      else
	set BACKEND_OUTPUT = $root:t
	if ($LIBRARY_MODE) set OUTPUT_NAME = $root:t.x
      endif
      if ($THROUGH_IFILES) then
	set BACKEND_TYPE = i
	set BACKEND_FLAGS = ($BACKEND_FLAGS -intermediate_output)
      else
	set BACKEND_TYPE = s
      endif
      if (! $?CHAIN_NAME) set CHAIN_NAME = \
		${AQ_ROOT_DIR}/library/$VERSION/TARGET/library.x
      if ($LIBRARY_MODE) then
	cat $be_inputs_actual | \
	${AQ_ROOT_DIR}/back_end/$VERSION/TARGET/back_end.ENGINE,PROLOG \
		-xi $CHAIN_NAME -library -xo $OUTPUT_NAME -dbx \
		$BACKEND_FLAGS $BACKEND_FLAGS2 \
		-o $BACKEND_OUTPUT.$BACKEND_TYPE
      else
	cat $be_inputs_actual | \
	${AQ_ROOT_DIR}/back_end/$VERSION/TARGET/back_end.ENGINE,PROLOG \
		-xi $CHAIN_NAME -dbx $BACKEND_FLAGS $BACKEND_FLAGS2 \
		-o $BACKEND_OUTPUT.$BACKEND_TYPE
      endif
      set be_outputs = ($be_outputs $BACKEND_OUTPUT.$BACKEND_TYPE)
#ifndef NO_ASSEMBLE
      if (! $SAVE_SFILES && ! $THROUGH_IFILES) \
	set remove = ($remove $BACKEND_OUTPUT.$BACKEND_TYPE)
#endif
      unset time
    else
      echo "[WARNING: unable to map $be_inputs_public]"
    endif
  endif

#ifndef NO_ASSEMBLE
  if (! $THROUGH_SFILES && ! $THROUGH_IFILES) then
    set as_inputs = ($before_be_outputs $be_outputs $after_be_outputs)
    while ($#as_inputs)
      switch ($as_inputs[1])
	case *.s:
	  if ($VERBOSE_MODE) echo "assembling $as_inputs[1]"
	  set root = $as_inputs[1]:r
	  if ($STATISTICS) set time = (0 'Assemble time: User= %U System= %S Elapsed= %E Avg_Mem= %D')
	  set tail_count = "`$split_input -m $AS_INPUT_MAX_LINES -n $root:t -s as_input $as_inputs[1]`"
	  if ($tail_count != 0) then
	    $assembler -o $root:t.o $root:t.as_0.as_input
	    set remove = ($remove $root:t.as_0.as_input)
#ifndef NO_LINK
	    if (! $SAVE_OFILES) set remove = ($remove $root:t.o)
#endif
	    set i = 0
	    set ASSEMBLER_OUTPUT = $root:t.o
	    while ($i <= $tail_count)
	      $assembler -o $ASSEMBLER_OUTPUT $root:t.as_$i.as_input
	      set remove = ($remove $root:t.as_$i.as_input)
#ifndef NO_LINK
	      if (! $SAVE_OFILES) set remove = ($remove $ASSEMBLER_OUTPUT)
#endif
	      set ld_inputs = ($ld_inputs $ASSEMBLER_OUTPUT)
	      @ i++
	      set ASSEMBLER_OUTPUT = $root:t.as_$i.o
	    end
	  else
	    $assembler -o $root:t.o $as_inputs[1]
#ifndef NO_LINK
	    if (! $SAVE_OFILES) set remove = ($remove $root:t.o)
#endif
	    set ld_inputs = ($ld_inputs $root:t.o)
	  endif
	  unset time
	  breaksw
	case *.o:
	  set ld_inputs = ($ld_inputs $as_inputs[1])
	  breaksw
      endsw
      shift as_inputs
    end

#define STAR *
#ifndef NO_LINK
    if (! $THROUGH_OFILES && $#ld_inputs) then
      if ($VERBOSE_MODE) echo "linking $ld_inputs"
      if (! $?OUTPUT_NAME) set OUTPUT_NAME = $ld_inputs[1]:r
      if ($STATISTICS) set time = (0 'Link time: User= %U System= %S Elapsed= %E Avg_Mem= %D')
      $linker -o $OUTPUT_NAME $LINKER_FLAGS \
	      ${AQ_ROOT_DIR}/manager/$VERSION/TARGET/STAR.o \
	      ${AQ_ROOT_DIR}/library/$VERSION/TARGET/STAR.o \
	      $ld_inputs
      unset time
    endif
#endif
  endif
#endif
endif

rm -f $remove
