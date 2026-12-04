#include <day4.hpp>
#include <fstream>
#include <iostream>
#include <queue>
#include <cmath>

bool substring_of(const std::string& ref, const std::string& substr){
	if (ref.length() > substr.length()) return false;
	for(int i = 0; i < std::min(ref.length(), substr.length()); ++i){
			if(substr[i] != '?' && ref[i] != '?' && substr[i] != ref[i]) return false;
	}
	return true;
}

bool verify_seq(std::string& s, std::string& seq){
	uint32_t blocks = std::ceil(s.length()/(float)seq.length());
	for(int i = 0; i < blocks; ++i){
		std::string substr = s.substr(i*seq.length(), seq.length());
		if(!substring_of(substr, seq)) return false;
	}
	return true;
}
// Find the shortest common sequence
std::string find_seq(std::string& s){
	std::queue<std::string> q;

	if(s[0] == '?'){
			q.push("r");
			q.push("o");
			q.push("y");
			q.push("g");
			q.push("b");
			q.push("v");
	}else{
			q.push(s.substr(0, 1));
	}
	
	while(!q.empty()){
		std::string seq = q.front();
		q.pop();

		// verifiy if it is a valid sequence if so return
		if(verify_seq(s, seq)){
			return seq;
		}
		
		// Otherwise we add a character
		if(seq.length() == s.length()) continue;
		if(s[seq.length()] == '?'){
			q.push(seq+'r');
			q.push(seq+'o');
			q.push(seq+'y');
			q.push(seq+'g');
			q.push(seq+'b');
			q.push(seq+'v');
		}else{
			q.push(seq+s[seq.length()]);
		}
	}
	return s;
}

void day4::part1(std::string &path){
	std::fstream stream(path);

	uint32_t cost =0;
	std::string s;

	while(stream >> s){
		std::string sub_seq = find_seq(s);
		cost+= sub_seq.size();
	}
	std::cout << "Result: " << cost << std::endl;
}

void day4::part2(std::string &path){
}
