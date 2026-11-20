FIRST_LINE

/*
 * This script file makes the expected output files.  This is a temporary
 * file.
 */

set TEST_DIR = CWD

#include "aqtest_setup.cpp"

set save = 0
set noglob
set ENGINEP = $AQ_ENGINE_PROC,$AQ_ENGINE_OS,$AQ_ENGINE_PROLOG
set API = $TEST_DIR/../top_level/$AQ_ENGINE_VERSION/top_level.$ENGINEP

pushd $o_dir >& /dev/null

foreach a ($argv)
    unset noglob ; \
    pushd $s_dir >& /dev/null ; \
    set files = test_$a.pl ; \
    popd >& /dev/null ; \
    set noglob
    foreach f ($files)
	if (-e $i_dir/$f:r.input) then
	    unset noglob ; \
	    pushd $i_dir >& /dev/null ; \
	    set inputs = $f:r*.input ; \
	    popd >& /dev/null ; \
	    set noglob
	else
	    set inputs = "/dev/null"
	endif

	foreach i ($inputs)
	    if ($i == /dev/null) then
		$API << END
		    no_style_check(single_var).
		    assert(entry(_)).
		    assert(mode(_,_,_,_,_)).
		    assert(option(_)).
		    assert(notoption(_)).
		    assert(o(_)).
		    consult('$s_dir/$f').
		    tell('$o_dir/$f:r.output'),
			(main;write('main failed'),nl),told.
END
	    else
		$API << END
		    no_style_check(single_var).
		    assert(entry(_)).
		    assert(mode(_,_,_,_,_)).
		    assert(option(_)).
		    assert(notoption(_)).
		    assert(o(_)).
		    consult('$s_dir/$f').
		    see('$i_dir/$i'),tell('$o_dir/$i:r.output'),
			(main;write('main failed'),nl),seen,told.
END
	    endif
	end
    end
end

popd >& /dev/null
