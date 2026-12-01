#include "2026/Day01.hpp"
#include "coll-aoc-runner/strings/Format.hpp"
#include <print>
#include <queue>
#include <string>
#include <unordered_map>
#include <vector>

Day01_2026::Day01_2026()
{
	exampleInput = "57\n"
				   "57\n"
				   "55\n"
				   "57\n"
				   "76\n"
				   "78\n"
				   "57\n"
				   "45\n"
				   "43\n"
				   "78\n"
				   "43\n"
				   "76\n"
				   "43\n"
				   "78\n"
				   "57\n"
				   "45\n"
				   "57\n"
				   "76\n"
				   "43\n"
				   "43\n"
				   "76";
}

struct Entry
{
	int id;
	int count;
};

struct GreaterCount
{
	bool operator()(const Entry &lhs, const Entry &rhs)
	{
		if (lhs.count == rhs.count) return lhs.id < rhs.id;
		return lhs.count < rhs.count;
	}
};

struct LesserCount
{
	bool operator()(const Entry &lhs, const Entry &rhs)
	{
		if (lhs.count == rhs.count) return lhs.id < rhs.id;
		return lhs.count > rhs.count;
	}
};

string Day01_2026::part1(const string &input, bool example)
{
	unordered_map<int, int> idCounter;

	for (const auto &idStr : caoc::strings::split(input, "\n"))
	{
		const int id = stoi(idStr);

		if (idCounter.contains(id)) { idCounter[id]++; }
		else { idCounter[id] = 1; }
	}

	priority_queue<Entry, vector<Entry>, GreaterCount> ids;
	for (const auto &value : idCounter) { ids.push({.id = value.first, .count = value.second}); }

	int result = 1;

	for (int i = 0; i < 3; ++i)
	{
		result *= ids.top().id;
		ids.pop();
	}

	return to_string(result);
}

string Day01_2026::part2(const string &input, bool example)
{
	unordered_map<int, int> idCounter;

	for (const auto &idStr : caoc::strings::split(input, "\n"))
	{
		const int id = stoi(idStr);

		if (idCounter.contains(id)) { idCounter[id]++; }
		else { idCounter[id] = 1; }
	}

	priority_queue<Entry, vector<Entry>, LesserCount> ids;
	for (const auto &value : idCounter) { ids.push({.id = value.first, .count = value.second}); }

	int result = 1;

	for (int i = 0; i < 3; ++i)
	{
		result *= ids.top().id;
		ids.pop();
	}

	return to_string(result);
}
