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
#include <unordered_map>
#include <unordered_set>
#include <queue>

namespace day12a_2
{
	int main()
	{
		// BEGIN BOILERPLATE
		std::string input0;
		//std::ifstream ifile("day12_sample.txt");
		std::ifstream ifile("day12.txt");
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

		std::vector<std::array<std::string, 3>> present_shapes;

		struct grid_thing
		{
			int w;
			int h;
			std::array<int, 6> num_presents;
		};
		std::vector<grid_thing> things;

		// ez parse

		for (int i = 0; i < 6; i++)
		{
			present_shapes.emplace_back();
			int i2 = i * 5 + 1;
			for (int j = 0; j < 3; j++)
			{
				present_shapes.back()[j] = values[j + i2];
			}
		}

		for (int i = 6 * 5; i < values.size(); i++)
		{
			auto test = values[i];
			std::istringstream iss{ values[i] };
			int w;
			int h;
			char c;
			iss >> w;
			iss >> c;
			iss >> h;
			iss >> c;
			grid_thing t;
			t.w = w;
			t.h = h;
			for (int j = 0; j < 6; j++)
			{
				int v;
				iss >> v;
				t.num_presents[j] = v;
			}
			assert(iss.eof());
			things.push_back(t);
		}

		int total = 0;
		float pct_max = -99999.0f;
		float pct_min = 99999.0f;
		for (int i = 0; i < things.size(); i++)
		{
			grid_thing& g = things[i];
			int area = g.w * g.h;

			int area2 = 0;
			//for (int j = 0; j < 6; j++)
			//{
			//	area2 += 9 * g.num_presents[j];
			//}
			area2 += g.num_presents[0] * 9;					// H
			area2 += g.num_presents[1] * 9;					// awk
			area2 += (g.num_presents[2] / 2 + 1) * 3 * 4;	// tri
			area2 += (g.num_presents[3] / 2 + 1) * 4 * 4;	// U
			area2 += (g.num_presents[4] / 2 + 1) * 3 * 5;	// wedge
			area2 += (g.num_presents[5] / 2 + 1) * 3 * 4;	// wing

			float pct = static_cast<float>(area - area2) / area;
			std::cout << i << ": " << (area2 < area) << " diff: " << pct << '\n';
			if (pct_max < pct && pct < 0)
				pct_max = pct;
			if (pct_min > pct)
				pct_min = pct;
			
			if (area2 < area)
				total++;
			//__debugbreak();
		}

		// 545 TOO LOW
		// 575
		// 1000 TOO HIGH

		std::cout << pct_max << '\n';
		std::cout << pct_min << '\n';

		__debugbreak();
		return 0;
	}

}