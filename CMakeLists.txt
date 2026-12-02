cmake_minimum_required(VERSION 3.20)
project(fab_sim LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

option(FAB_ASAN "Address and Undefined Behavior sanitizers" OFF)
option(FAB_TSAN "Thread sanitizer" OFF)
if(FAB_ASAN AND FAB_TSAN)
  message(FATAL_ERROR "Use separate ASan and TSan builds")
endif()

# 共用編譯選項：所有 target 都 link 這個 INTERFACE library
add_library(fab_options INTERFACE)
if(CMAKE_CXX_COMPILER_ID MATCHES "GNU|Clang")
  target_compile_options(fab_options INTERFACE -Wall -Wextra -Wpedantic)
  if(FAB_ASAN)
    target_compile_options(fab_options INTERFACE -fsanitize=address,undefined -fno-omit-frame-pointer -g)
    target_link_options(fab_options INTERFACE -fsanitize=address,undefined)
  elseif(FAB_TSAN)
    target_compile_options(fab_options INTERFACE -fsanitize=thread -fno-omit-frame-pointer -g)
    target_link_options(fab_options INTERFACE -fsanitize=thread)
  endif()
endif()

include(CTest)

# Pointer drills（P01–P24）；故意 UB 的 drill 不註冊進 CTest
add_subdirectory(drills)

# Lab01 起加入：
# add_executable(mini_fab src/main.cpp)
# target_link_libraries(mini_fab PRIVATE fab_options)
# add_subdirectory(tests)
