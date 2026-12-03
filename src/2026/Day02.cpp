#include "2026/Day02.hpp"

#include <print>
#include <string>

Day02_2026::Day02_2026()
{
	exampleInput = "roygbvroygbvroygbv";
}

const std::string waypoints = "roygbvroygbv";

string Day02_2026::part1(const string &input, bool example)
{
	char current = 'r';
	int result	 = 0;

	for (const auto &waypoint : input)
	{
		auto distance = waypoints.find(waypoint, waypoints.find(current)) - waypoints.find(current);
		if (distance == 0) { distance = 6; }
		result += distance;
		current = waypoint;
	}

	return to_string(result);
}

string Day02_2026::part2(const string &input, bool example)
{
	unordered_map<char, int> counter;

	for (const auto &waypoint : input)
	{
		if (counter.contains(waypoint)) { counter[waypoint]++; }
		else { counter[waypoint] = 1; }
	}

	if (example)
	{
		for (const auto [left, right] : counter) { std::println("{}: {}", left, right); }
	}

	char current = 'r';
	int result	 = 0;

	for (const auto &order : "rvbgyo")
	{
		if (!counter.contains(order)) { continue; }

		auto distance = waypoints.find(order, waypoints.find(current)) - waypoints.find(current);
		if (distance == 0) { distance = 6; }
		result += distance + (counter[order] - 1) * 6;
		current = order;
	}

	return to_string(result);
}
