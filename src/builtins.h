#pragma once
#include <string>
#include <vector>
#include <unordered_map>
#include <functional>
#include <unordered_set>

inline const std::unordered_set<std::string> BUILTINS = {
    "exit", "echo", "type", "pwd"};

void echo(const std::vector<std::string> &tokens);
void type(const std::vector<std::string> &tokens);
void pwd();
void pwd(const std::vector<std::string> &tokens);