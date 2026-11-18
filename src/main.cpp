#include "../extern/EpiCube/lib/option.hpp"
#include "../extern/EpiCube/lib/utils.hpp"
#include "../src/block.hpp"
#include <cstring>


int main (int argc, const char* argv[]){

    auto scramble = make_sequence(argv[argc - 1]);
    unsigned max_depth = get_option("-M", argc, argv, 30);
    unsigned slackness = get_option("-O", argc, argv, 0);

    if (strcmp(argv[1], "l3c") == 0) {

        auto roots = solvers::make_222_roots(Cube333::CubieCube(scramble));
        show(solvers::three_step_l3c_solver.solve(roots, max_depth, slackness));

    } else {
        print("Invalid or no argument");
    };
    return 0;
}