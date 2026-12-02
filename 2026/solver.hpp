#ifndef GUARD_AOC_2026_SOLVER_H_
#define GUARD_AOC_2026_SOLVER_H_

#include <cassert>
#include <fstream>
#include <string>
#include <vector>

#define ALL(X) (X).begin(), (X).end()
#define REV(X) (X).begin(), (X).end(), std::greater<>()

struct ISolver {
protected:
	std::vector<std::string> read_delim(const std::string &path, const char delim) const {
		std::ifstream fp(path);
		assert(fp.is_open());

		std::vector<std::string> lines;
		std::string buffer;
		while( std::getline(fp, buffer, delim) ) {
			lines.push_back(buffer);
		}

		return lines;
	}

	std::vector<std::string> read_lines(const std::string &path) const {
		std::ifstream fp(path);
		assert(fp.is_open());

		std::vector<std::string> lines;
		std::string buffer;
		while( std::getline(fp, buffer) ) {
			lines.push_back(buffer);
		}

		return lines;
	}

	std::vector<int> read_numbers(const std::string &path) const {
		std::ifstream fp(path);
		assert(fp.is_open());

		std::vector<int> numbers;
		std::string buffer;
		while( std::getline(fp, buffer) ) {
			const size_t number = std::stoi(buffer);
			numbers.push_back(number);
		}

		return numbers;
	}

public:
	virtual std::string solve_p1(bool) const = 0;
	virtual std::string solve_p2(bool) const = 0;
};

#endif // !GUARD_AOC_2026_SOLVER_H_
