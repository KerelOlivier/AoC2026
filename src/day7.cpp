#include <day7.hpp>
#include <fstream>
#include <iostream>
#include <queue>
#include <string>
#include <unordered_map>
#include <utils.hpp>

void day7::part1(const std::string &path) {
  std::ifstream stream(path);
  std::string s;

  std::unordered_map<std::string, std::string> instructions;

  while (std::getline(stream, s) && s.size() > 0) {
    std::vector<std::string> splt = utils::split(s, " ");
    std::string loc = splt[0];
    std::string ins = s.substr(loc.length() + 1);
    instructions.emplace(loc, ins);
  }

  std::unordered_map<std::string, std::pair<int, int>> locations;

  std::queue<std::string> q;

  q.push("SHOVEL");

  while (!q.empty()) {
    std::string curr = q.front();
    q.pop();

    // Determine the dependencies of the instruction an resolve them
    std::string instr = instructions[curr];
    std::vector<std::string> parts = utils::split(instr, " ");
    if (parts[1] == "at") {
      // Position given directly
      std::vector<std::string> coords = utils::split(parts[2], ",");
      locations[curr] = {std::stoi(coords[0]), std::stoi(coords[1])};
    } else if (parts[1] == "between") {
      // Between 2 points
      if (locations.contains(parts[2]) && locations.contains(parts[4])) {
        locations[curr] = {
            (locations[parts[2]].first + locations[parts[4]].first) / 2,
            (locations[parts[2]].second + locations[parts[4]].second) / 2};
      } else {
        if (!locations.contains(parts[2])) {
          q.push(parts[2]);
        }
        if (!locations.contains(parts[4])) {
          q.push(parts[4]);
        }
        q.push(curr);
      }
    } else {
      // offset
      if (locations.contains(parts[3])) {
        std::vector<std::string> offset = utils::split(parts[1], ",");
        locations[curr] = {locations[parts[3]].first + std::stoi(offset[0]),
                           locations[parts[3]].second + std::stoi(offset[1])};
      } else {
        q.push(parts[3]);
        q.push(curr);
      }
    }
  }
  std::cout << "Result: " << locations["SHOVEL"].first << "," << locations["SHOVEL"].second << std::endl;
}

void day7::part2(const std::string &path) {}
