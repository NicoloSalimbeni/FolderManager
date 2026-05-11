#pragma once
#include "FolderManager/Folder.hpp"
#include <string>
class File
{
public:
  File(std::string path);
  ~File() = default;

  File(const File &)            = delete;
  File &operator=(const File &) = delete;

  std::string getFileType();
  std::string getFullPath();
  std::string getName(bool getAlsoType = false);

  void setParent(Folder *f);

private:
  Folder *parent_ = nullptr;
  std::string name_;
  std::string type_;
  std::string path_;
};
