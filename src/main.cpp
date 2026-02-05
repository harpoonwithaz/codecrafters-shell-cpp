// main.cpp

#include <iostream>
#include "utils.h"
#include "builtins.h"

int main()
{
    while (true)
    {
        // Flush after every std::cout / std:cerr
        std::cout << std::unitbuf;
        std::cerr << std::unitbuf;

        std::cout << "$ "; // prompt

        // parses input to tokens
        std::vector<std::string> tokens = getInput();
        std::string cmd = tokens[0];

        if (cmd == "exit") break;
        else if (cmd == "echo") echo(tokens);
        else if (cmd == "type") type(tokens);
        else if (cmd == "pwd") pwd();
        else if (cmd == "cd") cd(tokens);
        else
        {
            std::string exePath = findExecutable(cmd);
            if (!exePath.empty())
            {
                executeProgram(exePath, tokens);
            }
            else
            {
                std::cout << cmd << ": command not found" << std::endl;
            }
        }
    };
}
