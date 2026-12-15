#pragma once
#include <cassert>     // assert
#include <filesystem>  // locate table files
#include <fstream>     // write tables into files
#include <map>         // std::map
#include <queue>       // std::deque

#include "epic.hpp" // program name and table dir
#include "block.hpp" // 2x2x3 block solver
#include "../extern/EpiCube/333/cubie_cube.hpp"
#include "../extern/EpiCube/lib/pruning_table.hpp"
#include "../extern/EpiCube/lib/search.hpp"

namespace fs = std::filesystem;
using namespace cube333;

namespace two_gen {

using Pair = std::set<unsigned>;
using Pairing = std::set<Pair>;

extern const std::array<Pairing, 5> pairings;
void show(const Pair& pair);
void show(const Pairing& pairing);
Pair get_pair(const CubieCube& cc, const Pair& p);
Pairing get_pairing(const CubieCube& cc, const Pairing& pairing);
unsigned pairing_to_index(const std::set<Pair>& pairing);
unsigned pairing_index(const CubieCube& cc);
bool is_two_gen(const CubieCube& cc);

struct TwoGenFinish : BaseSolver {
    static constexpr std::array<Move, 6> moves{U, U2, U3, R, R2, R3};
    static constexpr std::array<unsigned, 7> edges{UF, UR, UB, UL, RF, RB, DR};
    static constexpr std::array<unsigned, 6> corners{ULF, URF, URB, ULB, DRF, DRB};

    static constexpr unsigned N_CP = factorial(5);
    static constexpr unsigned N_CO = ipow(3, 5);
    static constexpr unsigned N_EP = factorial(7);

    fs::path corner_pt_path = ptable_dir / "two_gen_corners";
    fs::path edge_pt_path =  ptable_dir / "two_gen_edges";
    std::array<unsigned, N_CP> corner_index_table;
    PruningTable<N_CP * N_CO> corner_ptable;
    PruningTable<N_EP> edge_ptable;

    TwoGenFinish();
    unsigned corner_index(const CubieCube& cc) const;
    unsigned edge_index(const CubieCube& cc) const ;
    void edges_from_index(const unsigned &c, CubieCube& cc) const ;
    unsigned index(const CubieCube& cc);
    void make_corner_index_table();
    unsigned estimate(const CubieCube& cc) const;
    bool is_solved(const CubieCube& cc) const;
    Solutions<CubieCube, Move> rotate(const Solutions<CubieCube, Move>& nodes) const;
    Solutions<CubieCube, Move> solve(const Solutions<CubieCube, Move> &roots) const;
};

struct TwoGenReduction : BaseSolver {
    static constexpr unsigned N_EQ_CLASSES = 336;   // 336 = 8! / 5!
    static constexpr unsigned ESIZE = ipow(2, 11);  // Number of possible eo states
    static constexpr unsigned TABLE_SIZE = N_EQ_CLASSES * ESIZE;
    std::string label = "two_gen_reduction";
    fs::path ptable_path = ptable_dir / label;

    TwoGenFinish two_gen_solver;
    solvers::B223 b223_solver;

    std::array<unsigned, Permutation<cube333::NC>::CARD> corner_equivalence_table;
    std::array<unsigned, N_EQ_CLASSES> cp_representants;
    PruningTable<TABLE_SIZE> ptable;

    TwoGenReduction(const solvers::B223 &, const TwoGenFinish &);
    unsigned index(const CubieCube& cc) const;
    void from_index(const unsigned &, CubieCube&) const; // couldn't make it work for ptable building
    bool is_solved(const CubieCube&) const;
    unsigned estimate(const CubieCube&) const;
    Solutions<CubieCube, Move> solve(const Solutions<CubieCube, Move> &) const;

};
}; // namespace two_gen

namespace solvers {
    using TwoGenSolver = MultiStep<CubieCube, Move, two_gen::TwoGenReduction, two_gen::TwoGenFinish>;

    TwoGenSolver make_two_gen_solver(const bool& niss, const unsigned& slackness, const unsigned& max_depth);
}