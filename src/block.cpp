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
    b222_solver.set_parameters("2x2x2", niss, slackness, max_depth);

    return b222_solver;
}

BLOX make_block_l3c_solver(const bool& niss, const unsigned& slackness, const unsigned& max_depth){
    static const Block<1, 3> b222({DLB}, {DL, DB, LB}, "222");
    static const Block<2, 4> f2lm1({DLF, DRB}, {LF, DF, DR, RB}, "222_to_f2l-1");
    static const Block<0, 4> top_cross({}, {UF, UL, UR, UB}, "f2l-1_to_solved_edges");
    static const std::vector<unsigned> b222_to_f2lm1_rotations = std::vector{
        symmetry_index(0,0,0,0),
        symmetry_index(1,0,0,0),
        symmetry_index(2,0,0,0),
    };

    auto b222_solver = make_222_block_solver(niss, slackness, max_depth);
    F2LM1 f2lm1_solver{b222_to_f2lm1_rotations, b222, f2lm1};
    f2lm1_solver.set_parameters("F2L-1", niss, slackness, max_depth);
    EDGES edge_solver{b222, f2lm1, top_cross};
    edge_solver.set_parameters("", niss, slackness, max_depth);
    L3C l3c_solver{edge_solver};
    l3c_solver.set_parameters("L3C", false, 0, max_depth); // no niss or slackness on l3c solver
    BLOX three_step_l3c_solver = make_multistep_solver(b222_solver, f2lm1_solver, l3c_solver);

    return  three_step_l3c_solver;
}


}; // namespace solvers

