#include <string>
#include <vector>
#include <sstream>
#include <fstream>
#include <cassert>
#include <algorithm>
#include <array>
#include <iostream>
#include <set>
#include <map>
#include <cmath>
#include <unordered_map>
#include <unordered_set>
#include <numeric>

// RUN THIS IN RELEASE MODE!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!
// RUN THIS IN RELEASE MODE!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!
// RUN THIS IN RELEASE MODE!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!
// RUN THIS IN RELEASE MODE!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!
// RUN THIS IN RELEASE MODE!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!

namespace std {
	template<>
	struct hash<std::vector<int>> {
		//size_t operator()(const std::vector<int>& v) const {
		//	size_t seed = v.size(); // Start with the size of the vector
		//	for (int i : v) {
		//		seed ^= std::hash<int>()(i) + 0x9e3779b9 + (seed << 6) + (seed >> 2);
		//	}
		//	return seed;
		//}
		size_t operator()(const std::vector<int>& v) const {
			size_t seed = 1;
			for (int i : v) {
				seed *= i;
			}
			return seed;
		}
	};
} // namespace std

namespace day10b_3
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

		struct eq
		{
			std::vector<int> buttons;
			int count;
		};

		struct machine_data
		{
			std::string indicators;
			std::string indicators_ref;
			std::vector<std::vector<int>> buttons; // [button_index][wiring_index] -> joltage_index
			std::vector<int> joltages;
			std::vector<int> joltages_ref;
			//std::unordered_set<int> buttons_pressed;
			//int pre_presses;

			std::vector<eq> constraint_eq; // [joltage_slot][button_index] -> enabled
		};

		std::vector<machine_data> machines;
		for (int i = 0; i < values.size(); i++)
		{
			machine_data data{};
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
				data.joltages_ref.push_back(v);
				data.joltages.push_back(0);
			}
			machines.push_back(data);
		}

		// -------------------------------------------------------
		// -------------------------------------------------------

		// build the basic starting equations
		for (auto& m : machines)
		{
			m.constraint_eq.resize(m.joltages_ref.size());
			for (int i = 0; i < m.joltages_ref.size(); i++)
			{
				m.constraint_eq[i].count = m.joltages_ref[i];
				m.constraint_eq[i].buttons.resize(m.buttons.size());
			}
			for (int j = 0; j < m.buttons.size(); j++)
			{
				auto& b = m.buttons[j];
				for (int k = 0; k < b.size(); k++)
				{
					int p = b[k];
					m.constraint_eq[p].buttons[j] = 1;
				}
			}
		}

		for (auto& m : machines)
		{

			// plug equations in to eachother for simpler equations
			//for (int q = 0; q < 3; q++)
			int prev_equation_count = -1;
			while (true)
			{
				std::vector<eq> joltage_eqs_temp;
				for (int i = 0; m.constraint_eq.size() && i < m.constraint_eq.size() - 1; i++)
				{
					for (int j = i + 1; j < m.constraint_eq.size(); j++)
					{
						int Aunmatched = 0;
						int Bunmatched = 0;

						int AddMatches = 0;
						int SubMatches = 0;

						auto& A = m.constraint_eq[i];
						auto& B = m.constraint_eq[j];

						for (int k = 0; k < A.buttons.size(); k++)
						{
							int button_a = A.buttons[k];
							int button_b = B.buttons[k];
							if (!!button_a == 1 && !button_b)
							{
								//  1 0
								// -1 0
								Aunmatched++;
							}
							else if (!!button_b == 1 && !button_a)
							{
								// 0  1
								// 0 -1
								Bunmatched++;
							}
							else if (button_a == 1 && button_b == 1 || button_a == -1 && button_b == -1)
							{
								//  1  1
								// -1 -1
								SubMatches++;
							}
							else if (button_a == 1 && button_b == -1 || button_a == -1 && button_b == 1)
							{
								//  1 -1
								// -1  1
								AddMatches++;
							}
							else if (!button_a && !button_b)
							{
								// 0 0
							}
							else
							{
								// sanity check
								assert(0);
							}
						}

						if (AddMatches && SubMatches)
						{
							// non-one coefficient case
						}
						else if (AddMatches && AddMatches < Aunmatched && AddMatches < Bunmatched ||
							SubMatches && SubMatches < Aunmatched && SubMatches < Bunmatched)
						{
							// there are fewer matches than either A or B's unmatches
							// which would cause there to be more unknowns than you started with
						}
						else if (Aunmatched + Bunmatched > 2) // TOGGLE THIS VALUE IF YOU RUN OUT OF MEMORY!!! 2, 3, 4
						{

						}
						else
						{
							eq src;
							eq dst;
							if (Aunmatched <= Bunmatched)
							{
								src = A;
								dst = B;
							}
							else
							{
								src = B;
								dst = A;
							}
							if (AddMatches)
							{
								for (int k = 0; k < src.buttons.size(); k++)
								{
									dst.buttons[k] += src.buttons[k];
								}
								dst.count += src.count;
							}
							else
							{
								for (int k = 0; k < src.buttons.size(); k++)
								{
									dst.buttons[k] -= src.buttons[k];
								}
								dst.count -= src.count;
								if (dst.count < 0)
								{
									dst.count = -dst.count;
									for (int k = 0; k < src.buttons.size(); k++)
									{
										dst.buttons[k] = -dst.buttons[k];
									}
								}
							}
							joltage_eqs_temp.push_back(dst);
						}

					}
				}
				m.constraint_eq.insert(m.constraint_eq.end(), joltage_eqs_temp.begin(), joltage_eqs_temp.end());

				// deduplicate redundant equations

				// vector -> set
				std::unordered_map<std::vector<int>, int> dedupe;
				for (int i = 0; i < m.constraint_eq.size(); i++)
				{
					auto& bs = m.constraint_eq[i].buttons;
					int ct = m.constraint_eq[i].count;
					auto it = dedupe.find(bs);
					if (it == dedupe.end())
					{
						dedupe[bs] = ct;
					}
					else
					{
						// if the equations are not exactly the same then you made a mistake
						assert(it->second == ct);
						it->second = std::min(it->second, ct);
					}

				}

				// set -> vector
				m.constraint_eq.clear();
				for (auto& d : dedupe)
				{
					eq w;
					w.buttons = d.first;
					w.count = d.second;
					m.constraint_eq.push_back(w);
				}

				if (prev_equation_count < m.constraint_eq.size())
				{
					prev_equation_count = m.constraint_eq.size();
					continue;
				}
				break;
			}
		}

		//__debugbreak();

		// -----------------------------------------------------------
		// -----------------------------------------------------------


		auto quick_joltage_check = [](const machine_data& m, const std::vector<int>& button_state) -> auto {
			// calculate the joltage levels from all the button presses
			auto joltage_levels = std::vector<int>(m.joltages_ref.size());
			for (int i = 0; i < button_state.size(); i++)
			{
				int count = button_state[i];
				const std::vector<int>& b = m.buttons[i];
				for (int k = 0; k < b.size(); k++)
				{
					int p = b[k];
					joltage_levels[p] += count;
				}
			}
			return joltage_levels;
		};

		struct button_state_check
		{
			std::vector<int> joltage_levels;
			std::vector<int> available_buttons;
			std::vector<int> best_equation;

			bool joltages_over;
			bool joltages_complete;
			bool constraints_valid;
			bool constraints_complete;
		};
		auto button_state_check_func = [](const machine_data& m, const std::vector<int>& button_state) -> button_state_check {

			button_state_check result;

			// calculate the joltage levels from all the button presses
			result.joltage_levels = std::vector<int>(m.joltages_ref.size());
			for (int i = 0; i < button_state.size(); i++)
			{
				int count = button_state[i];
				const std::vector<int>& b = m.buttons[i];
				for (int k = 0; k < b.size(); k++)
				{
					int p = b[k];
					result.joltage_levels[p] += count;
				}
			}

			// if joltage levels are maxed, then disable all buttons that increment that joltage slot
			result.available_buttons = std::vector<int>(m.buttons.size(), 1);
			result.joltages_over = false;
			result.joltages_complete = true;
			for (int i = 0; i < m.joltages_ref.size(); i++)
			{
				int joltage_remaining = m.joltages_ref[i] - result.joltage_levels[i];
				if (joltage_remaining > 0)
				{
					// not dead yet
					result.joltages_complete = false;
				}
				if (joltage_remaining < 0)
				{
					// if it went over then we pressed too many buttons, we can't recover
					// because that would be 2 extra button presses beyond what's needed
					result.joltages_over = true;
				}
				if (joltage_remaining <= 0)
				{
					// if all joltages take this path then we're finished
					for (int j = 0; j < m.buttons.size(); j++)
					{
						const std::vector<int>& b = m.buttons[j];
						for (int k = 0; k < b.size(); k++)
						{
							int p = b[k];
							if (p == i)
							{
								result.available_buttons[j] = 0;
								break;
							}
						}
					}
				}
			}

			// exclude buttons belonging to a satisfied constraint from being selected in a different constraint
			for (int j = 0; j < m.constraint_eq.size(); j++) // check each constraint
			{
				bool difference_equation = false;
				int sub_total = 0;
				for (int k = 0; k < m.constraint_eq[j].buttons.size(); k++) // for each button in constraint j
				{
					int button_type = m.constraint_eq[j].buttons[k];
					sub_total += button_state[k] * button_type; // how many times temp presses button k
					if (button_type == -1)
					{
						difference_equation = true;
					}
				}
				if (difference_equation)
					continue;
				int remaining = m.constraint_eq[j].count - sub_total;
				if (remaining == 0)
				{
					for (int k = 0; k < m.constraint_eq[j].buttons.size(); k++) // for each button in constraint j
					{
						int button_type = m.constraint_eq[j].buttons[k];
						if (button_type != 0)
						{
							result.available_buttons[k] = 0;
						}
					}
				}
			}

			// check if any constraints are being violated
			result.constraints_valid = true;
			result.constraints_complete = true;
			int fewest_unsolved_parameters = INT_MAX;
			int smallest_solution_tiebreak = INT_MAX;

			for (int j = 0; j < m.constraint_eq.size(); j++) // check each constraint
			{
				bool button_available = false;
				bool difference_equation = false;
				int sub_total = 0;
				int parameter_count = 0;

				for (int k = 0; k < m.constraint_eq[j].buttons.size(); k++) // for each button in constraint j
				{
					int button_type = m.constraint_eq[j].buttons[k];
					if (button_type == -1)
					{
						difference_equation = true;
					}
					if (button_type == 1)
					{
						parameter_count++;
					}
					sub_total += button_state[k] * button_type; // how many times temp presses button k

					// does this constraint have at least one button that can still be pressed?
					// note: only positive buttons can be pressed
					if (button_type == 1 && result.available_buttons[k])
					{
						button_available = true;
					}
				}

				if (sub_total != m.constraint_eq[j].count && !difference_equation && !button_available)
				{
					result.constraints_complete = false;
					result.constraints_valid = false;
					break;
				}

				if (button_available)
				{
					if (difference_equation)
					{
						int remaining = m.constraint_eq[j].count - sub_total;

						// HUGE BUG!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!
						// if remaining is positive then that means that we need sub_total to be larger
						// which means we need more positive values because there are too many negatives
						if (remaining > 0)
						{
							result.constraints_complete = false;

							if (fewest_unsolved_parameters > parameter_count)
							{
								fewest_unsolved_parameters = parameter_count;
								result.best_equation = m.constraint_eq[j].buttons;
							}
						}
					}
					else
					{
						int remaining = m.constraint_eq[j].count - sub_total;

						// too many presses according to constraint j
						if (remaining < 0)
						{
							result.constraints_complete = false;
							result.constraints_valid = false;
							break;
						}

						// not enough presses according to constraint j
						if (remaining > 0)
						{
							result.constraints_complete = false;

							if (fewest_unsolved_parameters >= parameter_count)
							{
								fewest_unsolved_parameters = parameter_count;
								result.best_equation = m.constraint_eq[j].buttons;
							}
						}
					}
				}

			}
			return result;
		};

		// -----------------------------------------------------------
		// -----------------------------------------------------------

		int total_button_presses = 0;
		for (int machine_num = 133; machine_num < machines.size(); machine_num++)
		{
			auto& m = machines[machine_num];
			std::cout << "begin machine #" << machine_num << '\n';
			std::vector<int> button_spec;
			std::unordered_map<std::vector<int>, int> button_presses;
			std::unordered_map<std::vector<int>, int> button_presses_temp;
			std::unordered_map<std::vector<int>, int> joltages_copies;

			std::vector<int> button_starting(m.buttons.size());
			int button_press_count = 0;

			// generate the starting button pattern
			for (int j = 0; j < m.constraint_eq.size(); j++) // check each constraint
			{
				int num_buttons_per_constraint = 0;
				int button_index_if_singluar = -1;
				bool use_this_equation = true;
				for (int k = 0; k < m.constraint_eq[j].buttons.size(); k++) // for each button in constraint j
				{
					int button_type = m.constraint_eq[j].buttons[k];
					if (button_type == -1)
					{
						use_this_equation = false;
						break;
					}
					if (button_type) // if button k is part of constraint j
					{
						num_buttons_per_constraint++;
						button_index_if_singluar = k;
					}
				}
				if (use_this_equation && num_buttons_per_constraint == 1)
				{
					button_starting[button_index_if_singluar] += m.constraint_eq[j].count;
					button_press_count += m.constraint_eq[j].count;
				}
			}


			std::cout << "\tstarting press #" << button_press_count << '\n';

			button_presses[button_starting];
			bool complete = false;
			while (true)
			{
				std::cout << "\t\tpress #" << button_press_count << " size: " << button_presses.size() << '\n';

				for (auto& b : button_presses)
				{
					{
						auto test = quick_joltage_check(m, b.first);
						auto it2 = joltages_copies.find(test);
						if (it2 != joltages_copies.end())
						{
							continue;
						}
						joltages_copies[test];
					}

					auto info = button_state_check_func(m, b.first);

					if (!info.constraints_valid)
					{
						continue;
					}
					if (info.joltages_over)
					{
						continue;
					}
					if (info.constraints_complete || info.joltages_complete)
					{
						complete = true;
						button_spec = b.first;
						break;
					}

					for (int i = 0; i < static_cast<int>(b.first.size()); i++)
					{
						if (info.best_equation[i] != 1)
							continue;
						if (info.available_buttons[i] != 1)
							continue;
						std::vector<int> temp = b.first;

						temp[i]++;

						button_presses_temp[temp];
					}
				}
				if (complete)
				{
					break;
				}
				if (button_presses_temp.size() == 0)
					__debugbreak();

				button_press_count++;
				button_presses = button_presses_temp;
				button_presses_temp.clear();
				joltages_copies.clear();
			}
			std::cout << "\tending press #" << button_press_count << '\n';
			total_button_presses += button_press_count;
			//__debugbreak();
		}
		std::cout << "final answer: " << total_button_presses << "\n\n";

		__debugbreak();
		__debugbreak();
		__debugbreak();
		__debugbreak();
		return 0;
	}

}