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
using namespace Cube333;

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
unsigned corner_index(const CubieCube& cc);
unsigned edge_index(const CubieCube& cc);
unsigned index(const CubieCube& cc);
}; // namespace two_gen