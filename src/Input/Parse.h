#pragma once

#include "Result.h"

#include <format>
#include <ranges>
#include <sstream>
#include <string>
#include <vector>

namespace Input
{
	template <typename T>
	Result<std::vector<T>> parseAsVector(const std::vector<std::string>& lines)
	{
		std::vector<T> values;
		for (const auto& [index, line] : std::views::enumerate(lines)) {
			std::istringstream stream(line);
			T value{};
			const bool isSingleValue = (stream >> value) && (stream >> std::ws).eof();

			if (!isSingleValue) {
				const std::string message = std::format("Expected a single value at line {}: \"{}\"", index + 1, line);
				return std::unexpected(Error{ Error::Code::InvalidValue, message });
			}
			values.push_back(value);
		}
		return values;
	}
}
