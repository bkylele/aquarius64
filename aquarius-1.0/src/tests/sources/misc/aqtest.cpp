FIRST_LINE

/*
 * This script file processes each benchmark in a list.  The first argument
 * specifies the type of processing.  The second argument is a list of
 * benchmarks (all benchmarks are processing if none are given).  The types
 * of processing available are:
 *	make_expected_output - run through Quintus prolog to determine the
 *		expected output from the benchmark.  Outputs are saved in
 *		Output/*.out.
 *	make_expected_bam - compile benchmarks with analysis, for the VLSI-BAM,
 *		and run on the VLSI-BAM simulator.  Outputs are saved in Bam.
 *		Saved files are: *.b (BAM code), *.v (VLSI-BAM code),
 *		*.r (repaired code), *.ro (reordered code), *.o (assembled),
 *		*.stats (execution statistics), and *.sim (program output).
 *		Processing logs are saved in Results/*.eb_log
 *	check_abs - compile benchmarks (writing versions) into BAM code and
 *		simulate using bamspec.  Program output is compared with
 *		expected outputs.  Processing logs are saved in
 *		Results/*.ca_log
 *	check_bam - compile benchmarks (writing versions) into VLSI-BAM code
 *		and simulate using bamsim.  Program output is compared with
 *		expected outputs.  Processing logs are saved in
 *		Results/*.cb_log
 *	check_mips - compile benchmarks (writing versions) into MIPS code
 *		and execute.  Program output is compared with expected outputs.
 */

if ($#argv != 1) then
    echo "usage: bench <processing-type>"
    exit
endif

echo ""
echo "Processing: $1"

#include "bench_setup.cpp"

exec $c_dir/bench1 $1 < $c_dir/benchmark.list >& $r_dir/$AQ_ENGINE_PROC,$AQ_ENGINE_OS/$1.log
