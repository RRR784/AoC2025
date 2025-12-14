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
#include <map>

namespace day11b
{

	int main()
	{
		// BEGIN BOILERPLATE
		std::string input0;
		//std::ifstream ifile("day11_sample2.txt");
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

		// [parent_node][child_node] -> count
		//std::unordered_map<std::string, std::unordered_map<std::string, uint64_t>> graph;
		std::unordered_map<std::string, std::unordered_set<std::string>> graph;

		for (auto& v : values)
		{
			std::istringstream iss{ v };
			std::string input_name;
			iss >> input_name;
			input_name.pop_back();

			std::unordered_set<std::string> outputs;
			while (!iss.eof())
			{
				std::string output_name;
				iss >> output_name;
				assert(outputs.count(output_name) == 0);
				outputs.insert(output_name);
			}
			graph[input_name] = outputs;
		}

		std::set<std::string> unique_nodes;
		for (auto& n : graph)
		{
			unique_nodes.insert(n.first);
			for (auto& c : n.second)
			{
				unique_nodes.insert(c);
			}
		}

		std::vector<std::string> sorted_table(unique_nodes.begin(), unique_nodes.end()); // [index] -> node_name
		std::map<std::string, int> inverse_sorted_table; // [node_name] -> index
		for (int i = 0; i < sorted_table.size(); i++)
		{
			inverse_sorted_table[sorted_table[i]] = i;
		}

		// 613x613
		std::vector<std::vector<uint64_t>> graph_table;
		int w = unique_nodes.size();
		int h = unique_nodes.size();

		graph_table.resize(h);
		for (int y = 0; y < h; y++)
		{
			graph_table[y].resize(w);
		}

		std::string svr_name = "svr"; // NOT "srv"
		//std::string svr_name = "you";
		std::string fft_name = "fft";
		std::string dac_name = "dac";
		std::string out_name = "out";
		int fft_ix = inverse_sorted_table[fft_name];
		int svr_ix = inverse_sorted_table[svr_name];  // NOT "srv"
		int dac_ix = inverse_sorted_table[dac_name];
		int out_ix = inverse_sorted_table[out_name];

		auto rebuild_graph = [&]() -> void
		{
			graph_table.clear();
			graph_table.resize(h);
			for (int y = 0; y < h; y++)
			{
				graph_table[y].resize(w);
			}
			for (auto& n : graph)
			{
				int y = inverse_sorted_table[n.first]; // parent_index
				for (auto& c : n.second)
				{
					int x = inverse_sorted_table[c]; // child_index
					graph_table[y][x]++;
				}
			}
		};

		auto get_children_by_name = [&](std::string name) -> std::map<std::string, uint64_t>
		{
			std::map<std::string, uint64_t> result;
			int y = inverse_sorted_table[name];
			for (int x = 0; x < w; x++)
			{
				uint64_t count = graph_table[y][x];
				if (count)
					result[sorted_table[x]] = count;
			}
			return result;
		};
		auto test0 = get_children_by_name(svr_name);

		auto get_children = [&](int from) -> std::vector<int>
		{
			std::vector<int> result;
			int y = from;
			for (int x = 0; x < w; x++)
			{
				uint64_t count = graph_table[y][x];
				if (count)
					result.push_back(x);
			}
			return result;
		};
		auto get_parents = [&](int to) -> std::vector<int>
		{
			std::vector<int> result;
			int x = to;
			for (int y = 0; y < h; y++) // cache issue?
			{
				uint64_t count = graph_table[y][x];
				if (count)
					result.push_back(y);
			}
			return result;
		};

		// ------------------------------------------------------------------
		// ------------------------------------------------------------------
		// ------------------------------------------------------------------

		auto find_paths = [&](int from_ix, int to_ix, int to_ix2)
		{
			rebuild_graph();
			while (true)
			{
				auto root_children = get_children(from_ix);
				for (int c : root_children) // zaw, et. al
				{
					if (c == to_ix)
						continue;
					if (c == to_ix2)
						continue;
					if (c == out_ix)
						continue;

					auto child_children = get_children(c); // children of zaw, etal.
					auto child_parents = get_parents(c); // parents of zaw, etal. (svr etal.)
					for (int cp : child_parents)
					{
						uint64_t count = graph_table[cp][c]; // from svr etal. to zaw etal.
						assert(count > 0);
						for (int cc : child_children)
						{
							uint64_t count2 = graph_table[c][cc]; // from zaw etal. to cub etal.
							assert(count2 > 0);
							graph_table[cp][cc] += count * count2;
						}
					}
					for (int cp : child_parents)
					{
						graph_table[cp][c] = 0;
						for (int cc : child_children)
						{
							graph_table[c][cc] = 0;
						}
					}
				}
				auto from_name = sorted_table[from_ix];
				auto test = get_children_by_name(from_name);

				int finished_size = 0;

				if (test.count("out"))
				{
					finished_size++;
				}
				if (to_ix != out_ix)
				{
					auto to_name = sorted_table[to_ix];
					if (test.count(to_name))
					{
						finished_size++;
					}
				}
				if (to_ix2 != out_ix)
				{
					auto to_name2 = sorted_table[to_ix2];
					if (test.count(to_name2))
					{
						finished_size++;
					}
				}
				if (test.size() <= finished_size)
				{
					for (auto& p : test)
					{
						std::cout << from_name << " -> " << p.first << ": " << p.second << '\n';
					}
					std::cout << '\n';
					break;
				}
			}

		};

		find_paths(fft_ix, dac_ix, out_ix);
		find_paths(dac_ix, fft_ix, out_ix);
		find_paths(svr_ix, fft_ix, dac_ix);
		find_paths(svr_ix, out_ix, out_ix);

		uint64_t a = 12025;
		uint64_t b = 7287396;
		uint64_t c = 6360;

		std::cout << "final answer: " << a * b * c;
		
		__debugbreak();

		// svr -> out
		rebuild_graph();
		while (true)
		{
			auto root_children = get_children(svr_ix);
			for (int c : root_children) // zaw, et. al
			{
				if (c == out_ix)
					continue;

				auto child_children = get_children(c); // children of zaw, etal.
				auto child_parents = get_parents(c); // parents of zaw, etal. (svr etal.)
				for (int cp : child_parents)
				{
					uint64_t count = graph_table[cp][c]; // from svr etal. to zaw etal.
					assert(count > 0);
					for (int cc : child_children)
					{
						uint64_t count2 = graph_table[c][cc]; // from zaw etal. to cub etal.
						assert(count2 > 0);
						graph_table[cp][cc] += count * count2;
					}
				}
				for (int cp : child_parents)
				{
					graph_table[cp][c] = 0;
					for (int cc : child_children)
					{
						graph_table[c][cc] = 0;
					}
				}
			}

			auto test = get_children_by_name(svr_name);
			if (test.size() == 1)
			{
				std::cout << "srv -> out: " << test["out"] << '\n';
				break;
			}
		}

		__debugbreak();

		return 0;
	}

}