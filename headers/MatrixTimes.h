//
// Created by User on 14.05.2026.
//

#ifndef FACTORYSIMULATION_MATRIXTIMES_H
#define FACTORYSIMULATION_MATRIXTIMES_H
#include <vector>
class MatrixTimes {
    std::vector<std::vector<int> > matrix;
    MatrixTimes()=default;
public:
    static MatrixTimes& getInstance() {
        static MatrixTimes theInstance;
        return theInstance;
    }

    MatrixTimes(const MatrixTimes&) = delete;
    MatrixTimes& operator=(const MatrixTimes&) = delete;
    void init(int M, int N) {
        matrix.assign(M - 1, std::vector<int>(N, 0));
    }
    void set_time(size_t type, size_t machine, size_t time) {
        matrix[type][machine] = static_cast<int>(time);
    }
    long long get_time(size_t type, size_t machine){
        return matrix[type][machine];
    }
    [[nodiscard]] size_t get_M()const {
        return matrix.size() + 1;
    }
};
#endif //FACTORYSIMULATION_MATRIXTIMES_H