#pragma once

#include <string>
#include <vector>

#include "solver.hpp"

struct Day04 : public ISolver {
private:
	bool try_solve(const std::string &barcode, const size_t i) const {
		size_t j, k;
		for( j = 0; j < i; ++j ) {
			char base = barcode[j];
			for( k = i + j; k < barcode.size(); k += i ) {
				const char curr = barcode[k];
				if( curr == '?' ) {
					continue;
				}

				if( base == '?' ) {
					base = curr;
					continue;
				}

				if( base != curr ) {
					return false;
				}
			}
		}

		return true;
	}

public:
	std::string solve_p1(bool) const override {
		std::vector<std::string> barcodes = this->read_lines("input/day04.txt");

		size_t i, total = 0;
		for( const std::string &barcode : barcodes ) {
			for( i = 1; i < barcode.size(); ++i ) {
				if( this->try_solve(barcode, i) ) {
					break;
				}
			}

			total += i;
		}

		return std::to_string(total);
	}

	std::string solve_p2(bool) const override {
		std::ifstream fp("input/day04.txt");
		assert(fp.is_open());

		std::string barcode;
		std::string buffer;
		while( std::getline(fp, buffer) ) {
			barcode += buffer;
		}

		fp.close();

		size_t i;
		for( i = 1; i < barcode.size(); ++i ) {
			if( this->try_solve(barcode, i) ) {
				break;
			}
		}

		return std::to_string(i);
	}
};
