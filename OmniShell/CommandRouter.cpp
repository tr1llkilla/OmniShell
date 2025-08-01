#include "CommandRouter.h"
#include <sstream>
#include <algorithm>
#include <iostream>
#include "ShellExecutor.h"  // Needed for the dummy execution

CommandRouter::CommandRouter() {
    registerCommand("ls", [](const std::vector<std::string>&) {
        return ShellExecutor::run("dir");
        });

    registerCommand("omni:repair_dism", [](const std::vector<std::string>&) {
        return ShellExecutor::run("DISM /Online /Cleanup-Image /RestoreHealth");
        });
}

void CommandRouter::registerCommand(const std::string& name, CommandFunction func) {
    commandMap[name] = func;
}

std::string CommandRouter::dispatch(const std::string& input) {
    auto tokens = tokenize(input);
    if (tokens.empty()) return "No command input.";
    std::string cmd = normalize(tokens[0]);

    if (commandMap.find(cmd) != commandMap.end()) {
        return commandMap[cmd](tokens);
    }
    else {
        return ShellExecutor::run(input);  // fallback
    }
}

std::vector<std::string> CommandRouter::tokenize(const std::string& input) {
    std::istringstream stream(input);
    std::string token;
    std::vector<std::string> tokens;
    while (stream >> token) {
        tokens.push_back(token);
    }
    return tokens;
}

std::string CommandRouter::normalize(const std::string& cmd) {
    std::string lower = cmd;
    std::transform(lower.begin(), lower.end(), lower.begin(), ::tolower);
    return lower;
}
