cmake_minimum_required(VERSION 3.16)
project(var8_tests LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_AUTOMOC ON)

find_package(QT NAMES Qt6 Qt5 REQUIRED COMPONENTS Test)
find_package(Qt${QT_VERSION_MAJOR} REQUIRED COMPONENTS Test)

add_executable(test_var8
  test_var8.cpp
  ../backend_server/rsacrypto.cpp
  ../backend_server/dichotomy.cpp
  ../backend_server/graphalgo.cpp
)

target_include_directories(test_var8 PRIVATE ../backend_server)
target_link_libraries(test_var8 Qt${QT_VERSION_MAJOR}::Test)

add_test(NAME var8_algorithms COMMAND test_var8)
