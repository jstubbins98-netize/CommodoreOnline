/* Upper/lower case character ROM: keyboard PETSCII -> ASCII -> screen RAM. */
static unsigned char key_ascii(unsigned char c)
{
    if (c >= 65 && c <= 90) return c + 32;
    if (c >= 193 && c <= 218) return c - 128;
    if (c == 20) return 8;
    if (c == 95) return 27;
    if (c == 164) return '_';
    return c < 128 ? c : 0;
}
static unsigned char screen_code(unsigned char c)
{
    if (c >= 'a' && c <= 'z') return c - 96;
    if (c == '@' || (c >= '[' && c <= '^')) return c - 64;
    if (c == '_') return 100;
    if (c >= 32 && c <= 90) return c;
    if (c == '|') return 93;
    if (c == '{') return 27;
    if (c == '}') return 29;
    return '?';
}
