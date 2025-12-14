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

// one machine per line
// 1. indicator light diagram []
// 2. button wiring schematics ()
// 3. joltage requirements {}

// indicator light must match those in the diagram
// . means off
// # means on
// all indicator lights are initially off

// you can toggle a light by pressing a button
// each button lists which indicator lights it toggles
// 0 is the first light, an so on

// determine the fewest total presses required to correctly configure all indicator lights

// example solution: 2 + 3 + 2 = 7

// need some kind of transition thing where we know where we were and where it takes us
// so that we know the fewest number of clicks that we need to get to a particular state


namespace day10a
{
	int main()
	{
		// BEGIN BOILERPLATE
		std::string input0;
		//std::ifstream ifile("day10_sample.txt");
		std::ifstream ifile("day10.txt");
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

		struct machine_data
		{
			std::string indicators;
			std::string indicators_ref;
			std::vector<std::vector<int>> buttons;
			std::vector<int> joltages;
		};

		std::vector<machine_data> machines;
		for (int i = 0; i < values.size(); i++)
		{
			machine_data data;
			std::istringstream iss{ values[i] };
			char c;
			int v;
			iss >> c;
			assert(c == '[');
			while (true)
			{
				iss >> c;
				if (c == ']')
					break;
				data.indicators.push_back('.');
				if (c == '.')
				{
					data.indicators_ref.push_back(c);
				}
				else if (c == '#')
				{
					data.indicators_ref.push_back(c);
				}
				else
				{
					assert(0);
				}
			}
			while (true)
			{
				iss >> c;
				if (c == '{')
					break;
				assert(c == '(');
				data.buttons.emplace_back();
				while (true)
				{
					iss >> c;
					if (c == ')')
						break;
					iss.putback(c);
					iss >> v;
					iss >> c;
					if (c != ',')
						iss.putback(c);
					data.buttons.back().push_back(v);
				}
			}
			assert(c == '{');
			while (true)
			{
				iss >> c;
				if (c == '}')
					break;
				iss.putback(c);
				iss >> v;
				iss >> c;
				if (c != ',')
					iss.putback(c);
				data.joltages.push_back(v);
			}
			machines.push_back(data);
		}

		int total_press_count = 0;
		for (int i = 0; i < machines.size(); i++)
		{
			auto& m = machines[i];
			std::unordered_map<std::string, int> states;
			states[m.indicators] = 0;
			while (true)
			{
				bool new_state = false;
				std::unordered_map<std::string, int> states_temp = states;
				for (auto state : states)
				{
					int press_count = state.second;
					for (int j = 0; j < m.buttons.size(); j++)
					{
						std::string temp_state = state.first;
						auto& b = m.buttons[j];
						for (int k = 0; k < b.size(); k++)
						{
							auto p = b[k];
							char& c = temp_state[p];
							if (c == '.')
							{
								c = '#';
							}
							else if (c == '#')
							{
								c = '.';
							}
							else
							{
								assert(0);
							}
						}
						if (states_temp.find(temp_state) == states_temp.end())
						{
							states_temp[temp_state] = INT_MAX;
						}
						if (states_temp[temp_state] > press_count + 1)
						{
							new_state = true;
							states_temp[temp_state] = press_count + 1;
						}
					}
				}
				states = states_temp;
				if (!new_state)
				{
					auto t = states_temp.find(m.indicators_ref);
					assert(t != states_temp.end());
					total_press_count += t->second;
					break;
				}
			}
			
			//__debugbreak();

		}


		__debugbreak();
		return 0;
	}

}