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

// it seems like you would pick three tiles and then you just need to check that the fourth tile is inside the polygon?
// no other vertex can be inside the rectangle unless it's on the edge

// requirements:
//	must have red tiles in opposite corners
//	any other tile must be red or green

// hints:
// we can see that every side shares a vertex with the next side, and the other vertex of the next side shares with the next, etc.
// the points are somewhat consisently increasing or decreasing
// there are some large jumps: 1522 -> 94564 -> 94564 -> 1975
// seems like we need some kind of scanline
// every three points is either an inside rect or an outside rect
	// but there is no reason why an outside rect cant be filled by other inside rects

// AH HA, it's a circle with a chunk cut out of it.
// so it looks like it has to be some kind of long narrow strip


// things we don't know:
// do the lines ever cross or is it a proper polygon?

// we need to take the higher y coordinate then find a similar y coordinate on the opposite side

namespace day9b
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
	bool point_inside(coordinate& c0, coordinate& c1, coordinate& point)
	{
		int x0 = std::min(c0.x, c1.x);
		int y0 = std::min(c0.y, c1.y);
		int x1 = std::max(c0.x, c1.x);
		int y1 = std::max(c0.y, c1.y);
		if (point.x > x0 && point.x < x1 && point.y > y0 && point.y < y1)
			return true;
		return false;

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


		coordinate cA = { 94564,50077 };
		coordinate cB = { 94564,48699 };
		std::vector<coordinate> coordinatesA;
		std::vector<coordinate> coordinatesB;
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
			if (y > cA.y)
			{
				coordinatesA.push_back(co);
			}
			if (y < cB.y)
			{
				coordinatesB.push_back(co);
			}

		}

		uint64_t max_areaA = 0;
		for (int i = 0; i < coordinatesA.size(); i++)
		{
			auto& c0 = coordinatesA[i];
			bool valid = true;
			for (int a = 0; a < coordinatesA.size(); a++)
			{
				auto& pt = coordinatesA[a];
				if (point_inside(c0, cA, pt))
				{
					valid = false;
					break;
				}
			}
			if (!valid)
				continue;
			uint64_t area = rect_area(cA, coordinatesA[i]);
			if (area == 1560475800)
				__debugbreak();
			max_areaA = std::max(max_areaA, area);
		}

		uint64_t max_areaB = 0;
		for (int i = 0; i < coordinatesB.size(); i++)
		{
			auto& c0 = coordinatesB[i];
			bool valid = true;
			for (int a = 0; a < coordinatesB.size(); a++)
			{
				auto& pt = coordinatesB[a];
				if (point_inside(c0, cB, pt))
				{
					valid = false;
					break;
				}
			}
			if (!valid)
				continue;
			uint64_t area = rect_area(cB, coordinatesB[i]);
			max_areaB = std::max(max_areaB, area);
		}

		uint64_t maxmax = std::max(max_areaA, max_areaB);
		//coordinate a{ 3151, 39152 };
		//coordinate b{ 96359, 40329 };
		//uint64_t test = rect_area(a, b);
		__debugbreak();

		// 109800202 TOO LOW
		// 421775816 TOO LOW
		// 2856833681 WRONG ANSWER, WAIT 5 MINUTES
		// 1560475800

		//uint64_t max_area = 0;
		//for (int i = 0; i < coordinates.size() - 1; i++)
		//{
		//	for (int j = i + 1; j < coordinates.size(); j++)
		//	{
		//		uint64_t area = rect_area(coordinates[i], coordinates[j]);
		//		max_area = std::max(max_area, area);
		//	}
		//}

		__debugbreak();
		return 0;
	}

}



// 128306297 wrong answer (hehe) 
//coordinate a{ 1975,48699 };
//coordinate b{ 94564,50077 };
//uint64_t test = rect_area(a, b);
//__debugbreak();