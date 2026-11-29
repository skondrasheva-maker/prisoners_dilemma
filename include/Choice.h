#pragma once

#include <stdexcept>
#include <string>

enum class Choice {
	Cooperate,
    Defect
};

inline char choiceToChar(Choice choice) {
	return (choice == Choice::Cooperate) ? 'C' : 'D';
}

inline Choice charToChoice(char c) {
	if (c == 'C' || c == 'c') return Choice::Cooperate;
	if (c == 'D' || c == 'd') return Choice::Defect;
	throw std::invalid_argument(std::string("Unknown symbol in matrix: ") + c);
}