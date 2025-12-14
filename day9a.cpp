#include <string>
#include <vector>
#include <sstream>
#include <fstream>
#include <cassert>
#include <algorithm>
#include <array>
#include <iostream>
#include <set>
#include <cmath>

namespace day9a
{
	struct coordinate
	{
		uint64_t x;
		uint64_t y;
	};
	uint64_t rect_area(coordinate& c0, coordinate& c1)
	{
		uint64_t w = std::max(c0.x, c1.x) - std::min(c0.x, c1.x) + 1;
		uint64_t h = std::max(c0.y, c1.y) - std::min(c0.y, c1.y) + 1;
		return w * h;
	}
	int main()
	{
		// BEGIN BOILERPLATE
		std::string input0;
		//std::ifstream ifile("day9_sample.txt");
		std::ifstream ifile("day9.txt");
		if (ifile.is_open())
		{
			while (!ifile.eof())
			{
				std::string line;
				std::getline(ifile, line);
				input0 += line + '\n';
			}
			assert(input0.back() == '\n');
			input0.pop_back(); // no trailing newline character please
			//__debugbreak();
		}
		else
		{
			assert(0);
		}

		std::vector<std::string> values;
		std::string temp;
		for (char c : input0)
		{
			if (c == '\n')
			{
				values.push_back(temp);
				temp = "";
				continue;
			}
			temp += c;
		}
		values.push_back(temp);



		std::vector<coordinate> coordinates;
		for (int i = 0; i < values.size(); i++)
		{
			std::istringstream iss{ values[i] };
			int x;
			char c;
			int y;
			iss >> x;
			iss >> c;
			iss >> y;
			coordinate co;
			co.x = x;
			co.y = y;
			coordinates.push_back(co);
		}

		uint64_t max_area = 0;
		for (int i = 0; i < coordinates.size() - 1; i++)
		{
			for (int j = i + 1; j < coordinates.size(); j++)
			{
				uint64_t area = rect_area(coordinates[i], coordinates[j]);
				max_area = std::max(max_area, area);
			}

		}

		__debugbreak();
		return 0;
	}

}