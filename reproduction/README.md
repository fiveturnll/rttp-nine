# Nine legal histories on ten teams at capacity three

Read the [Chinese note](../paper/RTTP_nine_zh.md) or the [English paper](../paper/RTTP_nine.pdf). The [LaTeX source](../paper/RTTP_nine.tex) is also available. The proof concerns prescribed rows with at most one row of sizes 3,2,2,2. The designated team has its nine away games in a single marker. Only the nine other histories are guaranteed. Neither an arbitrary marker split nor a universal ten-team completion is claimed.

## Construct an order for one input

From the unpacked root, run the following with Python 3.10 or newer.

~~~bash
python3 construct.py example.json 9 > order.json
python3 construct.py example2.json 9 1 > attempt.json
~~~

Input may be an array of ten rows, or a JSON object containing this array as "trips". Each row is a list of ordered trips. Use team numbers 0 through 9 and enter every other team exactly once per row. The designated team argument defaults to 9. It must be the unique four-trip team if there is one. The optional last integer asks for full completion attempts on at most that many distinct terminal prefix states. The standalone constructor takes the first admissible cut and can exhaustively search its prefix states. Runtime varies by input. It does not optimize routes or compute the independent lower bound.

The "events" array gives traveler and destination set in search order, with one all-opponents marker in projection mode. The "games_away_home" array gives the actual 90 oriented fixtures as [away,home]. "nine_only" is a projection and leaves the marker team's away streak illegal. Only "all_ten" denotes a legal full schedule. The extra attempts are optional. Failure of those attempts does not disprove existence. The constructor is separate from the exhaustive proof.

## Two small obstruction certificates

~~~bash
python3 obstruction.py
python3 obstruction.py 2
~~~

Each JSON stores the rows, reserved trips, original prefix, three legal nine-team projections, an alternate prefix and a complete schedule. The checker verifies the first-departure obstructions, directions, opponent lists, run lengths, game counts and unit-metric cost. It also exhausts a relaxed 102-state search on the second example. These two scripts need no compiler.

## Finite proof

Use a writable copy, GNU C++17 with libstdc++ supporting bitset traversal, and Python 3.10 or newer with only the standard library. Keep assertions on. The full computation is substantial. JOBS controls parallel processes.

~~~bash
python3 run.py check
JOBS=4 python3 run.py all
JOBS=4 python3 crosscheck.py
~~~

The check command verifies the graph totals, coverage domains, expected records, inheritance of the bounds, and examples. The all command additionally rebuilds and repeats the four finite stages. They can be run separately using selection, prefix, eight and nine as arguments to run.py. Each stage compares the computed data with the stored records, ignoring only order between records. Verification requires every stage. The stored counts are not stand-alone proofs.

The optional crosscheck interchanges the two implementations of the visitor-pair traversal on every 257th retained graph, starting from the first. All certified vectors agreed for 182 graphs in this run. Pass an integer argument to set the stride. These implementations share the solver for one pair of rows. This comparison is not independent external verification.

## Contents

- selection/ contains the earlier selection proof and its reference output. The subdirectory driver is invoked by run.py.
- graphs.cpp generates the graphs before the final two restrictions. Each line records arc count, orbit size and seven outgoing masks.
- extra.hpp, prefix.cpp, adapt.cpp implement prefix witnesses, product covers and the two modes of interface checking. The first column of each prefix log is the one-based line in the graph generator. Subsequent fields give arcs, tuple count, queries, search attempts, largest box, mean volume and mean bit operations per query rounded down, orbit size, rejections and accepted boxes.
- minimal.hpp, engine.hpp and step8.cpp enumerate marker bounds and verify the eight-team step. For each vertex i, bit i of a bound encodes at least two and bit 7+i encodes three. With the empty graph the first vertex always uses the separate zero-visit test. results/lib lists graph index, minimal vectors, rejected minima, visitor pairs, candidate tests, individual set checks, witness calls, search nodes, retained count and retained masks.
- nine.hpp, rectangles.hpp, pairs.cpp check nine-team extensions one visitor pair at a time. bulk.hpp and bulk.cpp group up to 64 visitor pairs in parallel. results/base9.log uses the first implementation for two or more zero rows and the second otherwise. results/lift9.log uses the second for additional bounds. Each line records graph index, candidate count, number of visitor pairs, table or block checks, individual search calls, retained count and retained masks. Diagnostics about discarded candidates on standard error from pairs.cpp are expected.
- profile_tools.py raises single coordinates, removes redundant tests and forms the input for complete prefix rechecks. An abandoned bound never certifies a case.
- results/prefix.log, results/adapt.log and results/recover9.log hold the three prefix computations. verification.txt records the final audit and cross-check output.

The proof computation used fixed graph-index seeds and multiple batches. The driver merges that work into one reproducible run. The full stages were computed during development. The final assembled package was audited with check and the sampled cross-check.
