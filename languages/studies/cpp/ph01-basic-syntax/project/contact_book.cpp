// project/contact_book.cpp —— 简单通讯录（ph01 阶段项目）
// 来源：languages/studies/cpp/ph01-basic-syntax/project/，对应 cpp.md ph01「推荐项目」第一个
// 原版环境：Apple clang（g++ 兼容），C++17
// 编译：g++ -Wall -Wextra -std=c++17 contact_book.cpp -o contact_book
// 运行：./contact_book   （按菜单输入数字；姓名可能含空格，内部用 getline 读取）
#include <iostream>
#include <string>
#include <vector>

struct Contact {
    std::string name;
    std::string phone;
};

// 读取一行非空输入；姓名可能含空格，因此统一用 getline
static bool read_line(const std::string& prompt, std::string& line) {
    for (;;) {
        std::cout << prompt;
        if (!std::getline(std::cin, line)) {
            return false;  // EOF 或读取错误，交给菜单退出
        }
        if (line.find_first_not_of(" \t\r") != std::string::npos) {
            return true;
        }
        std::cout << "输入不能为空，请重试。\n";
    }
}

static bool add_contact(std::vector<Contact>& contacts) {
    Contact c;
    if (!read_line("姓名: ", c.name) || !read_line("电话: ", c.phone)) {
        return false;  // 信息尚未录完，不保存
    }
    contacts.push_back(c);  // Contact 很小，直接拷贝进 vector
    std::cout << "已添加: " << c.name << '\n';
    return true;
}

static void list_contacts(const std::vector<Contact>& contacts) {
    if (contacts.empty()) {
        std::cout << "（通讯录为空）\n";
        return;
    }
    for (size_t i = 0; i < contacts.size(); ++i) {
        std::cout << i + 1 << ". " << contacts[i].name
                  << "  " << contacts[i].phone << '\n';
    }
}

// 按姓名查找，返回下标；未找到返回 contacts.size()
static size_t find_index(const std::vector<Contact>& contacts,
                         const std::string& name) {
    for (size_t i = 0; i < contacts.size(); ++i) {
        if (contacts[i].name == name) {
            return i;
        }
    }
    return contacts.size();
}

static bool find_contact(const std::vector<Contact>& contacts) {
    std::string name;
    if (!read_line("要查找的姓名: ", name)) return false;
    const size_t idx = find_index(contacts, name);
    if (idx < contacts.size()) {
        std::cout << contacts[idx].name << "  " << contacts[idx].phone << '\n';
    } else {
        std::cout << "未找到: " << name << '\n';
    }
    return true;
}

static bool remove_contact(std::vector<Contact>& contacts) {
    std::string name;
    if (!read_line("要删除的姓名: ", name)) return false;
    const size_t idx = find_index(contacts, name);
    if (idx < contacts.size()) {
        contacts.erase(contacts.begin() + static_cast<long>(idx));
        std::cout << "已删除: " << name << '\n';
    } else {
        std::cout << "未找到: " << name << '\n';
    }
    return true;
}

int main() {
    std::vector<Contact> contacts;

    std::cout << "简单通讯录（命令：1 添加 / 2 列出 / 3 查找 / 4 删除 / 0 退出）\n";
    for (;;) {
        std::string choice;
        if (!read_line("> ", choice)) break;

        if (choice == "0") {
            break;
        } else if (choice == "1") {
            if (!add_contact(contacts)) break;
        } else if (choice == "2") {
            list_contacts(contacts);
        } else if (choice == "3") {
            if (!find_contact(contacts)) break;
        } else if (choice == "4") {
            if (!remove_contact(contacts)) break;
        } else {
            std::cout << "无效命令，请输入 0~4。\n";
        }
    }
    std::cout << "再见！\n";
    return 0;
}
