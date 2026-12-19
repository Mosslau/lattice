/* dbc.h —— 极简 DBC 信号字典：按 (bus, id) 编解码车速与点火信号（ph16 project） */
#ifndef PH16_DBC_H
#define PH16_DBC_H

#include <stdbool.h>
#include <stdint.h>

#define MSG_SPEED_ID 0x0B4u
#define MSG_IGN_ID 0x1A0u

/* 编码：把物理值写入 8 字节 CAN 帧；超出 0..250 km/h 返回 false */
bool dbc_encode_speed(double kmh, uint8_t frame[8]);
/* 解码：按 (bus, id) 查表；总线/报文不匹配或越界返回 false */
bool dbc_decode_speed(uint8_t bus, uint16_t id, const uint8_t frame[8], double *kmh);
bool dbc_encode_ign(bool on, uint8_t frame[8]);
bool dbc_decode_ign(uint8_t bus, uint16_t id, const uint8_t frame[8], bool *on);

#endif
