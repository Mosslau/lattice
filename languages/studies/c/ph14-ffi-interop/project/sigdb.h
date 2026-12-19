/* sigdb.h —— ph14 阶段项目: 车载信号缓存 C ABI 库（opaque handle + 错误码/消息） */
#ifndef SIGDB_H
#define SIGDB_H

#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

typedef struct sigdb sigdb_t;   /* opaque */

#define SIGDB_OK          0
#define SIGDB_ERR_BADARG (-1)   /* 参数非法（NULL/空名字/空输出） */
#define SIGDB_ERR_NOMEM  (-2)   /* 内存不足 */
#define SIGDB_ERR_FULL   (-4)   /* 信号表容量已满 */
#define SIGDB_ERR_NOTFOUND (-5) /* 信号不存在 */

#define SIGDB_MAX_SIGNALS 256u
#define SIGDB_MAX_NAME_LEN 64u

/* create/destroy：谁 create 谁 destroy */
sigdb_t *sigdb_create(int32_t *err_out);
int32_t sigdb_destroy(sigdb_t *db);

/* set：写入/覆盖一个信号值（拷贝名字）；返回 0 或负错误码 */
int32_t sigdb_set(sigdb_t *db, const char *name, double value);

/* get：读取信号值到调用方指针；不存在返回 SIGDB_ERR_NOTFOUND */
int32_t sigdb_get(const sigdb_t *db, const char *name, double *out);

/* count：当前已登记信号数量（负值表示参数错误） */
int32_t sigdb_count(const sigdb_t *db);

/* clear：清空全部信号 */
int32_t sigdb_clear(sigdb_t *db);

/* 错误消息：静态字符串，借用（无需释放） */
const char *sigdb_strerror(int32_t err);

#ifdef __cplusplus
}
#endif

#endif
