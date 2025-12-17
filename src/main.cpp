#include <iostream>
#include <sstream>
#include <vector>
#include <string>

int main() {
    while (true) {
        // Print prompt
        std::cout << "$ ";
        std::cout.flush();

        // Read input
        std::string line;
        if (!std::getline(std::cin, line)) {
            break;
        }

        // Handle exit (exact match)
        if (line == "exit") {
            return 0;
        }

        // Split input into tokens
        std::istringstream iss(line);
        std::vector<std::string> tokens;
        std::string token;

        while (iss >> token) {
            tokens.push_back(token);
        }

        if (tokens.empty()) {
            continue;
        }

        /* ---------------- echo builtin ---------------- */
        if (tokens[0] == "echo") {
            for (size_t i = 1; i < tokens.size(); i++) {
                std::cout << tokens[i];
                if (i + 1 < tokens.size()) {
                    std::cout << " ";
                }
            }
            std::cout << "\n";
            continue;
        }

        /* ---------------- type builtin ---------------- */
        if (tokens[0] == "type") {
            if (tokens.size() > 1) {
                std::string cmd = tokens[1];
                if (cmd == "exit" || cmd == "echo" || cmd == "type") {
                    std::cout << cmd << " is a shell builtin\n";
                } else {
                    std::cout << cmd << ": not found\n";
                }
            }
            continue;
        }

        /* ---------------- invalid command ---------------- */
        std::cout << tokens[0] << ": command not found\n";
    }

    return 0;
}
