#pragma once

#include "IStrategy.h"
#include <random>

class AlwaysCooperate : public IStrategy {
public:
	Choice makeMove() override;
	void updateHistory(Choice myMove, Choice opp1Move, Choice opp2Move) override {}
	void reset() override {}
};

class AlwaysDefect : public IStrategy {
public:
	Choice makeMove() override;
	void updateHistory(Choice myMove, Choice opp1Move, Choice opp2Move) override {}
	void reset() override {}
};

class RandomStrategy : public IStrategy {
public:
	RandomStrategy();
	Choice makeMove() override;
	void updateHistory(Choice myMove, Choice opp1Move, Choice opp2Move) override {}
	void reset() override {}

private:
	std::mt19937 gen_; //алгоритм вихрь Мерсенна
	std::uniform_int_distribution<int> dist_;
};