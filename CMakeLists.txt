cmake_minimum_required(VERSION 3.14)
project(NPCBattle)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Include directories
include_directories(include)
include_directories(googletest/googletest/include)

# Source files
set(SRC_FILES
    src/NPC.cpp
    src/NPCFactory.cpp
    src/Observer.cpp
)

# Main executable
add_executable(npc_battle main.cpp ${SRC_FILES})

# Google Test
add_subdirectory(googletest)

# Test executable
add_executable(npc_tests tests/test.cpp ${SRC_FILES})
target_link_libraries(npc_tests gtest_main)

# Enable testing
enable_testing()
add_test(NAME npc_tests COMMAND npc_tests)

# Copy log file
configure_file(log.txt log.txt COPYONLY)