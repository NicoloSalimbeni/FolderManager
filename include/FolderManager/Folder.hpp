#pragma once

#include <string>
#include <vector>

class File;

class Folder {
public:
  Folder(std::string path);
  ~Folder();

  Folder(const Folder &) = delete;
  Folder &operator=(const Folder &) = delete;

  // file finders
  std::vector<File *> findFiles(std::vector<std::string> substrings,
                                bool recursive = false);
  std::vector<File *> findFiles(std::string fileName, bool recursive = false);
  File *findFile(std::vector<std::string> substrings, bool recursive = false);
  File *findFile(std::string fileName, bool recursive = false);

  // folder finders
  std::vector<Folder *> findFolders(std::vector<std::string> substrings,
                                    bool recursive = false);
  std::vector<Folder *> findFolders(std::string folderName,
                                    bool recursive = false);
  Folder *findFolder(std::vector<std::string> substrings,
                     bool recursive = false);
  Folder *findFolder(std::string folderName, bool recursive = false);

  std::string getName();
  std::string getPath();

private:
  std::string name_;
  std::string path_;

  std::vector<Folder *> folders_;
  std::vector<File *> files_;

  static std::vector<File *> findFilesIn(std::string path);
  static std::vector<Folder *> findFoldersIn(std::string path);
};
