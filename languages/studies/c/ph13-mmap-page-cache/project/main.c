/* main.c —— 车载采集 append-only 日志工具 + 自测（ph13 project） */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "slog.h"

#define CHECK(c) do { if (!(c)) { printf("  [FAIL] %d: %s\n", __LINE__, #c); return 1; } } while (0)

static int write_demo(const char *path, int n) {
    remove(path);
    for (int i = 0; i < n; ++i) {
        char payload[64];
        int len = snprintf(payload, sizeof payload, "t=%d,speed=%.1f", i, 20.0 + i * 2.5);
        int rc = slog_append(path, (const uint8_t *)payload, (uint32_t)len, 1);
        if (rc != SLOG_OK) { printf("append failed: %d\n", rc); return rc; }
    }
    return SLOG_OK;
}

static int run_demo(void) {
    const char *path = "/tmp/ph13-demo.slog";
    printf("== 写入 3 条采集记录 ==\n");
    if (write_demo(path, 3) != SLOG_OK) return 1;
    size_t valid = 0, torn = 0; int n = 0;
    int rc = slog_replay(path, &valid, &torn, &n);
    printf("replay: rc=%d records=%d valid=%zu torn=%zu\n", rc, n, valid, torn);
    if (rc != SLOG_OK || n != 3) return 1;

    printf("== 追加 5 字节残尾（模拟半写入）==\n");
    FILE *fp = fopen(path, "ab");
    if (!fp) return 1;
    fwrite("hello", 1, 5, fp);
    fclose(fp);
    rc = slog_replay(path, &valid, &torn, &n);
    printf("replay: rc=%d records=%d valid=%zu torn=%zu\n", rc, n, valid, torn);
    if (n != 3 || torn != valid) return 1;

    printf("== 截断修复后再回放 ==\n");
    if (slog_truncate(path, valid) != SLOG_OK) return 1;
    rc = slog_replay(path, &valid, &torn, &n);
    printf("replay: rc=%d records=%d valid=%zu torn=%zu\n", rc, n, valid, torn);
    printf("verify: rc=%d records=%d -> %s\n", rc, n, (rc == SLOG_OK && n == 3) ? "OK" : "FAIL");
    remove(path);
    return (rc == SLOG_OK && n == 3) ? 0 : 1;
}

static int run_tests(void) {
    printf("== 自测 ==\n");
    const char *path = "/tmp/ph13-test.slog";
    CHECK(write_demo(path, 2) == SLOG_OK);
    size_t valid = 0, torn = 0; int n = 0;
    CHECK(slog_replay(path, &valid, &torn, &n) == SLOG_OK && n == 2 && torn == 0);
    printf("  [PASS] 2 条记录往返\n");

    FILE *fp = fopen(path, "ab");
    CHECK(fp != NULL);
    fwrite("xyz", 1, 3, fp);
    fclose(fp);
    CHECK(slog_replay(path, &valid, &torn, &n) == SLOG_ERR_TORN && n == 2);
    CHECK(torn == valid);
    printf("  [PASS] 残尾识别 torn=%zu\n", torn);

    CHECK(slog_truncate(path, valid) == SLOG_OK);
    CHECK(slog_replay(path, &valid, &torn, &n) == SLOG_OK && n == 2);
    printf("  [PASS] ftruncate 修复后可继续回放\n");

    CHECK(slog_append(path, (const uint8_t *)"t=2,speed=30.0", 14, 1) == SLOG_OK);
    CHECK(slog_replay(path, &valid, &torn, &n) == SLOG_OK && n == 3);
    printf("  [PASS] 修复后继续追加\n");

    remove(path);
    printf("ph13-slog OK\n");
    return 0;
}

int main(int argc, char **argv) {
    const char *cmd = argc > 1 ? argv[1] : "demo";
    if (strcmp(cmd, "test") == 0) return run_tests();
    if (strcmp(cmd, "demo") == 0) return run_demo();
    printf("usage: %s [test|demo]\n", argv[0]);
    return 2;
}
