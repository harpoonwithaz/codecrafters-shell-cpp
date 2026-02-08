#include "utils.h"
#include <cstdlib>
#include <filesystem>
#include <sstream>
#include <unistd.h>
#include <sys/wait.h>
#include <iostream>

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

// Helper function to get cross platform home directory path
fs::path getHomeDirectory()
{
    const char *home = nullptr;

#ifdef _WIN32
    home = std::getenv("USERPROFILE");
    if (!home)
    {
        // Fallback for older Windows systems
        const char *drive = std::getenv("HOMEDRIVE");
        const char *path = std::getenv("HOMEPATH");
        if (drive && path)
        {
            return fs::path(drive) / path;
        }
    }
#else
    home = std::getenv("HOME");
#endif

    return home ? fs::path(home) : fs::path();
}

// Helper function to check if a file is executable
bool isExecutable(const fs::path &filePath)
{
    return access(filePath.c_str(), X_OK) == 0;
}

// Helper function to search for executable in PATH directories
std::string findExecutable(std::string cmd)
{
    std::vector<std::string> pathDirs = parsePATH();

    for (const std::string &dir : pathDirs)
    {
        fs::path fullPath = fs::path(dir) / cmd;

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

// Helper function to parse input into tokens
std::vector<std::string> getInput()
{
    std::string userInput;
    getline(std::cin, userInput);
    
    std::vector<std::string> tokens;
    bool inSingleQuote = false;
    bool inDoubleQuote = false;
    for (int i = 0; i < userInput.size(); i++)
    {
        char c = userInput[i];
        if (c == '\'' && !inDoubleQuote)
        {
            inSingleQuote = !inSingleQuote;
        }
        else if (c == '\"' && !inSingleQuote)
        {
            inDoubleQuote = !inDoubleQuote;
        }
        else if (c == '\\')
        {
            // hardcoded characters we escape if in double quotes
            bool specialEscape = (c == '\"' || c == '\\' || c == '$' || c == '`');
            if (!inSingleQuote && !inDoubleQuote)
            {
                c = userInput[i + 1];
                i++; // skip over next iteration
            }
            else if (inDoubleQuote && specialEscape)
            {
                if (tokens.empty())
                {
                    tokens.push_back(""); // Start the first token
                }
                tokens.back() += c; // Append character to the current token
            }
        }
        else if (c == ' ' && (!inSingleQuote && !inDoubleQuote))
        {
            if (!tokens.empty() && !tokens.back().empty())
            {
                tokens.push_back(""); // Start a new token
            }
        }
        else
        {
            if (tokens.empty())
            {
                tokens.push_back(""); // Start the first token
            }
            tokens.back() += c; // Append character to the current token
        }
    }

    return tokens;
}