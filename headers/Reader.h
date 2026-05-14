//
// Created by User on 14.05.2026.
//

#ifndef FACTORYSIMULATION_READER_H
#define FACTORYSIMULATION_READER_H
#include <vector>
#include <string>
#include <fstream>
#include <sstream>
struct DTO {
    size_t M, N;
    std::vector<std::vector<int>> matrix;
    std::vector<std::vector<int>> details;
    DTO(size_t M_, size_t N_) : M(M_), N(N_) {
        matrix.assign(M - 1, std::vector<int>(N, 0));
        details.resize(N);
    }
};
class Reader {
    std::string wrong_line;
    bool success=false;

    std::vector<long long> line_to_numbers(const std::string& line);

public:
    Reader()=default;
    std::string get_wrong_line() {
        return wrong_line;
    }
    DTO read(const std::string& filename);
};
#endif //FACTORYSIMULATION_READER_H