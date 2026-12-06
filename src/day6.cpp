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
          dist = std::min(dist, distances[neighbour]+1);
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

	for(const auto& p: distances){
		if(max_distance < p.second){
			max_distance = p.second;
			max_id = p.first;
		}
	}

	std::cout << "Result: " << max_id <<  std::endl;
}

void day6::part2(const std::string &path) { std::ifstream stream(path); }
