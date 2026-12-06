#include "../src/two_gen.hpp"

void pairing_test() {
    assert(two_gen::pairing_index(CubieCube()) == 0);

    CubieCube cube;
    cube.apply(make_sequence("R' U R' U' R' U' R' U R U R2"));
    for (const two_gen::Pairing& key : two_gen::pairings) {
        two_gen::Pairing value = two_gen::get_pairing(cube, key);
        assert(value == key);
    }
}

void two_gen_index_test() {
    two_gen::TwoGenFinish solver;

    CubieCube cube;
    for (unsigned k = 0; k < 105; ++k) {
        cube.apply(make_sequence("R U"));
    }

    assert(solver.index(cube) == 0);

    for (unsigned k : solver.corner_index_table) {
        assert(k < 40320);
    }
    std::set<unsigned> check_duplicates{solver.corner_index_table.begin(),
                                        solver.corner_index_table.end()};
    assert(check_duplicates.size() == 120);
}

void two_gen_finish_test() {
    two_gen::TwoGenFinish solver;
    CubieCube cc(make_sequence("R U R U R U R U R U R U R U R U"));
    assert(two_gen::is_two_gen(cc));
    auto root = make_root(cc);

    auto solutions = solver.solve({root});
    assert(solutions.size() == 2);
    assert(solutions[0]->depth == 15);
}

// void two_gen_reduction_index_test() {
//     namespace b223 = block_solver_223;
//     two_gen_reduction::load_tables();
//     auto root = two_gen_reduction::cc_initialize(CubieCube());
//     auto cube = root->state;

//     assert(two_gen_reduction::is_solved(cube));
//     for (auto move : {R, U, R3, U2, R}) {
//         two_gen_reduction::apply(move, cube);
//     }
//     assert(two_gen_reduction::is_solved(cube));
//     assert(two_gen_reduction::estimate(cube) == 0);

//     for (auto move : {F, B3, R2, F3, B}) {
//         two_gen_reduction::apply(move, cube);
//     }
//     assert(two_gen_reduction::is_solved(cube));
//     assert(two_gen_reduction::estimate(cube) == 0);

//     two_gen_reduction::apply(F, cube);
//     assert(two_gen_reduction::max_estimate(cube[1]) == 1);
//     two_gen_reduction::apply(B, cube);
//     assert(two_gen_reduction::max_estimate(cube[1]) == 2);
// }

// void two_gen_reduction_solve_test() {
//     auto root = two_gen_reduction::initialize("R U R U R' U2 R' B D R U");

//     auto solutions = two_gen_reduction::solve(root, 20, 0);
//     assert(solutions.size() == 1);
//     assert(solutions[0]->depth == 4);
// }

// void two_gen_solve_test() {
//     Algorithm scramble(
//         "R' U' F U' R' D L' U2 B' R2 U2 D' B2 R2 U' R2 U L2 B2 L F' R' U' F");
//     auto root = std::make_shared<StepNode>(scramble);
//     auto solutions = reduction({root}, 25, 1000, 0);
//     for (auto&& node : solutions) {
//         std::cout << "----------------" << std::endl;
//         node->get_skeleton({"2-gen Reduction", "Finish"}).show();
//     }
// }

int main() {
    pairing_test();
    two_gen_index_test();
    two_gen_finish_test();
    // two_gen_reduction_index_test();
    // two_gen_reduction_solve_test();
    // two_gen_solve_test();
    return 0;
}