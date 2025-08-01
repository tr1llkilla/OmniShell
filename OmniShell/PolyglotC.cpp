#include "PolyglotC.h"
#include "ShellExecutor.h"
#include <tinyxml2.h>
#include <sstream>

std::string PolyglotC::buildFromXml(const std::string& xmlFile) {
    using namespace tinyxml2;
    XMLDocument doc;
    doc.LoadFile(xmlFile.c_str());

    std::ostringstream result;
    auto* root = doc.FirstChildElement("PolyglotBuild");
    for (auto* mod = root->FirstChildElement("Module"); mod; mod = mod->NextSiblingElement("Module")) {
        std::string lang = mod->FirstChildElement("Language")->GetText();
        std::string src = mod->FirstChildElement("Source")->GetText();

        if (lang == "cpp")
            result << ShellExecutor::compile(src) << "\n";
        else if (lang == "zig")
            result << ShellExecutor::run("zig build-exe " + src) << "\n";
        else if (lang == "java")
            result << ShellExecutor::run("javac " + src) << "\n";
        else if (lang == "haskell")
            result << ShellExecutor::run("ghc " + src) << "\n";
    }
    return result.str();
}
