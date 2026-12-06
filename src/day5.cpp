#include <day5.hpp>
#include <fstream>
#include <iostream>
#include <utils.hpp>
#include <vector>

void day5::part1(const std::string &path) {
  std::ifstream stream(path);

	std::string input;
	std::getline(stream, input);
	
	std::vector<std::string> actions = utils::split(input, " ");

	for(const std::string& s: actions){
		std::cout << s << std::endl;
	}

  std::cout << "Result: " << std::endl;
}

void day5::part2(const std::string &path) {
  std::ifstream stream(path);
  std::cout << "Result: " << std::endl;
}
