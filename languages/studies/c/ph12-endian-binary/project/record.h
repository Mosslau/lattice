/* record.h —— 车载 CAN 记录文件格式（ph12 project：二进制 record 解析） */
#ifndef PH12_RECORD_H
#define PH12_RECORD_H

#include <stddef.h>
#include <stdint.h>

#define LOG_MAGIC 0x43414E4Cu      /* "CANL" */
#define REC_MAGIC 0x52454331u      /* "REC1" */
#define LOG_VERSION 1u
#define LOG_HEADER_SIZE 8u         /* magic4 + version2 + reserved2 */
#define REC_HEADER_SIZE 7u         /* magic4 + kind1 + len2 */
#define REC_CRC_SIZE 4u
#define REC_MAX_PAYLOAD 256u

enum {
    LOG_OK = 0,
    LOG_ERR_IO = -1,
    LOG_ERR_MAGIC = -2,
    LOG_ERR_VERSION = -3,
    LOG_ERR_TYPE = -4,
    LOG_ERR_TRUNC = -5,
    LOG_ERR_CRC = -6,
    LOG_ERR_LEN = -7
};

enum { REC_KIND_SPEED = 1, REC_KIND_IGN = 2 };

int log_write_header(void *fp);
int log_append_record(void *fp, uint8_t kind, const uint8_t *payload, uint16_t len);
int log_read_header(const uint8_t *buf, size_t size, size_t *off);
int log_parse_record(const uint8_t *buf, size_t size, size_t *off,
                     uint8_t *kind, const uint8_t **payload, uint16_t *len);
uint32_t log_crc32(const uint8_t *data, size_t len);

#endif
