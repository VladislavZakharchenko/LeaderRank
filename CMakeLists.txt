cmake_minimum_required(VERSION 3.20)
project(LeaderRankProject)
set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
add_executable(LeaderRank
        main.cpp
        LeaderRank.h
        Reader.h
        Writer.h
        Converter.h
)