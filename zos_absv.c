/* z/OS port: z/OS XL C runtime helpers for complex absolute value,
 * normally provided by CEE.SCEELIB (not autocalled by the clang
 * default SYSLIB concatenation). Same semantics: |a + bi|. */
typedef struct { float re, im; } cfloat_;
typedef struct { double re, im; } cdouble_;
float _xlcabsv(cfloat_ *z) {
    float a = z->re, b = z->im;
    if (a < 0) a = -a;
    if (b < 0) b = -b;
    if (a == 0) return b;
    if (b == 0) return a;
    return (a > b) ? a * __builtin_sqrt(1 + (b / a) * (b / a))
                   : b * __builtin_sqrt(1 + (a / b) * (a / b));
}
double _xlzabsv(cdouble_ *z) {
    double a = z->re, b = z->im;
    if (a < 0) a = -a;
    if (b < 0) b = -b;
    if (a == 0) return b;
    if (b == 0) return a;
    return (a > b) ? a * __builtin_sqrt(1 + (b / a) * (b / a))
                   : b * __builtin_sqrt(1 + (a / b) * (a / b));
}
