#ifndef C2R_PORT
_Static_assert(sizeof(int) == 4 && sizeof(long) == 4 && sizeof(void *) == 4, "ARM32 matching widths");
#endif
/* Reducing each 5552-byte block bounds the unsigned accumulators. */
/* adler32 0x96eac, 516 bytes */
unsigned int adler32(unsigned int adler, const unsigned char *buf, unsigned len) {
    unsigned int sum2;
    unsigned n;
    sum2 = adler >> 16;
    adler &= 0xffffU;
    if (len == 1) {
        adler += buf[0];
        if (adler >= 65521U) adler -= 65521U;
        sum2 += adler;
        if (sum2 >= 65521U) sum2 -= 65521U;
        return adler | (sum2 << 16);
    }
    if (buf == 0) return 1U;
    if (len < 16) {
        while (len--) {
            adler += *buf++;
            sum2 += adler;
        }
        if (adler >= 65521U) adler -= 65521U;
        sum2 %= 65521U;
        return adler | (sum2 << 16);
    }
    while (len >= 5552U) {
        len -= 5552U;
        n = 5552U / 16;
        do {
            adler += buf[0];
            sum2 += adler;
            adler += buf[1];
            sum2 += adler;
            adler += buf[2];
            sum2 += adler;
            adler += buf[3];
            sum2 += adler;
            adler += buf[4];
            sum2 += adler;
            adler += buf[5];
            sum2 += adler;
            adler += buf[6];
            sum2 += adler;
            adler += buf[7];
            sum2 += adler;
            adler += buf[8];
            sum2 += adler;
            adler += buf[9];
            sum2 += adler;
            adler += buf[10];
            sum2 += adler;
            adler += buf[11];
            sum2 += adler;
            adler += buf[12];
            sum2 += adler;
            adler += buf[13];
            sum2 += adler;
            adler += buf[14];
            sum2 += adler;
            adler += buf[15];
            sum2 += adler;
            buf += 16;
        } while (--n);
        adler %= 65521U;
        sum2 %= 65521U;
    }
    if (len) {
        while (len >= 16U) {
            len -= 16U;
            adler += buf[0];
            sum2 += adler;
            adler += buf[1];
            sum2 += adler;
            adler += buf[2];
            sum2 += adler;
            adler += buf[3];
            sum2 += adler;
            adler += buf[4];
            sum2 += adler;
            adler += buf[5];
            sum2 += adler;
            adler += buf[6];
            sum2 += adler;
            adler += buf[7];
            sum2 += adler;
            adler += buf[8];
            sum2 += adler;
            adler += buf[9];
            sum2 += adler;
            adler += buf[10];
            sum2 += adler;
            adler += buf[11];
            sum2 += adler;
            adler += buf[12];
            sum2 += adler;
            adler += buf[13];
            sum2 += adler;
            adler += buf[14];
            sum2 += adler;
            adler += buf[15];
            sum2 += adler;
            buf += 16;
        }
        while (len--) {
            adler += *buf++;
            sum2 += adler;
        }
        adler %= 65521U;
        sum2 %= 65521U;
    }
    return adler | (sum2 << 16);
}
