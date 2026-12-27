# Risch algorithm — reading list

Reference material for anyone who wants to understand *why* Phase 5's
symbolic integrator stops where it does, or who is tempted to push it
further.

## Why this is here

[The Phase 5 specification](../phases/phase5-spec.md) excludes general
Risch-class symbolic integration. Implementing differential field
extensions and their algebraic operations would go well beyond the
calculator's integration rules. There are also concrete constraints in
the current implementation.

- Numeric nodes in [the expression tree](../../src/math/cas/expr.hpp)
  use floating-point values. Arbitrary-precision integer and rational
  operations would require a representation for those values.
- [The expression pool](../../src/math/cas/expr.cpp) shares a fixed
  workspace with temporary arrays. Large intermediate expressions
  can exhaust the space available to one calculation.
- Pico 1 performs floating-point calculations in software. Measure the
  runtime and stack on both boards before extending a transformation.

## Reading order, easiest to hardest

1. **Wikipedia — Risch algorithm**
   <https://en.wikipedia.org/wiki/Risch_algorithm>

   Start here: why integration of elementary functions is *decidable* at all,
   why differentiation is trivial and integration is not, and where the
   algorithm fails to terminate in practice.

2. **Bronstein — Symbolic Integration Tutorial** (ISSAC'98 course notes)
   <https://www-sop.inria.fr/cafe/Manuel.Bronstein/publications/issac98.pdf>

   The actual on-ramp. Written as course notes, meant to be read start to
   finish rather than referenced.

3. **Bronstein — *Symbolic Integration I: Transcendental Functions***
   (book, 2nd ed., Springer)

   The reference textbook. **Chapter 2 alone is worth reading in isolation**
   — rational function integration via Hermite reduction plus
   Rothstein-Trager / Lazard-Rioboo-Trager. It is the fully-worked, tractable
   slice, before differential fields and Liouville's theorem for the
   transcendental case.

4. **MathWorld — Risch Algorithm**
   <https://mathworld.wolfram.com/RischAlgorithm.html>

   Quick-reference summary, useful once the shape is already clear from (1)
   and (2).

5. **SymPy's Risch implementation** (source — browse the repo)

   Compare the implemented cases with Bronstein's pseudocode, paying
   particular attention to restrictions on the input class.
   Discussion thread: <https://groups.google.com/g/sympy/c/bYHtVOmKEFs>

## Past the base algorithm

Generalization of Risch's algorithm to special functions (erf, Ei, …):

- Springer: <https://link.springer.com/chapter/10.1007/978-3-7091-1616-6_12>
- arXiv preprint: <https://arxiv.org/pdf/1305.1481>

## What Phase 5 does instead

The [integrator](../../src/math/cas/integrate.cpp) combines a table of
known primitives, linearity, linear substitutions and one level of
integration by parts. A definite integral can fall back to numerical
integration. Failure to find a symbolic result leaves open whether an
elementary antiderivative exists. See [ti-parity.md](../notes/ti-parity.md)
for the original feature comparison.
