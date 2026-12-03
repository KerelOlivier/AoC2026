#include <day3.hpp>
#include <fstream>
#include <iostream>

void day3::visualize_map(std::vector<std::vector<bool>> &map) {
  for (const std::vector<bool> &row : map) {
    for (const bool v : row) {
      std::cout << (v ? '#' : '.');
    }
    std::cout << std::endl;
  }
}

uint32_t find_squares(uint32_t row, uint32_t col,
                      std::vector<std::vector<bool>> &map) {
  uint32_t count = 0;

  for (uint32_t side = 1;
       side < std::min(map.size() - row, map[0].size() - col); ++side) {
    if (map[row + side][col] && map[row][col + side] &&
        map[row + side][col + side])
      ++count;
  }

  return count;
}



void day3::part1(std::string path) {
  std::fstream stream(path);

  std::vector<std::vector<bool>> map;

  std::string s;

  while (stream >> s) {
    std::vector<bool> b;
    for (const char &c : s) {
      b.push_back(c == '#');
    }
    map.push_back(b);
  }

  uint32_t count = 0;
  for (int row = 0; row < map.size(); ++row) {
    for (int col = 0; col < map[0].size(); ++col) {
      if (map[row][col]) {
        // Count squares with this corner
        count += find_squares(row, col, map);
      }
    }
  }

  std::cout << "Result: " << count << std::endl;
}

void day3::part2(std::string path) {}
