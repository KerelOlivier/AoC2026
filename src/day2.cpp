#include <day2.hpp>
#include <fstream>
#include <iostream>
#include <unordered_map>


void day2::part1(std::string path){
	std::ifstream stream(path);
	std::string input;
	stream >> input;
	
	std::unordered_map<char, uint32_t> values = {
		{'r', 0},
		{'o', 1},
		{'y', 2},
		{'g', 3},
		{'b', 4},
		{'v', 5},
	};


	uint32_t i =0;
	uint32_t dist = 0;
	char pos = 'r';
	for(int i = 0; i < input.length(); ++i){
		char target = input[i];
		uint32_t d = values[target] <= values[pos] ? 6 - values[pos] + values[target] : values[target] - values[pos];
		dist +=d;
		pos = target;
	}

	std::cout << "Result: "<< dist << std::endl;
}

void day2::part2(std::string path){

}
