#pragma once

inline char *u128_to_chars(char *e, unsigned __int128 x) {
    constexpr unsigned long long B = 10000000000000000000ULL;
    while (x >= B) {
        unsigned long long r = x % B;
        x /= B;
        for (int i = 0; i < 19; i++) *--e = char('0' + r % 10), r /= 10;
    }
    unsigned long long r = x;
    do *--e = char('0' + r % 10), r /= 10; while (r);
    return e;
}

inline std::ostream &operator<<(std::ostream &o, unsigned __int128 x) {
    char buf[40], *e = buf + 40, *p = u128_to_chars(e, x);
    return o << std::string_view(p, e - p);
}
inline std::ostream &operator<<(std::ostream &o, __int128 x) {
    char buf[41], *e = buf + 41, *p = u128_to_chars(e, x < 0 ? -(unsigned __int128)x : x);
    if (x < 0) *--p = '-';
    return o << std::string_view(p, e - p);
}

inline std::istream &operator>>(std::istream &i, unsigned __int128 &x) {
    std::string s;
    if (!(i >> s)) return i;
    x = 0;
    for (char c : s) if (c != '+') x = x * 10 + (c - '0');
    return i;
}
inline std::istream &operator>>(std::istream &i, __int128 &x) {
    std::string s;
    if (!(i >> s)) return i;
    unsigned __int128 u = 0;
    for (char c : s) if (c != '-' && c != '+') u = u * 10 + (c - '0');
    x = s[0] == '-' ? -u : u;
    return i;
}
