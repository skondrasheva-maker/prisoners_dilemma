#include "GameMatrix.h";
#include <fstream>
#include <stdexcept>

GameMatrix::GameMatrix() {
	loadDefault();
}

void GameMatrix::loadDefault() {
	matrix_.clear();
    matrix_[{Choice::Cooperate, Choice::Cooperate, Choice::Cooperate}] = { 7, 7, 7 };
    matrix_[{Choice::Cooperate, Choice::Cooperate, Choice::Defect}] = { 3, 3, 9 };
    matrix_[{Choice::Cooperate, Choice::Defect, Choice::Cooperate}] = { 3, 9, 3 };
    matrix_[{Choice::Defect, Choice::Cooperate, Choice::Cooperate}] = { 9, 3, 3 };
    matrix_[{Choice::Cooperate, Choice::Defect, Choice::Defect}] = { 0, 5, 5 };
    matrix_[{Choice::Defect, Choice::Cooperate, Choice::Defect}] = { 5, 0, 5 };
    matrix_[{Choice::Defect, Choice::Defect, Choice::Cooperate}] = { 5, 5, 0 };
    matrix_[{Choice::Defect, Choice::Defect, Choice::Defect}] = { 1, 1, 1 };
}

std::array<int, 3> GameMatrix::getScores(Choice c1, Choice c2, Choice c3) const {
    return matrix_.at({ c1, c2, c3 });
}

void GameMatrix::loadFromFile(const std::string& filename) {
    std::ifstream file;
    file.open(filename);
    file.exceptions(std::ifstream::failbit | std::ifstream::badbit);
    std::map<std::array<Choice, 3>, std::array<int, 3>> tempMatrix;
    for (int i = 0; i < 8; ++i) {
        char c1, c2, c3;
        int s1, s2, s3;
        file >> c1 >> c2 >> c3 >> s1 >> s2 >> s3;
        std::array<Choice, 3> key = {
            charToChoice(c1),
            charToChoice(c2),
            charToChoice(c3)
        };
        tempMatrix[key] = { s1, s2, s3 };
    }
    if (tempMatrix.size() != 8) {
        throw std::runtime_error("Matrix file must contain 8 unique combinations");
    }
    matrix_ = std::move(tempMatrix);
}