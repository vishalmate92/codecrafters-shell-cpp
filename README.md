# 🐚 Build Your Own Shell (C++)

A minimal **POSIX-compliant Unix shell** implemented in **C++**, built as part of the **CodeCrafters – Build Your Own Shell** challenge.

This project demonstrates low-level systems programming concepts such as process creation, command parsing, environment variable handling, and builtin command execution.

---

## 🚀 Features

### Built-in Commands

* `exit` — terminate the shell
* `echo` — print arguments to standard output
* `pwd` — print current working directory
* `type` — identify builtins and executable files
* `cd` — change directories (absolute paths implemented)

### External Program Execution

* Searches executables using the `PATH` environment variable
* Executes programs using `fork()`, `execv()`, and `waitpid()`
* Correct argument passing (`argv` handling)

---

## 🛠️ Technologies & Concepts

* **C++**
* **POSIX / Unix system calls**

  * `fork`, `execv`, `waitpid`
  * `getcwd`, `chdir`
  * `stat`, `access`
* **Process management**
* **Environment variables (`PATH`)**
* **REPL design**
* **Command parsing**

---

## 📂 Project Structure

```
codecrafters-shell-cpp/
├── src/
│   └── main.cpp
├── your_program.sh
├── CMakeLists.txt
└── README.md
```

---

## ▶️ Running the Shell

### Requirements

* Linux or macOS
* C++ compiler (g++)
* CMake

### Run

```bash
./your_program.sh
```

---

## 🧪 Example Usage

```bash
$ pwd
/home/user/projects/codecrafters-shell-cpp

$ echo hello world
hello world

$ type ls
ls is /usr/bin/ls

$ cd /usr/local/bin
$ pwd
/usr/local/bin

$ exit
```

---

## 📚 What I Learned

* How Unix shells locate and execute programs
* Difference between built-in commands and external executables
* Process creation and lifecycle management
* Proper argument passing to child processes
* Error handling for filesystem and OS-level operations

---

## 🔮 Future Improvements

* Relative path support for `cd`
* Home directory expansion (`~`)
* Quoting and escaping
* Input/output redirection
* Pipes (`|`)
* Command history

---

## 🙌 Acknowledgements

* [CodeCrafters](https://codecrafters.io) for the structured systems programming challenge
* POSIX & Unix documentation

---

## 👤 Author

**Vishal Mate**
Computer Science Engineering Student
GitHub: [https://github.com/vishalmate92](https://github.com/vishalmate92)
