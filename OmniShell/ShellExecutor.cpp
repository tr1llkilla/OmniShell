#include "ShellExecutor.h"
#include <cstdlib>

std::string ShellExecutor::run(const std::string& cmd) {
    system(cmd.c_str());
    return "[run executed]";
}

std::string ShellExecutor::compile(const std::string& src) {
    std::string command = "cl.exe " + src;
    system(command.c_str());
    return "[compiled " + src + "]";
}
