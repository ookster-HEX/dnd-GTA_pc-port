cmake_minimum_required(VERSION 3.21)
project(dnd_gta LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

include(GNUInstallDirs)
include(CTest)

add_library(process STATIC
  process/datatypes.cpp
  process/datastore.cpp
  process/process.cpp
)
target_include_directories(process PUBLIC ${CMAKE_CURRENT_SOURCE_DIR})

if(MSVC)
  target_compile_options(process PRIVATE /W4)
else()
  target_compile_options(process PRIVATE -Wall -Wextra -Wpedantic)
endif()

if(EXISTS "${CMAKE_CURRENT_SOURCE_DIR}/cli_interface")
  file(GLOB_RECURSE CLI_SOURCES CONFIGURE_DEPENDS cli_interface/*.cpp)
  if(CLI_SOURCES)
    add_executable(dnd_gta_cli ${CLI_SOURCES})
    target_link_libraries(dnd_gta_cli PRIVATE process)
    install(TARGETS dnd_gta_cli RUNTIME DESTINATION ${CMAKE_INSTALL_BINDIR})
  endif()
endif()
