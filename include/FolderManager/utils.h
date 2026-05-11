#pragma once
#include <array>
#include <chrono>
#include <cstdio>
#include <iostream>
#include <memory>
#include <stdexcept>
#include <string>

namespace utils
{
std::string getEnv(const char *env_name);
std::string executeInTerminal(const char *cmd);
} // namespace utils
