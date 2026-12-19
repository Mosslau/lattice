// 来源：project/ —— 字符串哈希表（链地址法 strmap）实现
// 链地址法 + djb2 变体哈希；值拷贝语义，不依赖调用者缓冲区生命周期
// 验证环境：Apple clang（gcc 兼容），-Wall -Wextra -std=c99
// 编译：gcc -Wall -Wextra -std=c99 strmap.c main.c -o strmap
// 验证状态：已验证
#include "strmap.h"

#include <stdlib.h>
#include <string.h>

#define STRMAP_DEFAULT_BUCKETS 101

static unsigned int strmap_hash(const char *key, size_t bucket_count) {
    unsigned int hash = 5381;
    int c;
    while ((c = *key++)) hash = ((hash << 5) + hash) + (unsigned int)c;
    return hash % bucket_count;
}

static char *strmap_strdup(const char *s) {
    size_t len = strlen(s) + 1;
    char *copy = malloc(len);
    if (copy != NULL) memcpy(copy, s, len);
    return copy;
}

StrMap *strmap_create(void) {
    StrMap *kv = malloc(sizeof(StrMap));
    if (kv == NULL) return NULL;
    kv->buckets = calloc(STRMAP_DEFAULT_BUCKETS, sizeof(StrMapNode *));
    if (kv->buckets == NULL) { free(kv); return NULL; }
    kv->bucket_count = STRMAP_DEFAULT_BUCKETS;
    kv->size = 0;
    return kv;
}

void strmap_destroy(StrMap *kv) {
    if (kv == NULL) return;
    for (size_t i = 0; i < kv->bucket_count; i++) {
        StrMapNode *cur = kv->buckets[i];
        while (cur != NULL) {
            StrMapNode *tmp = cur;
            cur = cur->next;
            free(tmp->key);
            free(tmp->value);
            free(tmp);
        }
    }
    free(kv->buckets);
    free(kv);
}

int strmap_put(StrMap *kv, const char *key, const char *value) {
    unsigned int idx = strmap_hash(key, kv->bucket_count);
    for (StrMapNode *cur = kv->buckets[idx]; cur != NULL; cur = cur->next) {
        if (strcmp(cur->key, key) == 0) {          /* 覆盖写入 */
            char *new_value = strmap_strdup(value);
            if (new_value == NULL) return -1;
            free(cur->value);
            cur->value = new_value;
            return 1;
        }
    }
    StrMapNode *n = malloc(sizeof(StrMapNode));
    if (n == NULL) return -1;
    n->key = strmap_strdup(key);
    n->value = strmap_strdup(value);
    if (n->key == NULL || n->value == NULL) {
        free(n->key);
        free(n->value);
        free(n);
        return -1;
    }
    n->next = kv->buckets[idx];
    kv->buckets[idx] = n;
    kv->size++;
    return 0;
}

int strmap_get(const StrMap *kv, const char *key, char *out, size_t out_cap) {
    unsigned int idx = strmap_hash(key, kv->bucket_count);
    for (StrMapNode *cur = kv->buckets[idx]; cur != NULL; cur = cur->next) {
        if (strcmp(cur->key, key) == 0) {
            size_t vlen = strlen(cur->value);
            if (out == NULL || out_cap == 0) return 1;   /* 只探测存在性 */
            if (vlen >= out_cap) vlen = out_cap - 1;     /* 截断防溢出 */
            memcpy(out, cur->value, vlen);
            out[vlen] = '\0';
            return 1;
        }
    }
    return 0;
}

int strmap_delete(StrMap *kv, const char *key) {
    unsigned int idx = strmap_hash(key, kv->bucket_count);
    StrMapNode *cur = kv->buckets[idx], *prev = NULL;
    while (cur != NULL && strcmp(cur->key, key) != 0) {
        prev = cur;
        cur = cur->next;
    }
    if (cur == NULL) return 0;
    if (prev == NULL) kv->buckets[idx] = cur->next;
    else              prev->next = cur->next;
    free(cur->key);
    free(cur->value);
    free(cur);
    kv->size--;
    return 1;
}

int strmap_contains(const StrMap *kv, const char *key) {
    unsigned int idx = strmap_hash(key, kv->bucket_count);
    for (StrMapNode *cur = kv->buckets[idx]; cur != NULL; cur = cur->next)
        if (strcmp(cur->key, key) == 0) return 1;
    return 0;
}

size_t strmap_size(const StrMap *kv) {
    return kv ? kv->size : 0;
}

size_t strmap_keys(const StrMap *kv, void (*visitor)(const char *key)) {
    size_t visited = 0;
    for (size_t i = 0; i < kv->bucket_count; i++)
        for (StrMapNode *cur = kv->buckets[i]; cur != NULL; cur = cur->next) {
            if (visitor != NULL) visitor(cur->key);
            visited++;
        }
    return visited;
}
