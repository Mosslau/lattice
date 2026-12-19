/* sol-04-quant-layer.c —— 练习 4 参考实现：INT8 量化线性层（已实测）
 * cc -Wall -Wextra -std=c11 sol-04-quant-layer.c -o /tmp/ph16c-sol04 -lm && /tmp/ph16c-sol04
 */
#include <math.h>
#include <stdint.h>
#include <stdio.h>

#define IN 8u
#define OUT 3u

static int8_t q8(double x, double scale) {
    long v = llround(x / scale);
    if (v > 127) v = 127;
    if (v < -127) v = -127;
    return (int8_t)v;
}

static double max_abs(const double *x, unsigned n) {
    double m = 0.0;
    for (unsigned i = 0; i < n; ++i)
        if (fabs(x[i]) > m) m = fabs(x[i]);
    return m;
}

#define CHECK(c) do { if (!(c)) { printf("FAIL %d: %s\n", __LINE__, #c); return 1; } } while (0)

int main(void) {
    const double x[IN] = {0.2, -0.5, 0.8, 1.2, -1.0, 0.3, 0.0, -0.7};
    const double w[OUT][IN] = {
        {0.10, -0.20, 0.30, 0.40, -0.15, 0.05, 0.25, -0.30},
        {-0.30, 0.10, 0.20, -0.25, 0.35, 0.15, -0.05, 0.40},
        {0.05, 0.05, -0.10, 0.10, -0.05, 0.20, -0.15, 0.25},
    };
    const double sx = max_abs(x, IN) / 127.0;
    double sw[OUT];
    int8_t qx[IN];
    for (unsigned i = 0; i < IN; ++i) qx[i] = q8(x[i], sx);

    int ok = 1;
    for (unsigned o = 0; o < OUT; ++o) {
        sw[o] = max_abs(w[o], IN) / 127.0;
        int32_t acc = 0;
        double ref = 0.0;
        for (unsigned i = 0; i < IN; ++i) {
            int8_t qw = q8(w[o][i], sw[o]);
            acc += (int32_t)qx[i] * (int32_t)qw;
            ref += x[i] * w[o][i];
        }
        double got = (double)acc * sx * sw[o];
        double err = fabs(got - ref);
        printf("out[%u]: int32=%d dequant=%.5f float=%.5f abs_err=%.5f\n",
               o, acc, got, ref, err);
        if (err > 0.01 * (fabs(ref) + 1.0)) ok = 0;
    }
    CHECK(ok);
    CHECK(q8(1e6, 1.0) == 127);
    CHECK(q8(-1e6, 1.0) == -127);
    printf("sol-04 OK\n");
    return 0;
}
