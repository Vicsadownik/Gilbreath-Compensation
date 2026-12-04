VIC·TORI — GILBREATH MINIMAL 1B
04 December 2026

Two modes, same exact recurrence for stored values. Linux x86-64, CPU with AVX-512, VPCLMULQDQ and VPOPCNTDQ. Single worker. Segmented odd-only sieve, one packed working array, two small head vectors. Only latest checkpoint is replaced atomically. No history or extended statistics. Current numerical input limit is 10^15, not a practical guarantee. Gaps must fit signed int; the code stops if this limit is exceeded.

Build:
 g++ -O3 -march=native -std=c++17 -fopenmp minimal.cpp -o minimal
 g++ -O3 -march=native -std=c++17 -fopenmp verify.cpp -o verify
 ./verify
Usage: ./minimal LIMIT PREFIX_BITS RESUME SAVE REPORT_EVERY
 PREFIX_BITS=0: full diagonal, exact S, actual final residue compared to formula, full suffix coverage checked.
 PREFIX_BITS=512: only first 512 elements (integer head + packed bits); rigorous sufficient certificate for the logical full diagonal, NOT full construction or an independent comparison of actual final residue for long diagonals. S is a lower bound, not exact full sum. Fixed prefix length can fail to certify; the program stops (exit 2) rather than assert success. Cannot reconstruct omitted tail from a prefix checkpoint.
 '-' for RESUME: start at p=3; '-' for SAVE: no disk checkpoint.

Examples (use separate checkpoint files):
 ./minimal 1000000000 512 - latest_prefix.gil 100000000
 ./minimal 2000000000 512 latest_prefix.gil latest_prefix.gil 100000000
 ./minimal 35000000 0 full30inplace.gil latest_full.gil 5000000

Certificate proof. At p=3 empty diagonal, true. Assume all omitted elements of previous row are binary. Compute prefix with original absolute differences, never using compensation formula. Check state x after the retained old prefix <=1; all subsequent operations on binary inputs preserve binary state, so all omitted new elements are binary, including residual. If no omission, x is exact final residual and is checked. Let P be sum of retained new prefix, A_i sum of retained elements strictly before position i. For every retained nonbinary v_i check A_i+2v_i <= P+1 (max over such i); this implies v_i <= 1+sum of retained elements after i, and therefore the full suffix inequality. Every binary element, retained or omitted, automatically satisfies full suffix inequality. Also check actual k <= previous prefix sum +1, hence k <= true S+1. Consequently full coverage and correctness for all k follow from the previously proved equivalence for every certified row. No assumed statistical property of tail. The full sum and independent numerical formula comparison are deliberately not computed for long rows in prefix mode. No universal infinite-domain proof claimed.

Validation: verify.cpp independently computes each scalar diagonal up to 100000 and checks all explicit full and prefix elements, sums, and binary property of every omitted element. Full in-place continuation 25M->30M matches original 30M checkpoint byte for byte. Prefix continuation 600M->1B matches uninterrupted 1B checkpoint byte for byte. 600M run used the earlier two-buffer implementation (minimal_two_buffer.cpp). 1B run uses minimal.cpp (one packed buffer). All times are observed wall seconds in the same available cloud environment but not controlled microbenchmarks. No full-diagonal run beyond 30M completed in this stage. Full mode complexity quadratic in number of primes, prefix certificate mode linear in prime count for fixed prefix plus segmented sieve costs, conditional on certificate continuing to hold.

Checkpoint files included: prefix1b.gil (GIP1), full30inplace.gil (GIL1). Prefix checkpoints preserve a trusted established tail-binary invariant, not omitted bits; do not resume from untrusted files. Source data verification is distinct from mathematical certification. Check SHA256SUMS.txt before use; outputs overwrite the designated latest file.
