// Copyright 2025, LumenLuminis
#include <filesystem>
#include <string>
#include <vector>
// #include <iostream>
namespace fs = std::filesystem;

/**
 * @brief split the PATH env var into each location
 *
 * @param path the original PATH string
 * @return vector of string paths
 */
std::vector<std::string> split_path(std::string path) {
  std::vector<std::string> v;

  int start, end;
  start = end = 0;
  char dl = ':';
  while ((start = path.find_first_not_of(dl, end)) != std::string::npos) {
    end = path.find(dl, start);
    v.push_back(path.substr(start, end - start));
  }
  return v;
}

/**
 * @brief Given a command and the PATH variable, return the first match of that binary with its full path
 *
 * @param path PATH string
 * @param command binary name string
 * @return full binary path
 */
std::string find_command_in_path(std::string path, std::string command) {
  std::vector<std::string> paths = split_path(path);
  fs::path f{};
  std::string foundpath = "";
  for (std::string c_path : paths) {
    // std::cout << c_path+"/"+command << std::endl;
    fs::path f{c_path + "/" + command};
    if (fs::exists(f)) {
      // std::cout << f << "exists" << std::endl;
      foundpath = c_path + "/" + command;
      break;
    }
  }

  return foundpath;
}
