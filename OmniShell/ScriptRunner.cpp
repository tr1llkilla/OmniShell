#include "ScriptRunner.h"
#include "CommandRouter.h"
#include <fstream>
#include <sstream>

std::string ScriptRunner::runScript(const std::string& filename) {
    std::ifstream file(filename);
    std::string line, output;
    CommandRouter router;

    while (std::getline(file, line)) {
        if (!line.empty())
            output += router.dispatch(line) + "\n";
    }

    return output;
}
