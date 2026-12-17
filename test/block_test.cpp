#include "../src/block.hpp"

using namespace cube333;

void test_partial() {
    CubieCube cc;
    Block<0, 4> cross({}, {DF, DL, DB, DR});
    Block<1, 3> b222 ({DLB}, {DL, DB, LB});
    Block<4, 0> top_corners ({ULF, URF, URB, ULB}, {});

    auto check_index = [](const auto& b) -> void {
        CubieCube cc;
        for (unsigned c = 0; c < b.CARD; ++c) {
            b.from_index(c, cc);
            assert(b.index(cc) == c);
        }
    };

    check_index(cross);
    check_index(b222);
    check_index(top_corners);
}

void test_block_solves() {
    auto cc = CubieCube("R F L B");
    auto root = cube333::make_root(cc);

    Block<0, 4> cross({}, {DF, DL, DB, DR}, "cross");
    BlockSolver cross_solver{cross};

    assert(cross_solver.estimate(cc) == 4);
    cc.apply(B3);
    assert(cross_solver.estimate(cc) == 3);
    cc.apply(L3);
    assert(cross_solver.estimate(cc) == 2);
    cc.apply(F3);
    assert(cross_solver.estimate(cc) == 1);
    cc.apply(R3);
    assert(cross_solver.estimate(cc) == 0);

    auto solutions = cross_solver.solve({root});
    assert(solutions.back()->depth == 4);

    Block<2, 3> block1({DLB, DLF}, {DL, LF, LB}, "LD_123");
    Block<2, 3> block2({DLB, DLF}, {DL, DF, DB}, "DL_123");

    BlockSolver b223_solver{block1, block2};
    solutions = b223_solver.solve(cube333::make_root(CubieCube::random_state()));
}

void test_premoves() {
    auto pre = cube333::make_premove(CubieCube(), false, 0);
    assert(pre.size() == 1);
    pre = cube333::make_premove(CubieCube(), true, 0);
    assert(pre.size() == 2);
    pre = cube333::make_premove(CubieCube(), false, 2);
    assert(pre.size() == 262);

    Block<0, 4> cross({}, {DF, DL, DB, DR}, "cross");
    BlockSolver cross_solver{cross};
    cross_solver.set_parameters("Cross", false, 6, 0);

    auto cc = CubieCube("R' U' F L' B' L' F' D' F' R' L' U B R2 B D2 R2 B2 R2 B L2 D2 L2 F2 R' U' F");
    auto roots = cube333::make_premove(cc, 1, true);
    auto solutions = cross_solver.solve(roots);
}

void test_multistep(){
    Block<0, 4> cross({}, {DF, DL, DB, DR}, "cross");
    BlockSolver cross_solver{cross};
    cross_solver.set_parameters("Cross", true, 6, 1);
    Block<1, 1> first_pair({DLB}, {LB}, "first pair");
    BlockSolver xcross_solver(cross, first_pair);
    xcross_solver.set_parameters("first pair", true, 9, 0);

    auto root = cube333::make_root(CubieCube("R' U' F B2 L2 B2 L' R2 B2 R' U2 R' F R B D' L R F' U2 F2 D2 U' R' U' F"));
    auto inspection = make_multistep_solver(cross_solver, xcross_solver);
    auto solutions = inspection.solve(root);
    inspection.show(solutions);
    assert(solutions.size() == 1);
    assert(solutions[0]->depth == 9);
}

int main(){
    test_partial();
    test_block_solves();
    test_premoves();
    test_multistep();
	return 0;
}