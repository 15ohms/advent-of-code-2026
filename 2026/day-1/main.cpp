#include <cctype>
#include <iostream>
#include <map>
#include <string>
#include <vector>
#include <fstream>

/*
 * I want this to work as so:
 * We take an input file
 * Loop over and covert to int and store in an input vector
 * Then we add them to a map where they are sorted by IDs
 * At the end, we copy the values to vectors
 * and keep track of the top values in the values array
 * so we don't need to sort.
 * Soo uhh i gotta get started now. If you are CTN reading this I may not be available today
 * feel free to do the rest w/o me and we can compare later
 * I just did a bunch of standardized testing
 * So I am fried today.
 *
 */


std::vector<int> solve(std::vector<int> input_vector)
{
	std::map<int, int> scores;// (ID, AMOOUNT)
	std::vector<int> topThree;

	for (int id : input_vector)
	{
		auto it = scores.find(id);
		if (it == scores.end())
		{
			std::cout << "an item not found \n";
			// CASE: not found
			scores.insert({id, 1});
		}
		else
		{
			std::cout << "An item already found \n";
			// CASE: already found
			it->second++;
		}

		topThree.clear();

        for (const auto& [candidateId, count] : scores)
        {
            auto position = topThree.begin();

            while (position != topThree.end())
            {
                int positionCount = scores[*position];

                if (count > positionCount || // You have to flip to < for part two
                    (count == positionCount && candidateId < *position))
                {
                    break;
                }

                ++position;
            }

            topThree.insert(position, candidateId);

            if (topThree.size() > 3)
                topThree.pop_back();
        }
	}
	std::cout << "Done with mapping!";
	return topThree;
}


int main()
{
	std::fstream input_file("input.txt");
	if (!input_file)
	{
		std::cerr << "Input File input.txt not found.";
	}
	std::string s;
	std::vector<int> input_vector;

	while(std::getline(input_file, s))
	{
		input_vector.push_back(std::stoi(s));
	}

	std::vector<int> output = solve(input_vector);
	std::cout << std::to_string(output[0]*output[1]*output[2]);

}
