//
// Created by User on 14.05.2026.
//

#ifndef FACTORYSIMULATION_STATESIMULATOR_H
#define FACTORYSIMULATION_STATESIMULATOR_H
#include <queue>
#include <vector>
#include <iostream>

#include "Machine.h"
#include "MatrixTimes.h"
#include "Presenter.h"
class StateSimulator {
    size_t M, N;
    long long current_time=0;
    std::vector<Machine> machines;
    std::vector<long long> time_points;
    long long next_time = -1;
    bool finish_flag;
    bool start = false;
    size_t details_in_work;
    MatrixTimes& matrix;
    std::vector<std::vector<int>> all_details;
    Presenter& presenter;


    void detail_ready(size_t id, size_t machine);
    void handle_current_state();
    void find_next_time();


public:
    StateSimulator(const size_t& M, const size_t& N, std::vector<std::vector<int>> all_details, Presenter& presenter): presenter(presenter), M(M), N(N), matrix(MatrixTimes::getInstance()), all_details(std::move(all_details)), finish_flag(false), details_in_work(0) {}
    void init();
    void next_step();

    [[nodiscard]] bool finished() const{
        return finish_flag;
    }
    [[nodiscard]] size_t get_current_time() const {
        return current_time;
    }

};
#endif //FACTORYSIMULATION_STATESIMULATOR_H