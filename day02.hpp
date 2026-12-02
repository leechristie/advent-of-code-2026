#pragma once

#include <utility>

#include "input.hpp"

namespace Day02
{

    std::pair<int, int> solve(const Input::PuzzleInput& input);

    [[maybe_unused]] float benchmark(Input::PuzzleInput& input, int times, int samples);

}
