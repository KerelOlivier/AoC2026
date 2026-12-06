#include <day5.hpp>
#include <fstream>
#include <iostream>
#include <stack>
#include <unordered_set>
#include <utils.hpp>
#include <vector>

// curr: The current display value
// instr: The instruction
uint32_t press_button(const uint32_t curr, const std::string &instr) {
  if (instr == "")
    return curr;

  // Clean the instruction
  std::string instruction = instr.substr(1, instr.length() - 2);

  if (instruction[0] == '*') {
    uint32_t val = std::stoi(instr.substr(2, instr.length() - 3));
    return curr * val;
  } else if (instruction[0] == '/') {
    uint32_t val = std::stoi(instr.substr(2, instr.length() - 3));
    return curr / val;
  } else if (instruction[0] == 'o') {
    return utils::dec2oct(curr);
  } else if (instruction[0] == 'b') {
    return curr / 10;
  } else if (instruction.find("->") < instruction.length()) {
    std::vector<std::string> vals = utils::split(instruction, "->");
    std::string c = std::to_string(curr);
    std::string r = utils::replace_all(c, vals[0], vals[1]);
    return std::stoi(r);
  } else {
    return curr * 10 + std::stoi(instruction);
  }

  return curr;
}

void day5::part1(const std::string &path) {
  std::ifstream stream(path);

  std::string input;
  std::getline(stream, input);

  std::vector<std::string> actions = utils::split(input, " ");
  actions.push_back("");

  std::unordered_set<uint32_t> vals;

  for (const std::string &a1 : actions) {
    uint32_t a = press_button(0, a1);
    for (const std::string &a2 : actions) {
      uint32_t b = press_button(a, a2);
      for (const std::string &a3 : actions) {
        uint32_t c = press_button(b, a3);
        vals.insert(c);
      }
    }
  }

  uint32_t res = 0;
  for (const uint32_t &v : vals) {
    res += v;
  }

  std::cout << "Result: " << res << std::endl;
}

void day5::part2(const std::string &path) {
  std::ifstream stream(path);

  std::unordered_set<uint32_t> vals;

  // Read instructions
  std::string input;
  std::getline(stream, input);
  std::vector<std::string> actions = utils::split(input, " ");

  std::stack<std::pair<uint32_t, std::string >> s;

  for (std::string &str : actions) {
    s.emplace(0, str);
  }

  while (!s.empty()) {
    auto curr = s.top();
    s.pop();

    uint32_t next = press_button(curr.first, curr.second);
    if (std::to_string(next).length() <= 4 && !vals.contains(next)) {
			vals.insert(next);
      for (const std::string &str : actions) {
        s.emplace(next, str);
      }
    }
  }

  uint32_t res = 0;
  for (const uint32_t &v : vals) {
    res += v;
  }

  std::cout << "Result: " << res << std::endl;
}
