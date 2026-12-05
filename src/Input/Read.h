#pragma once

#include "Parse.h"
#include "Result.h"

#include <filesystem>
#include <string>
#include <string_view>
#include <vector>

namespace Input
{
	std::filesystem::path path(std::string_view fileName);

	Result<std::vector<std::string>> readLines(std::string_view fileName);

	template <typename T>
	Result<std::vector<T>> readAsVector(std::string_view fileName)
	{
		return readLines(fileName).and_then(parseAsVector<T>);
	}
}
