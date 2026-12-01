#include "Simulator.h" 
#include "IStrategy.h"
#include "StrategyFactory.h"

#include <iostream>
#include <memory>
#include <stdexcept>
#include <vector>

Simulator::Simulator(const SimulationConfig& config) : config_(config) {}

void Simulator::run() {
	initMatrix();

	switch (config_.mode) {
		case GameMode::Detailed:
			runDetailed();
			break;
		case GameMode::Fast:
			runFast();
			break;
		case GameMode::Tournament:
			runTournament();
			break;
	}
}

void Simulator::initMatrix() {
	if (!config_.matrixFile.empty()) {
		matrix_.loadFromFile(config_.matrixFile);
	}
}

void Simulator::runDetailed() {
	std::array<std::string, 3> names = {
		config_.strategyNames[0],
		config_.strategyNames[1],
		config_.strategyNames[2]
	};

	std::array<int, 3> totalScores = playMatch(names, true);

	std::cout << "\n=== Final Results (Detailed) ===\n";
	for (size_t i = 0; i < 3; i++) {
		std::cout << names[i] << ": " << totalScores[i] << "\n";
	}
}

void Simulator::runFast() {
	std::array<std::string, 3> names = {
		config_.strategyNames[0],
		config_.strategyNames[1],
		config_.strategyNames[2]
	};

	std::array<int, 3> totalScores = playMatch(names, false);

	std::cout << "=== Final Results (Fast, " << config_.steps << " steps) ===\n";
	for (size_t i = 0; i < 3; ++i) {
		std::cout << names[i] << ": " << totalScores[i] << "\n";
	}
}

void Simulator::runTournament() {
	const size_t n = config_.strategyNames.size();
	std::vector<int> overallScores(n, 0);

	std::cout << "=== Tournament Started (" << n << " strategies, "
		<< config_.steps << " steps per match) ===\n\n";

	int matchNumber = 1;
	for (size_t i = 0; i < n; ++i) {
		for (size_t j = i + 1; j < n; ++j) {
			for (size_t k = j + 1; k < n; ++k) {
				std::array<std::string, 3> names = {
					config_.strategyNames[i],
					config_.strategyNames[j],
					config_.strategyNames[k]
				};

				std::array<int, 3> matchScores = playMatch(names, false);

				overallScores[i] += matchScores[0];
				overallScores[j] += matchScores[1];
				overallScores[k] += matchScores[2];

				std::cout << "Match " << matchNumber++ << ": "
					<< names[0] << " (" << matchScores[0] << ") vs "
					<< names[1] << " (" << matchScores[1] << ") vs "
					<< names[2] << " (" << matchScores[2] << ")\n";
			}
		}
	}

	std::cout << "\n=== Tournament Standings ===\n";
	for (size_t i = 0; i < n; ++i) {
		std::cout << config_.strategyNames[i] << ": " << overallScores[i] << "\n";
	}
}

std::array<int, 3> Simulator::playMatch(const std::array<std::string, 3>& playerNames, bool detailed) {
	std::array<std::unique_ptr<IStrategy>, 3> players = {
		StrategyFactory::create(playerNames[0], config_.configDir),
		StrategyFactory::create(playerNames[1], config_.configDir),
		StrategyFactory::create(playerNames[2], config_.configDir)
	};

	for (auto& player : players) {
		player->reset();
	}

	std::array<int, 3> totalScores = { 0, 0, 0 };

	for (int step = 1; step <= config_.steps; ++step) {
		std::array<Choice, 3> moves = {
			players[0]->makeMove(),
			players[1]->makeMove(),
			players[2]->makeMove()
		};

		std::array<int, 3> roundScores = matrix_.getScores(moves[0], moves[1], moves[2]);

		for (size_t p = 0; p < 3; ++p) {
			totalScores[p] += roundScores[p];
		}

		players[0]->updateHistory(moves[0], moves[1], moves[2]);
		players[1]->updateHistory(moves[1], moves[0], moves[2]);
		players[2]->updateHistory(moves[2], moves[0], moves[1]);

		if (detailed) {
			std::cout << "\n--- Round " << step << " ---\n";
			std::cout << "Moves: "
				<< playerNames[0] << "=" << choiceToChar(moves[0]) << ", "
				<< playerNames[1] << "=" << choiceToChar(moves[1]) << ", "
				<< playerNames[2] << "=" << choiceToChar(moves[2]) << "\n";
			std::cout << "Round scores: +" << roundScores[0]
				<< ", +" << roundScores[1]
				<< ", +" << roundScores[2] << "\n";
			std::cout << "Total scores: " << totalScores[0]
				<< ", " << totalScores[1]
				<< ", " << totalScores[2] << "\n";

			if (step < config_.steps) {
				std::cout << "Press Enter for next round (or type 'quit' to stop): ";
				std::string input;
				std::getline(std::cin, input);
				if (input == "quit") {
					break;
				}
			}
		}
	}

	return totalScores;
}

char Simulator::choiceToChar(Choice choice) {
	return (choice == Choice::Cooperate) ? 'C' : 'D';
}