#include "FolderManager/File.hpp"
#include "FolderManager/utils.h"
#include <sstream>

File::File(std::string path)
{

  // search if there is a file type

  bool isThereType = false;
  int index_tmp    = path.size() - 1;
  while (index_tmp >= 0)
  {
    if (path.at(index_tmp) != '.')
    {
      index_tmp--;
      continue;
    }
    else if (path.at(index_tmp) == '.' && index_tmp != 0)
    {
      isThereType = true;
      break;
    }
  }

  int index_type = path.size() - 1;

  if (isThereType)
  {
    while (index_type >= 0)
    {
      if (path.at(index_type) != '.')
      {
        if (index_type != 0)
        {
          index_type--;
          continue;
        }
        else
        {
          break;
        }
      }
      index_type += 1;
      break;
    }

    type_ = path.substr(index_type, path.size() - index_type);
  }
  else
  {
    type_ = "none";
  }

  // search for file name in the path
  int index = path.size() - 1;
  while (index >= 0)
  {
    if (path.at(index) != '/')
    {
      if (index != 0)
      {
        index--;
        continue;
      }
      else
      {
        break;
      }
    }
    index += 1;
    break;
  }

  name_ = path.substr(index, index_type - index - 1);

  // identify full path of the file
  path_ = utils::executeInTerminal(std::string("realpath " + path).c_str());
}

std::string File::getFileType()
{
  return type_;
}

std::string File::getFullPath()
{
  return path_;
}

std::string File::getName(bool getAlsoType)
{

  if (type_ != "none" && getAlsoType)
  {
    return name_ + "." + type_;
  }
  return name_;
}

void File::setParent(Folder *f)
{
  parent_ = f;
}
