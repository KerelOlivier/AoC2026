#include <day5.hpp>
#include <fstream>
#include <iostream>
#include <utils.hpp>
#include <vector>

// curr: The current display value
// instr: The instruction

uint32_t press_button(const uint32_t curr, const std::string &instr) {
	// Clean the instruction
	std::string instruction = instr.substr(1, instr.length()-2);

  if (instruction[0] == '*') {
    uint32_t val = std::stoi(instr.substr(2, instr.length() - 3));
    return curr * val;
  } else if (instruction[0] == '/') {
    uint32_t val = std::stoi(instr.substr(2, instr.length() - 3));
		return curr / val;
  } else if (instruction[0] == 'o') {
		return utils::dec2oct(curr);
  } else if (instruction[0] == 'b') {
		return curr/10; 
	} else if (instruction.find("->") < instruction.length()){
		std::vector<std::string> vals = utils::split(instruction, "->");
		std::string c = std::to_string(curr);
		return std::stoi(utils::replace_all(c, vals[0], vals[1]));
	} else { 
		return curr * 10 + std::stoi(instruction);
  }

  return 0;
}

void day5::part1(const std::string &path) {
  std::ifstream stream(path);

  std::string input;
  std::getline(stream, input);

  std::vector<std::string> actions = utils::split(input, " ");

  uint32_t res = 0;
  for (const std::string &s : actions) {
    res = press_button(res, s);
		std::cout << res << std::endl;
  }

  std::cout << "Result: " << res << std::endl;
}

void day5::part2(const std::string &path) {
  std::ifstream stream(path);
  std::cout << "Result: " << std::endl;
}
