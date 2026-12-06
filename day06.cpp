#include "day06.hpp"

#include <unordered_set>
#include <utility>
#include <vector>

#include "input.hpp"
#include "solve.hpp"

namespace
{

    using light_t = std::uint16_t;

    std::size_t isqrt(std::size_t square)
    {
        std::size_t min {};
        std::size_t max = square;
        while (min < max)
        {
            const std::size_t mid = (max + min) / 2;
            if (mid * mid == square)
            {
                return mid;
            }
            if (mid * mid < square)
            {
                min = mid + 1;
            } else
            {
                assert(mid * mid > square);
                max = mid - 1;
            }
        }
        throw std::runtime_error("unable to find isqrt");
    }

    class  Instruction
    {
        light_t m_id {};
        std::vector<light_t> m_wires {};

    public:

        [[maybe_unused]] [[nodiscard]] const light_t& id() const &
        {
            return m_id;
        }

        [[maybe_unused]] [[nodiscard]] const std::vector<light_t>& wires() const &
        {
            return m_wires;
        }

        explicit Instruction(const std::string_view& line)
        {
            m_wires.reserve(4);
            light_t current_integer {};
            for (const char& c: line)
            {
                if (c == '-')
                {
                    m_id = current_integer;
                    current_integer = 0;
                } else if (c == ',')
                {
                    m_wires.push_back(current_integer);
                    current_integer = 0;
                } else
                {
                    assert(c >= '0' && c <= '9');
                    current_integer *= 10;
                    current_integer += static_cast<light_t>(c - '0');
                }
            }
            m_wires.push_back(current_integer);

        }

        [[maybe_unused]] friend std::ostream& operator<<(std::ostream& os, const Instruction& instruction)
        {

            os << instruction.m_id << " -> ";
            bool first = true;
            for (const auto& wire: instruction.m_wires)
            {
                if (!first)
                {
                    os << ", ";
                }
                os << wire;
                first = false;
            }

            return os;

        }
    };

    std::vector<Instruction> parse_instructions(Input::PuzzleInput& input)
    {
        std::vector<Instruction> instructions {};
        for (auto line = input.next_line(); line.has_value(); line = input.next_line())
        {
            instructions.emplace_back(line.value());
        }
        return instructions;
    }

    std::unordered_set<light_t> find_id_unordered_set(const std::vector<Instruction>& instructions)
    {
        std::unordered_set<light_t> id_set {};
        for (const Instruction& instruction: instructions)
        {
            id_set.insert(instruction.id());
            for (const light_t& wire: instruction.wires())
            {
                id_set.insert(wire);
            }
        }
        return id_set;
    }

    std::size_t count_instructed_wires(const std::vector<Instruction>& instructions, [[maybe_unused]] const size_t square_size)
    {
        std::size_t count {};
        for (const Instruction& instruction: instructions)
        {
            count += instruction.wires().size();
        }
        assert((square_size - 1) * square_size * 2 == count);
        return count;
    }

    std::pair<light_t, light_t> find_id_range(const std::unordered_set<light_t>& id_unordered_set)
    {
        int minimum = -1;
        int maximum = -1;
        for (const light_t& id: id_unordered_set)
        {
            if (minimum == -1 || static_cast<int>(id) < minimum)
            {
                minimum = static_cast<int>(id);
            }
            if (maximum == -1 || static_cast<int>(id) > maximum)
            {
                maximum = static_cast<int>(id);
            }
        }
        return {minimum, maximum};
    }

    struct Neighbours
    {

        std::array<light_t, 4> neighbours {};
        std::size_t num_neighbours {};

        [[nodiscard]] bool is_corner() const
        {
            return num_neighbours == 2;
        }

        [[nodiscard]] bool is_edge() const
        {
            return num_neighbours == 3;
        }

        [[nodiscard]] bool is_middle() const
        {
            return num_neighbours == 4;
        }

    };

    std::vector<bool> generate_light_exists_bool(const std::unordered_set<light_t>& id_unordered_set, const light_t& id_max)
    {
        std::vector<bool> light_exists {};
        light_exists.resize(id_max + 1);
        for (const auto id: id_unordered_set)
        {
            light_exists[id] = true;
        }
        return light_exists;
    }

    std::vector<Neighbours> generate_light_neighbours(const std::vector<Instruction>& instructions, const light_t& id_max)
    {
        std::vector<Neighbours> light_neighbours {};
        light_neighbours.resize(id_max + 1);
        for (const Instruction& instruction: instructions)
        {
            const light_t& id = instruction.id();
            for (const light_t& neighbour: instruction.wires())
            {
                light_neighbours[id].neighbours[light_neighbours[id].num_neighbours++] = neighbour;
                light_neighbours[neighbour].neighbours[light_neighbours[neighbour].num_neighbours++] = id;
                assert(light_neighbours[id].num_neighbours <= 4);
                assert(light_neighbours[neighbour].num_neighbours <= 4);
            }
        }
        return light_neighbours;
    }

    std::array<std::size_t, 3> count_num_by_shapes(const std::vector<bool>& light_exists, const std::vector<Neighbours>& light_neighbours, const light_t& id_min, const light_t& id_max, [[maybe_unused]] const std::size_t square_size)
    {
        std::size_t num_corner {};
        std::size_t num_edge {};
        std::size_t num_middle {};
        for (auto i = id_min; i <= id_max; i++)
        {
            if (light_exists[i])
            {
                assert(light_neighbours[i].num_neighbours >= 2 && light_neighbours[i].num_neighbours <= 4);
                if (light_neighbours[i].is_corner())
                {
                    num_corner++;
                }
                else if (light_neighbours[i].is_edge())
                {
                    num_edge++;
                }
                else if (light_neighbours[i].is_middle())
                {
                    num_middle++;
                }
            }
        }
        assert (num_corner == 4);
        assert (num_edge == (square_size - 2) * 4);
        assert (num_middle == (square_size - 2) * (square_size - 2));
        assert (num_corner + num_edge + num_middle == square_size * square_size);
        return {num_corner, num_edge, num_middle};
    }

    light_t find_first_corner(
        const std::vector<bool>& light_exists,
        const std::vector<Neighbours>& light_neighbours,
        const light_t& id_min,
        const light_t& id_max)
    {
        for (auto i = id_min; i <= id_max; i++)
        {
            if (light_exists[i])
            {
                if (light_neighbours[i].is_corner())
                {
                    return i;
                }
            }
        }
        throw std::runtime_error("did not find any corners");
    }

    class Grid
    {

        std::vector<light_t> m_lights {};
        std::size_t m_square_size;
        std::vector<bool> m_light_has_been_placed {};
        light_t m_id_min;
        light_t m_id_max;

        [[maybe_unused]] [[nodiscard]] bool has_no_other_neighbour_has_been_placed(
            const Neighbours& neighbours,
            const light_t unplaced_neighbour) const
        {
            for (size_t i {}; i < neighbours.num_neighbours; i++)
            {
                const auto current_neighbour = neighbours.neighbours[i];
                if (current_neighbour != unplaced_neighbour)
                {
                    if (!m_light_has_been_placed[current_neighbour])
                    {
                        return false;
                    }
                }
            }
            return true;
        }

    public:

        explicit Grid(
            const std::size_t square_size,
            const light_t id_min,
            const light_t id_max)
        {
            m_square_size = square_size;
            m_id_min = id_min;
            m_id_max = id_max;
            m_lights.resize(m_square_size * m_square_size);
            m_light_has_been_placed.resize(m_id_max + 1);
        }

        [[nodiscard]] [[maybe_unused]] light_t get(
            const std::size_t y,
            const std::size_t x) const
        {
            assert(y < m_square_size && x < m_square_size);
            const auto index = y * m_square_size + x;
            return m_lights[index];
        }

        void insert(
            const std::size_t y,
            const std::size_t x,
            const light_t light)
        {
            assert(light != 0);
            assert(y < m_square_size && x < m_square_size);
            const auto index = y * m_square_size + x;
            if (const auto existing_light = m_lights[index];
                existing_light != 0 && existing_light != light)
            {
                std::stringstream err {};
                err << "cannot overwrite light at (" << y << ", " << x <<  "), current value = " << existing_light << ", new value = " << light;
                throw std::runtime_error(err.str());
            }
            m_lights[index] = light;
            m_light_has_been_placed[light] = true;
        }

        void insert_all_neighbours(
            const std::size_t y,
            const std::size_t x,
            const std::vector<Neighbours>& all_neighbour_sets)
        {
            assert(y < m_square_size && x < m_square_size);
            const auto index = y * m_square_size + x;
            const auto light = m_lights[index];
            assert(light != 0);
            assert(m_light_has_been_placed[light]);
            if (y == 0 && x == 0) // top-left corner
            {
                insert(0, 0, light);
                assert(all_neighbour_sets[light].is_corner());
                insert(0, 1, all_neighbour_sets[light].neighbours[0]);
                insert(1, 0, all_neighbour_sets[light].neighbours[1]);
            }
            else if (y == 0 && x < m_square_size - 1) // top edge
            {
                for (std::size_t n_index {}; n_index < all_neighbour_sets[light].num_neighbours; n_index++) {
                    const auto n = all_neighbour_sets[light].neighbours[n_index];
                    assert(n != 0);
                    const auto neighbour_set_of_current_neighbour = all_neighbour_sets[n];
                    if (neighbour_set_of_current_neighbour.is_middle())
                    {
                        insert(1, x, n);
                    }
                    if (!m_light_has_been_placed[n] && !neighbour_set_of_current_neighbour.is_middle())
                    {
                        insert(0, x + 1, n);
                    }
                }
            }
            else if (y == 0 && x == m_square_size - 1) // top-right corner
            {
                const light_t second_corner = get(0, m_square_size - 1);
                const light_t below_second_corner = only_unplaced_neighbour(second_corner, all_neighbour_sets);
                insert(1, m_square_size - 1, below_second_corner);
            }
            else if (y > 0 && x == m_square_size - 1 && y < m_square_size - 1) // right edge
            {
                for (std::size_t n_index {}; n_index < all_neighbour_sets[light].num_neighbours; n_index++) {
                    const auto n = all_neighbour_sets[light].neighbours[n_index];
                    assert(n != 0);
                    const auto neighbour_set_of_current_neighbour = all_neighbour_sets[n];
                    if (neighbour_set_of_current_neighbour.is_middle())
                    {
                        insert(y, x - 1, n);
                    }
                    if (!m_light_has_been_placed[n] && !neighbour_set_of_current_neighbour.is_middle())
                    {
                        insert(y + 1, x, n);
                    }
                }
            }
            else if (y == m_square_size - 1 && x == m_square_size - 1) // bottom-right corner
            {
                const light_t third_corner = get(m_square_size - 1, m_square_size - 1);
                const light_t left_of_third_corner = only_unplaced_neighbour(third_corner, all_neighbour_sets);
                insert(m_square_size - 1, m_square_size - 2, left_of_third_corner);
            }
            else if (y == m_square_size - 1 && x > 0 && x < m_square_size - 1) // bottom edge
            {
                for (std::size_t n_index {}; n_index < all_neighbour_sets[light].num_neighbours; n_index++) {
                    const auto n = all_neighbour_sets[light].neighbours[n_index];
                    assert(n != 0);
                    const auto neighbour_set_of_current_neighbour = all_neighbour_sets[n];
                    if (neighbour_set_of_current_neighbour.is_middle())
                    {
                        insert(y - 1, x, n);
                    }
                    if (!m_light_has_been_placed[n] && !neighbour_set_of_current_neighbour.is_middle())
                    {
                        insert(y, x - 1, n);
                    }
                }
            }
            else if (y == m_square_size - 1 && x == 0) // bottom-left corner
            {
                const light_t fourth_corner = get(y, x);
                const light_t above_forth_corner = only_unplaced_neighbour(fourth_corner, all_neighbour_sets);
                insert(y - 1, x, above_forth_corner);
            }
            else if (y > 0 && y < m_square_size - 1 && x == 0) // left edge
            {
                for (std::size_t n_index {}; n_index < all_neighbour_sets[light].num_neighbours; n_index++) {
                    const auto n = all_neighbour_sets[light].neighbours[n_index];
                    assert(n != 0);
                    const auto neighbour_set_of_current_neighbour = all_neighbour_sets[n];
                    if (neighbour_set_of_current_neighbour.is_middle())
                    {
                        insert(y, x + 1, n);
                    }
                    if (!m_light_has_been_placed[n] && !neighbour_set_of_current_neighbour.is_middle())
                    {
                        insert(y - 1, x, n);
                    }
                }
            }
            else // center piece !!!assuming build from top
            {
                assert(get(y - 1, x) != 0); // build from top going right
                assert(get(y, x - 1) != 0); // build from top going right
                assert(get(y, x + 1) != 0); // build from top going right
                assert(get(y + 1, x) == 0); // build from top going right
                const light_t below = only_unplaced_neighbour(light, all_neighbour_sets);
                insert(y + 1, x, below);
            }
        }

        [[maybe_unused]] friend std::ostream& operator<<(std::ostream& os, const Grid& grid)
        {
            for (std::size_t y {}; y < grid.m_square_size; y++)
            {
                if (y)
                {
                    os << "\n";
                }
                for (std::size_t x {}; x < grid.m_square_size; x++)
                {
                    if (x)
                    {
                        os << " ";
                    }
                    const light_t light = grid.get(y, x);
                    if (light)
                    {
                        if (light < 10) os << " ";
                        if (light < 100) os << " ";
                        if (light < 1000) os << " ";
                        os << light;
                    } else
                    {
                        os << "   .";
                    }
                }
            }
            return os;
        }

        [[maybe_unused]] [[nodiscard]] bool DEBUG_wire_exists(const light_t light, const light_t neighbour, const std::vector<Neighbours>& all_neighbour_sets)
        {
            assert(light != 0);
            assert(neighbour != 0);
            for (const auto n: all_neighbour_sets[light].neighbours)
            {
                if (neighbour == n)
                {
                    return true;
                }
            }
            return false;
        }

        [[maybe_unused]] [[nodiscard]] bool DEBUG_are_connected_ore_one_not_placed(const light_t light1, const light_t light2, const std::vector<Neighbours>& all_neighbour_sets) {
            if (light1 == 0 || light2 == 0)
            {
                return true;
            }
            return DEBUG_wire_exists(light1, light2, all_neighbour_sets) && DEBUG_wire_exists(light2, light1, all_neighbour_sets);
        }

        [[maybe_unused]] void DEBUG_valid_grid(const std::vector<Neighbours>& all_neighbour_sets)
        {
            std::size_t checks {};
            std::cout << "validating grid horizontal wires . . ." << std::endl;
            for (std::size_t y {}; y < m_square_size; y++)
            {
                for (std::size_t x1 {}; x1 < m_square_size - 1; x1++)
                {
                    const auto x2 = x1 + 1;
                    const light_t light1 = get(y, x1);
                    const light_t light2 = get(y, x2);
                    if (!DEBUG_are_connected_ore_one_not_placed(light1, light2, all_neighbour_sets))
                    {
                        throw std::runtime_error("error");
                    }
                    if (light1 != 0 && light2 != 0)
                    {
                        checks++;
                    }
                }
            }
            for (std::size_t y1 {}; y1 < m_square_size - 1; y1++)
            {
                for (std::size_t x {}; x < m_square_size; x++)
                {
                    const auto y2 = y1 + 1;
                    const light_t light1 = get(y1, x);
                    const light_t light2 = get(y2, x);
                    if (!DEBUG_are_connected_ore_one_not_placed(light1, light2, all_neighbour_sets))
                    {
                        throw std::runtime_error("error");
                    }
                    if (light1 != 0 && light2 != 0)
                    {
                        checks++;
                    }
                }
            }
            std::cout << "    valid after " << checks << " wired checked!" << std::endl;
        }

        [[nodiscard]] light_t only_unplaced_neighbour(const light_t light, const std::vector<Neighbours>& all_neighbour_sets) const
        {
            const Neighbours& current_light_neighbour_set = all_neighbour_sets[light];
            for (size_t neighbour_index {}; neighbour_index < current_light_neighbour_set.num_neighbours; neighbour_index++)
            {
                const auto& current_neighbour = current_light_neighbour_set.neighbours[neighbour_index];
                if (!m_light_has_been_placed[current_neighbour])
                {
                    assert(has_no_other_neighbour_has_been_placed(current_light_neighbour_set, current_neighbour));
                    return current_neighbour;
                }
            }
            throw std::runtime_error("unable to find unplaced neighbour");
        }

        void construct_frame(const std::vector<Neighbours>& light_neighbours,
                             const std::vector<bool>& light_exists)
        {

            // top-left corner
            const auto first_corner = find_first_corner(light_exists, light_neighbours, m_id_min, m_id_max);
            insert(0, 0, first_corner);
            insert_all_neighbours(0, 0, light_neighbours);

            // top row
            for (std::size_t x {1}; x < m_square_size - 1; x++)
            {
                insert_all_neighbours(0, x, light_neighbours);
            }

            // top-right corner
            insert_all_neighbours(0, m_square_size - 1, light_neighbours);

            // right column
            for (std::size_t y {1}; y < m_square_size - 1; y++)
            {
                insert_all_neighbours(y, m_square_size - 1, light_neighbours);
            }

            // bottom-right corner
            insert_all_neighbours(m_square_size - 1, m_square_size - 1, light_neighbours);

            // bottom row
            for (std::size_t x {m_square_size - 2}; x >= 1; x--)
            {
                insert_all_neighbours(m_square_size - 1, x, light_neighbours);
            }

            // bottom-left corner
            insert_all_neighbours(m_square_size - 1, 0, light_neighbours);

            // left column
            for (std::size_t y {m_square_size - 2}; y >= 2; y--)
            {
                insert_all_neighbours(y, 0, light_neighbours);
            }

        }

        void fill_inside(const std::vector<Neighbours>& light_neighbours)
        {
            for (std::size_t y {1}; y <= m_square_size - 4; y++)
            {
                for (std::size_t x {2}; x <= m_square_size - 3; x++)
                {
                    insert_all_neighbours(y, x, light_neighbours);
                }
            }
        }

        [[nodiscard]] std::pair<int, int> locate(int light) const
        {
            for (std::size_t y {0}; y < m_square_size; y++)
            {
                for (std::size_t x {0}; x < m_square_size; x++)
                {
                    if (get(y, x) == light)
                    {
                        return {y, x};
                    }
                }
            }
            throw std::runtime_error("unable to locate light");
        }

    };

    void transpose(std::pair<int, int>& location)
    {
        std::swap(location.first, location.second);
    }

    void transpose(std::pair<int, int>& location1,
                   std::pair<int, int>& location2,
                   std::pair<int, int>& location3,
                   std::pair<int, int>& location2026)
    {
        transpose(location1);
        transpose(location2);
        transpose(location3);
        transpose(location2026);
    }

    void mirror(std::pair<int, int>& location, const std::size_t square_size)
    {
        location.second = static_cast<int>(square_size) - location.second - 1;
    }

    void mirror(std::pair<int, int>& location1,
                std::pair<int, int>& location2,
                std::pair<int, int>& location3,
                std::pair<int, int>& location2026,
                const std::size_t square_size)
    {
        mirror(location1, square_size);
        mirror(location2, square_size);
        mirror(location3, square_size);
        mirror(location2026, square_size);
    }

    void flip(std::pair<int, int>& location, const std::size_t square_size)
    {
        location.first = static_cast<int>(square_size) - location.first - 1;
    }

    void flip(std::pair<int, int>& location1,
              std::pair<int, int>& location2,
              std::pair<int, int>& location3,
              std::pair<int, int>& location2026,
              const std::size_t square_size)
    {
        flip(location1, square_size);
        flip(location2, square_size);
        flip(location3, square_size);
        flip(location2026, square_size);
    }

    std::optional<std::pair<int, int>> correct_orrientation(
        std::pair<int, int> location1,
        std::pair<int, int> location2,
        std::pair<int, int> location3,
        std::pair<int, int> location2026)
    {
        int dy = 30 - location1.first;
        int dx = 47 - location1.second;
        location2.first += dy;
        location2.second += dx;
        location3.first += dy;
        location3.second += dx;
        location2026.first += dy;
        location2026.second += dx;
        if (location2 == std::pair{59, 29} && location3 == std::pair{35, 56})
        {
            return location2026;
        }
        return std::nullopt;
    }

    std::pair<int, int> all_orrientations(
        std::pair<int, int>& location1,
        std::pair<int, int>& location2,
        std::pair<int, int>& location3,
        std::pair<int, int>& location2026,
        const std::size_t square_size)
    {

        if (const auto result = correct_orrientation(location1, location2, location3, location2026); result.has_value())
        {
            return result.value();
        }

        transpose(location1, location2, location3, location2026);
        if (const auto result = correct_orrientation(location1, location2, location3, location2026); result.has_value())
        {
            return result.value();
        }
        transpose(location1, location2, location3, location2026);

        mirror(location1, location2, location3, location2026, square_size);
        if (const auto result = correct_orrientation(location1, location2, location3, location2026); result.has_value())
        {
            return result.value();
        }
        mirror(location1, location2, location3, location2026, square_size);

        flip(location1, location2, location3, location2026, square_size);
        if (const auto result = correct_orrientation(location1, location2, location3, location2026); result.has_value())
        {
            return result.value();
        }
        flip(location1, location2, location3, location2026, square_size);

        transpose(location1, location2, location3, location2026);
        flip(location1, location2, location3, location2026, square_size);
        if (const auto result = correct_orrientation(location1, location2, location3, location2026); result.has_value())
        {
            return result.value();
        }
        flip(location1, location2, location3, location2026, square_size);
        transpose(location1, location2, location3, location2026);

        mirror(location1, location2, location3, location2026, square_size);
        flip(location1, location2, location3, location2026, square_size);
        if (const auto result = correct_orrientation(location1, location2, location3, location2026); result.has_value())
        {
            return result.value();
        }
        flip(location1, location2, location3, location2026, square_size);
        mirror(location1, location2, location3, location2026, square_size);

        transpose(location1, location2, location3, location2026);
        mirror(location1, location2, location3, location2026, square_size);
        if (const auto result = correct_orrientation(location1, location2, location3, location2026); result.has_value())
        {
            return result.value();
        }
        mirror(location1, location2, location3, location2026, square_size);
        transpose(location1, location2, location3, location2026);

        transpose(location1, location2, location3, location2026);
        mirror(location1, location2, location3, location2026, square_size);
        flip(location1, location2, location3, location2026, square_size);
        if (const auto result = correct_orrientation(location1, location2, location3, location2026); result.has_value())
        {
            return result.value();
        }
        flip(location1, location2, location3, location2026, square_size);
        mirror(location1, location2, location3, location2026, square_size);
        transpose(location1, location2, location3, location2026);

        throw std::runtime_error("unable to find correct orrientation");

    }

}

namespace Day06
{

    std::pair<int, std::pair<int, int>> solve(Input::PuzzleInput& input)
    {

        const auto instructions = parse_instructions(input);
        const auto id_unordered_set = find_id_unordered_set(instructions);
        const auto num_ids = id_unordered_set.size();
        const auto square_size = isqrt(num_ids);
        const auto [id_min, id_max] = find_id_range(id_unordered_set);
        [[maybe_unused]] const auto wire_count = count_instructed_wires(instructions, square_size);
        const auto light_exists = generate_light_exists_bool(id_unordered_set, id_max);
        const auto light_neighbours = generate_light_neighbours(instructions, id_max);
        [[maybe_unused]] const auto [num_corner, num_edge, num_middle]
        = count_num_by_shapes(light_exists, light_neighbours, id_min, id_max, square_size);

        auto grid = Grid(square_size, id_min, id_max);
        grid.construct_frame(light_neighbours, light_exists);
        grid.fill_inside(light_neighbours);

        const size_t middle_index = square_size / 2;
        const auto part1 = grid.get(middle_index, middle_index);

        auto location1 = grid.locate(1);
        auto location2 = grid.locate(2);
        auto location3 = grid.locate(3);
        auto location2026 = grid.locate(2026);

        const auto part2 = all_orrientations(location1, location2, location3, location2026, square_size);

        return {part1, {part2.second, part2.first}};

    }

}
