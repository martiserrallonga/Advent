#include "Day01.h"

#include <algorithm>
#include <functional>
#include <iterator>
#include <ranges>
#include <unordered_map>

namespace
{
	constexpr int ammountOfIds = 3;

	struct IdCount
	{
		int id;
		int count;
	};

	std::vector<IdCount> sortByCount(const std::vector<int>& ids) {
		std::unordered_map<int, int> counts;
		for (const int id : ids) {
			if (auto found = counts.find(id); found != counts.end())
				++found->second;
			else
				counts.emplace(id, 1);
		}

		auto toIdCount = std::views::transform([](const auto& entry) {
			const auto& [id, count] = entry;
			return IdCount{ id, count };
		});

		std::vector<IdCount> idCounts = counts | toIdCount | std::ranges::to<std::vector>();
		std::ranges::sort(idCounts, std::ranges::greater{}, &IdCount::count);
		return idCounts;
	}

	int multiplyFirstIds(std::ranges::input_range auto&& idCounts) {
		auto takeFirstN = std::views::take(ammountOfIds);
		auto toId = std::views::transform(&IdCount::id);
		auto ids = idCounts | takeFirstN | toId;

		return std::ranges::fold_left(ids, 1, std::multiplies{});
	}
}

namespace Day01
{
	int solveA(const std::vector<int>& data) {
		const std::vector<IdCount> idCounts = sortByCount(data);
		return multiplyFirstIds(idCounts);
	}

	int solveB(const std::vector<int>& data) {
		const std::vector<IdCount> idCounts = sortByCount(data);
		return multiplyFirstIds(idCounts | std::views::reverse);
	}
}