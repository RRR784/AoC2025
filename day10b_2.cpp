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

//------------------------------------------------------------
// part 1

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

//------------------------------------------------------------
// part2

// ignore the indicator light diagrams
// there is one counter per joltage requirement, they are all initally set to zero
// each button indicates the counter it affects
// the counter is increased by one each time

// fewest total presses to configure each machine's joltage level

// example solution: 10 + 12 + 11 = 33

// we can look at the data and see that for some buttons they are the only ones that change a joltage level
// thus we can say that some buttons must be pressed EXACTLY that many times, no more and no less
// and then we just have to deduce how many times to press the remaining buttons to get the answer

// for any given state
// we can multiply the state by X
// and then multiply the number of button presses by the same X
// wont work there are primes

// we can take it one at a time
// if there are X ways to press 3 buttons 28 times
// then out of those combinations which one produces "good" values in the other slots?

// if we want to minimize the number of button presses
// then we want to maximally press the button that increases the overall joltage the most on each press
// for example one button might overall increase the joltage by 6 and another one only by 2
// we would want to press the +6 the most amount of times before we press the +2 button

// okay we only try to increment one button type at a time up to it's limit
// when that button is pressed to its limit then it's locked out and we might be constrained/forced to press the remaning buttons exactly enought times to the limit etc
// that can get us pretty close and then brute force the last little bit

// there are a couple ideas that I am balancing:
// -> favor the individual buttons that have the highest joltage per press
// -> fill a single joltage slot to max, which eliminates other buttons that use that joltage slot
// -> eliminiate buttons such that there is only one button left to fill another joltage slot

// 1. favor buttons with the most joltage slots
// 2. favor buttons that don't share a voltage slot with other buttons
// 3. favor joltage slots with small values

// we need a way to fill the favored slots up with some kind of permutation
// and then quickly fill in the constrained slots when those buttons are eliminiated

// NP-hard
// the problem is obviously that we need to discard most of the branches
// the trick is which herusistic do we use to discard?
// how about we discard to 50% of the branches with the smallest  joltage for the same number of clicks

namespace std {
	template<>
	struct hash<std::vector<int>> {
		size_t operator()(const std::vector<int>& v) const {
			size_t seed = v.size(); // Start with the size of the vector
			for (int i : v) {
				seed ^= std::hash<int>()(i) + 0x9e3779b9 + (seed << 6) + (seed >> 2);
			}
			return seed;
		}
	};
} // namespace std

namespace day10b_2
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

			std::vector<eq> joltage_eqs; // [joltage_slot][button_index] -> enabled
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

		// for each machine
		// for each joltage slot
		// we have an array where the index is the button index and the value is if that button has an effect
		// and we have a constant coefficient that says what number we need to get when we add the button presses

		for (auto& m : machines)
		{
			m.joltage_eqs.resize(m.joltages_ref.size());
			for (int i = 0; i < m.joltages_ref.size(); i++)
			{
				m.joltage_eqs[i].count = m.joltages_ref[i];
				m.joltage_eqs[i].buttons.resize(m.buttons.size());
			}
			for (int j = 0; j < m.buttons.size(); j++)
			{
				auto& b = m.buttons[j];
				for (int k = 0; k < b.size(); k++)
				{
					int p = b[k];
					m.joltage_eqs[p].buttons[j] = 1;
				}
			}
		}

		// now figure if there are any equations that can be swapped in directly
		// if there is one joltage level that is parallel with another we can take out the overlapping buttons and subtract the count
		// to get a smaller system of equations
		// man this is so weird.
		// so you can have a situation where a constraint is less strict than another constraint??
		//		well you can have one joltage slot limit a button by X
		//		and a different joltage slot limit button by Y
		//		and Y can be less or greater than X
		//		and you want to make sure you keep the smaller one

		for (auto& m : machines)
		{

			for (int q = 0; q < 3; q++)
			{
				std::vector<eq> joltage_eqs_temp;
				for (int i = 0; m.joltage_eqs.size() && i < m.joltage_eqs.size() - 1; i++)
				{
					for (int j = i + 1; j < m.joltage_eqs.size(); j++)
					{
						int Aunmatched = 0;
						int Bunmatched = 0;

						int AddMatches = 0;
						int SubMatches = 0;

						auto& A = m.joltage_eqs[i];
						auto& B = m.joltage_eqs[j];

						bool first_order = true;
						for (int k = 0; k < A.buttons.size(); k++)
						{
							int button_a = A.buttons[k];
							int button_b = B.buttons[k];
							if (!!button_a == 1 && !button_b)
							{
								Aunmatched++;
							}
							else if (!!button_b == 1 && !button_a)
							{
								Bunmatched++;
							}
							else if (button_a == 1 && button_b == 1 || button_a == -1 && button_b == -1)
							{
								SubMatches++;
							}
							else if (button_a == 1 && button_b == -1 || button_a == -1 && button_b == 1)
							{
								AddMatches++;
							}
							else if (!button_a && !button_b)
							{
								
							}
							else
							{
								assert(0);
								first_order = false;
								break;
							}
						}
						if (!first_order)
							continue;

						if (AddMatches && SubMatches)
						{
							// edge case...
						}
						else if (AddMatches && AddMatches <= Aunmatched + Bunmatched)
						{

						}
						else if (SubMatches && SubMatches <= Aunmatched + Bunmatched)
						{

						}
						else if (Aunmatched + Bunmatched > 3)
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
				m.joltage_eqs.insert(m.joltage_eqs.end(), joltage_eqs_temp.begin(), joltage_eqs_temp.end());


				// deduplicate and keep the most strict limit
				std::unordered_map<std::vector<int>, int> dedupe;
				for (int i = 0; i < m.joltage_eqs.size(); i++)
				{
					auto& bs = m.joltage_eqs[i].buttons;
					int ct = m.joltage_eqs[i].count;
					auto it = dedupe.find(bs);
					if (it == dedupe.end())
					{
						dedupe[bs] = ct;
					}
					else
					{
						assert(it->second == ct);
						it->second = std::min(it->second, ct);
					}

				}
				m.joltage_eqs.clear();
				for (auto& d : dedupe)
				{
					eq w;
					w.buttons = d.first;
					w.count = d.second;
					m.joltage_eqs.push_back(w);
				}

			}

		}

		__debugbreak();

		// for some reason I had believed that the equalities would automatically validate for me if a single joltage was over it's limit
		// but apparently that is not the case, i mean obviously not right? if a + b = 100 and we test a == 100 then eveything is OK
		// except that will probably be over the joltage limit for the slots affected by a... but we didn't check that yet
		auto calc_joltage_from_buttons = [](machine_data& m, const std::vector<int>& button_state) -> std::vector<int> {
			std::vector<int> result(m.joltages_ref.size());
			for (int i = 0; i < button_state.size(); i++)
			{
				int b = button_state[i];
				for (int j = 0; j < m.buttons[i].size(); j++)
				{
					result[j] += b;
				}
			}
			return result;
		};
		auto valid_joltage_from_buttons = [&calc_joltage_from_buttons](machine_data& m, const std::vector<int>& button_state) -> bool {
			auto j = calc_joltage_from_buttons(m, button_state);
			for (int i = 0; i < m.joltages_ref.size(); i++)
			{
				if (j[i] > m.joltages_ref[i])
					return false;
			}
			return true;
		};

		struct button_info
		{
			bool valid = true;
			bool complete = true;
		};
		auto validate_buttons = [](machine_data& m, const std::vector<int>& button_state) -> button_info {
			button_info info{};
			for (int j = 0; j < m.joltage_eqs.size(); j++) // check each constraint
			{
				bool difference_equation = false;
				int sub_total = 0;
				for (int k = 0; k < m.joltage_eqs[j].buttons.size(); k++) // for each button in constraint j
				{
					int button_type = m.joltage_eqs[j].buttons[k];
					if (button_type == -1)
					{
						difference_equation = true;
					}
					sub_total += button_state[k] * button_type; // how many times temp presses button k
				}

				if (difference_equation)
				{
					// difference equations cannot be tested for validity
					if (sub_total != m.joltage_eqs[j].count)
					{
						info.complete = false;
					}
				}
				else
				{
					// too many presses according to constraint j
					if (sub_total > m.joltage_eqs[j].count)
					{
						info.valid = false;
						info.complete = false;
						return info;
					}

					// not enough presses according to constraint j
					if (sub_total < m.joltage_eqs[j].count)
					{
						info.complete = false;
					}
				}

			}
			return info;
		};

		// return the buttons that you should press on this button_state
		// 1. has the fewest unsolved parameters
		// 2. has the smallest solution if there is a tie
		auto best_equation = [](machine_data& m, const std::vector<int>& button_state) -> std::vector<int> {

			int fewest_unsolved_parameters = INT_MAX;
			int smallest_solution_tiebreak = INT_MAX;
			std::vector<int> buttons_to_solve;

			for (int j = 0; j < m.joltage_eqs.size(); j++) // check each constraint
			{
				int parameter_count = 0;
				int sub_total = 0;
				bool difference_equation = false;

				for (int k = 0; k < m.joltage_eqs[j].buttons.size(); k++) // for each button in constraint j
				{
					int button_type = m.joltage_eqs[j].buttons[k];
					if (button_type == -1)
					{
						difference_equation = true;
					}

					if (button_type) // if button k is part of constraint j
					{
						parameter_count++;
						sub_total += button_state[k] * button_type; // how many times temp presses button k
					}
				}
				if (difference_equation)
				{
					if (sub_total != m.joltage_eqs[j].count)
					{
						// this one is unsolved
						int remaining = std::abs(m.joltage_eqs[j].count - sub_total);
						if (fewest_unsolved_parameters > parameter_count)
						{
							fewest_unsolved_parameters = parameter_count;
							smallest_solution_tiebreak = remaining;
							buttons_to_solve = m.joltage_eqs[j].buttons;
						}
						else if (fewest_unsolved_parameters == parameter_count)
						{
							if (smallest_solution_tiebreak > remaining)
							{
								fewest_unsolved_parameters = parameter_count;
								smallest_solution_tiebreak = remaining;
								buttons_to_solve = m.joltage_eqs[j].buttons;
							}
						}
					}
				}
				else
				{
					if (sub_total > m.joltage_eqs[j].count) // too many presses according to constraint j
					{
						// this one is invalid
						//assert(0);
						__debugbreak();
						return {};
					}
					if (sub_total < m.joltage_eqs[j].count)
					{
						// this one is unsolved
						int remaining = m.joltage_eqs[j].count - sub_total;
						if (fewest_unsolved_parameters > parameter_count)
						{
							fewest_unsolved_parameters = parameter_count;
							smallest_solution_tiebreak = remaining;
							buttons_to_solve = m.joltage_eqs[j].buttons;
						}
						else if (fewest_unsolved_parameters == parameter_count)
						{
							if (smallest_solution_tiebreak > remaining)
							{
								fewest_unsolved_parameters = parameter_count;
								smallest_solution_tiebreak = remaining;
								buttons_to_solve = m.joltage_eqs[j].buttons;
							}
						}
					}
				}
				if (sub_total == m.joltage_eqs[j].count)
				{
					// this one is solved, keep going because it might have an unsolved parameter
					//assert(0);
					//return {};
				}
			}
			assert(buttons_to_solve.size());
			return buttons_to_solve;
		};

		int total_button_presses = 0;
		int machine_num = 0;
		for (auto& m : machines)
		{
			std::cout << "begin machine #" << machine_num++ << '\n';
			std::vector<int> button_spec;
			std::unordered_map<std::vector<int>, int> button_presses;
			std::unordered_map<std::vector<int>, int> button_presses_temp;

			std::vector<int> button_starting(m.buttons.size());
			int button_press_count = 0;

			// generate the starting button pattern
			for (int j = 0; j < m.joltage_eqs.size(); j++) // check each constraint
			{
				int num_buttons_per_constraint = 0;
				int button_index_if_singluar = -1;
				bool use_this_equation = true;
				for (int k = 0; k < m.joltage_eqs[j].buttons.size(); k++) // for each button in constraint j
				{
					int button_type = m.joltage_eqs[j].buttons[k];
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
					button_starting[button_index_if_singluar] += m.joltage_eqs[j].count;
					button_press_count += m.joltage_eqs[j].count;
				}
			}


			std::cout << "\tstarting press #" << button_press_count << '\n';

			button_presses[button_starting];
			bool complete = true;
			while (true)

			{
				button_press_count++;
				std::cout << "\t\tpress #" << button_press_count << " size: " << button_presses.size() << '\n';
				for (auto& b : button_presses)
				{

					auto debug_joltage_state = calc_joltage_from_buttons(m, b.first);

					// first check the node (solved edge case)
					button_info info = validate_buttons(m, b.first);

					bool joltage_valid = valid_joltage_from_buttons(m, b.first);
					if (!joltage_valid)
					{
						__debugbreak();
						continue;
					}

					assert(info.valid);
					if (info.complete)
					{
						button_press_count--;
						complete = true;
						button_spec = b.first;
						break;
					}

					std::vector<int> buttons_to_solve = best_equation(m, b.first);
					// then check each branch
					for (int i = 0; i < static_cast<int>(b.first.size()); i++)
					{
						if (!buttons_to_solve[i])
							continue;
						if (buttons_to_solve[i] == -1)
							continue;

						std::vector<int> temp = b.first;

						temp[i]++;

						auto debug_joltage_state2 = calc_joltage_from_buttons(m, temp);

						bool joltage_valid = valid_joltage_from_buttons(m, temp);
						if (!joltage_valid)
							continue;

						auto it = button_presses_temp.find(temp);
						if (it != button_presses_temp.end())
						{
							continue;
						}

						button_info info = validate_buttons(m, temp);
						complete = info.complete;
						bool valid = info.valid;

						if (!valid) // too many presses according to constraint j
						{
							continue;
						}
						if (valid)
						{
							button_presses_temp[temp];
						}
						if (complete)
						{
							button_spec = temp;
							break;
						}
					}
					if (complete)
					{
						break;
					}
				}
				if (complete)
				{
					break;
				}
				if (button_presses_temp.size() == 0)
					__debugbreak();

				button_presses = button_presses_temp;
				button_presses_temp.clear();
			}
			std::cout << "\tending press #" << button_press_count << '\n';
			total_button_presses += button_press_count;
			__debugbreak();
		}
		std::cout << "final answer: " << total_button_presses << "\n\n";

		__debugbreak();

		struct process_state_result2
		{
			bool dead = false;
			std::vector<int> next_buttons;
		};

		// just check the button and joltage states but don't try to solve it
		auto process_state2 = [](machine_data& machine, const std::vector<int>& joltage_state) -> process_state_result2
		{
			process_state_result2 result;
			std::vector<int> button_state = std::vector<int>(machine.buttons.size(), 1);
			std::vector<int> joltage_remaining(joltage_state.size());
			bool needs_joltage = false;


			int min_joltage = INT_MAX; // SWAP 1
			//int min_joltage = INT_MIN;
			int min_joltage_index = -1;

			for (int i = 0; i < joltage_state.size(); i++)
			{
				int joltage_needed = machine.joltages_ref[i];
				int joltage_current = joltage_state[i];
				joltage_remaining[i] = joltage_needed - joltage_current;

				// base case, keep going
				if (joltage_remaining[i] > 0)
				{
					if (machine.joltages_ref[i] < min_joltage) // SWAP 2
						//if (machine.joltages_ref[i] > min_joltage)
					{
						min_joltage = machine.joltages_ref[i];
						min_joltage_index = i;
					}
					needs_joltage = true;
				}
				// maxed out joltage, disable any button that would increment it further
				else if (joltage_remaining[i] == 0)
				{
					for (int j = 0; j < machine.buttons.size(); j++)
					{
						std::vector<int>& b = machine.buttons[j];
						for (int k = 0; k < b.size(); k++)
						{
							int p = b[k];
							if (p == i)
							{
								button_state[j] = 0;
								break;
							}
						}
					}
				}
				// too much joltage, we should have disabled the button before we got here
				else if (joltage_remaining[i] < 0)
				{
					assert(0);
					result.dead = true;
					return result;
				}
			}

			int available_buttons = 0;
			for (int i = 0; i < button_state.size(); i++)
			{
				if (button_state[i])
				{
					auto& b = machine.buttons[i];
					for (int k = 0; k < b.size(); k++)
					{
						if (b[k] == min_joltage_index)
						{
							result.next_buttons.push_back(i);
							available_buttons++;
							break;
						}
					}
				}
			}

			// needs joltage but we don't have any buttons left
			if (needs_joltage && !available_buttons)
			{
				result.dead = true;
				return result;
			}

			return result;
		};


		struct process_state_result
		{
			std::vector<int> joltage_state;
			std::vector<int> button_state;
			int press_count = 0;
			bool dead = false;
			std::vector<int> next_buttons;
		};
		// this is the original full solver
		// the first available solution is not guaranteed to be the fewest clicks except on the first iteration from empty state
		//std::unordered_map<std::vector<int>, process_state_result> state_cache;
		auto process_state = [](machine_data& machine, const std::vector<int>& joltage_state) -> process_state_result
		{
			//auto it = state_cache.find(joltage_state);
			//if (it != state_cache.end())
			//	return it->second;
			process_state_result result;
			result.joltage_state = joltage_state;
			result.button_state = std::vector<int>(machine.buttons.size(), 1);
			std::vector<int> joltage_remaining(result.joltage_state.size());

			while (true)
			{
				bool finished = true;

				// first figure out which joltage slots are maxed out
				// then disable any buttons that use that joltage slot
				for (int i = 0; i < result.joltage_state.size(); i++)
				{
					int joltage_needed = machine.joltages_ref[i];
					int joltage_current = result.joltage_state[i];
					joltage_remaining[i] = joltage_needed - joltage_current;

					// we maxed out one joltage slot with it's only button
					// which in turned caused this joltage slot to go over... its dead
					if (joltage_remaining[i] < 0)
					{
						result.dead = true;
						//state_cache[joltage_state] = result;
						return result;
					}
					if (joltage_remaining[i] == 0)
					{
						for (int j = 0; j < machine.buttons.size(); j++)
						{
							std::vector<int>& b = machine.buttons[j];
							for (int k = 0; k < b.size(); k++)
							{
								int p = b[k];
								if (p == i)
								{
									result.button_state[j] = 0;
									break;
								}
							}
						}
					}
				}

				// then figure out for each joltage slot, how many buttons are available for it
				std::unordered_map<int, int> joltage_mappings;
				std::unordered_map<int, int> joltage_mappings_buttons;
				for (int j = 0; j < machine.buttons.size(); j++)
				{
					if (result.button_state[j])
					{
						auto& b = machine.buttons[j];
						for (int k = 0; k < b.size(); k++)
						{
							auto p = b[k];
							joltage_mappings[p]++;
							joltage_mappings_buttons[p] = j;
						}
					}
				}

				// then any joltage slot that only has a single button is maxed out with that button
				for (auto& j : joltage_mappings)
				{
					if (j.second == 1)
					{
						finished = false;
						int button = joltage_mappings_buttons[j.first];
						if (result.button_state[button])
						{
							result.press_count += joltage_remaining[j.first];
							auto& button_mapping = machine.buttons[button];
							for (auto& ix : button_mapping)
							{
								result.joltage_state[ix] += joltage_remaining[j.first];
							}
						}
						result.button_state[button] = 0;
					}
				}
				if (finished)
					break;

				// then we have to disable buttons that we just maxed out, it's a LOOP
			}

			// did we just solve it?
			bool finished = true;
			for (int i = 0; i < joltage_remaining.size(); i++)
			{
				if (joltage_remaining[i] > 0)
				{
					finished = false;
				}
			}
			if (finished)
			{
				//state_cache[joltage_state] = result;
				return result;
			}


			// figure out which remaining joltages have the lowest overall ref
			int min_joltage = INT_MAX;
			int min_joltage_index = INT_MAX;
			for (int i = 0; i < joltage_remaining.size(); i++)
			{
				if (joltage_remaining[i] > 0 && min_joltage > machine.joltages_ref[i])
				{
					min_joltage = machine.joltages_ref[i];
					min_joltage_index = i;
				}
			}

			// lets pick the joltage with the fewest buttons incrementing it?
			// we are already doing that by accident and it's not working...

			for (int i = 0; i < result.button_state.size(); i++)
			{
				if (!result.button_state[i])
					continue;
				auto& b = machine.buttons[i];
				for (int k = 0; k < b.size(); k++)
				{
					if (b[k] == min_joltage_index)
					{
						result.next_buttons.push_back(i);
						break;
					}
				}
			}

			if (!result.next_buttons.size())
			{
				result.dead = true;
				//state_cache[joltage_state] = result;
				return result;
			}

			//state_cache[joltage_state] = result;
			return result;
		};

		// total presses for all machines combined
		int total_press_count = 0;

		for (int i = 0; i < machines.size(); i++)
		{
			std::cout << "begin machine #" << i << '\n';
			auto& m = machines[i];

			// PREPROCESS PASS
			auto pre_process = process_state(m, m.joltages);
			if (pre_process.joltage_state == m.joltages_ref)
			{
				std::cout << "\tlowest found (initial): " << pre_process.press_count << '\n';
				total_press_count += pre_process.press_count;
				continue;
			}
			std::cout << "\tinitial: " << pre_process.press_count << '\n';

			std::unordered_map<std::vector<int>, int> states;
			states[pre_process.joltage_state] = pre_process.press_count;
			int min_solve_count = INT_MAX;
			bool running = true;
			int iteration_count = 0;
			while (running)
			{
				std::unordered_map<std::vector<int>, int> new_states;

				for (auto& state : states)
				{
					process_state_result new_state = process_state(m, state.first);
					//process_state_result2 new_state = process_state2(m, state.first);

					if (new_state.dead)
						continue;

					if (new_state.joltage_state == m.joltages_ref)
					{
						int solve_count = state.second + new_state.press_count;
						if (min_solve_count > solve_count)
						{
							min_solve_count = solve_count;
							std::cout << "\tpotential found (solved): " << min_solve_count << '\n';
						}
						continue;
					}

					if (new_state.press_count)
					{
						int solve_count = state.second + new_state.press_count;
						auto it = new_states.find(new_state.joltage_state);
						if (it == new_states.end())
						{
							new_states[new_state.joltage_state] = solve_count;
						}
						else
						{
							it->second = std::min(it->second, solve_count);
						}
						continue;
					}

					for (int j : new_state.next_buttons)
					{
						std::vector<int> temp_state = state.first;
						int solve_count = state.second + 1;

						// state transition
						auto& b = m.buttons[j];
						for (int k = 0; k < b.size(); k++)
						{
							auto p = b[k];
							temp_state[p]++;
							assert(temp_state[p] <= m.joltages_ref[p]);
						}

						// check if it's a solution
						if (temp_state == m.joltages_ref)
						{
							if (min_solve_count > solve_count)
							{
								min_solve_count = solve_count;
								std::cout << "\tpotential found (incremented): " << min_solve_count << '\n';
							}
							continue;
						}

						// otherwise we pass it to the next round
						auto it = new_states.find(temp_state);
						if (it == new_states.end())
						{
							new_states[temp_state] = solve_count;
						}
						else
						{
							it->second = std::min(it->second, solve_count);
						}
					}
				}

				iteration_count++;

				std::cout << "#" << iteration_count << " states: " << new_states.size() << '\n';

				// made it to the end...
				if (new_states.size() == 0)
				{
					std::cout << "\tlowest found (end): " << min_solve_count << '\n';
					total_press_count += min_solve_count;
					break;
				}
				states = new_states;
			}
			//__debugbreak();
		}
		__debugbreak();
		return 0;
	}

}