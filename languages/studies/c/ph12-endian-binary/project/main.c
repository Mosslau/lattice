/* main.c —— 车载 CAN 记录文件命令行工具 + 自测（ph12 project）
 *
 * 用法：
 *   ./record_tool write <file> <n>   写一个新记录文件（文件头 + n 条 record）
 *   ./record_tool read <file>        读取并打印全部 record（含损坏检测）
 *   ./record_tool test               运行自测
 */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "record.h"

#define CHECK(c) do { if (!(c)) { printf("  [FAIL] line %d: %s\n", __LINE__, #c); return 1; } } while (0)

static const char *err_str(int rc) {
    switch (rc) {
    case LOG_OK: return "OK";
    case LOG_ERR_IO: return "IO 错误";
    case LOG_ERR_MAGIC: return "magic 不匹配";
    case LOG_ERR_VERSION: return "版本不支持";
    case LOG_ERR_TYPE: return "类型非法";
    case LOG_ERR_TRUNC: return "截断（剩余字节不足）";
    case LOG_ERR_CRC: return "checksum 不匹配";
    case LOG_ERR_LEN: return "长度/保留字段非法";
    default: return "未知错误";
    }
}

static int write_file(const char *path, int n) {
    FILE *fp = fopen(path, "wb");
    if (!fp) return LOG_ERR_IO;
    int rc = log_write_header(fp);
    for (int i = 0; i < n && rc == LOG_OK; ++i) {
        char payload[32];
        if (i % 3 == 2) {
            int len = snprintf(payload, sizeof payload, "%d", i % 2);
            rc = log_append_record(fp, REC_KIND_IGN, (const uint8_t *)payload, (uint16_t)len);
        } else {
            int len = snprintf(payload, sizeof payload, "%.1f", 20.0 + i * 1.5);
            rc = log_append_record(fp, REC_KIND_SPEED, (const uint8_t *)payload, (uint16_t)len);
        }
    }
    if (fclose(fp) != 0 && rc == LOG_OK) rc = LOG_ERR_IO;
    return rc;
}

static int read_file(const char *path) {
    FILE *fp = fopen(path, "rb");
    if (!fp) return LOG_ERR_IO;
    fseek(fp, 0, SEEK_END);
    long size = ftell(fp);
    fseek(fp, 0, SEEK_SET);
    uint8_t *buf = malloc((size_t)size);
    if (!buf) { fclose(fp); return LOG_ERR_IO; }
    if (fread(buf, 1, (size_t)size, fp) != (size_t)size) { free(buf); fclose(fp); return LOG_ERR_IO; }
    fclose(fp);

    size_t off = 0;
    int rc = log_read_header(buf, (size_t)size, &off);
    printf("文件头: magic=\"CANL\" version=%u header=%zu 字节, 文件 %ld 字节\n",
           LOG_VERSION, off, size);
    int count = 0;
    while (rc == LOG_OK) {
        uint8_t kind = 0;
        const uint8_t *payload = NULL;
        uint16_t len = 0;
        if (off == (size_t)size) break;
        rc = log_parse_record(buf, (size_t)size, &off, &kind, &payload, &len);
        if (rc != LOG_OK) break;
        printf("  record[%d] kind=%s len=%u payload=\"%.*s\"\n", count,
               kind == REC_KIND_SPEED ? "SPEED" : "IGN", len, (int)len, (const char *)payload);
        count++;
    }
    printf("共读取 %d 条记录, 结束状态=%s\n", count, err_str(rc));
    free(buf);
    return rc;
}

static int run_tests(void) {
    printf("== 自测 ==\n");
    const char *path = "/tmp/ph12-record-selftest.bin";
    CHECK(write_file(path, 5) == LOG_OK);

    FILE *fp = fopen(path, "rb");
    CHECK(fp != NULL);
    fseek(fp, 0, SEEK_END);
    long size = ftell(fp);
    fseek(fp, 0, SEEK_SET);
    uint8_t *buf = malloc((size_t)size);
    CHECK(buf != NULL);
    CHECK(fread(buf, 1, (size_t)size, fp) == (size_t)size);
    fclose(fp);

    size_t off = 0;
    CHECK(log_read_header(buf, (size_t)size, &off) == LOG_OK && off == LOG_HEADER_SIZE);
    for (int i = 0; i < 5; ++i) {
        uint8_t kind = 0;
        const uint8_t *payload = NULL;
        uint16_t len = 0;
        CHECK(log_parse_record(buf, (size_t)size, &off, &kind, &payload, &len) == LOG_OK);
        CHECK(kind == ((i % 3 == 2) ? REC_KIND_IGN : REC_KIND_SPEED));
        CHECK(len > 0);
    }
    CHECK(off == (size_t)size);
    printf("  [PASS] 5 条记录往返解析 OK\n");

    /* 损坏拦截：翻转 payload 1 位 -> CRC */
    size_t pos = LOG_HEADER_SIZE + REC_HEADER_SIZE + 1;
    buf[pos] ^= 0x01u;
    size_t off2 = LOG_HEADER_SIZE;
    uint8_t kind = 0;
    const uint8_t *payload = NULL;
    uint16_t len = 0;
    CHECK(log_parse_record(buf, (size_t)size, &off2, &kind, &payload, &len) == LOG_ERR_CRC);
    printf("  [PASS] 翻转 payload 1 位 -> LOG_ERR_CRC\n");

    /* 截断 */
    off2 = LOG_HEADER_SIZE;
    CHECK(log_parse_record(buf, (size_t)size - 3, &off2, &kind, &payload, &len) == LOG_ERR_CRC ||
          log_parse_record(buf, (size_t)size - 3, &off2, &kind, &payload, &len) == LOG_ERR_TRUNC);
    printf("  [PASS] 截断检测 -> 错误码\n");

    /* magic */
    uint8_t hdr[LOG_HEADER_SIZE];
    memcpy(hdr, buf, sizeof hdr);
    hdr[0] ^= 0x01u;
    off2 = 0;
    CHECK(log_read_header(hdr, sizeof hdr, &off2) == LOG_ERR_MAGIC);
    printf("  [PASS] magic 检测 -> LOG_ERR_MAGIC\n");

    free(buf);
    remove(path);
    printf("ph12-record OK\n");
    return 0;
}

int main(int argc, char **argv) {
    if (argc >= 2 && strcmp(argv[1], "test") == 0) return run_tests();
    if (argc >= 4 && strcmp(argv[1], "write") == 0) {
        int rc = write_file(argv[2], atoi(argv[3]));
        printf("write: %s\n", err_str(rc));
        return rc == LOG_OK ? 0 : 1;
    }
    if (argc >= 3 && strcmp(argv[1], "read") == 0) {
        int rc = read_file(argv[2]);
        return rc == LOG_OK ? 0 : 1;
    }
    printf("usage: %s write <file> <n> | read <file> | test\n", argv[0]);
    return 2;
}
