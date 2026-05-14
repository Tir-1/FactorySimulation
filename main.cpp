#include <iostream>
#include "Reader.h"
#include "StateSimulator.h"
#include "MatrixTimes.h"
#include "Presenter.h"
int main(int argc, char* argv[]) {
    if (argc < 2) {
        std::cerr << "filename is not specified" << std::endl;
        return 1;
    }
    std::string filename = argv[1];
    Reader reader;
    try {
        DTO data = reader.read(filename);
        MatrixTimes& matrix = MatrixTimes::getInstance();
        matrix.init(static_cast<int>(data.M), static_cast<int>(data.N));
        for (size_t i = 0; i < data.M-1; i++) {
            for (size_t j = 0; j < data.N; j++) {
                matrix.set_time(i, j, data.matrix[i][j]);
            }
        }
        Presenter presenter(std::cout);
        StateSimulator simulator(data.M, data.N, data.details, presenter);
        simulator.init();
        while (!simulator.finished()) {
            simulator.next_step();
        }
        presenter.write_end(simulator.get_current_time());
    }
    catch (const std::exception& e) {
        std::cerr << e.what() << std::endl;
        std::cerr << reader.get_wrong_line() << std::endl;
        return 1;
    }
    return 0;
}