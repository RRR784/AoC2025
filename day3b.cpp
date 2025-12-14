#include <string>
#include <vector>
#include <sstream>
#include <fstream>
#include <cassert>

namespace day3b
{
	int main()
	{
		std::string input0;
		//std::ifstream ifile("day3_sample.txt");
		std::ifstream ifile("day3.txt");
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

		uint64_t max_joltage = 0;
		for (auto& bank : values)
		{
			std::vector<int> digits;
			int max0_pos = -1;
			int max0_srch_pos = -1;
			for (int b = 0; b < 12; b++)
			{
				int max0 = -1;
				for (int ix = bank.size() - 1 - (11 - b); ix > max0_srch_pos; ix--)
				{
					char c = bank[ix] - '0';
					if (max0 <= c)
					{
						max0 = c;
						max0_pos = ix;
					}
				}
				max0_srch_pos = max0_pos;
				digits.push_back(max0);
			}
			uint64_t temp = 0;
			int p = 0;
			for (int d = digits.size() - 1; d >= 0; d--)
			{
				temp += digits[d] * std::pow(10, p++);
			}
			max_joltage += temp;
		}

		// 172886048065379

		__debugbreak();
		return 0;
	}

}