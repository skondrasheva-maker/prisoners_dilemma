#include "ArgParser.h"
#include "Simulator.h"

#include <cstdlib>
#include <ctime>
#include <exception>
#include <iostream>

int main(int argc, char* argv[]) {
    std::srand(static_cast<unsigned int>(std::time(nullptr)));

    try {
        SimulationConfig config = ArgParser::parse(argc, argv);
        Simulator simulator(config);
        simulator.run();
    }
    catch (const std::exception& e) {
        std::cerr << "Error: " << e.what() << "\n";
        std::cerr << "Usage: prisoners_dilemma <strategy1> <strategy2> <strategy3> [options]\n"
            << "Options:\n"
            << "  --mode=[detailed|fast|tournament]\n"
            << "  --steps=<number>\n"
            << "  --configs=<directory>\n"
            << "  --matrix=<filename>\n";
        return 1;
    }

    return 0;
}