cmake_minimum_required(VERSION 3.16)
project(black_scholes_option_pricing CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

if(NOT CMAKE_BUILD_TYPE AND NOT CMAKE_CONFIGURATION_TYPES)
  set(CMAKE_BUILD_TYPE Release)
endif()

add_executable(option_pricing main.cpp black_scholes.cpp)

if(MSVC)
  target_compile_options(option_pricing PRIVATE /W4)
else()
  target_compile_options(option_pricing PRIVATE -Wall -Wextra)
endif()

enable_testing()
add_test(NAME selftest COMMAND option_pricing selftest)

install(TARGETS option_pricing RUNTIME DESTINATION bin)
