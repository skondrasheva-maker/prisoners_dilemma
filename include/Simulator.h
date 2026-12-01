#pragma once

#include "Choice.h"
#include "ArgParser.h"
#include "GameMatrix.h"

#include <array>
#include <string>

class Simulator {
public:
	explicit Simulator(const SimulationConfig& config);
	void run();

private:
	SimulationConfig config_;
	GameMatrix matrix_;

	void initMatrix();
	void runFast();
	void runDetailed();
	void runTournament();

	std::array<int, 3> playMatch(const std::array<std::string, 3>& playerNames, bool detailed);
	static char choiceToChar(Choice choice);
};