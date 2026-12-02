#include <day2.hpp>
#include <fstream>
#include <iostream>
#include <unordered_map>

uint32_t run_program(std::string input){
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

	return dist;

}


void day2::part1(std::string path){
	std::ifstream stream(path);
	std::string input;
	stream >> input;

	uint32_t dist = run_program(input);
	std::cout << "Result: "<< dist << std::endl;
}

void day2::part2(std::string path){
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

	std::unordered_map<char, uint32_t> occ;
	
	for(const auto& v :input){
		occ.try_emplace(v, 0);
		++occ[v];
	}

	uint32_t i = 0;
	if(occ.contains('r')){for(uint32_t j =0; j < occ['r']; ++j){input[i] = 'r'; ++i;}}
	if(occ.contains('v')){for(uint32_t j =0; j < occ['v']; ++j){input[i] = 'v'; ++i;}}
	if(occ.contains('b')){for(uint32_t j =0; j < occ['b']; ++j){input[i] = 'b'; ++i;}}
	if(occ.contains('g')){for(uint32_t j =0; j < occ['g']; ++j){input[i] = 'g'; ++i;}}
	if(occ.contains('y')){for(uint32_t j =0; j < occ['y']; ++j){input[i] = 'y'; ++i;}}
	if(occ.contains('o')){for(uint32_t j =0; j < occ['o']; ++j){input[i] = 'o'; ++i;}}

	uint32_t dist = run_program(input);
	std::cout << "Result: "<< dist << std::endl;
}
