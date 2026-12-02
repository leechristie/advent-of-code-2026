#pragma once

#include <utility>

#include "util.hpp"

namespace Day02
{

    std::pair<int, int> solve(Util::PuzzleInput& input);

    [[maybe_unused]] float benchmark(Util::PuzzleInput& input, int times, int samples);

}
