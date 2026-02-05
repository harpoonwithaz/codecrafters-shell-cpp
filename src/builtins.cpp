#include "builtins.h"
#include "utils.h"
#include <iostream>
#include <filesystem>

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

// Prints type of specified command to console
void type(const std::vector<std::string> &tokens)
{
    if (tokens.size() == 1)
    {
        return;
    }

    std::string cmd = tokens[1];

    // Check if command is a builtin command
    if (BUILTINS.count(cmd))
    {
        std::cout << cmd << " is a shell builtin\n";
        return;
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

void pwd()
{
    std::cout << std::filesystem::current_path().string() << std::endl;
}

void cd(const std::vector<std::string> &tokens)
{
    if (tokens.size() != 2)
    {
        return;
    }
    std::filesystem::path newDir = tokens[1];

    try
    {
        if (tokens[1] == "~")
        {
            newDir = getHomeDirectory();
            if (newDir.empty())
            {
                throw std::runtime_error("Could not find HOME directory from environment variables");
            }
        }
        std::filesystem::current_path(newDir);
    }
    catch (const std::filesystem::filesystem_error &ex)
    {
        std::cerr << "cd: /non-existing-directory: " << ex.code().message() << std::endl;
    }
    catch (const std::exception &e)
    {
        std::cerr << "Error: " << e.what() << std::endl; // caught other error
    }
}