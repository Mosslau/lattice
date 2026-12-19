// project/decoder_api.h —— C ABI 信号解码插件接口（宿主与插件共享契约）
#ifndef PH19_PROJECT_DECODER_API_H
#define PH19_PROJECT_DECODER_API_H

#ifdef __cplusplus
extern "C" {
#endif

typedef struct decoder decoder;  // opaque：实现细节在插件一侧

enum {
    DECODER_OK = 0,
    DECODER_ERR_BADARG = -1,
    DECODER_ERR_UNSUPPORTED = -2,
    DECODER_ERR_RANGE = -3
};

typedef struct decoder_api {
    int api_major;  // major 变 = 结构/语义断裂，宿主拒绝
    int api_minor;  // major 不变时 minor 只增
    decoder* (*create)(const char* config);
    void (*destroy)(decoder* dec);
    // payload 为字符串形式（插件自行解释格式）；结果写入 out
    int (*decode)(const decoder* dec, const char* payload, double* out);
    const char* (*describe)(const decoder* dec);
} decoder_api;

extern const decoder_api* decoder_get_api(void);

#ifdef __cplusplus
}
#endif

#endif
