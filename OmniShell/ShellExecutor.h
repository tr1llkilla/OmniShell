#pragma once
#include <string>

class ShellExecutor {
public:
    static std::string run(const std::string& cmd);
    static std::string compile(const std::string& src);
};
