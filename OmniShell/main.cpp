#include <iostream>
#include <string>
#include <filesystem>

#include "CommandRouter.h"
#include "ScriptRunner.h"
#include "SensorManager.h"
#include "PolyglotC.h"

void printBanner() {
	std::cout << R"(              ____  _                            
  ___   ___     ___   _          /  __|| |_   
 / _ \ | _ \   /   | |  \  | |(_)\__  \|  _ \ 
| (_) || |\ \_/ /| | | |\\ | || | __) || | | | ?
 \___/ |_| \___/ |_| |_| \\|_||_||___/ |_| |_|(_)
         OmniShell RootMode CLI v1.0
    Multi-Syntax | Polyglot | Self-Healing
================================================
)" << std::endl;
}

void loadConfig() {
    // Placeholder: You can read OmniConfig.xml and apply settings here.
    std::cout << "[*] OmniConfig.xml loaded (default settings active).\n";
}

void monitorSensors() {
    std::cout << "[*] Monitoring active sensors...\n";
    auto sensors = SensorManager::listSensors();
    for (const auto& s : sensors) {
        std::cout << "[" << s.label << "] " << s.value << " " << s.unit << "\n";
        if (s.id == "thermal_cpu" && s.value > 85.0) {
            std::cout << "[!] CPU overheating detected. Initiating DISM repair...\n";
            std::cout << CommandRouter().dispatch("omni:repair_dism") << "\n";
        }
    }
}

int main(int argc, char* argv[]) {
    printBanner();
    loadConfig();

    CommandRouter router;

    // Support CLI args to run scripts or builds
    if (argc > 1) {
        std::string mode = argv[1];
        if (mode == "--script" && argc == 3) {
            std::string scriptPath = argv[2];
            std::cout << ScriptRunner::runScript(scriptPath) << "\n";
            return 0;
        }
        else if (mode == "--build" && argc == 3) {
            std::string xmlPath = argv[2];
            std::cout << PolyglotC::buildFromXml(xmlPath) << "\n";
            return 0;
        }
        else if (mode == "--monitor") {
            monitorSensors();
            return 0;
        }
        else {
            std::cerr << "Usage:\n"
                "  OmniShell.exe --script <file.scabi>\n"
                "  OmniShell.exe --build <file.xml>\n"
                "  OmniShell.exe --monitor\n";
            return 1;
        }
    }

    // Interactive mode
    std::string input;
    std::cout << "[OmniShell] Enter 'exit' to quit.\n";
    while (true) {
        std::cout << ">>> ";
        std::getline(std::cin, input);
        if (input == "exit") break;
        std::string output = router.dispatch(input);
        std::cout << output << "\n";
    }

    return 0;
}
