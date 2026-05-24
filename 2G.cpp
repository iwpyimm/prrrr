#include <iostream>
#include <fstream>
#include <string>
#include <vector>
#include <unordered_map>
#include <unordered_set>

void process_file(const std::string& filename, std::unordered_map<std::string, int>& global_counts)
{
    std::ifstream file(filename);
    if (!file.is_open()) {
        std::cerr << "Ошибка: не удалось открыть файл " << filename << std::endl;
        return;
    }

    std::unordered_set<std::string> unique_file_lines;
    std::string line;

    while (std::getline(file, line)) {
        unique_file_lines.insert(line);
    }

    for (const auto& unique_line : unique_file_lines) {
        global_counts[unique_line]++;
    }
}

int main(int argc, char* argv[])
{
    if (argc < 2) {
        std::cout << "Использование: " << argv[0] << " <файл1> <файл2> [файл3 ...]" << std::endl;
        return 0;
    }

    std::unordered_map<std::string, int> global_counts;

    for (int i = 1; i < argc; ++i) {
        process_file(argv[i], global_counts);
    }

    std::cout << "Строки, встречающиеся как минимум в двух файлах:\n";
    std::cout << "------------------------------------------------\n";

    bool found = false;
    for (const auto& [line, count] : global_counts) {
        if (count >= 2) {
            std::cout << line << std::endl;
            found = true;
        }
    }

    if (!found) {
        std::cout << "[Таких строк не обнаружено]" << std::endl;
    }

    return 0;
}