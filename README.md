



This program solves for the coefficients of a polynomial given roots and their values expressed in various numeric bases. It reads input from a JSON file (`input.json`), converts the values to decimal, and uses Gaussian elimination to find the polynomial coefficients.

## How It Works

* Parses the JSON input containing the number of roots (`n`), the minimum roots needed (`k`), and each root’s base and value.
* Converts each root’s value from its base to a decimal integer.
* Uses the root indices as x-values and the converted values as y-values.
* Constructs a Vandermonde matrix and applies Gaussian elimination to solve for the polynomial coefficients.
* Prints the coefficients to the console.

## Usage

1. Place your `input.json` file in the same directory as the executable.

2. Compile the C program:

   ```bash
   gcc -o polynomial_solver polynomial_solver.c -lm
   ```

3. Run the program:

   ```bash
   ./polynomial_solver
   ```

4. View the polynomial coefficients output in the terminal.

## Input Format

The input file must be named `input.json` and follow this structure:

```json
{
  "keys": {
    "n": <number_of_roots>,
    "k": <minimum_roots_needed>
  },
  "1": {
    "base": "<base_of_root_1>",
    "value": "<value_of_root_1>"
  },
  "2": {
    "base": "<base_of_root_2>",
    "value": "<value_of_root_2>"
  },
  ...
}
```

Example:

```json
{
  "keys": {
    "n": 4,
    "k": 3
  },
  "1": {
    "base": "10",
    "value": "4"
  },
  "2": {
    "base": "2",
    "value": "111"
  },
  "3": {
    "base": "10",
    "value": "12"
  },
  "6": {
    "base": "4",
    "value": "213"
  }
}
```




