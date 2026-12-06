#include <cmath>
#include <day6.hpp>
#include <fstream>
#include <graph.hpp>
#include <iostream>
#include <queue>
#include <utils.hpp>

uint32_t find_corner(graph::Graph &g) {

  for (const std::pair<uint32_t, std::unordered_set<uint32_t>> &p : g.edges) {
    if (p.second.size() == 2)
      return p.first;
  }

  return 0;
}

void day6::part1(const std::string &path) {
  std::ifstream stream(path);

  graph::Graph g(true);

  std::string s;
  while (stream >> s) {
    std::vector<std::string> v1 = utils::split(s, "-");
    std::vector<std::string> v2 = utils::split(v1[1], ",");

    uint32_t source = std::stoi(v1[0]);
    for (const std::string &target : v2) {
      g.insert_edge(source, std::stoi(target));
    }
  }

  // Calculate the distances to the edge for each node
  std::unordered_map<uint32_t, uint32_t> distances;

  uint32_t corner = find_corner(g);

  std::queue<uint32_t> beachline;
  beachline.push(corner);

  while (!beachline.empty()) {
    uint32_t curr = beachline.front();
    beachline.pop();

    uint32_t dist = 999999;
    if (g.edges[curr].size() <= 3) {
      dist = 0;
    } else {
      // Calculate the min distance of it's neighbours
      for (const uint32_t neighbour : g.edges[curr]) {
        if (distances.contains(neighbour))
          dist = std::min(dist, distances[neighbour] + 1);
      }

      if (distances.contains(curr)) {
        if (distances[curr] <= dist)
          // Already at current shortest path
          continue;
      }
    }

    distances[curr] = dist;

    for (const uint32_t neighbour : g.edges[curr]) {
      if (!distances.contains(neighbour) || distances[neighbour] > dist)
        beachline.push(neighbour);
    }
  }
  uint32_t max_distance = 0;
  uint32_t max_id = 0;

  for (const auto &p : distances) {
    if (max_distance < p.second) {
      max_distance = p.second;
      max_id = p.first;
    }
  }

  std::cout << "Result: " << max_id << std::endl;
}

std::vector<std::vector<uint32_t>> construct_grid(graph::Graph &g) {
  std::vector<std::vector<uint32_t>> grid;
  std::unordered_set<uint32_t> visited;

  std::uint32_t side = std::sqrt(g.nodes.size());

  // Find a starting point corner
  uint32_t curr = find_corner(g);
  uint32_t left = curr;

  std::vector<uint32_t> tmp = {curr};
  visited.insert(curr);

  // fill first row
  for (uint32_t c = 1; c < side; ++c) {
    // Find edge not yet visited in the neighbours
    for (const uint32_t neighbour : g.edges[curr]) {
      if (g.edges[neighbour].size() < 4 && !visited.contains(neighbour)) {
        tmp.push_back(neighbour);
        visited.insert(neighbour);
        curr = neighbour;
        break;
      }
    }
  }

  grid.push_back(tmp);

  for (uint32_t row = 1; row < side; ++row) {
    // Find new left side
    for (const uint32_t neighbour : g.edges[left]) {
      if (!visited.contains(neighbour) && g.edges[neighbour].size() < 4) {
        left = neighbour;
        break;
      }
    }

    curr = left;

    tmp.clear();
    tmp.push_back(curr);
    visited.insert(curr);
    for (int col = 1; col < side; ++col) {
      // Determine intersection
      for (const uint32_t n1 : g.edges[curr]) {
        if (g.edges[grid[grid.size() - 1][col]].contains(n1) &&
            !visited.contains(n1)) {
          tmp.push_back(n1);
          visited.insert(n1);
          curr = n1;
        }
      }
    }
    grid.push_back(tmp);
  }

  return grid;
}

void day6::part2(const std::string &path) {
  std::ifstream stream(path);

  graph::Graph g(true);

  std::string s;
  while (stream >> s) {
    std::vector<std::string> v1 = utils::split(s, "-");
    std::vector<std::string> v2 = utils::split(v1[1], ",");

    uint32_t source = std::stoi(v1[0]);
    for (const std::string &target : v2) {
      g.insert_edge(source, std::stoi(target));
    }
  }

  std::vector<std::vector<uint32_t>> grid = construct_grid(g);

  std::pair<int, int> id1;
  std::pair<int, int> id2;
  std::pair<int, int> id3;
  std::pair<int, int> id2026;
  // find the lights, 1, 2, 3 and 2026
  for (int row = 0; row < grid.size(); ++row) {
    for (int col = 0; col < grid.size(); ++col) {
      if (grid[row][col] == 1)
        id1 = {row, col};
      if (grid[row][col] == 2)
        id2 = {row, col};
      if (grid[row][col] == 3)
        id3 = {row, col};
      if (grid[row][col] == 2026)
        id2026 = {row, col};
    }
  }

  // calculate the relative offset of 2026
  std::pair<int, int> delta = {id1.first - id2026.first,
                               id1.second - id2026.second};

  std::pair<int, int> delta_ref = {id1.first - id2.first,
                                   id1.second - id2.second};


  // Recalculate the 2026 coordinates
  // The light with ID 1 goes at coordinates 47,30.
  // The light with ID 2 goes at coordinates 29,59.
  // The light with ID 3 goes at coordinates 56,35.

  if (std::abs(delta_ref.first) != 18) {
    int tmp = 0;
    tmp = delta.first;
    delta.first = delta.second;
    delta.second = tmp;

    tmp = delta_ref.first;
    delta_ref.first = delta_ref.second;
    delta_ref.second = tmp;
  }

  if (delta_ref.first == -18) {
    delta.first *= -1;
    delta_ref.first *= -1;
  }
  if (delta_ref.second == 29) {
    delta.second *= -1;
    delta_ref.second *= -1;
  }

  std::cout << "Result: " << 47 - delta.first << ","
            << 30 - delta.second << std::endl;
}
