// exercises/sol-04-signal-model.cpp —— 练习 4 参考实现：ISignalBuffer/ISignalIndex/IModelExecutor 接口与实现
// 验证环境：Apple clang（g++ 兼容），C++17
// 编译：g++ -Wall -Wextra -std=c++17 sol-04-signal-model.cpp -o sol04
// 运行：./sol04
// 已验证：本环境编译零警告，输出读回原文、contains 判断、RuleExecutor 执行信息
#include <iostream>
#include <string>
#include <unordered_map>
#include <vector>

class ISignalBuffer {
public:
    virtual ~ISignalBuffer() = default;
    virtual void write(int frame_id, const std::string& data) = 0;
    virtual std::string read(int frame_id) = 0;
};

class MemorySignalBuffer : public ISignalBuffer {
public:
    void write(int frame_id, const std::string& data) override {
        buffers_[frame_id] = data;
    }
    std::string read(int frame_id) override {
        const auto it = buffers_.find(frame_id);
        return it == buffers_.end() ? "" : it->second;
    }

private:
    std::unordered_map<int, std::string> buffers_;
};

class ISignalIndex {
public:
    virtual ~ISignalIndex() = default;
    virtual void insert(int key) = 0;
    virtual bool contains(int key) = 0;
};

class VectorIndex : public ISignalIndex {
public:
    void insert(int key) override { keys_.push_back(key); }
    bool contains(int key) override {
        for (const int k : keys_)
            if (k == key) return true;
        return false;
    }

private:
    std::vector<int> keys_;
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

    VectorIndex index;
    index.insert(42);
    std::cout << "contains 42: " << index.contains(42) << "\n";
    std::cout << "contains 7: " << index.contains(7) << "\n";

    RuleExecutor scanner;
    run_model(scanner, "decode_speed");
    return 0;
}
