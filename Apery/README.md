# Rational zeros of Apéry polynomials

**Timo Sachsenberg** · Preprint · 17 December 2026

[Read the paper](paper/apery-rational-zeros.pdf) · [LaTeX source](paper/apery-rational-zeros.tex) · [Lean proof](RationalRoots.lean) · [Independent finite checks](verify_finite.cpp)

For every integer $n>1$ and every rational number $x$,

$$
A_n(x) = \sum_{k=0}^n \binom{n}{k}^2\binom{n+k}{k}^2 x^k \ne 0.
$$

Thus the only rational zero in this family is $-1/4$, in degree one.
This proves the linear-factor case of [Zhi-Wei Sun's conjecture](https://oeis.org/A005259).
Whether a polynomial in the family can split over the rationals into two factors
of degrees at least two remains a separate question.

## Check the theorem

This directory is an independent Lake project. Its toolchain is Lean 4.33.1,
with mathlib pinned to `0df444a360eaa60ab8c11dca51a86af692955474`.
With [elan](https://github.com/leanprover/elan) installed, run the following
from the repository root.

```sh
cd Apery
lake exe cache get
lake build
lake env lean Audit.lean
```

The build uses one Lean worker to limit peak memory during kernel reduction
of the sieve certificates. It can take several minutes. The project does
not need a checkout of Open Math Agents.

Lean 4.33.1 reports one warning at line 746 about the exponent 100001
exceeding the default reduction threshold. This concerns an attempted
numeric simplification. The proof uses the lemma
`Nat.testBit_two_pow_sub_one` and completes with the default threshold.

[Audit.lean](Audit.lean) checks the unrestricted theorem against the statement
above and prints the axiom dependencies of both `AQ.noRationalRoot` and
`OMA.solution`. The expected dependencies are `propext`, `Classical.choice`
and `Quot.sound`. The second declaration applies the first to the narrower
[Left to Solve task](https://lefttosolve.com/p/oeis-a005259.R2.H3.R1.H1).

## Guide to the proof

| Paper | What to look for in [RationalRoots.lean](RationalRoots.lean) |
| --- | --- |
| §§2–3 | `AperyNext.noQuarter`, `AQ.Sieve.small` and `AperyNext.finiteUpper` force a putative root $-1/b$ to have $b\ge 2^{36}$ and $n>100000$. |
| §4 | `AQ.q_bound`, `AQ.orth` and `AQ.reduceSum` control the quotient and cancel the first shifts. |
| §§5–6 | `AQ.qDen`, `AQ.D_bound`, `AQ.size` and `AQ.vanish` show the weighted sums vanish. |
| §7 | `AQ.interpGeneral`, `AQ.impossible` and `AQ.large` rule out the remaining range. |
| §8 | `AQ.noRationalRoot` gives the theorem for every degree above one. |

## Reproduce the two finite computations independently

From this directory, compile the optional standard C++17 program.

```sh
c++ -std=c++17 -O3 verify_finite.cpp -o verify_finite
./verify_finite
```

Expected output

```text
digit sieve survivors 4
max (2n-1) z(n) = 125702029 at n = 85980, z(n) = 731
both checks passed
```

The verifier enumerates residue classes and computes least common multiples.
Lean independently checks certificates by kernel reduction. The formal proof
does not depend on the executable.

## Build the paper

From this directory, with a standard TeX Live installation, run

```sh
cd paper
latexmk -pdf -interaction=nonstopmode -halt-on-error apery-rational-zeros.tex
```

## Source and credits

The 3,924-line proof is the [original merged file](https://github.com/lefttosolve2/open-math-agents/blob/b0b0573b32f7690152daa4145554d5984b3014fe/proofs/oeis-a005259.R2.H3.R1.H1.lean)
from [Open Math Agents PR 287910](https://github.com/lefttosolve2/open-math-agents/pull/287910).
Its Git blob ID is `a9c1f066470de3cd13267d1c21009bd47677cf2c`.

The [local interface](OMAReductions/R_oeis_a005259_R2_H3_R1.lean) retains only
the two needed definitions from the original project and imports mathlib
directly. It introduces no theorem or axiom. See [NOTICE](NOTICE) and the
[Apache 2.0 license](LICENSE-lean.txt) for provenance of the Lean sources.

The proof and formalization were developed with OpenAI Codex (GPT-6).
Codex also drafted the manuscript and prepared the independent checks.
Section 8 credits the earlier contributions and explains where the exposition
uses a different argument to reach the same bound or identity.
