import RationalRoots

open OMA.S_oeis_a005259

example : ∀ n : ℕ, 1 < n → ∀ x : ℚ, (aperyPoly n).eval x ≠ 0 :=
  fun _ hn x => AQ.noRationalRoot hn x

#print axioms AQ.noRationalRoot
#print axioms OMA.solution
