import Mathlib.Algebra.GCDMonoid.Finset
import Mathlib.Algebra.Polynomial.Taylor
import Mathlib.Algebra.Polynomial.Roots
import Mathlib.Data.Nat.Choose.Bounds
import Mathlib.Data.Nat.Choose.Central
import Mathlib.Data.Nat.Choose.Factorization
import Mathlib.Data.Nat.Choose.Lucas
import Mathlib.Data.Nat.Choose.Vandermonde
import Mathlib.Data.Nat.Factorization.LCM
import Mathlib.FieldTheory.Finite.Basic
import Mathlib.NumberTheory.Padics.PadicVal.Basic
import Mathlib.RingTheory.Polynomial.RationalRoot
import Mathlib.Tactic.Field
import Mathlib.Tactic.FinCases
import Mathlib.Tactic.GCongr
import Mathlib.Tactic.IntervalCases
import Mathlib.Tactic.LinearCombination
import Mathlib.Tactic.Linarith
import Mathlib.Tactic.NormNum
import Mathlib.Tactic.Positivity
import Mathlib.Tactic.Push
import Mathlib.Tactic.Ring

/-!
Minimal interface for the proof in open-math-agents PR 287910.
Extracted from the statement by @niclorusso and the reduction by @i-qedaudit
at b0b0573b32f7690152daa4145554d5984b3014fe (Apache-2.0).
Only the two definitions below are needed. No conjecture is imported.
-/

namespace OMA.S_oeis_a005259

open Polynomial

/-- The Apéry polynomial `A_n(x) = Sum_{k=0..n} binomial(n,k)^2 * binomial(n+k,k)^2 * x^k`
over `ℚ`. -/
noncomputable def aperyPoly (n : ℕ) : ℚ[X] :=
  ∑ k ∈ Finset.range (n + 1), C ((n.choose k : ℚ) ^ 2 * ((n + k).choose k : ℚ) ^ 2) * X ^ k

end OMA.S_oeis_a005259

namespace OMA.R_oeis_a005259_R2_H3_R1

/-- For the remaining mixed indices, the only possible rational roots have a positive
even denominator dividing the square of the central binomial coefficient. -/
def H1 : Prop := ∀ n : ℕ, 1<n → (∀ p r : ℕ, p.Prime → n ≠ p^(r+1)) →
  (∀ r : ℕ, n ≠ 3*11^r) →
  ∀ b : ℤ, 0<b → 2∣b → b∣((2*n).choose n : ℤ)^2 →
    (OMA.S_oeis_a005259.aperyPoly n).eval (-1/(b:ℚ)) ≠ 0

end OMA.R_oeis_a005259_R2_H3_R1
