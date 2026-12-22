/* Math_Cosf reduces its argument with a split value of pi before
 * evaluating the odd polynomial in double precision. */
const double g_cosinePolynomialCoefficients[5] = {
    1.0,
    -0.16666659550427756,
    0.008333066246082155,
    -0.0001980960290193795,
    2.605780637968037e-06
};
const double g_cosineInversePi = 0.3183098861837907;
const double g_cosinePiHigh = 3.1415926218032837;
const double g_cosinePiLow = 3.178650954705639e-08;
const float g_cosineLargeAngleZero = 0.0f;

/* Twelve bytes between the audio save file name and the polynomial.
 * DE repeats the second coefficient here after a zero word. */
#if defined(VERSION_DE)
struct {
    int zero;
    double coefficient;
} __attribute__((packed)) g_cosinePrefix = { 0, -0.16666659550427756 };
#elif defined(VERSION_EU)
float g_cosinePrefix[3] = { 2147483648.0f, 30.0f, 0.0f };
#elif defined(VERSION_EU_X) || defined(VERSION_US_REV1)
int g_cosinePrefix[3] = { 0, 5, 5 };
#elif defined(VERSION_US)
char g_cosinePrefix[12] = "\0\0\017VID_MODE_";
#endif
