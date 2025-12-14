#include <string>
#include <vector>
#include <sstream>
#include <fstream>
#include <cassert>
#include <algorithm>
#include <array>
#include <iostream>

namespace day7a
{
	int main()
	{
		// BEGIN BOILERPLATE
		std::string input0;
		std::ifstream ifile("day7_sample.txt");
		//std::ifstream ifile("day7.txt");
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

		int h = values.size();
		int w = values[0].size();
		for (auto& row : values)
		{
			assert(row.size() == w);
		}
		// END BOILERPLATE

		int count = 0;
		for (int y = 0; y < h - 1; y++)
		{
			for (int x = 0; x < w; x++)
			{
				char c = values[y][x];
				char next_c = values[y + 1][x];
				if (c == 'S' && next_c == '.')
				{
					values[y + 1][x] = '|';
				}
				if (c == '|' && next_c == '^')
				{
					values[y + 1][x - 1] = '|';
					values[y + 1][x + 1] = '|';
					count++;
				}
				else if (c == '|')
				{
					values[y + 1][x] = '|';
				}
			}
		}

		for (int y = 0; y < h; y++)
		{
			for (int x = 0; x < w; x++)
			{
				std::cout << values[y][x];
			}
			std::cout << '\n';
		}

		//int count = 0;
		//for (int x = 0; x < w; x++)
		//{
		//	if (values.back()[x] == '|')
		//}
		__debugbreak();
		return 0;
	}

}