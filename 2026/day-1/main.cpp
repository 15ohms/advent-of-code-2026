#include <chrono>
#include <cmath>
#include <iostream>
#include <map>
#include <string>
#include <vector>
#include <fstream>
std::vector<int> solve(std::vector<int> input_vector)
{
	std::map<int, int> scores;// (ID, AMOOUNT)
	std::vector<int> topThree;

	for (int id : input_vector)
	{
		auto it = scores.find(id);
		if (it == scores.end())
		{
			// CASE: not found
			scores.insert({id, 1});
		}
		else
		{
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
	return topThree;
}


int main()
{
	auto begin = std::chrono::high_resolution_clock::now();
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
	auto end = std::chrono::high_resolution_clock::now();
	std::cout << std::chrono::duration_cast<std::chrono::nanoseconds>(end-begin).count() << "ns" << std::endl;

}
