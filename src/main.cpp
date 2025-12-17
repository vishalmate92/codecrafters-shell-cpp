#include <iostream>
#include <string>
#include <sstream>

int main() {
    std::string input;

    while (true) {
        // 1. Print prompt
        std::cout << "$ ";
        std::cout.flush(); // important for interactive programs

        // 2. Read input
        if (!std::getline(std::cin, input)) {
            break; // safety: in case stdin closes
        }

        // Ignore empty input (optional but safe)
        if (input.empty()) {
            continue;
        }

        // 3. Extract command name (first word)
        std::stringstream ss(input);
        std::string command;
        ss >> command;

        // 4. Print error message
        std::cout << command << ": command not found" << std::endl;
    }

    return 0;
}
