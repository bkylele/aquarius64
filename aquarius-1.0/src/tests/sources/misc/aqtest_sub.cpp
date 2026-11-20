FIRST_LINE

/*
 * This file is used in 'bench'.  See that file.
 */

#include "bench_setup.cpp"

set benchmarks = ()
while (1)
    set x = $<
    set x = ($x)
    if ($#x == 0) continue
    if ($x[1] == end) break
    if ($x[1] == '#') continue
    switch ($1)
	case check_abs:
	    if ($x[2] == yes) set benchmarks = ($benchmarks $x[1])
	    breaksw
	case check_engine:
	    if ($x[3] == yes) set benchmarks = ($benchmarks $x[1])
	    breaksw
        case time_engine:
            if ($x[5] != 0) set benchmarks = ($benchmarks $x[1] $x[5])
            breaksw
    endsw
end

exec $c_dir/$1 $benchmarks
