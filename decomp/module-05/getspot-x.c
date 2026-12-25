/* Part-field leaves; original ..0x31524, 0x318e0, 0x8ffc4. */
/* getspotX 0x314ce, 14 bytes */
int getspotX(const unsigned char *bytes) {
    return bytes[3] + ((bytes[2] & 1) << 8);
}

/* getspotY 0x314dc, 14 bytes */
int getspotY(const unsigned char *bytes) {
    return bytes[4] + ((bytes[2] & 2) << 7);
}

/* getPartAlpha 0x314ea, 10 bytes */
int getPartAlpha(const unsigned char *bytes) {
    return ((bytes[2] >> 6) << 6) + 0x3f;
}

/* getPartColor 0x314f4, 8 bytes */
int getPartColor(const unsigned char *bytes) {
    return bytes[5] & 0xf;
}

/* getPartEffect 0x314fc, 6 bytes */
int getPartEffect(const unsigned char *bytes) {
    return bytes[5] >> 4;
}

/* getPartOp 0x31502, 28 bytes */
int getPartOp(const unsigned char *bytes) {
    int value = bytes[6] & 0xf;
    if (value > 7) return (value - 7) * 10 + 0x1f;
    return (value << 2) + 3;
}

/* getPartRotate 0x3151e, 6 bytes */
int getPartRotate(const unsigned char *bytes) {
    return bytes[6] >> 5;
}

/* getPartScale 0x318e0, 8 bytes */
int getPartScale(const unsigned char *bytes) {
    return ((unsigned)bytes[6] << 27) >> 31;
}

/* getPartsIndex 0x314c2, 4 bytes */
unsigned getPartsIndex(const unsigned char *bytes) { return bytes[1]; }
