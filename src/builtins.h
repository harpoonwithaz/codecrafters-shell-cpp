// builtins.h

// Builtin command logic

#include <iostream>
#include <string>
#include <vector>
#include <filesystem>
#include <cstdlib>
#include <unistd.h>

// Print string to the console
void echo(const std::string &str)
{
    std::cout << str << std::endl;
}

// Helper function to split PATH and search for executables
std::vector<std::string> parsePATH()
{
    std::vector<std::string> directories;
    const char* pathEnv = std::getenv("PATH");
    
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

// Prints type of specified command to console
void type(const std::string &cmd)
{
    std::string builtins[3] = {"exit", "echo", "type"};

    // Check if command is a builtin command
    for (const std::string& builtin : builtins)
    {
        if (cmd == builtin)
        {
            std::cout << cmd << " is a shell builtin" << std::endl;
            return;
        }
    }

    // Search for executable in PATH directories
    std::vector<std::string> pathDirs = parsePATH();
    
    for (const std::string& dir : pathDirs)
    {
        std::filesystem::path fullPath = std::filesystem::path(dir) / cmd;
        
        if (isExecutable(fullPath))
        {
            std::cout << cmd << " is " << fullPath.string() << std::endl;
            return;
        }
    }

    std::cout << cmd << ": not found" << std::endl;
    return;
}