#include <algorithm>
#include <iostream>
#include <fstream>
#include <iterator>
#include <ostream>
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
		std::cerr << "for loop ran \n";
		auto firstCandidateIt = row.begin();
		auto nextCandidateIt = row.begin();
		int sideDistance = 0;

		while (firstCandidateIt != row.end())
		{
			// TODO: rewrite firstCandidateIt to work

			// Now firstCandidateIt should be correct.
			
			
			// We know that the first candidate is good. Although before we find one square and move on,
			// We must loop over all next possible candidates to assure that there are not more squares
			// Stemming from the same original. This will be done with some Iterator magic I am very
			// Looking forward to writing (lol god help me I am trying to keep these proffesional)

			while (nextCandidateIt != row.end())
			{
				// first actually find the next one
				nextCandidateIt = std::find(firstCandidateIt+1, row.end(), '#'); // Again: the +1 is so that another match is not immediately found

				sideDistance = std::distance(firstCandidateIt, nextCandidateIt);
				std::cout << std::to_string(sideDistance) << std::endl;
			}
		}
		
		/* First find the next candidate
		auto nextCandidateIt = std::find(positionInRow, row.end(), '#');
		positionInRow = nextCandidateIt; 

		// Now check along row until it ends or until it finds a #
		auto nextRowCandidateIt = std::find(positionInRow, row.end(), '#');
		if (nextCandidateIt == row.end())
		{
			std::cerr << "No more hashtags in current row! \n";
			break;
		}*/

	}
	return squareCount;
}


int main()
{
	std::vector<std::vector<char>> inputVector = readInputFile();
	solve(inputVector);
}
