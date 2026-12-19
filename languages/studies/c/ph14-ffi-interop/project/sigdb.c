/* sigdb.c —— 车载信号缓存 C ABI 库实现（ph14 project） */
#include "sigdb.h"

#include <stdlib.h>
#include <string.h>

typedef struct {
    char name[SIGDB_MAX_NAME_LEN];
    double value;
    int used;
} sig_entry_t;

struct sigdb {
    sig_entry_t entries[SIGDB_MAX_SIGNALS];
    uint32_t count;
};

static int valid_name(const char *name) {
    if (name == NULL || name[0] == '\0') return 0;
    return strlen(name) < SIGDB_MAX_NAME_LEN;
}

sigdb_t *sigdb_create(int32_t *err_out) {
    sigdb_t *db = calloc(1, sizeof *db);
    if (db == NULL) {
        if (err_out) *err_out = SIGDB_ERR_NOMEM;
        return NULL;
    }
    if (err_out) *err_out = SIGDB_OK;
    return db;
}

int32_t sigdb_destroy(sigdb_t *db) {
    if (db == NULL) return SIGDB_ERR_BADARG;
    free(db);
    return SIGDB_OK;
}

int32_t sigdb_set(sigdb_t *db, const char *name, double value) {
    if (db == NULL || !valid_name(name)) return SIGDB_ERR_BADARG;
    for (uint32_t i = 0; i < SIGDB_MAX_SIGNALS; ++i) {
        if (db->entries[i].used && strcmp(db->entries[i].name, name) == 0) {
            db->entries[i].value = value;
            return SIGDB_OK;
        }
    }
    for (uint32_t i = 0; i < SIGDB_MAX_SIGNALS; ++i) {
        if (!db->entries[i].used) {
            memcpy(db->entries[i].name, name, strlen(name) + 1);
            db->entries[i].value = value;
            db->entries[i].used = 1;
            db->count++;
            return SIGDB_OK;
        }
    }
    return SIGDB_ERR_FULL;
}

int32_t sigdb_get(const sigdb_t *db, const char *name, double *out) {
    if (db == NULL || !valid_name(name) || out == NULL) return SIGDB_ERR_BADARG;
    for (uint32_t i = 0; i < SIGDB_MAX_SIGNALS; ++i) {
        if (db->entries[i].used && strcmp(db->entries[i].name, name) == 0) {
            *out = db->entries[i].value;
            return SIGDB_OK;
        }
    }
    return SIGDB_ERR_NOTFOUND;
}

int32_t sigdb_count(const sigdb_t *db) {
    if (db == NULL) return SIGDB_ERR_BADARG;
    return (int32_t)db->count;
}

int32_t sigdb_clear(sigdb_t *db) {
    if (db == NULL) return SIGDB_ERR_BADARG;
    memset(db->entries, 0, sizeof db->entries);
    db->count = 0;
    return SIGDB_OK;
}

const char *sigdb_strerror(int32_t err) {
    switch (err) {
    case SIGDB_OK: return "ok";
    case SIGDB_ERR_BADARG: return "bad argument";
    case SIGDB_ERR_NOMEM: return "out of memory";
    case SIGDB_ERR_FULL: return "signal table full";
    case SIGDB_ERR_NOTFOUND: return "signal not found";
    default: return "unknown error";
    }
}
