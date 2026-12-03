#pragma once

#include <algorithm>
#include <cstddef>
#include <string>
#include <vector>

#include "solver.hpp"

struct Day03 : public ISolver {
public:
	std::string solve_p1(bool) const override {
		std::vector<std::string> lines = this->read_lines("input/day03.txt");

		const size_t sz = lines.size();

		size_t i, j, k, squares = 0;
		for( i = 0; i < sz; ++i ) {
			const std::string &line = lines[i];
			for( j = 0; j < sz; ++j ) {
				if( line[j] == '.' ) {
					continue;
				}

				const size_t limit = sz - std::max(i, j);
				for( k = 1; k < limit; ++k ) {
					if( line[j + k] == '#' && lines[i + k][j] == '#' && lines[i + k][j + k] == '#' ) {
						++squares;
					}
				}
			}
		}

		return std::to_string(squares);
	}

	std::string solve_p2(bool) const override {
		std::vector<std::string> lines = this->read_lines("input/day03.txt");

		const int sz = lines.size();

		size_t squares = 0;
		int i, j, y, l;
		for( i = 0; i < sz; ++i ) {
			const std::string &line = lines[i];
			for( j = 0; j < sz; ++j ) {
				if( line[j] == '.' ) {
					continue;
				}

				const int limit = sz - std::max(i, j);
				for( y = 1; y < limit; ++y ) {
					for( l = j - y; l < j + y; ++l ) {
						if( l < 0 ) {
							continue;
						}

						if( l > (int)sz ) {
							break;
						}

						if( lines[i + y][l] == '#' ) {
							const int x = l - j;

							const int x0 = i + y - x, y0 = l + y;
							const int x1 = i - x, y1 = j + y;
							if( x0 < 0 || x0 >= sz || x1 < 0 || x1 >= sz || y0 < 0 || y0 >= sz || y1 < 0 || y1 >= sz ) {
								continue;
							}

							if( lines[x0][y0] == '#' && lines[x1][y1] == '#' ) {
								++squares;
							}
						}
					}
				}
			}
		}

		return std::to_string(squares);
	}
};
