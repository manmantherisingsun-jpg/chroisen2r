/* getFormalEquationVal, 58 bytes: base + scale * (level + 10)^power / 10^power.
   Power 0 is linear, power 100 subtracts. The loop keeps level + 10 as a loop invariant. */
int getFormalEquationVal(int level, int power, int base, int scale) {
    int step, numerator, denominator;
    if (power == 0) return base + level * scale;
    if (power != 100) {
        numerator = 1;
        denominator = 1;
        for (step = 0; step < power; step++) {
            numerator *= level + 10;
            denominator *= 10;
        }
        return base + scale * numerator / denominator;
    }
    return base - level * scale;
}
