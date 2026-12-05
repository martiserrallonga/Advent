#pragma once

#include <expected>
#include <string>

namespace Input
{
	struct Error
	{
		enum class Code {
			FileNotFound,
			InvalidValue,
		};

		Code code;
		std::string message;
	};

	template <typename T>
	using Result = std::expected<T, Error>;
}
