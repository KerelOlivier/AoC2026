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
			
		offset = next + delimiter.length();
  }
  return res;
}

std::string utils::replace_all(const std::string str, const std::string target, const std::string replacement){
	if(target.length() != replacement.length()) return str;
	std::string::size_type offset = 0;
	std::string res = str;
	while(true){
		std::string::size_type next = str.find(target, offset);

		if(next >= str.length()) return res;
		res.replace(next, next + replacement.length(), res);
			
		offset = next + target.length();
  }

	return res;
}

uint32_t utils::dec2oct(uint32_t t){
	uint32_t res = 0;

	for(int i = 30 ; i >= 0; i-=3){
		res = res * 10 + ((t >> i) & 0b111);
	}

	return res;
}

