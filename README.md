# Gilbreath's Conjecture
## The Direct and Inverse Laws of Diagonal Compensation

![VIC·TORI research cover](assets/cover.png)

**VIC·TORI Research — The Power of Contact**

Official project website: [vic-tori.ai](https://vic-tori.ai/).

Two exact mathematical laws for a finite sequence of nonnegative integers under an explicitly characterized structural condition. For prime-generated diagonals, this condition has been computationally certified through the prime-value bound 1,000,000,000. **This is not a proof of the unrestricted Gilbreath conjecture.**

For a normalized right diagonal r of length n, let S = sum(r), k be the incoming half-gap, and F be the final residual of successive absolute differences. Full coverage means r[i] <= 1 + sum(r[j] for j > i). It holds if and only if F(k) = max(k-S, (k+S) mod 2) for every nonnegative integer k. Under full coverage the inverse law is F(k) >= 2 iff delta K >= 2(n+1) + W, where W = sum((i-1)*r[i]) with one-based indexing. See the [paper](paper/gilbreath.pdf) for proofs and definitions.

| Verification | Prime-value bound | Transitions | Result |
|---|---:|---:|---|
| Original scalar full diagonal | 5,000,000 | 348,511 | zero failures (archived) |
| SIMD full diagonal | 30,000,000 | 1,857,857 | zero failures; reproduced final checkpoint |
| Exact prefix certificate (512 elements) | 1,000,000,000 | 50,847,532 | zero uncertified transitions; reproduced final checkpoint |

The 1B run proves full coverage by a sufficient finite certificate at every transition. It does not construct the entire omitted binary tail or separately compare the inverse resource threshold at scale. The full coverage condition is necessary and sufficient for the direct identity for all hypothetical integer inputs, not for Gilbreath's conjecture alone. The mathematical laws are independent of these finite tests. All reported limits are prime magnitudes, not counts.

## Reproduce

Portable Python test: `python3 tests/test_laws.py`.

Optimized C++: Linux x86-64 with AVX-512, VPCLMULQDQ and VPOPCNTDQ; GCC with OpenMP. From the repository root:

```sh
g++ -O3 -march=native -std=c++17 -fopenmp src/verify.cpp -o verify
./verify
g++ -O3 -march=native -std=c++17 -fopenmp src/minimal.cpp -o minimal
mkdir -p run
./minimal 30000000 0 - run/full30.gil 5000000 > run/full30.csv
./minimal 1000000000 512 - run/prefix1b.gil 100000000 > run/prefix1b.csv
cmp run/full30.gil results/oneb/full30inplace.gil
cmp run/prefix1b.gil results/oneb/prefix1b.gil
```

A failed certificate stops the program; it is not evidence of a counterexample. Resume only from trusted checkpoints. Archived sources, logs and checkpoints are preserved under `results/5m`, `results/full30` and `results/oneb` with their original checksum manifests. Earlier rerun records are at `results/full30.csv`, `results/prefix1b.csv` and `results/verify.txt`; the v1.0.0 repeat is in `results/release_1.0.0/`. Wall-clock timings are environment-dependent. Run `sha256sum -c SHA256SUMS` from the repository root to verify the release bundle.

## Research provenance

[The Power of Contact — discovery account](discovery/README.md). Mathematical verification is independent of AG. The internal AG implementation is deliberately not disclosed. The numerical range is not a claim of a world record or a priority claim.

## Status and citation

**Version 1.0.0 — 4 December 2026**

VIC·TORI Research: **VIKTOR — Human Researcher; TORI — AI Research Collaborator; Active Graph (AG) — Cognitive Research System.** VIKTOR is responsible for the manuscript; TORI is the project-designated AI research collaborator based on OpenAI language models. AG contributed candidate-function discovery; the proofs and verification do not depend on it. Cite the project using [CITATION.cff](CITATION.cff). The article is available as [PDF](paper/gilbreath.pdf) and LaTeX source. See [licenses](LICENSE.md) and [release verification](results/REPRODUCTION.md). No DOI or digital signature is claimed before actual deposit and signing.

To rebuild the article with a standard LaTeX installation: `cd paper && pdflatex gilbreath.tex && pdflatex gilbreath.tex`.


Local publication and signing instructions: [PUBLISH.md](PUBLISH.md).
