#include <graph.hpp>

void graph::Graph::insert_node(uint32_t node){
	nodes.insert(node);
}

void graph::Graph::insert_edge(uint32_t source, uint32_t target){
	// Insert nodes that are not yet in the node list
	nodes.insert(source);
	nodes.insert(target);

	// Add edge
	if(!edges.contains(source)){
		edges.emplace(source, std::unordered_set<uint32_t>{});
	}
	if(undirected && !edges.contains(target)){
		edges.emplace(target, std::unordered_set<uint32_t>{});
	}
	edges[source].insert(target);
	if(undirected)
		edges[target].insert(source);

	// Add reverse edge
	if(!edges_r.contains(target)){
		edges_r.emplace(target, std::unordered_set<uint32_t>{});
	}
	if(undirected && !edges_r.contains(source)){
		edges_r.emplace(source, std::unordered_set<uint32_t>{});
	}

	edges[target].insert(source);
	if(undirected)
		edges_r[source].insert(target);
}

void graph::Graph::remove_edge(uint32_t source, uint32_t target){
	// Remove edge
	if(edges.contains(source)){
		edges[source].erase(target);
	}
	if(undirected && edges.contains(target)){
		edges[target].erase(source);
	}
	// Remove reverse edge
	if(edges_r.contains(target)){
		edges_r[target].erase(source);
	}
	if(undirected && edges_r.contains(source)){
		edges[source].erase(target);
	}
}

void graph::Graph::remove_node(uint32_t node){
	// Remove node
	nodes.erase(node);
	// Remove connecting edges
	for(const uint32_t n: edges[node]){
		edges_r[n].erase(node);
		if(undirected) edges[n].erase(node);
	}
	edges.erase(node);
	edges_r.erase(node);
}
