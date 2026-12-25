/* png_read_int. Separate unit so callers see an external symbol. */
/* png_read_int 0x454d8, 24 bytes */
int png_read_int(const unsigned char *data, int offset) {
    unsigned char b0 = data[offset];
    unsigned char b3 = data[offset + 3];
    unsigned char b1 = data[offset + 1];
    unsigned char b2 = data[offset + 2];
    return (b0 << 24) | b3 | (b1 << 16) | (b2 << 8);
}
