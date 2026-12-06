#pragma once
#include <cstdint>
#include <unordered_map>
#include <unordered_set>

namespace graph {
class Graph {
	private:
		const bool undirected;
public:
	Graph(bool undirected = false): undirected(undirected){}

  std::unordered_set<uint32_t> nodes;
  std::unordered_map<uint32_t, std::unordered_set<uint32_t>> edges;
  std::unordered_map<uint32_t, std::unordered_set<uint32_t>> edges_r;

public:
  void insert_node(uint32_t node);
  void insert_edge(uint32_t source, uint32_t target);

  void remove_node(uint32_t node);
  void remove_edge(uint32_t source, uint32_t target);
};
} // namespace graph
