#include <iostream>
#include <sstream>
#include <vector>
#include <string>

int main() {
    while (true) {
        std::cout << "$ ";
        std::cout.flush();

        std::string line;
        if (!std::getline(std::cin, line)) {
            break;
        }

        // exit builtin
        if (line == "exit") {
            return 0;
        }

        // split input
        std::istringstream iss(line);
        std::vector<std::string> tokens;
        std::string token;

        while (iss >> token) {
            tokens.push_back(token);
        }

        // echo builtin
        if (!tokens.empty() && tokens[0] == "echo") {
            for (size_t i = 1; i < tokens.size(); i++) {
                std::cout << tokens[i];
                if (i + 1 < tokens.size()) {
                    std::cout << " ";
                }
            }
            std::cout << "\n";
            continue;
        }

        // invalid command
        if (!tokens.empty()) {
            std::cout << tokens[0] << ": command not found\n";
        }
    }

    return 0;
}
