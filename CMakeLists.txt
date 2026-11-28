cmake_minimum_required(VERSION 3.20)
project(VorionClient LANGUAGES CXX)

if(NOT WIN32)
    message(FATAL_ERROR "Vorion is a Windows-only standalone UI demo.")
endif()

add_executable(Vorion WIN32 src/main.cpp)
target_compile_features(Vorion PRIVATE cxx_std_17)
target_compile_definitions(Vorion PRIVATE UNICODE _UNICODE WIN32_LEAN_AND_MEAN NOMINMAX)
target_link_libraries(Vorion PRIVATE user32 gdi32)
