/* quant.h —— 固定 INT8 线性打分模型（ph16 project） */
#ifndef PH16_QUANT_H
#define PH16_QUANT_H

#include <stdbool.h>
#include <stdint.h>

/* 输入特征：窗口均值车速、窗口标准差、最大车速、加速度绝对值 */
#define FEAT_DIM 4u

/* 对称量化特征并做 int8 dot；返回反量化后的异常分数（无量纲） */
double quant_score(const double feat[FEAT_DIM], int *alert);
extern const int8_t k_model_w[FEAT_DIM];

#endif
