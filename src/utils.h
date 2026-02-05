#pragma once
#include <string>
#include <vector>
#include <filesystem>

namespace fs = std::filesystem;

// Helper function to split PATH and search for executables
std::vector<std::string> parsePATH();

// Helper function to get cross platform home directory path
fs::path getHomeDirectory();

// Helper function to check if a file is executable
bool isExecutable(const fs::path &filePath);

// Helper function to search for executable in PATH directories
std::string findExecutable(std::string cmd);

// Helper function to execute external program with args
void executeProgram(const std::string &program,
                    const std::vector<std::string> &tokens);

// Helper function to parse input into tokens
std::vector<std::string> getInput();