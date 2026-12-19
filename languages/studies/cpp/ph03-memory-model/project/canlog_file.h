// project/canlog_file.h —— RAII 文件类（头文件）
// 验证环境：Apple clang（g++ 兼容），C++17
// 编译：g++ -Wall -Wextra -std=c++17 main.cpp canlog_file.cpp -o canlog_file
// 已验证：本环境编译零警告
#ifndef CANLOG_FILE_H
#define CANLOG_FILE_H

#include <cstdio>
#include <string>

// RAII 文件类：封装 std::FILE*，追加写入、flush、自动关闭，禁拷贝允移动
class CanLogFile {
public:
    explicit CanLogFile(const std::string& path);
    ~CanLogFile();

    CanLogFile(const CanLogFile&) = delete;
    CanLogFile& operator=(const CanLogFile&) = delete;
    CanLogFile(CanLogFile&& other) noexcept;
    CanLogFile& operator=(CanLogFile&& other) noexcept;

    bool append(const std::string& key, const std::string& value);
    bool flush();
    explicit operator bool() const;

private:
    std::FILE* file_ = nullptr;
};

#endif  // CANLOG_FILE_H
