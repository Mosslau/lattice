/* quant.c —— 固定 INT8 线性打分模型（ph16 project） */
#include "quant.h"

#include <math.h>

/* 权重为 int8（教学用固定值），敏感度由特征缩放统一处理 */
const int8_t k_model_w[FEAT_DIM] = {20, -15, 45, 90};

static int8_t q8_clamp(double x, double scale) {
    long v = llround(x / scale);
    if (v > 127) v = 127;
    if (v < -127) v = -127;
    return (int8_t)v;
}

double quant_score(const double feat[FEAT_DIM], int *alert) {
    double max_abs = 0.0;
    for (unsigned i = 0; i < FEAT_DIM; ++i) {
        double a = fabs(feat[i]);
        if (a > max_abs) max_abs = a;
    }
    double sx = max_abs > 0.0 ? max_abs / 127.0 : 1.0;
    int8_t qx[FEAT_DIM];
    for (unsigned i = 0; i < FEAT_DIM; ++i) qx[i] = q8_clamp(feat[i], sx);

    int32_t acc = 0;
    for (unsigned i = 0; i < FEAT_DIM; ++i) {
        acc += (int32_t)qx[i] * (int32_t)k_model_w[i];
    }
    /* 权重按 0..127 归一化到 [-1,1] 的等效比例 */
    double score = (double)acc * sx / 127.0;
    if (alert) *alert = score > 15.0;
    return score;
}
