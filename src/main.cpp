#include <iostream>
#include <sstream>
#include <vector>
#include <string>

int main()
{
  while (true)
  {
    std::cout << "$ ";
    std::cout.flush();

    std::string line;
    if (!std::getline(std::cin, line))
    {
      break;
    }

    // exit builtin
    if (line == "exit")
    {
      return 0;
    }

    // split input
    std::istringstream iss(line);
    std::vector<std::string> tokens;
    std::string token;

    while (iss >> token)
    {
      tokens.push_back(token);
    }

    // type builtin
    if (!tokens.empty() && tokens[0] == "type")
    {
      if (tokens.size() > 1)
      {
        std::string cmd = tokens[1];

        if (cmd == "exit" || cmd == "echo" || cmd == "type")
        {
          std::cout << cmd << " is a shell builtin\n";
        }
        else
        {
          std::cout << cmd << ": not found\n";
        }
      }
      continue;
    }

    // invalid command
    if (!tokens.empty())
    {
      std::cout << tokens[0] << ": command not found\n";
    }
  }

  return 0;
}
