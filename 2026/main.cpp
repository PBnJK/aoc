/* AOC 2026 */

#include <cstddef>
#include <cstdlib>
#include <iostream>
#include <vector>

#include "day01.hpp"
#include "solver.hpp"

static const std::vector<ISolver *> solvers = {
	new Day01(),
};

int main(int argc, char *argv[]) {
	(void)argc;
	(void)argv;

	size_t i;
	for( i = 0; i < solvers.size(); ++i ) {
		const ISolver *solver = solvers[i];
		std::cout << "DAY " << (i + 1) << std::endl;
		std::cout << "  P1: " << solver->solve_p1(false) << std::endl;
		std::cout << "  P2: " << solver->solve_p2(false) << std::endl;
	}

	return EXIT_SUCCESS;
}
