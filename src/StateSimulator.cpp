#include "StateSimulator.h"


void StateSimulator::detail_ready(size_t id, size_t machine) {
    presenter.write_ready(current_time ,id, machine);
    details_in_work--;
    if (details_in_work == 0)finish_flag=true;
}

void StateSimulator::find_next_time() {
    next_time = -1;
    for (const auto& machine : machines) {
        if (!machine.empty()) {
            long long end = machine.get_time_end();
            if (next_time == -1 || end < next_time) {
                next_time = end;
            }
        }
    }
}

void StateSimulator::handle_current_state() {
        bool changed = true;
        while (changed) {
            changed = false;
            for (size_t i = 0; i < machines.size(); i++) { //Проходимся по станкам и смотрим, где завершилась работа
                if (!machines[i].empty() && machines[i].get_time_end() == current_time) {
                    changed = true;
                    auto detail = machines[i].pop_current();
                   // ready_machines.push_back(i);
                    presenter.write_finish(current_time ,detail.id, detail.type, i);
                    int next_type = detail.type + 1;
                    if (next_type == M - 1) { // Деталь стала финальной
                       detail_ready(detail.id, i);
                    }
                    else {
                        //направляем деталь на станок
                        long long min_time = -1;
                        size_t machine_id = 0;
                        for (size_t j = 0; j < machines.size(); j++) { //Ищем станок с минимальным временем ожидания
                            long long time = machines[j].get_wait_time();
                            if (min_time == -1 || time < min_time) {
                                min_time = time;
                                machine_id = j;
                            }
                        }
                        presenter.write_wait(current_time, detail.id, next_type, machine_id, machines[machine_id].get_queue_size());
                        long long handle_time = matrix.get_time(next_type, machine_id);
                        machines[machine_id].add_to_wait(Detail(detail.id, next_type, handle_time));
                       // if (machines[machine_id].empty())ready_machines.push_back(machine_id);
                    }
                }
            }
            //запускаем обработку новых деталей
            for (size_t i = 0; i < machines.size(); i++) {
                auto& machine = machines[i];
                if ( !machine.empty()) continue;
                if (machine.get_queue_size() < 1)continue;
                machine.do_next(current_time);
                presenter.write_start(current_time, machine.get_current_id(), machine.get_current_type(), i);
                changed = true;
            }
        }
        presenter.flush_messages();
    }


void StateSimulator::init() {
    time_points.assign(N, -1);
    machines.clear();
    this->finish_flag = false;
    size_t id = 0;
    for (size_t i = 0; i < N; ++i) {
        machines.emplace_back(i);
        const auto& details = all_details[i];
        for (int type : details) {
            machines[i].add_to_wait( Detail(id, type, matrix.get_time(type, i)) );
            id++;
        }
    }
    details_in_work = id;
    if (details_in_work == 0) finish_flag = true;
}

void StateSimulator::next_step() {
    if (finish_flag)return;
    if (!start) {
        start=true;
        handle_current_state();
        return;
    }
    find_next_time();
    if (next_time != -1) {
        current_time = next_time;
        handle_current_state();
    }
}