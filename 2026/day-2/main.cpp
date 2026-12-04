#include <iostream>
#include <fstream>
#include <string>
#include <unordered_map>
#include <vector>


/* APPROACH
 * Here I will make a hardcoded map of each combination and their distance
 * This I will reference for each input and then add them to a vector.
 * This I will add together and print the sum of
 */

std::unordered_map<std::string, int> distances  = {
    {"rr", 6}, {"ro", 1}, {"ry", 2}, {"rg", 3}, {"rb", 4}, {"rv", 5},
    {"or", 5}, {"oo", 6}, {"oy", 1}, {"og", 2}, {"ob", 3}, {"ov", 4},
    {"yr", 4}, {"yo", 5}, {"yy", 6}, {"yg", 1}, {"yb", 2}, {"yv", 3},
    {"gr", 3}, {"go", 4}, {"gy", 5}, {"gg", 6}, {"gb", 1}, {"gv", 2},
    {"br", 2}, {"bo", 3}, {"by", 4}, {"bg", 5}, {"bb", 6}, {"bv", 1},
    {"vr", 1}, {"vo", 2}, {"vy", 3}, {"vg", 4}, {"vb", 5}, {"vv", 6}
};

int solve(std::vector<char> input)
{
	std::cout << "Made into function";
	char previousInput = 'r';
	std::string s;
	int totalDistance = 0;
	for (auto ch : input)
	{
		std::cout << "into for loop";
		s = "";
		s += previousInput;
		s += ch;
		std::cout << s << std::endl;

		auto it = distances.find(s);
		std::cout << std::to_string(it->second) << "\n";
		totalDistance = totalDistance + it->second;
		std::cout << std::to_string(totalDistance) << "\n";
		previousInput = ch;
	}
	return totalDistance;
}


int main()
{
	std::fstream input_file("input.txt");
	std::vector<char> input_vector;

	if (!input_file)
		std::cerr << "Unable to open input file!";

	char character;
	while (input_file.get(character)) {
		std::cout << character;
		input_vector.push_back(character);
	}

	input_file.close();

	auto solved = solve(input_vector);
	std::cout << std::to_string(solved);
}
