#include "ArgParser.h"

#include <stdexcept>

SimulationConfig ArgParser::parse(int argc, char* argv[]) {
    SimulationConfig config;
    bool modeExplicitlySet = false; //для --mode

    for (int i = 1; i < argc; ++i) {
        std::string arg = argv[i];

        if (arg.rfind("--", 0) == 0) {
            size_t eqPos = arg.find('=');
            if (eqPos == std::string::npos) {
                throw std::invalid_argument("Invalid flag format (expected --key=value): " + arg);
            }

            std::string key = arg.substr(0, eqPos);
            std::string value = arg.substr(eqPos + 1);

            if (key == "--mode") {
                config.mode = parseMode(value);
                modeExplicitlySet = true;
            }
            else if (key == "--steps") {
                config.steps = parsePositiveInt(value, "--steps");
            }
            else if (key == "--configs") {
                if (value.empty()) {
                    throw std::invalid_argument("--configs path cannot be empty");
                }
                config.configDir = value;
            }
            else if (key == "--matrix") {
                if (value.empty()) {
                    throw std::invalid_argument("--matrix path cannot be empty");
                }
                config.matrixFile = value;
            }
            else {
                throw std::invalid_argument("Unknown flag: " + key);
            }
        }
        else {
            config.strategyNames.push_back(arg);
        }
    }

    if (config.strategyNames.size() < 3) {
        throw std::invalid_argument("At least 3 strategies must be specified");
    }

    if (!modeExplicitlySet) {
        config.mode = (config.strategyNames.size() > 3)
            ? GameMode::Tournament
            : GameMode::Detailed;
    }

    if (config.mode == GameMode::Tournament && config.strategyNames.size() < 4) {
        throw std::invalid_argument("Tournament mode requires at least 4 strategies");
    }

    if (config.mode != GameMode::Tournament && config.strategyNames.size() > 3) {
        throw std::invalid_argument("Detailed and fast modes require exactly 3 strategies");
    }

    return config;
}

GameMode ArgParser::parseMode(const std::string& modeStr) {
    if (modeStr == "detailed") {
        return GameMode::Detailed;
    }
    if (modeStr == "fast") {
        return GameMode::Fast;
    }
    if (modeStr == "tournament") {
        return GameMode::Tournament;
    }
    throw std::invalid_argument("Unknown game mode: " + modeStr);
}

int ArgParser::parsePositiveInt(const std::string& valueStr, const std::string& flagName) {
    size_t processedChars = 0;
    int value = 0;

    try {
        value = std::stoi(valueStr, &processedChars); //string to integer
    }
    catch (const std::exception&) {
        throw std::invalid_argument(flagName + " must be a valid integer, got: " + valueStr);
    }

    if (processedChars != valueStr.size() || value <= 0) {
        throw std::invalid_argument(flagName + " must be a positive integer (> 0), got: " + valueStr);
    }

    return value;
}