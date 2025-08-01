#pragma once

#include <string>
#include <unordered_map>
#include <functional>
#include <vector>

class CommandRouter {
public:
    using CommandFunction = std::function<std::string(const std::vector<std::string>&)>;

    CommandRouter();  // Constructor

    std::string dispatch(const std::string& input);

    void registerCommand(const std::string& name, CommandFunction func);

private:
    std::unordered_map<std::string, CommandFunction> commandMap;

    std::vector<std::string> tokenize(const std::string& input);
    std::string normalize(const std::string& command);
};
