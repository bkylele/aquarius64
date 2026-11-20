FIRST_LINE

/*
 * This script file checks the functionality of the interpreter, compiler,
 * back-end, and runtime for the current engine, on a set of Aquarius test
 * programs.
 */

set TEST_DIR = $AQ_ROOT_DIR/tests

#include "aqtest_setup.cpp"

set save = 0
/* set versions = (a0_f0 a0_f1 a1_f0 a1_f1) */
set versions = (a1_f1)
set noglob

set ENGINE = $AQ_ENGINE_PROC,$AQ_ENGINE_OS
set ENGINEP = $ENGINE,$AQ_ENGINE_PROLOG
set API = $TEST_DIR/../top_level/$AQ_ENGINE_VERSION/top_level.$ENGINEP
set APC = $TEST_DIR/../apc/$AQ_ENGINE_VERSION/$ENGINE/apc.$ENGINEP

pushd $t_dir/$AQ_ENGINE_PROC,$AQ_ENGINE_OS >& /dev/null

while ($#argv != 0)

    if ($1 == "-s") then
	set save = 1
	shift

    else if ($1 == "-v") then
	set versions = $2
	shift
	shift

    else
	# Get test file names
	unset noglob
	pushd $s_dir >& /dev/null ; \
	set files = test_$1.pl ; \
	popd >& /dev/null
	shift

	foreach f ($files)

	    echo ""
	    echo "Checking $f"

	    foreach v ($versions)

		echo "Version: $v"

		# Build the source file
		switch ($v)
	 	    case "a0_f0":
			cat << END > $f
			    :- notoption(analyze).
			    :- notoption(factor).
			    :- notoption(arithmetic_error_check).
END
			breaksw
		   case "a0_f1":
			cat << END > $f
			    :- notoption(analyze).
			    :- option(factor).
			    :- notoption(arithmetic_error_check).
END
			breaksw
		    case "a1_f0":
			cat << END > $f
			    :- option(analyze).
			    :- option(analyze_uninit_reg).
			    :- notoption(factor).
			    :- notoption(arithmetic_error_check).
END
			breaksw
		    case "a1_f1":
			cat << END > $f
			    :- option(analyze).
			    :- option(analyze_uninit_reg).
			    :- option(factor).
			    :- notoption(arithmetic_error_check).
END
		    breaksw
		endsw
		cat $s_dir/$f >> $f

		# Compile the test program
		$APC -v -vr $AQ_ENGINE_VERSION -sb -ss -so -st $f
		
		# Get input file names (if any)
		if (-e $i_dir/$f:r.input) then
		    pushd $i_dir >& /dev/null ; \
		    set inputs = $f:r*.input ; \
		    popd >& /dev/null
		else
		    set inputs = "/dev/null"
		endif

		# Run the test program, once for each input
		echo "Executing Benchmark"
		foreach i ($inputs)
		    if ($i == /dev/null) then
			if (-e $f:r.output) rm -f $f:r.output* >& /dev/null
			/bin/csh << END
			set time = (0 'User= %U System= %S Elapsed= %E Avg_Mem= %D')
			./$f:r > $f:r.output
END
			foreach o ($f:r.output*)
			    echo -n "Check compiler output $o"
			    diff $o_dir/$o $o | wc -l
			    diff $o_dir/$o $o
			end /* for each output */

			if (! -e $s_dir/$f:r.no_int) then
			    if (-e $f:r.output) rm -f $f:r.output* >& /dev/null
			    /bin/csh << END2
			    set time = (0 'User= %U System= %S Elapsed= %E Avg_Mem= %D')
			    $API << END
			    ['$f'].
			    tell('$f:r.output'),main,told.
END
END2
			    foreach o ($f:r.output*)
				echo -n "Check interpreter output $o"
				diff $o_dir/$o $o | wc -l
				diff $o_dir/$o $o
			    end /* for each output */
			endif /* no interpreter */

		    else
			if (-e $f:r.output) rm -f $f:r.output* >& /dev/null
			/bin/csh << END
			set time = (0 'User= %U System= %S Elapsed= %E Avg_Mem= %D')
			./$f:r > $i:r.output < $i_dir/$i
END
			foreach o ($i:r.output*)
			    echo -n "Check compiler output $o"
			    diff $o_dir/$o $o | wc -l
			    diff $o_dir/$o $o
			end /* for each output */

			if (! -e $s_dir/$f:r.no_int) then
			    if (-e $f:r.output) rm -f $f:r.output* >& /dev/null
			    /bin/csh << END2
			    set time = (0 'User= %U System= %S Elapsed= %E Avg_Mem= %D')
			    $API << END
			    ['$f'].
			    see('$i_dir/$i'),tell('$i:r.output'),main,told,seen.
END
END2
			    foreach o ($i:r.output*)
				echo -n "Check interpreter output $o"
				diff $o_dir/$o $o | wc -l
				diff $o_dir/$o $o
			    end /* for each output */
			endif /* no interpreter */

		    endif
		end /* for each input */

	    end /* for each version */

	    if (! $save) rm -f $f:r $f:r.*

	end /* for each file */

	set noglob

    endif

end /* while more arguments */

unset noglob

popd >& /dev/null

