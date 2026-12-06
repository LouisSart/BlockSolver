#pragma once
#include <cassert>     // assert
#include <filesystem>  // locate table files
#include <fstream>     // write tables into files
#include <map>         // std::map
#include <queue>       // std::deque

#include "epic.hpp" // program name and table dir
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

struct TwoGenFinish{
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

    std::string label = "2-gen finish";
    bool niss = false;
    unsigned slackness = 0;
    unsigned max_depth = 30;

    TwoGenFinish();
    unsigned corner_index(const CubieCube& cc) const;
    unsigned edge_index(const CubieCube& cc) const ;
    void edges_from_index(const unsigned &c, CubieCube& cc) const ;
    unsigned index(const CubieCube& cc);
    void make_corner_index_table();
    void set_parameters(std::string l, bool n, unsigned s, unsigned m);
    unsigned estimate(const CubieCube& cc) const;
    bool is_solved(const CubieCube& cc) const;
    Solutions<CubieCube, Move> rotate(const Solutions<CubieCube, Move>& nodes) const;
    Solutions<CubieCube, Move> solve(
        const Solutions<CubieCube, Move> &roots, const unsigned max_depth = 30,const unsigned slackness = 0) const;
};
}; // namespace two_gen