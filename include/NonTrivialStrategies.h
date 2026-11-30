#pragma once

#include "IStrategy.h"
#include <string>
#include <vector>
#include <deque>
#include <memory>

class TitForTat : public IStrategy {
public:
	Choice makeMove() override;
	void updateHistory(Choice myMove, Choice opp1Move, Choice opp2Move) override;
	void reset() override;
	void configure(const std::string& configDir) override;
private:
	int defectThreshold_ = 1;
	int lastOppDefects_ = 0; //кол-во споерников предавших в прошлом раунде
	bool isFirstMove_ = true;
};

class GoByMajority : public IStrategy {
public: 
	Choice makeMove() override;
	void updateHistory(Choice myMove, Choice opp1Move, Choice opp2Move) override;
	void reset() override;
	void configure(const std::string& configDir) override;
private:
	size_t moveRemember_ = 10;
	std::deque<int> defectsPerRound_;
};

class MetaStrategy : public IStrategy {
public:
	Choice makeMove() override;
	void updateHistory(Choice myMove, Choice opp1Move, Choice opp2Move) override;
	void reset() override;
	void configure(const std::string& configDir) override;
private:
	int switchPeriod_ = 5;
	int currentStep_ = 0;
	std::vector<std::unique_ptr<IStrategy>> subStrategies_;
};