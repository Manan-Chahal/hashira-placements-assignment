# Hashira Placements Assignment - Polynomial Interpolation Solution

## Problem Description
This is a Shamir's Secret Sharing implementation where we need to reconstruct a polynomial from its evaluations at different points, given in various number bases.

## Algorithm
1. **Base Conversion**: Convert all given values from their respective bases to decimal
2. **Point Formation**: Create (x, y) coordinate pairs where x is the root index and y is the converted decimal value
3. **Lagrange Interpolation**: Use Lagrange interpolation formula to find the polynomial's constant term (the secret)

## Key Concepts
- **n**: Total number of roots provided
- **k**: Minimum number of roots needed (degree of polynomial + 1)
- **Secret**: The constant term of the polynomial (value at x=0)

## Test Cases Results

### Test Case 1
- n=4, k=3
- Points: (1,4), (2,7), (3,12), (6,39)
- **Secret: 3**

### Test Case 2
- n=10, k=7
- Using first 7 points for interpolation
- **Secret: -6290016743746465792**

## Mathematical Formula
The Lagrange interpolation formula used:
```
f(0) = Σ(i=0 to k-1) yi * Π(j=0 to k-1, j≠i) (-xj)/(xi - xj)
```

## Compilation and Execution
```bash
g++ -o code code.cpp
./code.exe
```

## Files
- `code.cpp`: Main implementation
- `README.md`: This documentation file

## Implementation Details
- Uses double precision for handling large numbers
- Implements manual base conversion for bases 2-16
- Uses Lagrange interpolation for polynomial reconstruction
- Hardcoded test cases for verification
