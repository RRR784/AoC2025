#include <string>
#include <vector>
#include <sstream>
#include <fstream>
#include <cassert>

namespace day1b
{
	int main()
	{
		//	std::string input0 = R"(L68
		//L30
		//R48
		//L5
		//R60
		//L55
		//L1
		//L99
		//R14
		//L82)";

		std::string input0;
		//std::ifstream ifile("input1a_sample.txt");
		std::ifstream ifile("input1a.txt");
		if (ifile.is_open())
		{
			while (!ifile.eof())
			{
				std::string line;
				std::getline(ifile, line);
				input0 += line + '\n';
			}
			input0.pop_back(); // no trailing newline character please
			//__debugbreak();
		}
		else
		{
			assert(0);
		}

		std::vector<std::string> input0a;
		std::string temp;
		for (char c : input0)
		{
			if (c == '\n')
			{
				input0a.push_back(temp);
				temp = "";
				continue;
			}
			temp += c;
		}
		input0a.push_back(temp);

		std::vector<std::string> input0b;
		std::istringstream iss(input0);
		for (std::string line; std::getline(iss, line);)
		{
			input0b.push_back(line);
		}

		std::vector<std::pair<char, int>> input1a;
		for (auto& s : input0a)
		{
			char dir = s[0];
			int cnt = std::stoi(s.substr(1));
			input1a.emplace_back(dir, cnt);
		}

		int dial = 50;
		int count = 0;
		for (auto& c : input1a)
		{
			for (int i = 0; i < c.second; i++)
			{
				if (c.first == 'L')
				{
					dial--;
				}
				else
				{
					dial++;
				}
				if (dial == 100)
				{
					dial = 0;
				}
				else if (dial == -1)
				{
					dial = 99;
				}
				if (dial == 0)
				{
					count++;
				}
			}
		}

		// the trick is that if you start on zero then move left to be negative, that you didn't actually cross 0 again
		// 4720: TOO LOW
		// 5619: TOO LOW


		__debugbreak();
		return 0;
	}
}