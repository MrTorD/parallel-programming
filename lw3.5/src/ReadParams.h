#pragma once

#include "EconomyErrors.h"
#include <chrono>
#include <iostream>

int StringToIntStrictly(const std::string& str);
bool ReadIsParallel(std::istream& input);

std::tuple<std::chrono::seconds, bool, bool> ReadParams(std::istream& input, int argc, char* argv[])
{
	if (argc < 4)
	{
		throw std::invalid_argument("Invalid arguments count. Usage: program <seconds> <p | s> <l | q> flag");
	}

	int seconds = StringToIntStrictly(argv[1]);
	std::string isParallelStr = std::string(argv[2]);
	std::string isLoudStr = std::string(argv[3]);

	return { std::chrono::seconds(seconds), isParallelStr == "p", isLoudStr == "l" };
}

int StringToIntStrictly(const std::string& str)
{
	size_t pos;
	int value = std::stoi(str, &pos);
	if (pos != str.length())
	{
		throw ParseInputError("Days count parsing error. Provide positive integer as a day count");
	}

	if (value < 0)
	{
		throw ParseInputError("Days count should be positive integer");
	}

	return value;
}