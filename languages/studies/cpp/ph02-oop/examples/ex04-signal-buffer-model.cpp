// examples/ex04-signal-buffer-model.cpp —— ISignalBuffer/IModelExecutor 抽象接口：纯虚函数、override、虚析构
// 验证环境：Apple clang（g++ 兼容），C++17
// 编译：g++ -Wall -Wextra -std=c++17 ex04-signal-buffer-model.cpp -o ex04
// 运行：./ex04
// 已验证：本环境编译零警告，输出 read: can frame bytes / RuleExecutor running: decode_speed
#include <iostream>
#include <string>
#include <unordered_map>

class ISignalBuffer {
public:
    virtual ~ISignalBuffer() = default;  // C.35：多态基类必须有虚析构
    virtual void write(int frame_id, const std::string& data) = 0;
    virtual std::string read(int frame_id) = 0;
};

class MemorySignalBuffer : public ISignalBuffer {
public:
    void write(int frame_id, const std::string& data) override {  // C.128：重写标 override
        buffers_[frame_id] = data;
    }
    std::string read(int frame_id) override {
        const auto it = buffers_.find(frame_id);
        return it == buffers_.end() ? "" : it->second;
    }

private:
    std::unordered_map<int, std::string> buffers_;
};

class IModelExecutor {
public:
    virtual ~IModelExecutor() = default;
    virtual void execute(const std::string& plan) = 0;
};

class RuleExecutor : public IModelExecutor {
public:
    void execute(const std::string& plan) override {
        std::cout << "RuleExecutor running: " << plan << "\n";
    }
};

void run_model(IModelExecutor& exec, const std::string& plan) { exec.execute(plan); }

int main() {
    MemorySignalBuffer storage;
    storage.write(1, "can frame bytes");
    std::cout << "read: " << storage.read(1) << "\n";

    RuleExecutor scanner;
    run_model(scanner, "decode_speed");  // 基类引用 → 动态分派到派生类
    return 0;
}
