#include <iostream>
#include <string>

int main() 
{
    // Flush after every std::cout / std:cerr
    std::cout << std::unitbuf;
    std::cerr << std::unitbuf;

    while (true) 
    {
        // Read
        std::cout << "$ ";
        std::string userInput;
        getline(std::cin, userInput);

        // Eval
        if (userInput == "exit") break;
        else
        {
            std::cout << userInput << ": command not found" << std::endl;
        }
    };
}
