#include "../extern/EpiCube/lib/option.hpp"
#include "../extern/EpiCube/lib/utils.hpp"
#include "../src/block.hpp"
#include <cstring>


int main (int argc, const char* argv[]){

    auto scramble = make_sequence(argv[argc - 1]);
    const bool niss = find_option("-N", argc, argv);
    const unsigned slackness = get_option("-O", argc, argv, 0);
    const unsigned max_depth = get_option("-M", argc, argv, 30);

    if (strcmp(argv[1], "block_l3c") == 0) {

        auto solver = solvers::make_block_l3c_solver(niss, slackness, max_depth);
        auto solutions = solver.solve<false>(make_root(Cube333::CubieCube(scramble)));
        solver.show(solutions);

    } else if (strcmp(argv[1], "l3c") == 0) {

        auto solver = solvers::make_l3c_solver(niss, slackness, max_depth);
        auto solutions = solver.solve(make_root(Cube333::CubieCube(scramble)));
        solutions.sort_by_depth();
        solutions.show();

    } else if (strcmp(argv[1], "222") == 0) {

        auto solver = solvers::make_222_block_solver(niss, slackness, max_depth);
        auto solutions = solver.solve(make_root(Cube333::CubieCube(scramble)));
        solutions.sort_by_depth();
        solutions.show();

    } else if (strcmp(argv[1], "223") == 0) {

        auto solver = solvers::make_223_block_solver(niss, slackness, max_depth);
        auto solutions = solver.solve(make_root(Cube333::CubieCube(scramble)));
        solutions.sort_by_depth();
        solutions.show();

    } else { print("Invalid or no argument"); }

    return 0;
}