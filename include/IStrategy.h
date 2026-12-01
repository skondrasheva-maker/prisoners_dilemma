#pragma once
#include "Choice.h"
#include <string>

class IStrategy {
public:
	virtual ~IStrategy() = default;

	virtual Choice makeMove() = 0;
	virtual void updateHistory(Choice myMove, Choice opp1Move, Choice op2Move) = 0;
	virtual void reset() {}
	virtual void configure(const std::string& confDir) {}

};