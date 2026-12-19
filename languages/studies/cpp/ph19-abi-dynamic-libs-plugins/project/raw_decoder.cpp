// project/raw_decoder.cpp —— 原始十进制车速解码插件（ph19 project）
#include "decoder_api.h"

#include <cstdlib>
#include <cstring>

struct decoder {
    int unused;
};

static decoder* create(const char* config) {
    (void)config;
    return new decoder{0};
}
static void destroy(decoder* dec) { delete dec; }

static int decode(const decoder* dec, const char* payload, double* out) {
    if (dec == nullptr || payload == nullptr || out == nullptr) return DECODER_ERR_BADARG;
    char* end = nullptr;
    double v = std::strtod(payload, &end);
    if (end == payload || (end != nullptr && *end != '\0')) return DECODER_ERR_UNSUPPORTED;
    if (v < 0.0 || v > 250.0) return DECODER_ERR_RANGE;
    *out = v;
    return DECODER_OK;
}
static const char* describe(const decoder* dec) {
    (void)dec;
    return "raw-decimal speed decoder";
}

extern "C" const decoder_api* decoder_get_api(void) {
    static const decoder_api api = {1, 0, create, destroy, decode, describe};
    return &api;
}
