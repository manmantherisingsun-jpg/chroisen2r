/* ROOT. DistanceCheck supplies a sign-extended 32-bit value. */
/* ROOT 0x1686e, 152 bytes */
int ROOT(long long value) {
    long long scaled;
    long long dividend;
    long long guess;
    if (value <= 0)
        return 0;
    scaled = value * 100;
    dividend = scaled * 100;
    guess = 50;
    for (;;) {
        long long next = (dividend / guess + guess) / 2;
        long long difference = __builtin_llabs(next - guess);
        if (difference <= 10)
            return (next + 50) / 100;
        guess = next;
    }
}
