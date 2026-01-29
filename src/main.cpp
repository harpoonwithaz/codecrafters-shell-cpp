#include <iostream>
#include <string>
#include <sstream>
#include <deque>

// Builtins
void echo(std::string& str)
{
    std::cout << str << std::endl;
}

int main() 
{
    // Flush after every std::cout / std:cerr
    std::cout << std::unitbuf;
    std::cerr << std::unitbuf;

    while (true) 
    {
        std::cout << "$ ";
        std::string userInput;
        getline(std::cin, userInput);

        // parses input to command and arguments
        size_t spacePos = userInput.find(" "); // separator between builtin and arguments
        std::string builtin = userInput.substr(0, spacePos);
        std::string arguments = userInput.substr(spacePos, -1);

        if (builtin == "exit") break;
        if (builtin == "echo") echo(arguments);
        else
        {
            std::cout << userInput << ": command not found" << std::endl;
        }
    };
}
