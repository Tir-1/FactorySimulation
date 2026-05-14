//
// Created by User on 14.05.2026.
//

#ifndef FACTORYSIMULATION_PRESENTER_H
#define FACTORYSIMULATION_PRESENTER_H
#include <queue>
#include <string>
#include <iostream>
class Presenter {
    std::ostream& os;
    std::queue<std::string> finish_message{};
    std::queue<std::string> start_message{};
    std::queue<std::string> wait_message{};
    std::queue<std::string> ready_message{};
public:
    explicit Presenter(std::ostream& os) : os(os) {}
    void write_start(long long current_time, size_t id, size_t operation, size_t machine) {
        start_message.push("start " + std::to_string(current_time) + " " + std::to_string(id) + " " + std::to_string(operation) + " " + std::to_string(machine));
    }
    void write_finish(long long current_time,size_t id, size_t operation, size_t machine) {
        finish_message.push("finish " + std::to_string(current_time) + " " + std::to_string(id) + " " + std::to_string(operation) + " " + std::to_string(machine));
    }
    void write_wait(long long current_time,size_t id, size_t operation, size_t machine, size_t queue_size) {
        wait_message.push("wait " + std::to_string(current_time) + " " + std::to_string(id) + " " + std::to_string(operation) + " " + std::to_string(machine) + " " + std::to_string(queue_size));
    }
    void write_ready(long long current_time,size_t id, size_t machine) {
        ready_message.push("ready " + std::to_string(current_time) + " " + std::to_string(id) + " " + std::to_string(machine));
    }
    void flush_messages() {
        while (!finish_message.empty()) {
            os << finish_message.front() << '\n'; finish_message.pop();
        }
        while (!start_message.empty()) {
            os << start_message.front() << '\n'; start_message.pop();
        }
        while (!wait_message.empty()) {
            os << wait_message.front() << '\n'; wait_message.pop();
        }
        while (!ready_message.empty()) {
            os << ready_message.front() << '\n'; ready_message.pop();
        }
    }
    void write_end(size_t time) {
        os << "stop " << std::to_string(time) << "\n";
    }
};
#endif //FACTORYSIMULATION_PRESENTER_H