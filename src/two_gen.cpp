#include "two_gen.hpp"

namespace two_gen {

void show(const Pair& pair) {
    std::cout << "{";
    for (const unsigned c : pair) {
        std::cout << (Corner)c << ",";
    }
    std::cout << "\b}";
}

void show(const Pairing& pairing) {
    for (const Pair& p : pairing) {
        show(p);
    }
    std::cout << std::endl;
}

Pair get_pair(const CubieCube& cc, const Pair& p) {
    Pair ret;
    for (const unsigned& c : p) {
        assert(cc.cp[c] != NONE_C);
        assert(cc.cp[c] != DLF);
        assert(cc.cp[c] != DLB);
        ret.insert(cc.cp[c]);
    }
    return ret;
}

Pairing get_pairing(const CubieCube& cc, const Pairing& pairing) {
    Pairing ret;
    for (const Pair pair : pairing) {
        ret.insert(get_pair(cc, pair));
    }
    return ret;
}

const std::array<Pairing, 5> pairings{
    Pairing{{ULB, URB}, {ULF, DRB}, {URF, DRF}},  // V
    Pairing{{ULB, DRB}, {ULF, DRF}, {URF, URB}},  // W
    Pairing{{ULF, ULB}, {URF, DRB}, {URB, DRF}},  // X
    Pairing{{ULF, URB}, {URF, ULB}, {DRF, DRB}},  // Y
    Pairing{{ULF, URF}, {ULB, DRF}, {URB, DRB}}   // Z
};

unsigned pairing_to_index(const std::set<Pair>& pairing) {

    for (unsigned i = 0; i < pairings.size(); ++i) {
        if (pairings[i] == pairing) {
            return i;
        }
    }
    assert(false);  // pairing not found, cube not two gen
    return 0;
}

unsigned pairing_index(const CubieCube& cc) {
    Permutation<5> perm;
    for (unsigned i = 0; i < 5; ++i) {
        perm[i] = pairing_to_index(get_pairing(cc, pairings[i]));
    }
    return perm.index();
}
bool is_two_gen(const CubieCube& cc) {
    // CHECKME : this doesn't test things properly
    return (cc.cp[DLF] == DLF && cc.co[DLF] == 0) &&  // DLF solved
           (cc.cp[DLB] == DLB && cc.co[DLB] == 0) &&  // DLB solved
           (cc.ep[DF] == DF && cc.eo[DF] == 0) &&     // DF solved
           (cc.ep[DL] == DL && cc.eo[DL] == 0) &&     // DL solved
           (cc.ep[DB] == DB && cc.eo[DB] == 0) &&     // DB solved
           (cc.ep[LF] == LF && cc.eo[LF] == 0) &&     // LF solved
           (cc.ep[LB] == LB && cc.eo[LB] == 0) &&     // LB solved
           (cc.eo.index() == 0);                    // EO solved
}

unsigned TwoGenFinish::corner_index(const CubieCube& cc) const {
    Orientation<6, 3> co;

    // assert(is_two_gen(cc));

    for (unsigned k = 0; k < 6; ++k) {
        co[k] = cc.co[corners[k]];
    }

    unsigned cco = co.index(true);
    unsigned ccp = pairing_index(cc);

    return cco * N_CP + ccp;
}

unsigned TwoGenFinish::edge_index(const CubieCube& cc) const {
    static Permutation<7> ep;

    // assert(is_two_gen(cc));

    for (unsigned k = 0; k < 7; ++k) {
        ep[k] = cc.ep[edges[k]];
    };

    return ep.index();
}

void TwoGenFinish::edges_from_index(const unsigned &c, CubieCube& cc) const {
    static Permutation<7> ep;

    ep.set_from_index(c);

    for (unsigned k = 0; k < 7; ++k) {
        cc.ep[edges[k]] = ep[k];
    };
}

unsigned TwoGenFinish::index(const CubieCube& cc) {
    return (corner_index(cc) * 5040 + edge_index(cc)) / 2;
}

void TwoGenFinish::make_corner_index_table() {
    std::deque<CubieCube> queue;
    queue.push_back(CubieCube());
    corner_index_table.fill(40320);
    while (!queue.empty()) {
        CubieCube cc = queue.back();
        queue.pop_back();
        unsigned index = pairing_index(cc);
        if (corner_index_table[index] == 40320) {
            unsigned global = cc.cp.index();
            corner_index_table[index] = global;

            for (const Move m : {R, U}) {
                CubieCube next = cc;
                next.apply(m);
                queue.push_back(next);
            }
        }
    }
};

TwoGenFinish::TwoGenFinish() {
    label = "2-gen finish";
    make_corner_index_table();
    
    if (!corner_ptable.load(corner_pt_path)){
        print("Generating 2-gen finish corner table");
        corner_ptable.reset();
        BFS_traversal<CubieCube, Move>(
            [this](const Node<CubieCube, Move>::sptr node){corner_ptable[corner_index(node->state)] = node->depth;},
            [this](const Node<CubieCube, Move>::sptr node){return corner_ptable.is_assigned(corner_index(node->state));},
            {U, U2, U3, R, R2, R3}
        );
        corner_ptable.write(corner_pt_path);
        assert(corner_ptable.is_filled());
    }
    if (!edge_ptable.load(edge_pt_path)) {
        print("Generating 2-gen finish edge table");
        edge_ptable.template generate<CubieCube, true>(
            [this](const CubieCube& cc){return edge_index(cc);},
            [this](const unsigned &c, CubieCube& cc){edges_from_index(c, cc);},
            moves, 4, 7 // full DFS generation
        );
        edge_ptable.write(edge_pt_path);
    }
}

unsigned TwoGenFinish::estimate(const CubieCube& cc) const {
    return std::max(corner_ptable[corner_index(cc)], edge_ptable[edge_index(cc)]);
};

bool TwoGenFinish::is_solved(const CubieCube& cc) const {
    return estimate(cc) == 0;
};

Solutions<CubieCube, Move> TwoGenFinish::solve(const Solutions<CubieCube, Move>& roots) const {
    for (auto root : roots) {assert(is_two_gen(root->state));}
    return IDAstar<false, CubieCube, Move>(roots,
        [&](const CubieCube &cc) -> unsigned {return estimate(cc);},
        [&](const CubieCube &cc) -> bool {return is_solved(cc);},
        {U, U2, U3, R, R2, R3}, max_depth, slackness);
};

TwoGenReduction::TwoGenReduction(const solvers::B223 &block_solver, const TwoGenFinish &finisher) : b223_solver{block_solver}, two_gen_solver{finisher} {
    // Reduce the number of corner permutations by using an equivalence index
    // every two permutations with the same equivalence index have the same
    // reduction sequences to two gen.

    std::array<CubieCube, 120> two_gen_permutations;
    for (unsigned k = 0; k < 120; ++k) {
        unsigned p_index = two_gen_solver.corner_index_table[k];
        two_gen_permutations[k] = CubieCube();
        two_gen_permutations[k].cp.set_from_index(p_index);
        // permutation_from_index(p_index, two_gen_permutations[k].cp);
    }
    // unsigned check_counter = 0;
    corner_equivalence_table.fill(N_EQ_CLASSES);
    unsigned class_index = 0;

    BFS_traversal<CubieCube, Move>(
        [&](const CCNode node){
            for (const CubieCube& perm : two_gen_permutations) {
                CubieCube eq = perm;
                eq = eq * node->state;
                corner_equivalence_table[eq.cp.index()] =
                    class_index;
            } ++class_index;},
        [&](const CCNode node){return corner_equivalence_table[index(node->state)] == N_EQ_CLASSES;},
        HTM::moves);


    // std::deque<CubieCube> queue{CubieCube()};
    // while (queue.size() > 0) {
    //     CubieCube cc = queue.back();
    //     queue.pop_back();

    //     unsigned index = permutation_index(cc.cp);
    //     if (corner_equivalence_table[index] == N_EQ_CLASSES) {
    //         assert(class_index < N_EQ_CLASSES);

    //         for (const CubieCube& perm : two_gen_permutations) {
    //             CubieCube eq = perm;
    //             eq.apply(cc);
    //             corner_equivalence_table[permutation_index(eq.cp)] =
    //                 class_index;
    //         }
    //         for (auto move : HTM::moves) {
    //             CubieCube next = cc;
    //             next.apply(move);
    //             queue.push_front(next);
    //         }
    //         ++class_index;
    //     }
    // }
}

bool TwoGenReduction::is_solved(const CubieCube& cube) const {
    return b223_solver.is_solved(cube) && cube.eo.index() == 0 && corner_equivalence_table[cube.cp.index()] == 0;
}

unsigned TwoGenReduction::index(const CubieCube& cube) const {
    unsigned ci = corner_equivalence_table[cube.cp.index()];  // two gen corner
                                                          // equivalence class
    unsigned ei = cube.eo.index();                            // eo state index
    // unsigned cl = cube[0].cel;  // layout coordinate of the 3 edges from DL 123
    return ci * ESIZE + ei;
}

// unsigned max_estimate(const MultiBlockCube<NB>& cube) {
//     unsigned h223 =
//         std::max(b223::get_estimate(cube[0]), b223::get_estimate(cube[1]));
//     unsigned hphase2 = ptable[phase_2_index(cube)];
//     return std::max(h223, hphase2);
// }

unsigned TwoGenReduction::estimate(const CubieCube& cube) const {
    return std::max(b223_solver.estimate(cube), ptable.estimate(index(cube)));
};

// void load_tables() {
//     make_corner_equivalence_table();
//     if (ptable.load("two_gen_reduction")) {
//         return;
//     } else {
//         std::cout << "generating..." << std::endl;
//         ptable.generate_BFS<true>(
//             local_cc_initialize(CubieCube(), 1),
//             [](const Move& move, MultiBlockCube<NB>& cube) {
//                 local_apply(move, 1, cube);
//             },
//             phase_2_index);  // generate the pruning table
//         ptable.write("two_gen_reduction");
//     }
// }

// Node<Cube>::sptr initialize(const Algorithm& alg) {
//     CubieCube cc;
//     cc.apply(alg);
//     return cc_initialize(cc);
// }

// auto solve(const Node<Cube>::sptr root, const unsigned& max_depth,
//            const unsigned& slackness) {
//     auto solutions =
//         IDAstar<false>(root, apply, estimate, is_solved, max_depth, slackness);
//     return solutions;
// }

// auto multi_root_solve(const std::deque<Node<Cube>::sptr> roots, const unsigned& max_depth,
//            const unsigned& slackness) {
//     auto solutions =
//         IDAstar<false>(roots, apply, estimate, is_solved, max_depth, slackness);
//     return solutions;
// }

// }  // namespace two_gen_reduction

// auto finish =
//     make_stepper([](const CubieCube &cc){
//         return make_root<CubieCube>(cc, false);
//     }, two_gen::solve, STEPFINAL{}, NONISS);
// auto reduction = make_stepper(two_gen_reduction::cc_initialize,
//                               two_gen_reduction::solve, finish);
}  // namespace two_gen
