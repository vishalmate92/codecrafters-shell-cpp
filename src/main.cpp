#include <iostream>
#include <sstream>
#include <vector>
#include <string>
#include <cstdlib>
#include <unistd.h>
#include <sys/stat.h>
#include <sys/wait.h>
#include <limits.h>

#ifdef _WIN32
constexpr char PATH_SEPARATOR = ';';
#else
constexpr char PATH_SEPARATOR = ':';
#endif

bool is_executable(const std::string &path) {
    return access(path.c_str(), X_OK) == 0;
}

std::string find_executable(const std::string &cmd) {
    char *path_env = getenv("PATH");
    if (!path_env) return "";

    std::string path_str(path_env);
    std::stringstream ss(path_str);
    std::string dir;

    while (std::getline(ss, dir, PATH_SEPARATOR)) {
        std::string full_path = dir + "/" + cmd;
        struct stat sb;
        if (stat(full_path.c_str(), &sb) == 0 && is_executable(full_path)) {
            return full_path;
        }
    }
    return "";
}

int main() {
    while (true) {
        std::cout << "$ ";
        std::cout.flush();

        std::string line;
        if (!std::getline(std::cin, line)) {
            break;
        }

        // exit
        if (line == "exit") {
            return 0;
        }

        // tokenize
        std::istringstream iss(line);
        std::vector<std::string> tokens;
        std::string token;
        while (iss >> token) {
            tokens.push_back(token);
        }

        if (tokens.empty()) continue;

        /* ---------- echo ---------- */
        if (tokens[0] == "echo") {
            for (size_t i = 1; i < tokens.size(); i++) {
                std::cout << tokens[i];
                if (i + 1 < tokens.size()) std::cout << " ";
            }
            std::cout << "\n";
            continue;
        }

        /* ---------- pwd ---------- */
        if (tokens[0] == "pwd") {
            char cwd[PATH_MAX];
            if (getcwd(cwd, sizeof(cwd)) != nullptr) {
                std::cout << cwd << "\n";
            }
            continue;
        }

        /* ---------- type ---------- */
        if (tokens[0] == "type") {
            if (tokens.size() > 1) {
                std::string cmd = tokens[1];

                if (cmd == "exit" || cmd == "echo" || cmd == "type" || cmd == "pwd") {
                    std::cout << cmd << " is a shell builtin\n";
                } else {
                    std::string path = find_executable(cmd);
                    if (!path.empty()) {
                        std::cout << cmd << " is " << path << "\n";
                    } else {
                        std::cout << cmd << ": not found\n";
                    }
                }
            }
            continue;
        }

        /* ---------- external command ---------- */
        std::string exe_path = find_executable(tokens[0]);
        if (exe_path.empty()) {
            std::cout << tokens[0] << ": command not found\n";
            continue;
        }

        pid_t pid = fork();
        if (pid == 0) {
            std::vector<char *> argv;
            for (auto &arg : tokens) {
                argv.push_back(const_cast<char *>(arg.c_str()));
            }
            argv.push_back(nullptr);

            execv(exe_path.c_str(), argv.data());
            std::exit(1);
        } else {
            waitpid(pid, nullptr, 0);
        }
    }
    return 0;
}
