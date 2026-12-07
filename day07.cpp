#include "day07.hpp"

#include <fstream>
#include <unordered_map>
#include <utility>
#include <vector>

#include "input.hpp"
#include "solve.hpp"

namespace
{

    using index_t = std::uint16_t;
    using coordinate_t = std::int64_t;

    class Instructions
    {

    public:

        enum Instruction : std::int8_t
        {
            MISSING_LINE,
            KNOWN_LOCATION,
            RELATIVE_TO_ONE_REFERENCE_POINT,
            BETWEEN_TWO_REFERENCE_POINTS
        };

        class ItemData
        {

        public:

            Instruction m_instruction;
            coordinate_t m_y;
            coordinate_t m_x;
            index_t m_reference_point1;
            index_t m_reference_point2;

            [[nodiscard]] bool is_valid() const
            {
                return m_instruction != MISSING_LINE;
            }

            [[nodiscard]] std::pair<int, int> xy() const
            {
                if (m_instruction == KNOWN_LOCATION)
                {
                    return {m_x, m_y};
                }
                throw std::runtime_error("cannot return (x, y) for item without known location");
            }

            ItemData()
            {
                m_instruction = MISSING_LINE;
                m_y = 0; // not used
                m_x = 0; // not used
                m_reference_point1 = 0; // not used
                m_reference_point2 = 0; // not used
            }

            ItemData(const coordinate_t& y,
                     const coordinate_t& x) {
                m_instruction = KNOWN_LOCATION;
                m_y = y;
                m_x = x;
                m_reference_point1 = 0; // not used
                m_reference_point2 = 0; // not used
            }

            ItemData(const coordinate_t& dy,
                     const coordinate_t& dx,
                     const index_t reference_point) {
                m_instruction = RELATIVE_TO_ONE_REFERENCE_POINT;
                m_y = dy;
                m_x = dx;
                m_reference_point1 = reference_point;
                m_reference_point2 = 0; // not used
            }

            ItemData(const index_t reference_point1,
                     const index_t reference_point2) {
                m_instruction = BETWEEN_TWO_REFERENCE_POINTS;
                m_y = 0; // not used
                m_x = 0; // not used
                m_reference_point1 = reference_point1;
                m_reference_point2 = reference_point2;
            }

            [[maybe_unused]] friend std::ostream& operator<<(std::ostream& os, const ItemData& item_data)
            {
                if (item_data.m_instruction == MISSING_LINE)
                {
                    os << "ItemData()";
                } else if (item_data.m_instruction == KNOWN_LOCATION)
                {
                    os << "ItemData(y=" << item_data.m_y << ", x=" << item_data.m_x << ")";
                } else if (item_data.m_instruction == RELATIVE_TO_ONE_REFERENCE_POINT)
                {
                    os << "ItemData(dy=" << item_data.m_y << ", dx=" << item_data.m_x << ", reference_point=" << item_data.m_reference_point1 << ")";
                } else if (item_data.m_instruction == BETWEEN_TWO_REFERENCE_POINTS)
                {
                    os << "ItemData(m_reference_point1=" << item_data.m_reference_point1 << ", m_reference_point2=" << item_data.m_reference_point2 << ")";
                } else
                {
                    throw std::runtime_error("invalid ItemData in operator<<");
                }
                return os;
            }

        };

        std::unordered_map<index_t, std::string> m_item_names;
        std::unordered_map<std::string, index_t> m_id_lookup;
        std::vector<ItemData> m_item_data;
        index_t m_shovel_index;
        index_t m_x_index;

        void parse_line(const std::string_view& line)
        {

            auto iter = line.begin();
            while (*iter != ' ') { iter++; }
            const std::string label {std::string_view(line.begin(), iter)};

            assert(iter[0] == ' ');
            assert(iter[1] == 'i');
            assert(iter[2] == 's');
            assert(iter[3] == ' ');
            iter += 4;

            const auto try_emplace_label_result = m_id_lookup.try_emplace(label, static_cast<index_t>(m_id_lookup.size()));
            const index_t label_index = try_emplace_label_result.first->second;
            m_item_names[label_index] = label;
            if (label == "SHOVEL")
            {
                m_shovel_index = label_index;
            } else if (label == "X")
            {
                m_x_index = label_index;
            }

            if (m_item_data.size() <= label_index)
            {
                m_item_data.resize((label_index + 1) * 2);
            }
            assert(m_item_data.size() > label_index);

            if (*iter == 'a') // at
            {
                assert(iter[0] == 'a');
                assert(iter[1] == 't');
                assert(iter[2] == ' ');
                iter += 3;
                assert('0' <= *iter && *iter <= '9');
                coordinate_t x {};
                while (*iter != ',')
                {
                    x *= 10;
                    x += *iter - '0';
                    iter++;
                }
                assert(*iter == ',');
                iter++;
                assert('0' <= *iter && *iter <= '9');
                coordinate_t y {};
                while (iter != line.end())
                {
                    y *= 10;
                    y += *iter - '0';
                    iter++;
                }
                m_item_data[label_index] = ItemData(y, x);
                assert(iter == line.end());
            }
            else if (*iter == 'b') // between
            {
                assert(iter[0] == 'b');
                assert(iter[1] == 'e');
                assert(iter[2] == 't');
                assert(iter[3] == 'w');
                assert(iter[4] == 'e');
                assert(iter[5] == 'e');
                assert(iter[6] == 'n');
                assert(iter[7] == ' ');
                iter += 8;
                const auto iter_reference1 = iter;
                while (*iter != ' ') { iter++; }
                const auto reference1 = std::string {iter_reference1, iter};
                const auto try_emplace_reference1_result = m_id_lookup.try_emplace(reference1, static_cast<index_t>(m_id_lookup.size()));
                const index_t reference1_index = try_emplace_reference1_result.first->second;
                m_item_names[reference1_index] = reference1;
                assert(iter[0] == ' ');
                assert(iter[1] == 'a');
                assert(iter[2] == 'n');
                assert(iter[3] == 'd');
                assert(iter[4] == ' ');
                iter += 5;
                const auto reference2 = std::string {iter, line.end()};
                const auto try_emplace_reference2_result = m_id_lookup.try_emplace(reference2, static_cast<index_t>(m_id_lookup.size()));
                const index_t reference2_index = try_emplace_reference2_result.first->second;
                m_item_names[reference2_index] = reference2;
                m_item_data[label_index] = ItemData(reference1_index, reference2_index);
            }
            else // relative
            {
                coordinate_t dx_sign;
                if (*iter == '+') { dx_sign = 1; }
                else if (*iter == '-') { dx_sign = -1; }
                else
                {
                    throw std::runtime_error("invalid instruction!");
                }
                iter++;
                coordinate_t dx {};
                while (*iter != ',')
                {
                    dx *= 10;
                    dx += *iter - '0';
                    iter++;
                }
                dx *= dx_sign;
                assert(*iter == ',');
                iter++;coordinate_t dy_sign;
                if (*iter == '+') { dy_sign = 1; }
                else if (*iter == '-') { dy_sign = -1; }
                else
                {
                    throw std::runtime_error("invalid instruction!");
                }
                iter++;
                coordinate_t dy {};
                while (*iter != ' ')
                {
                    dy *= 10;
                    dy += *iter - '0';
                    iter++;
                }
                dy *= dy_sign;
                assert(iter[0] == ' ');
                assert(iter[1] == 'f');
                assert(iter[2] == 'r');
                assert(iter[3] == 'o');
                assert(iter[4] == 'm');
                assert(iter[5] == ' ');
                iter += 6;
                const auto reference = std::string {iter, line.end()};
                const auto try_emplace_reference_result = m_id_lookup.try_emplace(reference, static_cast<index_t>(m_id_lookup.size()));
                const index_t reference_index = try_emplace_reference_result.first->second;
                m_item_names[reference_index] = reference;
                m_item_data[label_index] = ItemData(dy, dx, reference_index);
            }
        }

        bool try_confirm_location_of(const index_t index_index, const int DEPTH)
        {
            for (int i = 0; i < DEPTH; i++) std::cout << "    ";
            std::cout << "try_confirm_location_of(" << index_index << ")" << std::endl;
            auto& data = m_item_data[index_index];
            if (data.m_instruction == KNOWN_LOCATION)
            {
                return true;
            }
            if (data.m_instruction == RELATIVE_TO_ONE_REFERENCE_POINT)
            {
                if (!try_confirm_location_of(data.m_reference_point1, DEPTH + 1))
                {
                    return false;
                }
                const auto& reference_point = m_item_data[data.m_reference_point1];
                const coordinate_t y = reference_point.m_y + data.m_y;
                const coordinate_t x = reference_point.m_x + data.m_x;
                data.m_y = y;
                data.m_x = x;
                data.m_instruction = KNOWN_LOCATION;
                return true;
            }
            if (data.m_instruction == BETWEEN_TWO_REFERENCE_POINTS)
            {
                if (!try_confirm_location_of(data.m_reference_point1, DEPTH + 1) || ! try_confirm_location_of(data.m_reference_point2, DEPTH + 1)) {
                    return false;
                }
                const auto& reference_point1 = m_item_data[data.m_reference_point1];
                const auto& reference_point2 = m_item_data[data.m_reference_point2];
                const coordinate_t y = (reference_point1.m_y + reference_point2.m_y) / 2;
                const coordinate_t x = (reference_point1.m_x + reference_point2.m_x) / 2;
                data.m_y = y;
                data.m_x = x;
                data.m_instruction = KNOWN_LOCATION;
                return true;
            }
            return false;
        }

        void confirm_location_of(const index_t index_index)
        {
            auto& data = m_item_data[index_index];
            if (data.m_instruction == KNOWN_LOCATION)
            {
                return;
            }
            if (data.m_instruction == RELATIVE_TO_ONE_REFERENCE_POINT)
            {
                confirm_location_of(data.m_reference_point1);
                const auto& reference_point = m_item_data[data.m_reference_point1];
                const coordinate_t y = reference_point.m_y + data.m_y;
                const coordinate_t x = reference_point.m_x + data.m_x;
                data.m_y = y;
                data.m_x = x;
                data.m_instruction = KNOWN_LOCATION;
                return;
            }
            if (data.m_instruction == BETWEEN_TWO_REFERENCE_POINTS)
            {
                confirm_location_of(data.m_reference_point1);
                confirm_location_of(data.m_reference_point2);
                const auto& reference_point1 = m_item_data[data.m_reference_point1];
                const auto& reference_point2 = m_item_data[data.m_reference_point2];
                const coordinate_t y = (reference_point1.m_y + reference_point2.m_y) / 2;
                const coordinate_t x = (reference_point1.m_x + reference_point2.m_x) / 2;
                data.m_y = y;
                data.m_x = x;
                data.m_instruction = KNOWN_LOCATION;
                return;
            }
            std::stringstream msg {};
            msg << "unable to locate item #" << index_index;
            throw std::runtime_error(msg.str());
        }

        std::pair<int, int> locate_shovel()
        {
            confirm_location_of(m_shovel_index);
            const auto& shovel_data = m_item_data[m_shovel_index];
            return shovel_data.xy();
        }

        explicit Instructions(Input::PuzzleInput& input)
        {
            m_shovel_index = std::numeric_limits<index_t>::max();
            m_x_index = std::numeric_limits<index_t>::max();
            for (auto line = input.next_line();
                 line.has_value();
                 line = input.next_line())
            {
                parse_line(line.value());
            }
            assert(m_shovel_index != std::numeric_limits<index_t>::max());
            assert(m_x_index != std::numeric_limits<index_t>::max());
        }

        [[maybe_unused]] friend std::ostream& operator<<(std::ostream& os, const Instructions& instructions)
        {
            os << "SHOVEL index: " << instructions.m_shovel_index << std::endl;
            os << "lookup:" << std::endl;
            for (const auto& [key, value]: instructions.m_id_lookup)
            {
                os << "  " << key << " -> " << value << std::endl;
            }
            const auto num_instructions = instructions.m_id_lookup.size();
            os << "instructions:" << std::endl;
            for (std::size_t i {}; i < num_instructions; i++)
            {
                if (const auto& data = instructions.m_item_data[i]; data.is_valid())
                {
                    std::cout << "  " << i << ": " << data << std::endl;
                } else
                {
                    std::cout << "  " << i << " is missing data" << std::endl;
                }
            }
            for (std::size_t i {num_instructions}; i < instructions.m_item_data.size(); i++)
            {
                std::cout << "  " << i << " is padding on the end of the vector" << std::endl;
            }
            return os;
        }

    };

}

namespace Day07
{

    std::pair<std::pair<int, int>, std::pair<int, int>> solve(Input::PuzzleInput& input)
    {

        Instructions instructions {input};

        const std::pair<int, int> part1 = instructions.locate_shovel();

        return {part1, {Solve::UNSOLVED, Solve::UNSOLVED}};

    }

}
