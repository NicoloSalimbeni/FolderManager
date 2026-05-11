#include "FolderManager/Folder.hpp"
#include "FolderManager/File.hpp"
#include "FolderManager/utils.h"
#include <sstream>
#include <stdexcept>
#include <string>
#include <vector>

Folder::Folder(std::string path) {

  path_ = utils::executeInTerminal(std::string("realpath " + path).c_str());

  // search for folder name in the path
  int index = path_.size() - 1;
  while (index >= 0) {
    if (path_.at(index) != '/') {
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

  name_ = path_.substr(index, path_.size() - index);

  folders_ = findFoldersIn(path);
  files_ = findFilesIn(path);
}

Folder::~Folder() {
  for (auto f : folders_) {
    delete f;
  }

  for (auto f : files_) {
    delete f;
  }
}

// ################
// # File Finders #
// ################

std::vector<File *>
Folder::findFilesComposite(std::vector<std::string> substrings,
                           bool recursive) {
  if (substrings.size() == 0) {
    throw std::runtime_error("substrings is empy in Folder::findFles()");
  }

  std::vector<File *> filesFound = {};

  if (recursive) {
    for (auto folder : folders_) {
      auto filesFound_tmp = folder->findFilesComposite(substrings, recursive);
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
  return findFilesComposite({fileName}, recursive);
}

File *Folder::findFileComposite(std::vector<std::string> substring,
                                bool recursive) {
  auto match = findFilesComposite(substring, recursive);
  if (match.size() != 1) {
    throw std::runtime_error("Folder::findFile number of matches found != 1");
  }
  return match.at(0);
}

File *Folder::findFile(std::string fileName, bool recursive) {
  return findFileComposite({fileName}, recursive);
}

// ##################
// # Folder finders #
// ##################

std::vector<Folder *>
Folder::findFoldersComposite(std::vector<std::string> substrings,
                             bool recursive) {
  if (substrings.size() == 0) {
    throw std::runtime_error("substrings is empy in Folder::findFolders()");
  }

  std::vector<Folder *> foldersFound = {};

  if (recursive) {
    for (auto folder : folders_) {
      auto foldersFound_tmp =
          folder->findFoldersComposite(substrings, recursive);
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
  std::vector<std::string> s = {folderName};
  return findFoldersComposite(s, recursive);
}

Folder *Folder::findFolderComposite(std::vector<std::string> substring,
                                    bool recursive) {
  auto match = findFoldersComposite(substring, recursive);
  if (match.size() != 1) {
    throw std::runtime_error("Folder::findFolder number of matches found != 1");
  }
  return match.at(0);
}

Folder *Folder::findFolder(std::string folderName, bool recursive) {
  std::vector<std::string> s = {folderName};
  return findFolderComposite(s, recursive);
}

// ###########
// # getters #
// ###########

std::string Folder::getName() { return name_; }

std::string Folder::getPath() { return path_; }

std::vector<Folder *> Folder::getAllFolders() { return folders_; }
std::vector<File *> Folder::getAllFiles() { return files_; }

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
