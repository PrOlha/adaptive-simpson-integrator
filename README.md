# Adaptive Simpson Integrator

A C++ numerical analysis utility that computes definite integrals of mathematical functions to a user-specified precision using **Composite Simpson's Rule** combined with **Runge's error estimation**.

## Features

* **Adaptive Grid Refinement:** Starts with an initial partition (`n = 4`) and dynamically doubles the number of subdivisions (`n *= 2`) until the estimated error falls below the target tolerance (`eps`).
* **Runge's Rule Error Estimation:** Evaluates integration accuracy at each refinement step using the formula $\vert{}S_{2n} - S_n\vert{} / 15$.
* **Function Pointer Architecture:** Accepts any single-variable mathematical function (`double (*func)(double)`) as an argument, making it easy to extend or integrate different expressions (currently configured for $f(x) = x^2 e^{-x}$).
* **Edge Case & Input Validation:** Handles inverted integration limits ($a > b$), zero-length intervals ($a = b$), and validates positive error tolerance values.

## Tech Stack

* **Language:** C++17
* **Standard Library:** `<cmath>`, `<iostream>`
* **Build System:** CMake
