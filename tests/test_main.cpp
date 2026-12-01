#include <gtest/gtest.h>

#include "ArgParser.h"
#include "GameMatrix.h"
#include "NonTrivialStrategies.h"
#include "Simulator.h"
#include "StrategyFactory.h"
#include "TrivialStrategies.h"

TEST(GameMatrixTest, DefaultScores) {
    GameMatrix matrix;

    auto scores1 = matrix.getScores(Choice::Cooperate, Choice::Defect, Choice::Cooperate);
    EXPECT_EQ(scores1[0], 3);
    EXPECT_EQ(scores1[1], 9);
    EXPECT_EQ(scores1[2], 3);

    auto scores2 = matrix.getScores(Choice::Cooperate, Choice::Defect, Choice::Defect);
    EXPECT_EQ(scores2[0], 0);
    EXPECT_EQ(scores2[1], 5);
    EXPECT_EQ(scores2[2], 5);
}

TEST(GameMatrixTest, ThrowsOnMissingFile) {
    GameMatrix matrix;
    EXPECT_THROW(matrix.loadFromFile("non_existent_matrix_file.txt"), std::exception);
}

TEST(StrategiesTest, BasicMovesAndReset) {
    AlwaysCooperate coop;
    EXPECT_EQ(coop.makeMove(), Choice::Cooperate);
    coop.updateHistory(Choice::Cooperate, Choice::Defect, Choice::Defect);
    EXPECT_EQ(coop.makeMove(), Choice::Cooperate);

    AlwaysDefect defect;
    EXPECT_EQ(defect.makeMove(), Choice::Defect);

    TitForTat tft;
    EXPECT_EQ(tft.makeMove(), Choice::Cooperate);
    tft.updateHistory(Choice::Cooperate, Choice::Defect, Choice::Cooperate);
    EXPECT_EQ(tft.makeMove(), Choice::Defect);

    tft.reset();
    EXPECT_EQ(tft.makeMove(), Choice::Cooperate);
}

TEST(StrategyFactoryTest, CreatesValidAndThrowsOnInvalid) {
    auto s1 = StrategyFactory::create("always_cooperate", "configs");
    ASSERT_NE(s1, nullptr);
    EXPECT_EQ(s1->makeMove(), Choice::Cooperate);

    auto s2 = StrategyFactory::create("always_defect", "configs");
    ASSERT_NE(s2, nullptr);
    EXPECT_EQ(s2->makeMove(), Choice::Defect);

    EXPECT_THROW(StrategyFactory::create("unknown_strategy", "configs"), std::invalid_argument);
}

TEST(ArgParserTest, ParsesValidArguments) {
    char arg0[] = "prisoners_dilemma.exe";
    char arg1[] = "always_cooperate";
    char arg2[] = "always_defect";
    char arg3[] = "tit_for_tat";
    char arg4[] = "--mode=fast";
    char arg5[] = "--steps=15";
    char* argv[] = { arg0, arg1, arg2, arg3, arg4, arg5 };

    SimulationConfig config = ArgParser::parse(6, argv);
    ASSERT_EQ(config.strategyNames.size(), 3);
    EXPECT_EQ(config.strategyNames[0], "always_cooperate");
    EXPECT_EQ(config.mode, GameMode::Fast);
    EXPECT_EQ(config.steps, 15);
}

TEST(ArgParserTest, ThrowsWhenLessThanThreeStrategies) {
    char arg0[] = "prisoners_dilemma.exe";
    char arg1[] = "always_cooperate";
    char arg2[] = "always_defect";
    char* argv[] = { arg0, arg1, arg2 };

    EXPECT_THROW(ArgParser::parse(3, argv), std::invalid_argument);
}

TEST(SimulatorTest, RunsFastMatchWithoutErrors) {
    SimulationConfig config;
    config.strategyNames = { "always_cooperate", "always_defect", "tit_for_tat" };
    config.mode = GameMode::Fast;
    config.steps = 5;

    Simulator sim(config);
    EXPECT_NO_THROW(sim.run());
}