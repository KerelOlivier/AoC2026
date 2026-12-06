#pragma once
#include <string>
#include <vector>
#include <cstdint>

namespace utils{
	std::vector<std::string> split(const std::string str, const std::string delimiter);
	std::string replace_all(const std::string str, const std::string target, const std::string replacement);

	uint32_t dec2oct(uint32_t t);
}
