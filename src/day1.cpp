#include <day1.hpp>
#include <fstream>
#include <iostream>
#include <unordered_map>

void day1::part1(std::string path) {
	std::ifstream stream(path);

	uint32_t v;	

	std::unordered_map<uint32_t, uint32_t> counter;

	uint32_t a = 0;
	uint32_t b = 0;
	uint32_t c = 0;

	counter.insert({0, 0u});
	// Count occurences
	while(stream >> v){
		if (counter.contains(v)){
			++counter[v];
		}else{
			counter.insert({v, 1u});
		}

		if(v == a || v == b || v == c) continue;
		if(counter[a] < counter[v]){
			a = v;
		}else if(counter[b] < counter[v]){
			b = v;
		}else if(counter[c] < counter[v]){
			c = v;
		}

	}

	uint32_t res = a*b*c;
	std::cout << "Result: " << res << std::endl;
}

void day1::part2(std::string path) {
	std::ifstream stream(path);

	uint32_t v;	

	std::unordered_map<uint32_t, uint32_t> counter;


	uint32_t a = 0;
	uint32_t b = 0;
	uint32_t c = 0;


	counter.insert({0, 100000u});

	// Count occurences
	while(stream >> v){
		if (counter.contains(v)){
			counter[v]++;
		}else{
			counter.insert({v, 1u});
		}

	}

	for (const auto& x : counter){
		v = x.first;
		if (v == 0) continue;

		if(counter[a] > counter[v]){
			c = b;
			b = a;
			a = v;
		}else if(counter[b] > counter[v]){
			c = b;
			b = v;
		}else if(counter[c] > counter[v]){
			c = v;
		}
	}


	uint32_t res = a*b*c;
	std::cout << "Result: " << res << std::endl;
}
