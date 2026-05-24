#include <iostream>
#include <string>
#include <string_view>
#include <algorithm> 
#include <iomanip> 
#include <cctype>
#include <cassert>

// Вспомогательные предикаты для проверки символов
bool is_even_digit(char ch) noexcept {
    return std::isdigit(static_cast<unsigned char>(ch)) && ((ch - '0') % 2 == 0);
}

bool is_odd_digit(char ch) noexcept {
    return std::isdigit(static_cast<unsigned char>(ch)) && ((ch - '0') % 2 != 0);
}

// Функция поиска самой длинной однородной цифровой подстроки
std::string_view find_longest_digit_substring(std::string_view text) noexcept
{
    std::string_view max_sub;

    auto it = text.begin();
    while (it != text.end())
    {
        it = std::find_if(it, text.end(), [](char ch)
            {
                return is_even_digit(ch) || is_odd_digit(ch);
            });

        if (it == text.end()) break;
        auto end_it = it;

        if (is_even_digit(*it))
        {
            end_it = std::find_if_not(it, text.end(), is_even_digit);
        }
        else
        {
            end_it = std::find_if_not(it, text.end(), is_odd_digit);
        }

        std::string_view current_sub(&*it, std::distance(it, end_it));
        if (current_sub.length() > max_sub.length())
        {
            max_sub = current_sub;
        }

        it = end_it;
    }

    return max_sub;
}

    void run_tests()
    {
        struct TestCase {
            std::string_view input;
            std::string_view expected;
        };

        TestCase tests[] = {
            {"abc246x1357yz", "1357"},
            {"text_code_86420", "86420"},
            {"Hello World!", ""},        
            {"2468_abc_1357", "2468"}, 
            {"12345", "1"}              
        };

        std::cout << std::left << std::setw(20) << "Входная строка"
            << std::setw(15) << "Ожидалось"
            << "Результат" << std::endl;
        std::cout << std::string(50, '-') << std::endl;

        for (auto const& test : tests) {
            std::string_view result = find_longest_digit_substring(test.input);

            // Красивый вывод с помощью std::quoted из <iomanip>
            std::cout << std::left << std::setw(20) << test.input
                << std::setw(15) << std::quoted(test.expected)
                << std::quoted(result) << std::endl;

            assert(result == test.expected);
        }

        std::cout << "\nВсе автоматические тесты успешно пройдены!" << std::endl;
    }

    int main()
    {
        run_tests();
        return 0;
    }