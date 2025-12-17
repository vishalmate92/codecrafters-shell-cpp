#include <iostream>
#include <string>

int main() {
    while (true) {
        std::cout << "$ ";
        std::cout.flush();

        std::string input;
        if (!std::getline(std::cin, input)) {
            break;
        }

        if (input == "exit") {
            return 0;   // ✅ terminate shell
        }

        std::cout << input << ": command not found\n";
    }

    return 0;
}
