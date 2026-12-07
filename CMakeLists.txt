cmake_minimum_required(VERSION 4.0)

set(CMAKE_CXX_STANDARD 23)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

project("aoc26")

include_directories(include)
SET(SRC_FILES
	"main.cpp"
	"src/utils.cpp"
	"src/graph.cpp"
	"src/day1.cpp"
	"src/day2.cpp"
	"src/day3.cpp"
	"src/day4.cpp"
	"src/day5.cpp"
	"src/day6.cpp"
	"src/day7.cpp"
)

add_executable("aoc26" ${SRC_FILES})
