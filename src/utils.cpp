#include <iostream>
#include <utils.hpp>

std::vector<std::string> utils::split(const std::string str, const std::string delimiter) {
  std::vector<std::string> res;
	std::string::size_type offset = 0;
	
  while (true) {
		std::string::size_type next = str.find(delimiter, offset);
			
		std::string substr = str.substr(offset, next-offset);
	
		if(substr.length() > 0) res.push_back(substr);

		if(next > str.length()){
			return res;
		}
			
		offset = next + 1;
  }
  return res;
}
