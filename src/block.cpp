#include "block.hpp"

namespace solvers {

B222 make_222_block_solver(const bool& niss, const unsigned& slackness, const unsigned& max_depth) {
    static const Block<1, 3> b222({DLB}, {DL, DB, LB}, "222");
    static const std::vector<unsigned> b222_rotations {
        symmetry_index(0,0,0,0),
        symmetry_index(0,1,0,0),
        symmetry_index(0,2,0,0),
        symmetry_index(0,3,0,0),
        symmetry_index(0,0,1,0),
        symmetry_index(0,1,1,0),
        symmetry_index(0,2,1,0),
        symmetry_index(0,3,1,0),
    };
    B222 b222_solver{b222_rotations, b222};
    b222_solver.set_parameters("", niss, slackness, max_depth);

    return b222_solver;
}

// const Block<2, 4> f2lm1({DLF, DRB}, {LF, DF, DR, RB}, "222_to_f2l-1");
// const Block<0, 4> top_cross({}, {UF, UL, UR, UB}, "f2l-1_to_solved_edges");


// const std::vector<unsigned> b222_to_f2lm1_rotations = std::vector{
//     symmetry_index(0,0,0,0),
//     symmetry_index(1,0,0,0),
//     symmetry_index(2,0,0,0),
// };

// const F2LM1 f2lm1_solver{b222_to_f2lm1_rotations, b222, f2lm1};
// const EDGES edge_solver{b222, f2lm1, top_cross};
// const L3C l3c_solver{edge_solver};
// const MultiStep<CubieCube, Move, B222, F2LM1, L3C> three_step_l3c_solver = make_multistep_solver(b222_solver, f2lm1_solver, l3c_solver);

}; // namespace solvers

