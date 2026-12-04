/* AOC 2026 */

#include <chrono>
#include <cstddef>
#include <cstdlib>
#include <iostream>
#include <vector>

#include "solver.hpp"

#include "day01.hpp"
#include "day02.hpp"
#include "day03.hpp"
#include "day04.hpp"

static const std::vector<ISolver *> solvers = {
	new Day01(),
	new Day02(),
	new Day03(),
	new Day04(),
};

int main(int argc, char *argv[]) {
	(void)argc;
	(void)argv;

	std::chrono::high_resolution_clock::time_point t0, td0, tp0, tf;

	t0 = std::chrono::high_resolution_clock::now();

	size_t i;
	for( i = 0; i < solvers.size(); ++i ) {
		const ISolver *solver = solvers[i];
		td0 = std::chrono::high_resolution_clock::now();
		std::cout << "DAY " << (i + 1) << std::endl;

		tp0 = std::chrono::high_resolution_clock::now();
		std::cout << "  STAR 1   " << solver->solve_p1(false) << std::flush;
		tf = std::chrono::high_resolution_clock::now();

		auto d = std::chrono::duration_cast<std::chrono::microseconds>(tf - tp0);
		std::cout << "   " << d.count() << "us" << std::endl;

		tp0 = std::chrono::high_resolution_clock::now();
		std::cout << "  STAR 2   " << solver->solve_p2(false) << std::flush;
		tf = std::chrono::high_resolution_clock::now();

		d = std::chrono::duration_cast<std::chrono::microseconds>(tf - tp0);
		std::cout << "   " << d.count() << "us" << std::endl;

		d = std::chrono::duration_cast<std::chrono::microseconds>(tf - td0);
		std::cout << "   TOTAL   " << d.count() << "us" << std::endl;
	}

	tf = std::chrono::high_resolution_clock::now();

	auto d = std::chrono::duration_cast<std::chrono::microseconds>(tf - t0);
	std::cout << std::endl << "ALL-in-ALL " << d.count() << "us" << std::endl;

	return EXIT_SUCCESS;
}
