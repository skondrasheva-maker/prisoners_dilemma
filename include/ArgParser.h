#pragma once

#include <string>
#include <vector>

enum class GameMode {
	Detailed,
	Fast,
	Tournament
};

struct SimulationConfig {
	std::vector<std::string> strategyNames;
	GameMode mode = GameMode::Detailed;
	int steps = 10;
	std::string configDir = "configs";
	std::string matrixFile = "";
};

class ArgParser {
public:
	static SimulationConfig parse(int argc, char* argv[]);
private:
	static GameMode parseMode(const std::string& modeStr);
	static int parsePositiveInt(const std::string& valueStr, const std::string& flagName);
};