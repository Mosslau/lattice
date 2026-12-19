// project/dbc_decoder.cpp —— DBC 大端位域车速解码插件（ph19 project）
#include "decoder_api.h"

#include <cstdlib>
#include <cstring>

struct decoder {
    double factor;
    double offset;
};

static decoder* create(const char* config) {
    (void)config;
    return new decoder{0.01, 0.0};
}
static void destroy(decoder* dec) { delete dec; }

// payload：4 位十六进制原始值，如 "0C1C" -> 3100 * 0.01 = 31.00 km/h
static int decode(const decoder* dec, const char* payload, double* out) {
    if (dec == nullptr || payload == nullptr || out == nullptr) return DECODER_ERR_BADARG;
    if (std::strlen(payload) != 4) return DECODER_ERR_UNSUPPORTED;
    char* end = nullptr;
    unsigned long raw = std::strtoul(payload, &end, 16);
    if (end == payload || (end != nullptr && *end != '\0')) return DECODER_ERR_UNSUPPORTED;
    const double v = static_cast<double>(raw) * dec->factor + dec->offset;
    if (v < 0.0 || v > 250.0) return DECODER_ERR_RANGE;
    *out = v;
    return DECODER_OK;
}
static const char* describe(const decoder* dec) {
    (void)dec;
    return "dbc-hex speed decoder (factor=0.01)";
}

extern "C" const decoder_api* decoder_get_api(void) {
    static const decoder_api api = {1, 0, create, destroy, decode, describe};
    return &api;
}
