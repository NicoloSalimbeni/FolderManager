#include "FolderManager/File.hpp"
#include "gtest/gtest.h"

TEST(File, constructor_1) {
  File f("File_0.txt");
  ASSERT_EQ(f.getName(), "File_0");
  ASSERT_EQ(f.getName(true), "File_0.txt");
  ASSERT_EQ(f.getFileType(), "txt");
  std::cout << f.getFullPath() << std::endl;
}

TEST(File, constructor_2) {
  File f("folder_1/File_1_1.cpp");
  ASSERT_EQ(f.getName(), "File_1_1");
  ASSERT_EQ(f.getName(true), "File_1_1.cpp");
  ASSERT_EQ(f.getFileType(), "cpp");
  std::cout << f.getFullPath() << std::endl;
}

TEST(File, constructor_3) {
  File f("./folder_1/File_1_1.cpp");
  ASSERT_EQ(f.getName(), "File_1_1");
  ASSERT_EQ(f.getName(true), "File_1_1.cpp");
  ASSERT_EQ(f.getFileType(), "cpp");
  std::cout << f.getFullPath() << std::endl;
}
