#include <iostream>
#include <string>

#include "day1.hpp"
#include "day2.hpp"
#include "day3.hpp"
#include "day4.hpp"
#include "day5.hpp"
#include "day6.hpp"
#include "day7.hpp"

int main(int argc, char **argv) {

  if (argc < 4) {
    std::cerr
        << "Not enough arguments expected at least 3 (day, part, input_file)"
        << std::endl;
    return 1;
  }

  std::cout << "===========================" << std::endl;
  std::cout << "Running Advent of Code 2026" << std::endl;
  std::cout << "===========================" << std::endl;

  int day = std::stoi(argv[1]);
  int part = std::stoi(argv[2]);
  std::string path = std::string(argv[3]);

  std::cout << "Day " << day << " part " << part << std::endl;
  switch (day) {
  case 1:
    if (part == 1)
      day1::part1(path);
    else
      day1::part2(path);
    break;
  case 2:
    if (part == 1)
      day2::part1(path);
    else
      day2::part2(path);
    break;
  case 3:
    if (part == 1)
      day3::part1(path);
    else
      day3::part2(path);
    break;
  case 4:
    if (part == 1)
      day4::part1(path);
    else
      day4::part2(path);
    break;
  case 5:
    if (part == 1)
      day5::part1(path);
    else
      day5::part2(path);
    break;
  case 6:
    if (part == 1)
      day6::part1(path);
    else
      day6::part2(path);
    break;
  case 7:
    if (part == 1)
      day7::part1(path);
    else
      day7::part2(path);
    break;
  default:
    std::cerr << "Invalid day: " << day << std::endl;
  }

  return 0;
}
