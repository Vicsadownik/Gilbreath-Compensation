# Reproduction and validation

Original archive SHA-256 manifests checked successfully. Fresh checks used the archived one-buffer implementation on an Intel Xeon Platinum 8573C environment, GCC with `-O3 -march=native -std=c++17 -fopenmp`. Exact full run through 30M: 17.793244 seconds; 512-prefix run through 1B: 18.850426 seconds. Both final binary checkpoints matched archived files byte-for-byte (`cmp` exit zero). Fresh scalar comparison through 100,000 matched every element and checked omitted-tail binarity. `law_tests.txt` records the separately added portable test of both analytic laws.

Original logs remain in their corresponding subdirectories with manifests unchanged. The full30 benchmarks also contain historical partial/failed performance trials; they are not completed verification ranges. No standalone numerical inverse-threshold measurement at 1B is claimed. No AG engine or internal logs are included.

## v1.0.0 pre-publication repeat

Independent law tests and scalar comparison repeated. Both large runs were launched concurrently in the same environment; their elapsed times are observations, not controlled benchmarks. Full 30M: 18.220353 s. Prefix 1B: 21.370144 s. Both exited successfully and `cmp` confirmed exact equality with the archived checkpoints. See `release_1.0.0/` for the output and checksum checks.
