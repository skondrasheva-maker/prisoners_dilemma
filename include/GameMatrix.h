#pragma once

#include "Choice.h"
#include <array>
#include <string>
#include <map>

class GameMatrix {
public:
	GameMatrix();
	void loadFromFile(const std::string& filename);
	std::array<int, 3> getScores(Choice c1, Choice c2, Choice c3) const;
private:
	std::map < std::array<Choice, 3>, std::array<int, 3>> matrix_;
	void loadDefault();
};