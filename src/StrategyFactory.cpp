#include "StrategyFactory.h"
#include "TrivialStrategies.h"
#include "NonTrivialStrategies.h"
#include <stdexcept>

std::unique_ptr<IStrategy> StrategyFactory::create(const std::string& name, const std::string& configDir) {
    std::unique_ptr<IStrategy> strategy;

    if (name == "always_cooperate") {
        strategy = std::make_unique<AlwaysCooperate>();
    }
    else if (name == "always_defect") {
        strategy = std::make_unique<AlwaysDefect>();
    }
    else if (name == "random") {
        strategy = std::make_unique<RandomStrategy>();
    }
    else if (name == "tit_for_tat") {
        strategy = std::make_unique<TitForTat>();
    }
    else if (name == "go_by_majority") {
        strategy = std::make_unique<GoByMajority>();
    }
    else if (name == "meta") {
        strategy = std::make_unique<MetaStrategy>();
    }
    else {
        throw std::invalid_argument("Unknown strategy name: " + name);
    }

    if (!configDir.empty()) {
        strategy->configure(configDir);
    }

    return strategy;
}