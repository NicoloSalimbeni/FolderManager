file(GLOB_RECURSE SOURCES "./*.cpp")
include(GoogleTest) # required for gtest_discover_tests
foreach(SOURCE_FILE ${SOURCES})
  get_filename_component(EXECUTABLE_NAME ${SOURCE_FILE} NAME_WE)

  add_executable(${EXECUTABLE_NAME} ${SOURCE_FILE})

  target_link_libraries(${EXECUTABLE_NAME} GTest::gtest gtest_main
                        FolderManager)

  # register tests discovered inside the binary (do NOT also call add_test)
  gtest_discover_tests(${EXECUTABLE_NAME}
                       WORKING_DIRECTORY ${CMAKE_CURRENT_BINARY_DIR})
endforeach()

add_executable(global_test ${SOURCES})
target_link_libraries(global_test GTest::gtest_main FolderManager)
