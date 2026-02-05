// main.cpp

#include <iostream>
#include <string>
#include <vector>
#include <filesystem>
#include <cstdlib>
#include <unistd.h>
#include <sstream>
#include <sys/wait.h>
#include <cstring>

// Print string to the console
void echo(const std::vector<std::string> &tokens)
{
    if (tokens.size() == 1)
    {
        return;
    }
    
    // skips the 0th index since it contains the command
    for (int i = 1; i < tokens.size(); i++)
    {
        std::cout << tokens[i] << " ";
    }
    std::cout << std::endl;
}

// Helper function to split PATH and search for executables
std::vector<std::string> parsePATH()
{
    std::vector<std::string> directories;
    const char *pathEnv = std::getenv("PATH");

    if (!pathEnv)
        return directories;

    std::string pathStr(pathEnv);
    size_t start = 0;
    size_t end = pathStr.find(':');

    while (end != std::string::npos)
    {
        directories.push_back(pathStr.substr(start, end - start));
        start = end + 1;
        end = pathStr.find(':', start);
    }

    // Add the last directory
    directories.push_back(pathStr.substr(start));

    return directories;
}

// Helper function to check if a file is executable
bool isExecutable(const std::filesystem::path &filePath)
{
    return access(filePath.c_str(), X_OK) == 0;
}

// Helper function to search for executable in PATH directories
std::string findExecutable(std::string cmd)
{
    std::vector<std::string> pathDirs = parsePATH();

    for (const std::string &dir : pathDirs)
    {
        std::filesystem::path fullPath = std::filesystem::path(dir) / cmd;

        if (isExecutable(fullPath))
        {
            return fullPath.string();
        }
    }

    return ""; // no executable
}

// Helper function to execute external program with args
void executeProgram(const std::string &program,
                    const std::vector<std::string> &tokens)
{
    pid_t processId = fork();

    if (processId == 0)
    {
        std::vector<char *> args;

        // command name
        args.push_back(const_cast<char *>(tokens[0].c_str()));
        
        // adds args after command name
        for (size_t i = 1; i < tokens.size(); i++)
        {
            args.push_back(const_cast<char *>(tokens[i].c_str()));
        }

        args.push_back(nullptr); // no more args

        // execute program with args
        execvp(program.c_str(), args.data());

        // execvp returns error
        exit(1);
    }
    else if (processId > 0)
    {
        int status;
        waitpid(processId, &status, 0); // prevent parent finishing before child process
    }
    else
    {
        std::cerr << "Failed to fork" << std::endl;
    }
}

// Prints type of specified command to console
void type(const std::vector<std::string> &tokens)
{
    if (tokens.size() == 1)
    {
        return;
    }

    std::string builtins[3] = {"exit", "echo", "type"};
    std::string cmd = tokens[1];

    // Check if command is a builtin command
    for (const std::string &builtin : builtins)
    {
        if (cmd == builtin)
        {
            std::cout << cmd << " is a shell builtin" << std::endl;
            return;
        }
    }

    std::string exePath = findExecutable(cmd);
    if (!exePath.empty())
    {
        std::cout << cmd << " is " << exePath << std::endl;
        return;
    }

    std::cout << cmd << ": not found" << std::endl;
    return;
}

std::vector<std::string> getInput()
{
    std::string userInput;
    getline(std::cin, userInput);

    std::vector<std::string> tokens;
    std::stringstream ss(userInput);
    std::string token;

    while (ss >> token)
    {
        tokens.push_back(token);
    }

    return tokens;
}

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

        if (cmd == "exit")
            break;
        else if (cmd == "echo")
            echo(tokens);
        else if (cmd == "type")
            type(tokens);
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
