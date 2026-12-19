/* cli.c —— C 调用方：sigdb C ABI 自测（ph14 project） */
#include <stdio.h>
#include <string.h>

#include "sigdb.h"

static int fails = 0;
#define CHECK(c) do { if (!(c)) { printf("  [FAIL] line %d: %s\n", __LINE__, #c); fails++; } } while (0)

int main(void) {
    int32_t err = -99;
    sigdb_t *db = sigdb_create(&err);
    CHECK(db != NULL && err == SIGDB_OK);
    CHECK(sigdb_count(db) == 0);

    CHECK(sigdb_set(db, "speed_kmh", 36.5) == SIGDB_OK);
    CHECK(sigdb_set(db, "soc_pct", 72.0) == SIGDB_OK);
    CHECK(sigdb_count(db) == 2);

    double v = 0.0;
    CHECK(sigdb_get(db, "speed_kmh", &v) == SIGDB_OK && v == 36.5);
    CHECK(sigdb_get(db, "soc_pct", &v) == SIGDB_OK && v == 72.0);

    CHECK(sigdb_set(db, "speed_kmh", 40.25) == SIGDB_OK); /* 覆盖 */
    CHECK(sigdb_get(db, "speed_kmh", &v) == SIGDB_OK && v == 40.25);
    CHECK(sigdb_count(db) == 2);

    CHECK(sigdb_get(db, "missing", &v) == SIGDB_ERR_NOTFOUND);
    CHECK(strcmp(sigdb_strerror(SIGDB_ERR_NOTFOUND), "signal not found") == 0);
    CHECK(sigdb_set(db, NULL, 1.0) == SIGDB_ERR_BADARG);
    CHECK(sigdb_set(db, "", 1.0) == SIGDB_ERR_BADARG);
    CHECK(sigdb_get(db, "speed_kmh", NULL) == SIGDB_ERR_BADARG);

    CHECK(sigdb_clear(db) == SIGDB_OK && sigdb_count(db) == 0);
    CHECK(sigdb_get(db, "speed_kmh", &v) == SIGDB_ERR_NOTFOUND);

    CHECK(sigdb_destroy(db) == SIGDB_OK);
    CHECK(sigdb_destroy(NULL) == SIGDB_ERR_BADARG);

    if (fails == 0) printf("sigdb-cli: all assertions passed\n");
    else printf("sigdb-cli: %d failures\n", fails);
    return fails == 0 ? 0 : 1;
}
