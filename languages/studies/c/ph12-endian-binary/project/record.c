/* record.c —— 车载 CAN 记录文件格式实现（ph12 project：二进制 record 解析） */
#include "record.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

static void put_be16(uint8_t *p, uint16_t v) {
    p[0] = (uint8_t)(v >> 8);
    p[1] = (uint8_t)v;
}

static void put_be32(uint8_t *p, uint32_t v) {
    p[0] = (uint8_t)(v >> 24);
    p[1] = (uint8_t)(v >> 16);
    p[2] = (uint8_t)(v >> 8);
    p[3] = (uint8_t)v;
}

static uint16_t be16(const uint8_t *p) {
    return (uint16_t)(((uint16_t)p[0] << 8) | p[1]);
}

static uint32_t be32(const uint8_t *p) {
    return ((uint32_t)p[0] << 24) | ((uint32_t)p[1] << 16) |
           ((uint32_t)p[2] << 8) | (uint32_t)p[3];
}

uint32_t log_crc32(const uint8_t *data, size_t len) {
    uint32_t crc = 0xFFFFFFFFu;
    for (size_t i = 0; i < len; ++i) {
        crc ^= data[i];
        for (int b = 0; b < 8; ++b) {
            crc = (crc >> 1) ^ (0xEDB88320u & (uint32_t)-(int32_t)(crc & 1u));
        }
    }
    return crc ^ 0xFFFFFFFFu;
}

int log_write_header(void *fp) {
    FILE *f = (FILE *)fp;
    uint8_t h[LOG_HEADER_SIZE];
    put_be32(h, LOG_MAGIC);
    put_be16(h + 4, LOG_VERSION);
    put_be16(h + 6, 0);
    return fwrite(h, 1, sizeof h, f) == sizeof h ? LOG_OK : LOG_ERR_IO;
}

int log_read_header(const uint8_t *buf, size_t size, size_t *off) {
    if (size < LOG_HEADER_SIZE) return LOG_ERR_TRUNC;      /* ① 长度先校验 */
    if (be32(buf) != LOG_MAGIC) return LOG_ERR_MAGIC;      /* ② magic */
    if (be16(buf + 4) != LOG_VERSION) return LOG_ERR_VERSION; /* ③ 版本 */
    if (be16(buf + 6) != 0) return LOG_ERR_LEN;            /* ④ reserved */
    *off = LOG_HEADER_SIZE;
    return LOG_OK;
}

int log_append_record(void *fp, uint8_t kind, const uint8_t *payload, uint16_t len) {
    FILE *f = (FILE *)fp;
    if (len > REC_MAX_PAYLOAD) return LOG_ERR_LEN;
    if (kind != REC_KIND_SPEED && kind != REC_KIND_IGN) return LOG_ERR_TYPE;
    size_t total = REC_HEADER_SIZE + (size_t)len + REC_CRC_SIZE;
    uint8_t *b = malloc(total);
    if (b == NULL) return LOG_ERR_IO;
    put_be32(b, REC_MAGIC);
    b[4] = kind;
    put_be16(b + 5, len);
    if (len > 0) memcpy(b + REC_HEADER_SIZE, payload, len);
    put_be32(b + REC_HEADER_SIZE + len, log_crc32(b, REC_HEADER_SIZE + len));
    int rc = fwrite(b, 1, total, f) == total ? LOG_OK : LOG_ERR_IO;
    free(b);
    return rc;
}

int log_parse_record(const uint8_t *buf, size_t size, size_t *off,
                     uint8_t *kind, const uint8_t **payload, uint16_t *len) {
    if (size - *off < REC_HEADER_SIZE) return LOG_ERR_TRUNC;   /* ① 头部长度 */
    if (be32(buf + *off) != REC_MAGIC) return LOG_ERR_MAGIC;   /* ② magic */
    uint8_t t = buf[*off + 4];
    if (t != REC_KIND_SPEED && t != REC_KIND_IGN) return LOG_ERR_TYPE; /* ③ 类型 */
    uint16_t l = be16(buf + *off + 5);
    if (l > REC_MAX_PAYLOAD) return LOG_ERR_LEN;
    if ((size_t)REC_HEADER_SIZE + l + REC_CRC_SIZE > size - *off)
        return LOG_ERR_TRUNC;                                  /* ④ 总长先校验 */
    uint32_t expect = be32(buf + *off + REC_HEADER_SIZE + l);
    if (log_crc32(buf + *off, REC_HEADER_SIZE + l) != expect)
        return LOG_ERR_CRC;                                    /* ⑤ checksum */
    *kind = t;
    *payload = buf + *off + REC_HEADER_SIZE;
    *len = l;
    *off += REC_HEADER_SIZE + (size_t)l + REC_CRC_SIZE;
    return LOG_OK;
}
