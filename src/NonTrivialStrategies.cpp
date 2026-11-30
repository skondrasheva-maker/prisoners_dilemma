#include "NonTrivialStrategies.h"
#include "StrategyFactory.h"
#include <fstream>
#include <stdexcept>
#include <numeric>

Choice TitForTat::makeMove() {
	if (isFirstMove_) {
		return Choice::Cooperate;
	}
	return (lastOppDefects_ >= defectThreshold_) ? Choice::Defect : Choice::Cooperate;
}

void TitForTat::updateHistory(Choice MyMove, Choice opp1Move, Choice opp2Move) {
	isFirstMove_ = false;
	lastOppDefects_ = 0;
	if (opp1Move == Choice::Defect) lastOppDefects_++;
	if (opp2Move == Choice::Defect) lastOppDefects_++;
}

void TitForTat::reset() {
	isFirstMove_ = true;
	lastOppDefects_ = 0;
}

void TitForTat::configure(const std::string& configDir) {
	if (configDir.empty()) return;

	std::ifstream file(configDir + "/tit_for_tat.txt");
	if (!file.is_open()) return;

	int threshold = 1;
	if (file >> threshold) {
		if (threshold < 1 || threshold > 2) {
			throw std::invalid_argument("tit_for_tat.txt: threshold must be 1 or 2");
		}
		defectThreshold_ = threshold;
	}
}

Choice GoByMajority::makeMove() {
	if (defectsPerRound_.empty()) return Choice::Cooperate;
	int totalDefects = accumulate(defectsPerRound_.begin(), defectsPerRound_.end(), 0);
	int totalOppMoves = static_cast<int>(defectsPerRound_.size()) * 2;
	int totalCooperates = totalOppMoves - totalDefects;
	return (totalDefects > totalCooperates) ? Choice::Defect : Choice::Cooperate;
}

void GoByMajority::updateHistory(Choice myMove,Choice opp1Move,Choice opp2Move) {
	int roundDefects = 0;
	if (opp1Move == Choice::Defect) roundDefects++;
	if (opp2Move == Choice::Defect) roundDefects++;
	defectsPerRound_.push_back(roundDefects);
	if (defectsPerRound_.size() > moveRemember_) {
		defectsPerRound_.pop_front(); //забываем самый старый
	}
}

void GoByMajority::reset() {
	defectsPerRound_.clear();
}

void GoByMajority::configure(const std::string& configDir) {
	if (configDir.empty()) return;

	std::ifstream file(configDir + "/go_by_majority.txt");
	if (!file.is_open()) return;

	int Remember = 10;
	if (file >> Remember) {
		if (Remember <= 0) {
			throw std::invalid_argument("go_by_majority.txt: window size must be > 0");
		}
		moveRemember_ = static_cast<size_t>(Remember);
	}
}

Choice MetaStrategy::makeMove() {
	if (subStrategies_.empty()) return Choice::Cooperate;
	size_t activeIdx = (currentStep_ / switchPeriod_) % subStrategies_.size();
	return subStrategies_[activeIdx]->makeMove();
}

void MetaStrategy::updateHistory(Choice myMove, Choice opp1Move, Choice opp2Move) {
	currentStep_++;
	for (auto& sub : subStrategies_) {
		sub->updateHistory(myMove, opp1Move, opp2Move);
	}
}

void MetaStrategy::reset() {
	currentStep_ = 0;
	for (auto& sub : subStrategies_) {
		sub->reset();
	}
}

void MetaStrategy::configure(const std::string& configDir) {
	if (configDir.empty()) return;

	std::ifstream file(configDir + "/meta.txt");
	if (!file.is_open()) return;

	int period = 5;
	if (!(file >> period) || period <= 0) {
		throw std::invalid_argument("meta.txt: invalid switch period");
	}
	switchPeriod_ = period;

	subStrategies_.clear();
	std::string stratName;
	while (file >> stratName) {
		if (stratName == "meta") {
			throw std::invalid_argument("meta.txt: recursive meta strategy is not allowed");
		}
		subStrategies_.push_back(StrategyFactory::create(stratName, configDir));
	}
}
