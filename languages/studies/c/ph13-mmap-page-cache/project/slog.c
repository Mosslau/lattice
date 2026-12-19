/* slog.c —— 车载采集 append-only 日志库实现（ph13 project：可靠文件 IO） */
#include "slog.h"

#include <errno.h>
#include <fcntl.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/stat.h>
#include <unistd.h>

static void put_be32(uint8_t *p, uint32_t v) {
    p[0] = (uint8_t)(v >> 24);
    p[1] = (uint8_t)(v >> 16);
    p[2] = (uint8_t)(v >> 8);
    p[3] = (uint8_t)v;
}
static uint32_t be32(const uint8_t *p) {
    return ((uint32_t)p[0] << 24) | ((uint32_t)p[1] << 16) |
           ((uint32_t)p[2] << 8) | (uint32_t)p[3];
}

static uint32_t crc32(const uint8_t *data, size_t len) {
    uint32_t crc = 0xFFFFFFFFu;
    for (size_t i = 0; i < len; ++i) {
        crc ^= data[i];
        for (int b = 0; b < 8; ++b)
            crc = (crc >> 1) ^ (0xEDB88320u & (uint32_t)-(int32_t)(crc & 1u));
    }
    return crc ^ 0xFFFFFFFFu;
}

static int write_full(int fd, const uint8_t *buf, size_t len) {
    size_t done = 0;
    while (done < len) {
        ssize_t n = write(fd, buf + done, len - done);
        if (n < 0) {
            if (errno == EINTR) continue;
            return SLOG_ERR_IO;
        }
        done += (size_t)n;
    }
    return SLOG_OK;
}

int slog_append(const char *path, const uint8_t *payload, uint32_t len, int sync) {
    if (len > SLOG_MAX_PAYLOAD) return SLOG_ERR_LEN;
    int fd = open(path, O_WRONLY | O_CREAT | O_APPEND, 0644);
    if (fd < 0) return SLOG_ERR_IO;
    uint8_t *buf = malloc(SLOG_HDR + len + SLOG_CRC);
    if (!buf) { close(fd); return SLOG_ERR_IO; }
    put_be32(buf, SLOG_MAGIC);
    put_be32(buf + 4, len);
    if (len) memcpy(buf + SLOG_HDR, payload, len);
    put_be32(buf + SLOG_HDR + len, crc32(buf, SLOG_HDR + len)); /* 覆盖 magic+len+payload */
    int rc = write_full(fd, buf, SLOG_HDR + len + SLOG_CRC);
    if (rc == SLOG_OK && sync && fsync(fd) != 0) rc = SLOG_ERR_IO;
    free(buf);
    if (close(fd) != 0 && rc == SLOG_OK) rc = SLOG_ERR_IO;
    return rc;
}

int slog_replay(const char *path, size_t *valid_size, size_t *torn_off, int *records) {
    int fd = open(path, O_RDONLY);
    if (fd < 0) return SLOG_ERR_IO;
    struct stat st;
    if (fstat(fd, &st) != 0) { close(fd); return SLOG_ERR_IO; }
    size_t size = (size_t)st.st_size;
    uint8_t *buf = malloc(size ? size : 1);
    if (!buf) { close(fd); return SLOG_ERR_IO; }
    size_t got = 0;
    while (got < size) {
        ssize_t n = read(fd, buf + got, size - got);
        if (n < 0) {
            if (errno == EINTR) continue;
            free(buf); close(fd); return SLOG_ERR_IO;
        }
        if (n == 0) break;
        got += (size_t)n;
    }
    close(fd);

    size_t off = 0;
    int count = 0;
    int rc = SLOG_OK;
    while (off < got) {
        if (got - off < SLOG_HDR) { rc = SLOG_ERR_TORN; break; }
        if (be32(buf + off) != SLOG_MAGIC) { rc = SLOG_ERR_MAGIC; break; }
        uint32_t len = be32(buf + off + 4);
        if (len > SLOG_MAX_PAYLOAD) { rc = SLOG_ERR_LEN; break; }
        if ((size_t)SLOG_HDR + len + SLOG_CRC > got - off) { rc = SLOG_ERR_TORN; break; }
        uint32_t expect = be32(buf + off + SLOG_HDR + len);
        if (crc32(buf + off, SLOG_HDR + len) != expect) { rc = SLOG_ERR_CRC; break; }
        off += SLOG_HDR + len + SLOG_CRC;
        count++;
    }
    if (valid_size) *valid_size = off;
    if (torn_off) *torn_off = (off == got) ? 0 : off;
    if (records) *records = count;
    free(buf);
    return rc;
}

int slog_truncate(const char *path, size_t size) {
    if (truncate(path, (off_t)size) != 0) return SLOG_ERR_IO;
    return SLOG_OK;
}
