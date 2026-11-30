#include "TrivialStrategies.h"

Choice AlwaysCooperate::makeMove() {
	return Choice::Cooperate;
}

Choice AlwaysDefect::makeMove() {
	return Choice::Defect;
}

RandomStrategy::RandomStrategy():gen_(std::random_device{}()), dist_(0, 1) {}
	Choice RandomStrategy::makeMove() {
		return (dist_(gen_) == 0) ? Choice::Cooperate : Choice::Defect;
	}
