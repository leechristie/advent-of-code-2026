#pragma once

#include <utility>
#include "input.hpp"

namespace Input
{
    class PuzzleInput;
}

namespace Day01
{
    std::pair<int, int> solve(Input::PuzzleInput& input);
    [[maybe_unused]] float benchmark(Input::PuzzleInput& input, int times, int samples);

}
