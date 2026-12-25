#include "../include/runtime-globals.h"


/* WINE_RAND 0x16178, 84 bytes */
int WINE_RAND(int maximum)
{
    unsigned long long seed;
    long long numerator;
    long long denominator;

    if (maximum <= 0)
        return 0;

    seed = *(unsigned long long *)&Next_Seed * 0x343fdULL + 0x269ec3ULL;
    /* Corresponding unsigned lvalues may access the signed seed object. */
    *(unsigned long long *)&Next_Seed = seed;

    numerator = (long long)((seed >> 16) & 0x7fffffffULL);
    /* ARM32 GCC maps the wrapped unsigned bound to its signed bit pattern. */
    denominator = (long long)(int)((unsigned int)maximum + 1U);
    return (int)(numerator % denominator);
}
