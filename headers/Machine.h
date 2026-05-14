
#ifndef FACTORYSIMULATION_FACTORY_H
#define FACTORYSIMULATION_FACTORY_H
#include <deque>
struct Detail {
    size_t id;
    int type;
    long long time;
    Detail(size_t id, int type, long long time) : id(id), type(type), time(time) {}
};
class Machine {
    int id;
    std::deque<Detail> wait;
    long long wait_time=0;
    Detail current{0, -1, 0};
    bool empty_flag=true;
    long long time_end=0;
public:
    explicit Machine(int id): id(id){}
    void add_to_wait(const Detail& detail) {
        wait.push_back(detail);
        wait_time += detail.time;
    }
    Detail pop_current() {
        empty_flag = true;
        return current;
    }
    long long do_next(long long start_time) {
        if (!wait.empty()) {
            current = wait.front();
            wait.pop_front();
            time_end = start_time + current.time;
            wait_time -= current.time;
            empty_flag = false;
        }
        return time_end;
    }
    [[nodiscard]] bool empty() const {
        return empty_flag;
    }
    [[nodiscard]] size_t get_current_type() const {
        return current.type;
    }
    [[nodiscard]] size_t get_current_id() const {
        return current.id;
    }
    [[nodiscard]] long long get_wait_time() const {
        return wait_time;
    }
    [[nodiscard]] long long get_time_end() const {
        return time_end;
    }
    [[nodiscard]] size_t get_queue_size()const {
        return wait.size();
    }

};
#endif //FACTORYSIMULATION_FACTORY_H