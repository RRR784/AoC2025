#include <string>
#include <vector>
#include <sstream>
#include <fstream>
#include <cassert>

namespace day4b
{
	int main()
	{
		std::string input0;
		//std::ifstream ifile("day4_sample.txt");
		std::ifstream ifile("day4.txt");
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
		int accessible = 0;
		int accessible_prev = -1;
		while (accessible > accessible_prev)
		{
			accessible_prev = accessible;
			for (int y = 0; y < h; y++)
			{
				for (int x = 0; x < w; x++)
				{
					if (values[y][x] == '.')
						continue;

					int adjacent = 0;
					if (x == 0)
					{
						if (y == 0)
						{
							// upper left corner
							// add x, add y

							if (values[y + 1][x + 0] == '@') adjacent++;
							//if (values[y - 1][x + 0] == '@') adjacent++;
							if (values[y + 0][x + 1] == '@') adjacent++;
							//if (values[y + 0][x - 1] == '@') adjacent++;

							if (values[y + 1][x + 1] == '@') adjacent++;
							//if (values[y - 1][x + 1] == '@') adjacent++;
							//if (values[y + 1][x - 1] == '@') adjacent++;
							//if (values[y - 1][x - 1] == '@') adjacent++;
						}
						else if (y == h - 1)
						{
							// lower left corner
							// sub y, add x

							//if (values[y + 1][x + 0] == '@') adjacent++;
							if (values[y - 1][x + 0] == '@') adjacent++;
							if (values[y + 0][x + 1] == '@') adjacent++;
							//if (values[y + 0][x - 1] == '@') adjacent++;

							//if (values[y + 1][x + 1] == '@') adjacent++;
							if (values[y - 1][x + 1] == '@') adjacent++;
							//if (values[y + 1][x - 1] == '@') adjacent++;
							//if (values[y - 1][x - 1] == '@') adjacent++;
						}
						else
						{
							// left column
							// add x

							if (values[y + 1][x + 0] == '@') adjacent++;
							if (values[y - 1][x + 0] == '@') adjacent++;
							if (values[y + 0][x + 1] == '@') adjacent++;
							//if (values[y + 0][x - 1] == '@') adjacent++;

							if (values[y + 1][x + 1] == '@') adjacent++;
							if (values[y - 1][x + 1] == '@') adjacent++;
							//if (values[y + 1][x - 1] == '@') adjacent++;
							//if (values[y - 1][x - 1] == '@') adjacent++;
						}
					}
					else if (x == w - 1)
					{
						if (y == 0)
						{
							// upper right corner
							// sub x, add y

							if (values[y + 1][x + 0] == '@') adjacent++;
							//if (values[y - 1][x + 0] == '@') adjacent++;
							//if (values[y + 0][x + 1] == '@') adjacent++;
							if (values[y + 0][x - 1] == '@') adjacent++;

							//if (values[y + 1][x + 1] == '@') adjacent++;
							//if (values[y - 1][x + 1] == '@') adjacent++;
							if (values[y + 1][x - 1] == '@') adjacent++;
							//if (values[y - 1][x - 1] == '@') adjacent++;
						}
						else if (y == h - 1)
						{
							// lower right corner
							// sub x, sub y

							//if (values[y + 1][x + 0] == '@') adjacent++;
							if (values[y - 1][x + 0] == '@') adjacent++;
							//if (values[y + 0][x + 1] == '@') adjacent++;
							if (values[y + 0][x - 1] == '@') adjacent++;

							//if (values[y + 1][x + 1] == '@') adjacent++;
							//if (values[y - 1][x + 1] == '@') adjacent++;
							//if (values[y + 1][x - 1] == '@') adjacent++;
							if (values[y - 1][x - 1] == '@') adjacent++;
						}
						else
						{
							// right column
							// sub x

							if (values[y + 1][x + 0] == '@') adjacent++;
							if (values[y - 1][x + 0] == '@') adjacent++;
							//if (values[y + 0][x + 1] == '@') adjacent++;
							if (values[y + 0][x - 1] == '@') adjacent++;

							//if (values[y + 1][x + 1] == '@') adjacent++;
							//if (values[y - 1][x + 1] == '@') adjacent++;
							if (values[y + 1][x - 1] == '@') adjacent++;
							if (values[y - 1][x - 1] == '@') adjacent++;
						}
					}
					else
					{
						if (y == 0)
						{
							// top row
							// add y

							if (values[y + 1][x + 0] == '@') adjacent++;
							//if (values[y - 1][x + 0] == '@') adjacent++;
							if (values[y + 0][x + 1] == '@') adjacent++;
							if (values[y + 0][x - 1] == '@') adjacent++;

							if (values[y + 1][x + 1] == '@') adjacent++;
							//if (values[y - 1][x + 1] == '@') adjacent++;
							if (values[y + 1][x - 1] == '@') adjacent++;
							//if (values[y - 1][x - 1] == '@') adjacent++;
						}
						else if (y == h - 1)
						{
							// bottom row
							// sub y

							//if (values[y + 1][x + 0] == '@') adjacent++;
							if (values[y - 1][x + 0] == '@') adjacent++;
							if (values[y + 0][x + 1] == '@') adjacent++;
							if (values[y + 0][x - 1] == '@') adjacent++;

							//if (values[y + 1][x + 1] == '@') adjacent++;
							if (values[y - 1][x + 1] == '@') adjacent++;
							//if (values[y + 1][x - 1] == '@') adjacent++;
							if (values[y - 1][x - 1] == '@') adjacent++;
						}
						else
						{
							// middle
							if (values[y + 1][x + 0] == '@') adjacent++;
							if (values[y - 1][x + 0] == '@') adjacent++;
							if (values[y + 0][x + 1] == '@') adjacent++;
							if (values[y + 0][x - 1] == '@') adjacent++;

							if (values[y + 1][x + 1] == '@') adjacent++;
							if (values[y - 1][x + 1] == '@') adjacent++;
							if (values[y + 1][x - 1] == '@') adjacent++;
							if (values[y - 1][x - 1] == '@') adjacent++;
						}
					}
					if (adjacent < 4)
					{
						values[y][x] = '.';
						accessible++;
					}
				}
			}
		}


		__debugbreak();
		return 0;
	}

}