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

namespace day11a
{
	int main()
	{
		// BEGIN BOILERPLATE
		std::string input0;
		//std::ifstream ifile("day11_sample.txt");
		std::ifstream ifile("day11.txt");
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

		std::unordered_map<std::string, std::vector<std::string>> graph;

		for (auto& v : values)
		{
			std::istringstream iss{ v };
			std::string input_name;
			iss >> input_name;
			input_name.pop_back();

			std::vector<std::string> outputs;
			while (!iss.eof())
			{
				std::string output_name;
				iss >> output_name;
				outputs.push_back(output_name);
			}

			graph[input_name] = outputs;
		}

		std::queue<decltype(graph)::value_type> nodes;
		nodes.push(*graph.find("you"));
		int output_count = 0;
		while (nodes.size())
		{
			auto n = nodes.front();
			nodes.pop();
			for (auto& p : n.second)
			{
				if (p == "out")
				{
					output_count++;
				}
				else
				{
					nodes.push(*graph.find(p));
				}
			}
		}
	

		__debugbreak();
		return 0;
	}

}