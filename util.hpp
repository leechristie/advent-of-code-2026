#pragma once

#include <array>
#include <cstddef>
#include <filesystem>
#include <sstream>
#include <string>

namespace Util
{

    // magic to replace with benchmarking framework later
    template <typename T>
    void do_not_optimize(T& value) {
        if constexpr (std::is_trivially_copyable_v<T> && sizeof(T) <= sizeof(void*)) {
            asm volatile("" : "+r,m"(value) : : "memory");
        } else {
            asm volatile("" : : "r,m"(&value) : "memory");
        }
    }
    template <typename T>
    void do_not_optimize(const T& value) {
        if constexpr (std::is_trivially_copyable_v<T> && sizeof(T) <= sizeof(void*)) {
            asm volatile("" : : "r,m"(value) : "memory");
        } else {
            asm volatile("" : : "r,m"(&value) : "memory");
        }
    }

    template <typename T, std::size_t N, bool MINIMUM = false>
    class HiScore
    {

        std::size_t m_length {};
        std::array<T, N> m_keys {};
        std::array<int, N> m_values {};

    public:

        void add(T key, int value)
        {
            std::size_t i {};
            while (i < m_length)
            {
                if (MINIMUM)
                {
                    if (value < m_values[i])
                    {
                        std::swap(key, m_keys[i]);
                        std::swap(value, m_values[i]);
                    }
                }
                else
                {
                    if (value > m_values[i])
                    {
                        std::swap(key, m_keys[i]);
                        std::swap(value, m_values[i]);
                    }
                }
                i++;
            }
            if (i < N)
            {
                m_keys[i] = key;
                m_values[i] = value;
                m_length++;
            }
        }

        [[nodiscard]] int key_product()
        {
            int product {1};
            for (std::size_t i {}; i < m_length; i++)
            {
                product *= m_keys[i];
            }
            return product;
        }

    };

}
