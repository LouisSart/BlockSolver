#pragma once
#include "../extern/EpiCube/lib/utils.hpp"

// global variables for the whole program.
// using inline means they have a single
// memory address across all compilation units

inline const fs::path program_name = "epic";
inline const fs::path data_dir = app_data_directory() / program_name;
inline const fs::path ptable_dir = data_dir / "ptables";