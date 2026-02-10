cmake_minimum_required(VERSION 3.16)
project(qc_app LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)

find_package(nlohmann_json CONFIG REQUIRED)
find_package(libpqxx CONFIG REQUIRED)

add_executable(qc_app src/main.cpp)
target_link_libraries(qc_app PRIVATE libpqxx::pqxx nlohmann_json::nlohmann_json)
