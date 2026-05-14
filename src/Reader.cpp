#include "Reader.h"
std::vector<long long> Reader::line_to_numbers(const std::string& line) {
    std::istringstream input(line);
    std::string word;
    std::vector<long long> numbers;
    while (input >> word) {
        try {
            size_t pos;
            long long number = stoll(word, &pos);
            if (pos != word.size())throw std::invalid_argument("Wrong input");
            numbers.push_back(number);
        }
        catch (std::exception& e) {
            wrong_line = line;
            throw ;
        }
    }
    return numbers;
}

DTO Reader::read(const std::string& filename) {
        try {
            std::ifstream file(filename);
            if (!file.is_open()) {
                throw std::runtime_error("Can't open file " + filename);
            }
            std::string line;
            if (!std::getline(file, line))throw std::runtime_error("Empty file " + filename);
            auto numbers = line_to_numbers(line);
            if (numbers.size() != 2 || (numbers[0] < 1 || numbers[0] > 100) || (numbers[1] < 1 || numbers[1] > 100)) {
                wrong_line = line;
                throw std::invalid_argument("Wrong input");
            }
            auto M = static_cast<size_t>(numbers[0]);auto N = static_cast<size_t>(numbers[1]);
            DTO dto{M, N};
            //СЧитываем матрицу
            for (int i = 0; i < M - 1; i++) {
                if (!std::getline(file, line)) throw std::invalid_argument("Size matrix not equal (M-1)xN ");
                auto vec = line_to_numbers(line);
                if (vec.size() != N){wrong_line = line; throw std::invalid_argument("Wrong input");}
                for (size_t j = 0; j < N; j++) {
                    if (vec[j] < 0 || vec[j] > 10000){wrong_line = line; throw std::invalid_argument("Wrong input");}
                    dto.matrix[i][j] = static_cast<int>(vec[j]);
                }
            }
            //Очереди деталей в станках
            long long check_sum = 0;
            for (size_t i = 0; i < N; i++) {
                if (!std::getline(file, line)) throw std::invalid_argument("not all details definded");
                auto vec = line_to_numbers(line);
                if (vec.empty()) {wrong_line = line; throw std::invalid_argument("Wrong input, empty details");}
                long long& count = vec[0];
                if (count < 0 || vec.size() != count + 1){wrong_line = line; throw std::invalid_argument("Wrong input");}
                check_sum += count;
                if (check_sum > 100000) {
                    wrong_line = line;
                    throw std::invalid_argument("Wrong input, too mane details");
                }
                for (size_t j = 1; j < vec.size(); j++) {
                    auto& type = vec[j];
                    if (type > M - 2 || type < 0) {
                        wrong_line = line;
                        throw std::invalid_argument("Wrong input");
                    }
                    dto.details[i].emplace_back(static_cast<int>(type));
                }
            }
            success = true;
            return dto;
        }
        catch (std::exception& e) {
            success = false;
            throw;
        }
    }