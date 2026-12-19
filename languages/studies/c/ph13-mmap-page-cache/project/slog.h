/* slog.h —— 车载采集 append-only 日志库（ph13 project：可靠文件 IO） */
#ifndef PH13_SLOG_H
#define PH13_SLOG_H

#include <stddef.h>
#include <stdint.h>

#define SLOG_MAGIC 0x534C4F47u   /* "SLOG" */
#define SLOG_HDR 8u              /* magic4 + len4 */
#define SLOG_CRC 4u
#define SLOG_MAX_PAYLOAD 4096u

enum {
    SLOG_OK = 0,
    SLOG_ERR_IO = -1,
    SLOG_ERR_MAGIC = -2,
    SLOG_ERR_LEN = -3,
    SLOG_ERR_CRC = -4,
    SLOG_ERR_TORN = -5
};

/* 追加一条记录：O_APPEND + write_full + fsync（刷盘边界） */
int slog_append(const char *path, const uint8_t *payload, uint32_t len, int sync);
/* 回放文件：返回合法记录字节偏移；torn/corrupt 尾以 *torn_off 报告 */
int slog_replay(const char *path, size_t *valid_size, size_t *torn_off, int *records);
/* 截断到给定偏移（残尾/损坏修复） */
int slog_truncate(const char *path, size_t size);

#endif
