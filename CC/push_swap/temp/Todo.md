# TODO
- add basic functions:
	- [ ]Argument and Flag Parsing: Parses command-line options (--simple, --medium, --complex, --adaptive, and --bench) and collects the integer arguments for stack a, handling empty input gracefully and reporting invalid syntax or unknown flags as errors.
	- [ ]Input Validation and Conversion: Checks each argument to ensure it represents a valid signed integer within range with no duplicates, converting strings into numerical values and triggering a clean error exit on invalid input.
	- [ ]Stack Initialization and Cleanup:Builds stack a in the exact order given (first argument at the top) and initializes an empty stack b, while providing cleanup routines to free all allocated memory safely on errors or completion.
	- [ ]Stack Inspection and Query Helpers:Queries stack state such as current size, whether stack a is already sorted in ascending order, or positions/values of elements (useful for small-input handling, checks, and strategy execution).
	- [X]Disorder Metric Calculator:Computes the initial disorder of stack a before any moves are made by comparing all pairs of elements to count out-of-order inversions relative to total pairs, returning a normalized value used by --adaptive and --bench.
	- [ ]Core Stack Operations: Implements the allowed stack instructions (sa, sb, ss, pa, pb, ra, rb, rr, rra, rrb, rrr), updating stack pointers/elements cleanly, enforcing no-op rules on empty/single-element cases where required, printing each operation to standard output, and tracking operation counts for --bench.
	- [ ]Benchmark and Error Output Handlers:Formats and writes "Error" to standard error when needed, and outputs benchmark metrics (disorder percentage, selected strategy and complexity class, total operations, and per-operation counts) to standard error when --bench is active.
	- [ ]Create the checker from the bonus.
