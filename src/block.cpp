#include "block.hpp"

namespace solvers {

B222 make_222_block_solver(const bool& niss, const unsigned& max_depth, const unsigned& slackness) {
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
    b222_solver.set_parameters("2x2x2", niss, max_depth, slackness);

    return b222_solver;
}

B223 make_223_block_solver(const bool& niss, const unsigned& max_depth, const unsigned& slackness) {
    static const Block<2, 3> block1({DLB, DLF}, {DL, LF, LB}, "LD_123");
    static const Block<2, 3> block2({DLB, DLF}, {DL, DF, DB}, "DL_123");
    static const std::vector<unsigned> b223_rotations = std::vector{
        symmetry_index(0,0,0,0), symmetry_index(2,0,0,0), symmetry_index(0,0,1,0),
        symmetry_index(0,1,0,0), symmetry_index(2,1,0,0), symmetry_index(0,1,1,0),
        symmetry_index(0,2,0,0), symmetry_index(2,2,0,0), symmetry_index(0,2,1,0),
        symmetry_index(0,3,0,0), symmetry_index(2,3,0,0), symmetry_index(0,3,1,0)
    };

    BlockSolver b223_solver{b223_rotations, block1, block2};
    b223_solver.set_parameters("223", niss, max_depth, slackness);

    return b223_solver;
}

L3C make_l3c_solver(const bool& niss, const unsigned& max_depth, const unsigned& slackness) {
    static const Block<1, 3> b222({DLB}, {DL, DB, LB}, "222");
    static const Block<2, 4> f2lm1({DLF, DRB}, {LF, DF, DR, RB}, "222_to_f2l-1");
    static const Block<0, 4> top_cross({}, {UF, UL, UR, UB}, "f2l-1_to_solved_edges");
    static const std::vector<unsigned> f2lm1_rotations = std::vector{
        symmetry_index(0,0,0,0), symmetry_index(0,1,0,0), symmetry_index(0,2,0,0), symmetry_index(0,3,0,0),
        symmetry_index(1,0,0,0), symmetry_index(1,1,0,0), symmetry_index(1,2,0,0), symmetry_index(1,3,0,0),
        symmetry_index(2,0,0,0), symmetry_index(2,1,0,0), symmetry_index(2,2,0,0), symmetry_index(2,3,0,0),
        symmetry_index(0,0,1,0), symmetry_index(0,1,1,0), symmetry_index(0,2,1,0), symmetry_index(0,3,1,0),
        symmetry_index(1,0,1,0), symmetry_index(1,1,1,0), symmetry_index(1,2,1,0), symmetry_index(1,3,1,0),
        symmetry_index(2,0,1,0), symmetry_index(2,1,1,0), symmetry_index(2,2,1,0), symmetry_index(2,3,1,0),
    };

    EDGES edge_solver{f2lm1_rotations, b222, f2lm1, top_cross};
    edge_solver.set_parameters("", niss, max_depth, slackness);
    L3C l3c_solver{edge_solver};
    l3c_solver.set_parameters("L3C", niss, max_depth, slackness);

    return l3c_solver;
}

BLOX make_block_l3c_solver(const bool& niss, const unsigned& max_depth, const unsigned& slackness){
    static const Block<1, 3> b222({DLB}, {DL, DB, LB}, "222");
    static const Block<2, 4> f2lm1({DLF, DRB}, {LF, DF, DR, RB}, "222_to_f2l-1");
    static const Block<0, 4> top_cross({}, {UF, UL, UR, UB}, "f2l-1_to_solved_edges");
    static const std::vector<unsigned> b222_to_f2lm1_rotations = std::vector{
        symmetry_index(0,0,0,0),
        symmetry_index(1,0,0,0),
        symmetry_index(2,0,0,0),
    };

    auto b222_solver = make_222_block_solver(niss, max_depth, slackness);
    F2LM1 f2lm1_solver{b222_to_f2lm1_rotations, b222, f2lm1};
    f2lm1_solver.set_parameters("F2L-1", niss, max_depth, slackness);
    EDGES edge_solver{b222, f2lm1, top_cross};
    edge_solver.set_parameters("", false, max_depth, slackness); // no niss on l3c as last step
    L3C l3c_solver{edge_solver};
    l3c_solver.set_parameters("L3C", false, max_depth, 0); // no slackness on l3c as last step
    BLOX three_step_l3c_solver = make_multistep_solver(b222_solver, f2lm1_solver, l3c_solver);

    return  three_step_l3c_solver;
}

Solutions<CubieCube, Move> premove(const Solutions<CubieCube, Move>& roots, const unsigned& p) {
    Solutions<CubieCube, Move> ret = roots;
    Solutions<CubieCube, Move> current;
    CubieCube cube;

    assert(std::ranges::all_of(roots, [](const Node<CubieCube, Move>::sptr node){ return node->depth == 0;}));

    for (unsigned k = 0; k < p; ++k) {
        for (auto node : ret) {
            if (node->depth == k) {
                auto children = node->expand(HTM::moves);
                current.insert(current.end(), children.begin(), children.end());
            }
        }
        ret.insert(ret.end(), current.begin(), current.end());
        current.clear();
    }

    return ret;
}
}; // namespace solvers

