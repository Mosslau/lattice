/* ex04-quant-int8.c —— INT8 定点量化推理内核（ph16 示例 4，已在本环境实测）
 *
 * 编译运行：
 *   cc -Wall -Wextra -std=c11 ex04-quant-int8.c -o /tmp/ph16c-ex04 -lm && /tmp/ph16c-ex04
 *
 * 教学点：
 *   ① 对称量化：scale = max_abs / 127，q = clamp(round(x / scale), -127, 127)；
 *   ② int8 × int8 的乘加必须用 int32 累加，避免溢出与精度丢失；
 *   ③ 反量化：y = acc * w_scale * x_scale（权重与输入各自一个缩放因子）；
 *   ④ 饱和与舍入误差：量化后的推理结果与浮点结果有误差，要用误差指标度量；
 *   ⑤ 定点内核不做浮点乘加，适合没有 FPU 或要求确定性延迟的端侧 MCU。
 */
#include <math.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>

static int8_t sat_int8(int32_t v) {
    if (v > 127) return 127;
    if (v < -127) return -127;
    return (int8_t)v;
}

static double max_abs(const double *x, size_t n) {
    double m = 0.0;
    for (size_t i = 0; i < n; ++i) {
        double a = fabs(x[i]);
        if (a > m) m = a;
    }
    return m;
}

/* 对称量化：scale 由调用方给出；返回实际使用的 scale */
static double quantize(const double *src, int8_t *dst, size_t n) {
    double m = max_abs(src, n);
    double scale = m > 0.0 ? m / 127.0 : 1.0;
    for (size_t i = 0; i < n; ++i) {
        int32_t q = (int32_t)llround(src[i] / scale);
        dst[i] = sat_int8(q);
    }
    return scale;
}

static double dequant_dot(const int8_t *a, const int8_t *b, size_t n,
                          double a_scale, double b_scale) {
    int32_t acc = 0;
    for (size_t i = 0; i < n; ++i) {
        acc += (int32_t)a[i] * (int32_t)b[i];
    }
    return (double)acc * a_scale * b_scale;
}

static double float_dot(const double *a, const double *b, size_t n) {
    double acc = 0.0;
    for (size_t i = 0; i < n; ++i) acc += a[i] * b[i];
    return acc;
}

int main(void) {
    const double x[8] = {0.9, -0.4, 0.35, 1.1, -0.8, 0.05, 0.6, -0.25};
    const double w[8] = {0.5, 0.25, -0.1, 0.8, -0.6, 0.3, -0.2, 0.45};
    int8_t qx[8], qw[8];
    double sx = quantize(x, qx, 8);
    double sw = quantize(w, qw, 8);

    printf("== 量化参数 ==\n");
    printf("x: max_abs=%.3f scale=%.6f\n", max_abs(x, 8), sx);
    printf("w: max_abs=%.3f scale=%.6f\n", max_abs(w, 8), sw);

    printf("\n== 量化值（int8）==\n");
    printf("q(x):");
    for (int i = 0; i < 8; ++i) printf(" %4d", qx[i]);
    printf("\nq(w):");
    for (int i = 0; i < 8; ++i) printf(" %4d", qw[i]);
    printf("\n");

    int32_t acc = 0;
    for (int i = 0; i < 8; ++i) acc += (int32_t)qx[i] * (int32_t)qw[i];
    double yq = dequant_dot(qx, qw, 8, sx, sw);
    double yf = float_dot(x, w, 8);
    printf("\n== 点积 ==\n");
    printf("int32 acc = %d\n", acc);
    printf("float  = %.6f\n", yf);
    printf("int8   = %.6f\n", yq);
    printf("abs_err= %.6f  rel_err=%.4f%%\n", fabs(yq - yf),
           fabs(yf) > 1e-12 ? fabs(yq - yf) / fabs(yf) * 100.0 : 0.0);

    /* 小矩阵乘：2 个输出神经元 × 8 维输入（int8 权重） */
    const int8_t W[2][8] = {
        {15, -32, 64, 127, -18, 40, 8, -50},
        {-12, 25, 6, -30, 90, -45, 20, 10},
    };
    const double ws[2] = {sw, sw};
    printf("\n== 2 输出 INT8 全连接层 ==\n");
    for (int o = 0; o < 2; ++o) {
        int32_t a = 0;
        double wf = 0.0;
        for (int i = 0; i < 8; ++i) {
            a += (int32_t)qx[i] * (int32_t)W[o][i];
            wf += x[i] * ((double)W[o][i] * ws[0]);
        }
        double yqr = (double)a * sx * ws[o];
        printf("out[%d] int32=%6d dequant=%8.4f float_ref=%8.4f abs_err=%.4f\n",
               o, a, yqr, wf, fabs(yqr - wf));
    }

    /* 溢出边界演示 */
    printf("\n== 饱和边界 ==\n");
    printf("sat_int8(200)=%d sat_int8(-200)=%d sat_int8(127)=%d\n",
           sat_int8(200), sat_int8(-200), sat_int8(127));
    return 0;
}
