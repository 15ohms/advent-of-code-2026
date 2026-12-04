#include <algorithm>
#include <cstdlib>
#include <iostream>
#include <iterator>
#include <ostream>
#include <pthread.h>
#include <string>
#include <fstream>
#include <unordered_map>
#include <vector>


std::unordered_map<std::string, int> DISTANCES;
std::vector<char> COLORS = {'r', 'o', 'y', 'g', 'b', 'v'};
/*std::unordered_map<std::string, int> DISTANCES  = {
    {"rr", 6}, {"ro", 1}, {"ry", 2}, {"rg", 3}, {"rb", 4}, {"rv", 5},
    {"or", 5}, {"oo", 6}, {"oy", 1}, {"og", 2}, {"ob", 3}, {"ov", 4},
    {"yr", 4}, {"yo", 5}, {"yy", 6}, {"yg", 1}, {"yb", 2}, {"yv", 3},
    {"gr", 3}, {"go", 4}, {"gy", 5}, {"gg", 6}, {"gb", 1}, {"gv", 2},
    {"br", 2}, {"bo", 3}, {"by", 4}, {"bg", 5}, {"bb", 6}, {"bv", 1},
    {"vr", 1}, {"vo", 2}, {"vy", 3}, {"vg", 4}, {"vb", 5}, {"vv", 6}
};*/


std::string readInputFile()
{
	std::string returnString;
	std::string line;
	std::fstream inputFile("input.txt");

	if (!inputFile)
	{
		std::cerr << "Input File Failed To Load!";
	}
	else
	{
		while (std::getline(inputFile, line))
		{
			returnString.append(line);
		}
	}
	inputFile.close();
	return returnString;
}


int solve(std::string inputString)
{
	std::cout << inputString << std::endl;
	int result = 0;
	char currentInstruction = 'r';
	std::string remaining = inputString;

	for (int i = 0; i < inputString.size(); ++i)
	{
		int winningScore = 0;
		char winningChar;

		for (char secondColor : COLORS)
		{
			if (remaining.find(secondColor) == std::string::npos) continue;

			std::string key = ""; key += currentInstruction; key +=secondColor;
			std::cerr << "key " << key;

			int currentDistance = DISTANCES.find(key)->second;
			std::cerr << " " << currentDistance << "\n";

			if (currentDistance > winningScore)
			{
				std::cerr << "winning score bigger \n";
				winningScore = currentDistance;
				winningChar = secondColor;
			}
		}
		remaining.erase(remaining.find(winningChar), 1);
		currentInstruction = winningChar;
		result += winningScore;
	}
	
	return result;
}


void calculateDistances()
{
	for (char firstColor : COLORS)
	{
		auto firstColorIt = std::find(COLORS.begin(), COLORS.end(), firstColor);
		for (char secondColor : COLORS)
		{
			auto secondColorIt = std::find(COLORS.begin(), COLORS.end(), secondColor);
			int distance = std::distance(firstColorIt, secondColorIt);
			if (distance == 0)
			{
				distance += 6;
			}
			else if (distance < 0)
			{
				distance = std::abs(distance);
			}

			// Now add to DISTANCES
			std::string key = "";
			key += firstColor; key +=secondColor;
			DISTANCES.insert({key, distance});
			//std::cout << key << " " << distance << "\n";
		}
	}
}


int main()
{
	calculateDistances();
	auto output = solve(readInputFile());
	std::cout << std::to_string(output);
}
