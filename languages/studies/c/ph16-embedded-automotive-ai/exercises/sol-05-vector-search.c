/* sol-05-vector-search.c —— 练习 5 参考实现：向量距离 + top-K（已实测）
 * cc -Wall -Wextra -std=c11 sol-05-vector-search.c -o /tmp/ph16c-sol05 -lm && /tmp/ph16c-sol05
 */
#include <math.h>
#include <stdio.h>

#define N 5u
#define D 3u
#define K 2u

static const double vecs[N * D] = {
    0.0, 0.0, 0.0,
    1.0, 0.0, 0.0,
    0.0, 1.0, 0.0,
    2.0, 0.0, 0.0,
    0.0, 0.0, 5.0,
};
static const double q[D] = {0.9, 0.1, 0.0};

static double l2(const double *a, const double *b) {
    double s = 0;
    for (unsigned i = 0; i < D; ++i) {
        double t = a[i] - b[i];
        s += t * t;
    }
    return s;
}
static double dot(const double *a, const double *b) {
    double s = 0;
    for (unsigned i = 0; i < D; ++i) s += a[i] * b[i];
    return s;
}
static double norm(const double *a) { return sqrt(dot(a, a)); }
static double cos_sim(const double *a, const double *b) {
    double na = norm(a), nb = norm(b);
    if (na == 0 || nb == 0) return 0.0;
    return dot(a, b) / (na * nb);
}

typedef struct { int id; double s; } hit;

static void insert_hit(hit *h, int id, double s, int descending) {
    int pos = K;
    for (int i = 0; i < (int)K; ++i) {
        int better = h[i].id < 0 || (descending ? s > h[i].s : s < h[i].s);
        if (better) { pos = i; break; }
    }
    if (pos == (int)K) return;
    for (int i = (int)K - 1; i > pos; --i) h[i] = h[i - 1];
    h[pos].id = id;
    h[pos].s = s;
}

#define CHECK(c) do { if (!(c)) { printf("FAIL %d: %s\n", __LINE__, #c); return 1; } } while (0)

int main(void) {
    hit h[K] = {{-1, 0}, {-1, 0}};
    for (unsigned i = 0; i < N; ++i)
        insert_hit(h, (int)i, l2(q, &vecs[i * D]), 0);
    CHECK(h[0].id == 1 && h[1].id == 0);

    hit hc[K] = {{-1, 0}, {-1, 0}};
    for (unsigned i = 0; i < N; ++i)
        insert_hit(hc, (int)i, cos_sim(q, &vecs[i * D]), 1);
    CHECK(hc[0].id == 1);
    CHECK(hc[1].id == 3);

    /* 零向量不参与 cosine 排序（分数 0），但不能除零 */
    CHECK(cos_sim(q, &vecs[0]) == 0.0);

    printf("L2 top2: id=%d(%.4f) id=%d(%.4f)\n",
           h[0].id, h[0].s, h[1].id, h[1].s);
    printf("Cosine top2: id=%d(%.4f) id=%d(%.4f)\n",
           hc[0].id, hc[0].s, hc[1].id, hc[1].s);
    printf("sol-05 OK\n");
    return 0;
}
