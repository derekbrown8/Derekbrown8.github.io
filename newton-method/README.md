# When Newton’s method skips the nearest root

**How much does a tighter tolerance cost, and which root does the method reach?**

[Open the executed notebook](analysis.ipynb) · Python · NumPy · numerical methods

I tested four initial guesses at two tolerances for the polynomial x²(x − 3)(x + 1). The factored form supplies the exact roots, so I checked both the final error and the residual for each run.

## Results

Starting at 2, the first step lands at −1 even though 3 is closer. Starting at 1, the error roughly halves near the double root at zero. Tightening the tolerance from 10⁻⁶ to 10⁻¹⁰ takes 34 iterations instead of 21. Starting at 4 takes just one extra iteration.

![Log error by iteration for four starting guesses](result.png)

The straight descent on the log scale shows linear convergence to the double root.

## Reproduce the analysis

Follow the [environment setup](../README.md#running-the-notebooks) and open [analysis.ipynb](analysis.ipynb) in JupyterLab. Run all cells from the top.

All functions, derivatives, test cases and checks are defined in the notebook. Run the cells in order to regenerate the error histories and convergence plot.
