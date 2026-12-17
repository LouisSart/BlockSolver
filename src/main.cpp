#include "../extern/EpiCube/lib/option.hpp"
#include "../extern/EpiCube/lib/utils.hpp"
#include "../src/block.hpp"
#include "../src/two_gen.hpp"
#include <cstring>


int main (int argc, const char* argv[]){

    auto scramble = make_sequence(argv[argc - 1]);
    const bool niss = find_option("-N", argc, argv);
    const unsigned slackness = get_option("-O", argc, argv, 0);
    const unsigned max_depth = get_option("-M", argc, argv, 30);
    const unsigned premoves = get_option("-P", argc, argv, 0);

    if (strcmp(argv[1], "block_l3c") == 0) {

        auto solver = solvers::make_block_l3c_solver(false, max_depth, slackness);
        auto solutions = solver.solve<false>(make_premove(cube333::CubieCube(scramble), niss, premoves));
        solver.show(solutions);

    } else if (strcmp(argv[1], "l3c") == 0) {

        auto solver = solvers::make_l3c_solver(niss, max_depth, slackness);
        auto solutions = solver.solve(make_root(cube333::CubieCube(scramble))); // no niss no premoves for final step
        solutions.sort_by_depth();
        solutions.show();

    } else if (strcmp(argv[1], "two_gen_reduction") == 0) {

        solvers::B223 block_solver = solvers::make_223_block_solver(false, max_depth, slackness);
        two_gen::TwoGenFinish solver;
        two_gen::TwoGenReduction redux{block_solver, solver};
        redux.set_parameters("two_gen_reduction", false, max_depth, slackness, false);

        auto solutions = redux.solve(make_premove(cube333::CubieCube(scramble), niss, premoves));
        solutions.sort_by_depth();
        solutions.show();

    } else if (strcmp(argv[1], "two_gen") == 0) {

        auto solver = solvers::make_two_gen_solver(false, max_depth, slackness);

        auto solutions = solver.solve(make_premove(cube333::CubieCube(scramble), niss, premoves));
        solutions.sort_by_depth();
        solver.show(solutions);

    } else if (strcmp(argv[1], "222") == 0) {
        auto solver = solvers::make_222_block_solver(false, max_depth, slackness);
        auto solutions = solver.solve(make_premove(cube333::CubieCube(scramble), niss, premoves));
        solutions.sort_by_depth();
        solutions.show();

    } else if (strcmp(argv[1], "223") == 0) {

        auto solver = solvers::make_223_block_solver(niss, max_depth, slackness);
        auto solutions = solver.solve(make_premove(cube333::CubieCube(scramble), niss, premoves));
        solutions.sort_by_depth();
        solutions.show();

    } else { print("Invalid or no argument"); }

    return 0;
}