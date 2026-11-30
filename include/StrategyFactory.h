#pragma once
#include "IStrategy.h"
#include <memory>
#include <string>

class StrategyFactory {
public:
	static std::unique_ptr<IStrategy> create(const std::string& name, const std::string& configDir = "");
};