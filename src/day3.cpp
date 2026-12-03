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

void visualize_square(std::vector<std::vector<bool>> &map, uint32_t row,
                      uint32_t col, uint32_t x1, uint32_t y1, uint32_t x2,
                      uint32_t y2, uint32_t x3, uint32_t y3) {

  for (int r = 0; r < map.size(); ++r) {
    for (int c = 0; c < map[0].size(); ++c) {
      if ((r == row && c == col))
        std::cout << "\x1B[32m";
      if ((r == y1 && c == x1) || (r == y2 && c == x2) || (r == y3 && c == x3))
        std::cout << "\x1B[31m";
      std::cout << (map[r][c] ? '#' : '.') << "\x1B[0m";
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

uint32_t find_squares_all_angles(uint32_t row, uint32_t col,
                                 std::vector<std::vector<bool>> &map) {
  uint32_t count = 0;

  for (uint32_t dx = 1; dx < map[0].size() - col; ++dx) {
    for (uint32_t dy = 0; dy < map.size() - row; ++dy) {

      uint32_t x1 = col + dx;
      uint32_t x2 = col + dx + dy;
      uint32_t x3 = col + dy;

      uint32_t y1 = row + dy;
      uint32_t y2 = row + dy - dx;
      uint32_t y3 = row - dx;

      if (y1 < map.size() && x1 < map[0].size() && map[y1][x1] &&
          y2 < map.size() && x2 < map[0].size() && map[y2][x2] &&
          y3 < map.size() && x3 < map[0].size() && map[y3][x3]) {

        ++count;
      }
    }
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

void day3::part2(std::string path) {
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
        count += find_squares_all_angles(row, col, map);
      }
    }
  }

  std::cout << "Result: " << count << std::endl;
}
