cmake_minimum_required(VERSION 3.20)
project(SpeechContestManagement LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

add_executable(speech_contest
    src/main.cpp
    src/speechManager.cpp
)

target_include_directories(speech_contest PRIVATE src)

if(MSVC)
    target_compile_options(speech_contest PRIVATE /utf-8)
endif()
