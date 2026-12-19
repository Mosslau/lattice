// 来源：project/ —— 字符串哈希表（链地址法 strmap）头文件
// 验证环境：Apple clang（gcc 兼容），-Wall -Wextra -std=c99
// 编译：gcc -Wall -Wextra -std=c99 strmap.c main.c -o strmap
// 验证状态：已验证
#ifndef STRMAP_H
#define STRMAP_H

#include <stddef.h>

typedef struct StrMapNode {
    char          *key;
    char          *value;
    struct StrMapNode *next;
} StrMapNode;

typedef struct {
    StrMapNode **buckets;
    size_t   bucket_count;
    size_t   size;
} StrMap;

/* 创建：默认 101 桶；失败返回 NULL */
StrMap *strmap_create(void);

/* 销毁：释放全部 key/value/节点 */
void strmap_destroy(StrMap *kv);

/* 写入：键已存在覆盖值返回 1；新建返回 0；内存不足返回 -1 */
int strmap_put(StrMap *kv, const char *key, const char *value);

/* 读取：存在则拷入 out 缓冲区（out_cap 含 \0）返回 1；不存在返回 0 */
int strmap_get(const StrMap *kv, const char *key, char *out, size_t out_cap);

/* 删除：存在返回 1，不存在返回 0 */
int strmap_delete(StrMap *kv, const char *key);

int strmap_contains(const StrMap *kv, const char *key);

size_t strmap_size(const StrMap *kv);

/* 遍历：对每个 key 调用 visitor(key)；返回访问的键数 */
size_t strmap_keys(const StrMap *kv, void (*visitor)(const char *key));

#endif /* STRMAP_H */
