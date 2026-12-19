/* ex05-vector-topk.c —— 向量距离内核与 top-K 选择（ph16 示例 5，已在本环境实测）
 *
 * 编译运行：
 *   cc -Wall -Wextra -std=c11 ex05-vector-topk.c -o /tmp/ph16c-ex05 -lm && /tmp/ph16c-ex05
 *
 * 教学点：
 *   ① 行主序连续布局：所有向量首尾相接，遍历时对缓存友好，也利于编译器自动向量化；
 *   ② L2 / 内积 / Cosine 三种距离的语义与零向量保护；
 *   ③ top-K 用固定容量插入排序（K=3），不需要堆或 qsort，确定性输出；
 *   ④ 相似度方向：L2 越小越相似，IP / Cosine 越大越相似。
 */
#include <math.h>
#include <stdint.h>
#include <stdio.h>

#define N_VEC 6u
#define DIM 4u
#define TOPK 3u

/* 行主序：vector i 的第 d 维在 data[i * DIM + d] */
static const float k_db[N_VEC * DIM] = {
    1.0f, 2.0f, 3.0f, 4.0f,
    1.1f, 1.9f, 3.1f, 4.2f,
    9.0f, 8.0f, 7.0f, 6.0f,
    -1.0f, -2.0f, -3.0f, -4.0f,
    2.0f, 0.0f, 0.0f, 0.0f,
    1.0f, 0.0f, 0.0f, 0.0f,
};
static const float k_query[DIM] = {1.0f, 2.0f, 3.0f, 4.0f};

typedef struct {
    int id;
    double score;
} hit_t;

static double l2_sq(const float *a, const float *b) {
    double s = 0.0;
    for (unsigned d = 0; d < DIM; ++d) {
        double diff = (double)a[d] - (double)b[d];
        s += diff * diff;
    }
    return s;
}

static double dot(const float *a, const float *b) {
    double s = 0.0;
    for (unsigned d = 0; d < DIM; ++d) s += (double)a[d] * (double)b[d];
    return s;
}

static double norm(const float *a) {
    double s = 0.0;
    for (unsigned d = 0; d < DIM; ++d) s += (double)a[d] * (double)a[d];
    return sqrt(s);
}

static double cosine(const float *a, const float *b) {
    double na = norm(a), nb = norm(b);
    if (na == 0.0 || nb == 0.0) return 0.0;
    return dot(a, b) / (na * nb);
}

static void topk_reset(hit_t *h) {
    for (unsigned i = 0; i < TOPK; ++i) {
        h[i].id = -1;
        h[i].score = 0.0;
    }
}

/* higher_better=true 时按 score 降序；false 时按 score 升序（L2） */
static void topk_push(hit_t *h, int id, double score, int higher_better) {
    unsigned pos = TOPK;
    for (unsigned i = 0; i < TOPK; ++i) {
        int better = higher_better ? (score > h[i].score) : (h[i].id < 0 || score < h[i].score);
        if (h[i].id < 0 || better) { pos = i; break; }
    }
    if (pos == TOPK) return;
    for (unsigned i = TOPK - 1; i > pos; --i) h[i] = h[i - 1];
    h[pos].id = id;
    h[pos].score = score;
}

int main(void) {
    hit_t l2[TOPK], ip[TOPK], cos[TOPK];
    topk_reset(l2); topk_reset(ip); topk_reset(cos);

    printf("query = (%.1f, %.1f, %.1f, %.1f), DIM=%u, N=%u\n",
           k_query[0], k_query[1], k_query[2], k_query[3], DIM, N_VEC);
    for (unsigned i = 0; i < N_VEC; ++i) {
        const float *v = &k_db[i * DIM];
        double d2 = l2_sq(k_query, v);
        double dp = dot(k_query, v);
        double cs = cosine(k_query, v);
        printf("id=%u vec=(%.1f,%.1f,%.1f,%.1f) l2=%.4f ip=%.4f cos=%.6f\n",
               i, v[0], v[1], v[2], v[3], d2, dp, cs);
        topk_push(l2, (int)i, d2, 0);
        topk_push(ip, (int)i, dp, 1);
        topk_push(cos, (int)i, cs, 1);
    }

    printf("\n== top-%u ==\n", TOPK);
    printf("L2 (小者优先):");
    for (unsigned i = 0; i < TOPK; ++i) {
        if (l2[i].id >= 0) printf(" id=%d(%.4f)", l2[i].id, l2[i].score);
    }
    printf("\nIP (大者优先):");
    for (unsigned i = 0; i < TOPK; ++i) {
        if (ip[i].id >= 0) printf(" id=%d(%.4f)", ip[i].id, ip[i].score);
    }
    printf("\nCosine (大者优先):");
    for (unsigned i = 0; i < TOPK; ++i) {
        if (cos[i].id >= 0) printf(" id=%d(%.6f)", cos[i].id, cos[i].score);
    }
    printf("\n");

    /* 关键结论断言 */
    if (!(l2[0].id == 0 && l2[1].id == 1)) {
        printf("FAIL: L2 top2 应为 id=0,1\n");
        return 1;
    }
    if (!(cos[0].id == 0)) {
        printf("FAIL: cosine top1 应为 id=0\n");
        return 1;
    }
    printf("OK: 距离内核与 top-K 结果符合预期\n");
    return 0;
}
