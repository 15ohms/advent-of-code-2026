#include <algorithm>
#include <array>
#include <charconv>
#include <iostream>
#include <fstream>
#include <iterator>
#include <string>
#include <sys/types.h>
#include <unordered_map>
#include <vector>
#include <format>


/* APPROACH:
 * I will make a std::vector<std::vector<char>>
 * This I will use to iterate over the list for each #
 */


std::vector<std::vector<char>> readInputFile()
{
	std::string returnString;
	std::string line;
	std::fstream inputFile("input.txt");
	std::vector<std::vector<char>> outputVector;

	if (!inputFile)
	{
		std::cerr << "Input File Failed To Load!";
	}
	else
	{
		while (std::getline(inputFile, line))
		{
			std::vector<char> lineVector = {};
			for (char c : line)
			{
				lineVector.push_back(c);
			}
			outputVector.push_back(lineVector);
		}
	}
	inputFile.close();
	return outputVector;
}


int solve(std::vector<std::vector<char>> input)
{
	int yCoordinate = 0;
	int xCoordinate = 0;
	std::vector<std::vector<int>> coordinatePoints;

	for (std::vector<char> row : input)
	{

		for (char characterInRow : row)
		{

			if (characterInRow == '#')
			{
				std::cerr << "Found a # at: " << xCoordinate << ", " << yCoordinate << "\n";
				coordinatePoints.push_back({xCoordinate, yCoordinate});
			}

			xCoordinate++;
		}

		yCoordinate++;
		xCoordinate = 0; // Reset when done with row
	}

	// Parsed file, now find squares
	for (int index = 0; index < coordinatePoints.size() - 1; index++)
	{
		std::vector<int> firstCandidate = coordinatePoints[index];
		std::vector<std::vector<int>> secondCandidateCandidates;
		int sideDistance = 0;

		for (std::vector<int> candidate : coordinatePoints)
		{
			if (candidate.data()[1] == firstCandidate[1])
			{
				secondCandidateCandidates.push_back(candidate);
				std::cerr << "Found a candidate\n";
				//coordinatePoints.erase(std::find(coordinatePoints.begin(), coordinatePoints.end(), candidate));
			}
		}
		// Found possible candidates. Now go over each
		// NOTE: I know I can optimize this. I am tired asf rn and I will go back and make an optimized versionof ths all I swear

		for (std::vector<int> candidate : secondCandidateCandidates)
		{
			sideDistance = firstCandidate[0] - candidate[0];

			std::cerr << "Is this the problem?";
			if (coordinatePoints.size() >= firstCandidate[1]+sideDistance)
			{
				if (coordinatePoints[firstCandidate[1] + sideDistance][firstCandidate[0]] == '#')
				{
					std::cerr << "found THIRD point!\n";
				}
			}
			else
			{
				break;
			}
		}
	}
	return 1;
}


int main()
{
	std::vector<std::vector<char>> inputVector = readInputFile();
	solve(inputVector);
}
