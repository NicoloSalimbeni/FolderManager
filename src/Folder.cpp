#include "FolderManager/Folder.hpp"
#include "FolderManager/File.hpp"
#include "FolderManager/utils.h"
#include <sstream>
#include <stdexcept>
#include <string>

Folder::Folder(std::string path) : path_(path) {
  // search for folder name in the path
  int index = path.size() - 1;
  while (index >= 0) {
    if (path.at(index) != '/') {
      if (index != 0) {
        index--;
        continue;
      } else {
        break;
      }
    }
    index += 1;
    break;
  }

  name_ = path.substr(index, path.size() - index);

  folders_ = findFoldersIn(path);
  files_ = findFilesIn(path);
}

// ################
// # File Finders #
// ################

std::vector<File *> Folder::findFiles(std::vector<std::string> substrings,
                                      bool recursive) {
  if (substrings.size() == 0) {
    throw std::runtime_error("substrings is empy in Folder::findFles()");
  }

  std::vector<File *> filesFound = {};

  if (recursive) {
    for (auto folder : folders_) {
      auto filesFound_tmp = folder->findFiles(substrings, recursive);
      filesFound.insert(filesFound.end(), filesFound_tmp.begin(),
                        filesFound_tmp.end());
    }
  }

  for (auto file : files_) {
    bool match = true;

    for (auto string : substrings) {
      if (file->getName(true).find(string) == std::string::npos) {
        match = false;
        break;
      }
    }

    if (match) {
      filesFound.push_back(file);
    }
  }

  return std::move(filesFound);
}

std::vector<File *> Folder::findFiles(std::string fileName, bool recursive) {
  return findFiles({fileName}, recursive);
}

File *Folder::findFile(std::vector<std::string> substring, bool recursive) {
  auto match = findFiles(substring, recursive);
  if (match.size() != 1) {
    throw std::runtime_error(
        "Folder::findFile more than 1 match found. Only one expected");
  }
  return match.at(0);
}

File *Folder::findFile(std::string fileName, bool recursive) {
  return findFile({fileName}, recursive);
}

// ##################
// # Folder finders #
// ##################

std::vector<Folder *> Folder::findFolders(std::vector<std::string> substrings,
                                          bool recursive) {
  if (substrings.size() == 0) {
    throw std::runtime_error("substrings is empy in Folder::findFolders()");
  }

  std::vector<Folder *> foldersFound = {};

  if (recursive) {
    for (auto folder : folders_) {
      auto foldersFound_tmp = folder->findFolders(substrings, recursive);
      foldersFound.insert(foldersFound.end(), foldersFound_tmp.begin(),
                          foldersFound_tmp.end());
    }
  }

  for (auto folder : folders_) {
    bool match = true;

    for (auto string : substrings) {
      if (folder->getName().find(string) == std::string::npos) {
        match = false;
        break;
      }
    }

    if (match) {
      foldersFound.push_back(folder);
    }
  }

  return std::move(foldersFound);
}

std::vector<Folder *> Folder::findFolders(std::string folderName,
                                          bool recursive) {
  return findFolders({folderName}, recursive);
}

Folder *Folder::findFolder(std::vector<std::string> substring, bool recursive) {
  auto match = findFolders(substring, recursive);
  if (match.size() != 1) {
    throw std::runtime_error(
        "Folder::findFolder more than 1 match found. Only one expected");
  }
  return match.at(0);
}

Folder *Folder::findFolder(std::string folderName, bool recursive) {
  return findFolder({folderName}, recursive);
}

// ###########
// # getters #
// ###########

std::string Folder::getName() { return name_; }

std::string Folder::getPath() { return path_; }

// ###########
// # helpers #
// ###########

std::vector<File *> Folder::findFilesIn(std::string path) {
  std::vector<File *> loadedFiles = {};

  std::stringstream command("");
  command << "find $(realpath \"" << path << "\") -maxdepth 1 -type f";

  std::string filesFound = utils::executeInTerminal(command.str().c_str());
  std::stringstream streamOfFiles(filesFound);

  std::string fileName = "";
  while (streamOfFiles >> fileName) {
    loadedFiles.push_back(new File(fileName));
  }

  return std::move(loadedFiles);
};

std::vector<Folder *> Folder::findFoldersIn(std::string path) {
  std::vector<Folder *> loadedFolders = {};

  std::stringstream command("");
  command << "find $(realpath \"" << path << "\") -maxdepth 1 -type d";

  std::string foldersFound = utils::executeInTerminal(command.str().c_str());
  std::stringstream streamOfFolders(foldersFound);

  std::string folderName = "";
  bool isFirst = true;
  while (streamOfFolders >> folderName) {
    if (isFirst) { // the first element is the name of the folder itself -> skip
      isFirst = false;
      continue;
    }

    loadedFolders.push_back(new Folder(folderName));
  }

  return std::move(loadedFolders);
};
