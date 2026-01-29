// builtins.h

// Builtin command logic

#include <iostream>
#include <string>

// Print string to the console
void echo(const std::string &str)
{
    std::cout << str << std::endl;
}

// 
void type(const std::string &cmd)
{
    std::string builtins[3] = {"exit", "echo", "type"};

    for (const std::string& builtin : builtins)
    {
        if (cmd == builtin)
        {
            std::cout << cmd << " is a shell builtin" << std::endl;
            return;
        }
    }

    std::cout << cmd << ": not found" << std::endl;
    return;
}