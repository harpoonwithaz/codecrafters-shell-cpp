// main.cpp

#include "builtins.h"

#include <iostream>
#include <string>
#include <sstream>

int main() 
{
    while (true) 
    {
        // Flush after every std::cout / std:cerr
        std::cout << std::unitbuf;
        std::cerr << std::unitbuf;

        std::cout << "$ ";
        std::string userInput;
        getline(std::cin, userInput);

        // parses input to command and arguments
        size_t spacePos = userInput.find(" "); // separator between command and arguments
        std::string builtin = userInput.substr(0, spacePos);
        std::string arguments = (spacePos != std::string::npos) ? userInput.substr(spacePos + 1) : "";

        if (builtin == "exit") break;
        else if (builtin == "echo") echo(arguments);
        else if (builtin == "type") type(arguments);
        else
        {
            std::cout << userInput << ": command not found" << std::endl;
        }
    };
}
