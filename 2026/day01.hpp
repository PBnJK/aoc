#ifndef GUARD_AOC_2026_DAY_01_H_
#define GUARD_AOC_2026_DAY_01_H_

#include <algorithm>
#include <cstddef>
#include <string>
#include <utility>
#include <array>

#include "solver.hpp"

struct Day01 : public ISolver {
private:
	std::array<std::pair<int, int>, 1000> obtainIDs(void) const {
		std::ifstream fp("input/day01.txt");
		assert(fp.is_open());

		std::array<std::pair<int, int>, 1000> pairs {};
		std::string buffer;
		while( std::getline(fp, buffer) ) {
			const size_t number = std::stoi(buffer);

			++pairs[number].first;
			pairs[number].second = number;
		}

		return pairs;
	}

public:
	std::string solve_p1(bool) const override {
		std::array<std::pair<int, int>, 1000> pairs = this->obtainIDs();
		std::sort(REV(pairs));

		const int M = pairs[0].second * pairs[1].second * pairs[2].second;
		return std::to_string(M);
	}

	std::string solve_p2(bool) const override {
		std::array<std::pair<int, int>, 1000> pairs = this->obtainIDs();
		std::sort(ALL(pairs));

		size_t i = 0;
		while( pairs[i].second == 0 ) {
			++i;
		}

		const int M = pairs[i].second * pairs[i + 1].second * pairs[i + 2].second;
		return std::to_string(M);
	}
};

#endif // !GUARD_AOC_2026_DAY_01_H_
