#pragma once

#include <array>
#include <string>
#include <unordered_map>
#include <vector>

#include "solver.hpp"

#define COLOUR_MAX (6)

struct Day02 : public ISolver {
	const std::unordered_map<char, int> map = {
		{ 'r', 0 },
		{ 'o', 1 },
		{ 'y', 2 },
		{ 'g', 3 },
		{ 'b', 4 },
		{ 'v', 5 },

	};

	std::vector<int> to_numbers(const std::string &str) const {
		std::vector<int> numbers;
		for( const char c : str ) {
			numbers.push_back(this->map.at(c));
		}

		return numbers;
	}

	std::array<unsigned, COLOUR_MAX> to_buckets(const std::string &str) const {
		std::array<unsigned, COLOUR_MAX> numbers { 0, 0, 0, 0, 0, 0 };
		for( const char c : str ) {
			++numbers[this->map.at(c)];
		}

		return numbers;
	}

public:
	std::string solve_p1(bool) const override {
		std::string program = this->read_all("input/day02.txt");
		std::vector<int> instructions = this->to_numbers(program);

		int pos = 0;
		int total_dist = 0;
		for( const int i : instructions ) {
			int dist = ((i - pos) + COLOUR_MAX) % COLOUR_MAX;
			if( dist == 0 ) {
				dist = COLOUR_MAX;
			}

			total_dist += dist;
			pos = (pos + dist) % COLOUR_MAX;
		}

		return std::to_string(total_dist);
	}

	std::string solve_p2(bool) const override {
		int pos = 0, total_dist = 0;
		std::string program = this->read_all("input/day02.txt");
		std::array<unsigned, COLOUR_MAX> buckets = this->to_buckets(program);

		size_t i;
		for( i = 0; i < program.size(); ++i ) {
			int j = pos;
			do {
				if( buckets[j] != 0 ) {
					--buckets[j];
					break;
				}

				if( --j < 0 ) {
					j = COLOUR_MAX - 1;
				}
			} while( j != pos );

			int dist = ((j - pos) + COLOUR_MAX) % COLOUR_MAX;
			if( dist == 0 ) {
				dist = COLOUR_MAX;
			}

			total_dist += dist;
			pos = (pos + dist) % COLOUR_MAX;
		}

		return std::to_string(total_dist);
	}
};
