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

void two_gen_reduction_index_test() {
    solvers::B223 block_solver = solvers::make_223_block_solver(false, 20, 0);
    two_gen::TwoGenFinish solver;
    two_gen::TwoGenReduction redux{block_solver, solver};

    CubieCube cube;
    for (unsigned k = 0; k < redux.TABLE_SIZE; ++k) {
        redux.from_index(k, cube);
        assert(redux.index(cube) == k);
    }

    cube = CubieCube();
    assert(redux.corner_equivalence_table[cube.cp.index()] == 0);
    cube.apply("R U R' U R' U R U R' U2");
    assert(redux.corner_equivalence_table[cube.cp.index()] == 0);
    assert(redux.is_solved(cube));
    assert(redux.estimate(cube) == 0);

    cube.apply("F B' R2 F' B");
    assert(redux.is_solved(cube));
    assert(redux.estimate(cube) == 0);

    cube.apply(D);
    assert(redux.estimate(cube) == 1);
    cube.apply(B);
    assert(redux.estimate(cube) == 2);
}

void two_gen_reduction_solve_test() {
    solvers::B223 block_solver = solvers::make_223_block_solver(false, 20, 0);
    two_gen::TwoGenFinish solver;
    two_gen::TwoGenReduction redux{block_solver, solver};
    redux.set_parameters("two_gen_reduction", 0, 4, 0, false);

    auto root = make_root(CubieCube("R U R U R' U2 R' B D R U"));
    auto solutions = redux.solve({root});
    assert(solutions.size() == 1);
    assert(solutions[0]->depth == 4);
}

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
    two_gen_reduction_index_test();
    two_gen_reduction_solve_test();
    // two_gen_solve_test();
    return 0;
}