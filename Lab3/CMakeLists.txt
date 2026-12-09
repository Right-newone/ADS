cmake_minimum_required(VERSION 4.2)

set(CMAKE_CXX_MODULE_STD ON)

add_executable("lab3")

target_compile_features("lab3" PUBLIC cxx_std_23)

target_sources("lab3"
  PRIVATE
    "main.cpp"
  PRIVATE FILE_SET "modules" TYPE CXX_MODULES FILES
  "menu.cppm" "functions.cppm" "classes.cppm")
