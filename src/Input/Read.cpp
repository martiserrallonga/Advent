#include "Read.h"

#include <format>
#include <fstream>

namespace Input
{
	std::filesystem::path path(std::string_view fileName)
	{
		return std::filesystem::path(ADVENT_INPUT_DIR) / fileName;
	}

	Result<std::vector<std::string>> readLines(std::string_view fileName)
	{
		const std::filesystem::path filePath = path(fileName);

		std::ifstream file(filePath);
		if (!file.is_open()) {
			const std::string message = std::format("Cannot open input file: {}", filePath.string());
			return std::unexpected(Error{ Error::Code::FileNotFound, message });
		}

		std::vector<std::string> lines;
		for (std::string line; std::getline(file, line);) {
			lines.push_back(line);
		}
		return lines;
	}
}
