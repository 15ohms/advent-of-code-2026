#include <algorithm>
#include <iostream>
#include <fstream>
#include <string>
#include <vector>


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
				std::cout << c << "\n";
			}
			outputVector.push_back(lineVector);
		}
	}
	inputFile.close();
	return outputVector;
}


int solve(std::vector<std::vector<char>> input)
{
	// TO CTN:
	// I know, but the commments are here for ease of debug,
	// And if I were to try to explain to someone else what
	// Is going on.
	// Not necessarily because I cannot read the code!

	int squareCount = 0;
	for (std::vector<char> row : input)
	{
		auto positionInRow = row.begin();

		// First find the next candidate
		auto nextCandidateIt = std::find(positionInRow, row.end(), '#');
		positionInRow = nextCandidateIt; 

		// Now check along row until it ends or until it finds a #
		auto nextRowCandidateIt = std::find(positionInRow, row.end(), '#');
		if (nextCandidateIt = row.end())
		{
			std::cerr << "No more hashtags in current row! \n";
			break;
		}

		// Above we eliminated the edge case
		// So now those that move on are those that,
		// Given there are matching hashtags
		// In the below row, could be sqaures
	}
}


int main()
{
	std::vector<std::vector<char>> inputVector = readInputFile();
}
