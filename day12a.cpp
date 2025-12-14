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

namespace day12a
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

		auto flip_shape = [](std::array<std::string, 3> in)->std::array<std::string, 3>
		{
			std::array<std::string, 3> result = in;
			for (int y = 0; y < 3; y++)
			{
				for (int x = 0; x < 3; x++)
				{
					result[y][x] = in[y][2 - x];
				}
			}
			return result;
		};
		auto rotate_shape = [](std::array<std::string, 3> in)->std::array<std::string, 3>
		{
			std::array<std::string, 3> result = in;
			for (int y = 0; y < 3; y++)
			{
				for (int x = 0; x < 3; x++)
				{
					result[x][2 - y] = in[y][x];
				}
			}
			return result;
		};

		auto generate_shapes = [&](std::array<std::string, 3> shape)->std::vector<std::array<std::string, 3>>
		{
			auto shape2 = rotate_shape(shape);
			auto shape3 = rotate_shape(shape2);
			auto shape4 = rotate_shape(shape3);

			auto shape5 = flip_shape(shape);
			auto shape6 = rotate_shape(shape5);
			auto shape7 = rotate_shape(shape6);
			auto shape8 = rotate_shape(shape7);

			std::vector<std::array<std::string, 3>> result = {
				shape,
				shape2,
				shape3,
				shape4,
				shape5,
				shape6,
				shape7,
				shape8,
			};

			std::vector<std::array<std::string, 3>> result2;
			for (int i = 0; i < result.size() - 1; i++)
			{
				bool match = false;
				for (int j = 0; j < result2.size(); j++)
				{
					if (result[i] == result2[j])
					{
						match = true;
						break;
					}
				}
				if (!match)
					result2.push_back(result[i]);
			}
			return result2;
		};

		//std::array<std::string, 3> shape = {
		//	"###",
		//	".##",
		//	"##.",
		//};
		//std::array<std::string, 3> shape = {
		//	"###",
		//	".#.",
		//	"###",
		//};

		std::vector<std::array<std::string, 3>> all_shapes;

		for (auto& s : present_shapes)
		{
			auto shapes = generate_shapes(s);
			all_shapes.insert(all_shapes.end(), shapes.begin(), shapes.end());
		}

		for (auto& s : all_shapes)
		{
			for (int y = 0; y < 3; y++)
			{
				for (int x = 0; x < 3; x++)
				{
					std::cout << s[y][x];
				}
				std::cout << '\n';
			}
			std::cout << '\n';
		}


		
		// present shapes #
		// "width and length" of the area
		// number of presents of each type that need to fit
		// presents can be rotated and flipped (90, -90, 180, x=y)

		// shapes cant overlap or stack, must fit perfectly

		// how many regions can fit the presents listed? FUCK YOU
		// you have to prove that there is not a configuration before you can discount it

		// question:
		// which presents can we fit together nicely while minimizing the wasted space?

		// what if we can make combinations of three of these guys and fill in their annoying little holes.

		// 0. I
		// 1. 7
		// 2. ^
		// 3. U
		// 4. 9
		// 5. \

		// 2 + 4 + 5 -> 3x6

		// lets just try to brute force the most presents we can fit in smaller rectangles and what they look like in terms of dead space

		auto insert_shape = [&](std::vector<std::string>& grid, std::array<std::string, 3> shape, int x_, int y_)->bool
		{
			int h = grid.size();
			int w = grid[0].size();
			if (x_ < 0 || y_ < 0 || x_ + 2 >= w || y_ + 2 >= h)
				return false;
			for (int y = 0; y < 3; y++)
			{
				int y0 = y_ + y;
				for (int x = 0; x < 3; x++)
				{
					int x0 = x_ + x;
					if (shape[y][x] == '#' && grid[y0][x0] == '.' || shape[y][x] == '.')
						continue;
					return false;
				}
			}
			for (int y = 0; y < 3; y++)
			{
				int y0 = y_ + y;
				for (int x = 0; x < 3; x++)
				{
					int x0 = x_ + x;
					grid[y0][x0] = shape[y][x];
				}
			}
			return true;
		};
		struct packs
		{
			std::vector<int> counts;
			std::vector<std::string> grid;
		};
		auto try_pack = [&](const std::vector<std::string>& grid) -> std::vector<packs>
		{
			int h = grid.size();
			int w = grid[0].size();
			assert(w >= 3 && h >= 3);
			std::vector<std::string> result = grid;
			std::vector<packs> p;
			std::vector<packs> p2;
			std::vector<packs> p_final;
			while (true)
			{
				packs pk;
				pk.counts.resize(all_shapes.size());
				bool found = false;
				for (int i = 0; i < all_shapes.size(); i++)
				{
					auto& s = all_shapes[i];
					for (int y = 0; y < h - 2; y++)
					{
						for (int x = 0; x < w - 2; x++)
						{
							if (insert_shape(result, s, x, y))
							{
								pk.counts[i]++;
								found = true;
								break;
							}
						}
						if (found)
							break;
					}	
					if (found)
					{
						pk.grid = result;
						p2.push_back(pk);
					}
				}
				if (!found)
				{
					//p_final
				}
			}
			return p;
		};

		// try every shape at every location and count how many '.' and '#' there are
		{
			int h = 6;
			int w = 3;
			std::vector<std::string> result;
			result.resize(h);
			for (int y = 0; y < h; y++)
			{
				result[y].resize(w, '.');
			}
			auto first_pack = try_pack(result);
			__debugbreak();
		}

		__debugbreak();
		return 0;
	}

}