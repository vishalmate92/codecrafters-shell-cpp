#include <iostream>
#include <sstream>
#include <vector>
#include <string>
#include <cstdlib>      // getenv
#include <sys/stat.h>   // stat
#include <unistd.h>     // access

#ifdef _WIN32
constexpr char PATH_SEPARATOR = ';';
#else
constexpr char PATH_SEPARATOR = ':';
#endif

bool is_executable(const std::string &path) {
    return access(path.c_str(), X_OK) == 0;
}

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

        // exit builtin
        if (line == "exit") {
            return 0;
        }

        // Tokenize input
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

                // Builtins
                if (cmd == "exit" || cmd == "echo" || cmd == "type") {
                    std::cout << cmd << " is a shell builtin\n";
                    continue;
                }

                // Search PATH
                char *path_env = getenv("PATH");
                bool found = false;

                if (path_env != nullptr) {
                    std::string path_str(path_env);
                    std::stringstream path_stream(path_str);
                    std::string dir;

                    while (std::getline(path_stream, dir, PATH_SEPARATOR)) {
                        std::string full_path = dir + "/" + cmd;

                        struct stat sb;
                        if (stat(full_path.c_str(), &sb) == 0 && is_executable(full_path)) {
                            std::cout << cmd << " is " << full_path << "\n";
                            found = true;
                            break;
                        }
                    }
                }

                if (!found) {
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
