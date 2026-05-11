#include "FolderManager/utils.h"
#include <functional>

#include <string>

namespace utils {

std::string getEnv(const char *env_name) {
  // Get the environmental variable
  const char *envVar = std::getenv(env_name);
  // Check if the environmental variable is empty
  if (envVar == nullptr) {
    throw std::runtime_error("ERROR: Environmental variable " +
                             std::string(env_name) + " is not set or empty.");
  }

  // Convert the environmental variable to a C++ string
  return std::string(envVar);
}

std::string executeInTerminal(const char *cmd) {
  std::array<char, 128> buffer;
  std::string result;
  std::unique_ptr<FILE, std::function<int(FILE *)>> pipe(
      popen(cmd, "r"), [](FILE *f) { return pclose(f); });
  if (!pipe) {
    throw std::runtime_error("popen() failed!");
  }
  while (fgets(buffer.data(), static_cast<int>(buffer.size()), pipe.get()) !=
         nullptr) {
    result += buffer.data();
  }
  auto endpos = result.find_last_not_of("\r\n");
  if (endpos == std::string::npos) {
    result.clear();
  } else {
    result.erase(endpos + 1);
  }

  return result;
}
} // namespace utils
