#include "FolderManager/File.hpp"
#include "FolderManager/Folder.hpp"
#include "gtest/gtest.h"
#include <deque>
#include <stdexcept>

TEST(Folder, constructor) {
  Folder f("folder_1");
  ASSERT_EQ(f.getName(), "folder_1");
  std::cout << f.getPath() << std::endl;
}

TEST(Folder, getters) {
  Folder f("folder_1");

  auto folders = f.getAllFolders();
  ASSERT_EQ(folders.size(), 2);
  for (auto f_tmp : folders)
    std::cout << f_tmp->getPath() << std::endl;

  auto files = f.getAllFiles();
  ASSERT_EQ(files.size(), 2);
  ASSERT_FALSE(files.at(0)->getName().find("File_1_") == std::string::npos);
  for (auto f_tmp : files)
    std::cout << f_tmp->getFullPath() << std::endl;
}

TEST(Folder, finders) {
  Folder folder("folder_1");

  auto f = folder.findFile("File_1_1.cpp");
  std::cout << f->getFullPath() << std::endl;

  ASSERT_THROW(folder.findFileComposite({"File_1_1_1", "txt"}, true),
               std::runtime_error);
}

TEST(Folder, present_folder) {
  Folder f(".");
  std::cout << f.getPath() << std::endl;
  std::cout << f.getName() << std::endl;
}
