#include "2026/Day06.hpp"
#include "coll-aoc-runner/algorithms/Dijkstras.hpp"
#include "coll-aoc-runner/strings/Format.hpp"
#include "coll-aoc-runner/structs/Grid.hpp"
#include "coll-aoc-runner/structs/Vector2.hpp"
#include <algorithm>
#include <format>
#include <functional>
#include <unordered_map>
#include <unordered_set>

Day06_2026::Day06_2026()
{
	exampleInput = "7-8\n"
				   "6-9,8\n"
				   "1-4,6\n"
				   "5-7,6,2\n"
				   "9-2,4\n"
				   "3-1\n"
				   "8-3";
}

struct Node
{
	int id;
	vector<int> edges{};
};

tuple<vector<int>, int> findCorners(const unordered_map<int, Node> &nodes)
{
	vector<int> corners;
	for (const auto &node : nodes)
	{
		if (node.second.edges.size() == 2) { corners.emplace_back(node.first); }
	}

	auto [dist, prev] = algorithms::findBestPath<int>(corners[0],
		[&nodes](int pos) -> vector<tuple<double, int>>
		{
			vector<tuple<double, int>> neighbors;

			for (const auto &edge : nodes.at(pos).edges) { neighbors.push_back({1, edge}); }

			return neighbors;
		});

	std::sort(corners.begin(), corners.end(), [&dist](int lhs, int rhs) { return dist[lhs] < dist[rhs]; });

	return {corners, dist[corners[1]] + 1};
}

string Day06_2026::part1(const string &input, bool example)
{
	unordered_map<int, Node> nodes;

	for (const auto &line : caoc::strings::split(input, "\n"))
	{
		auto split = caoc::strings::split(line, "-");

		int id = stoi(split[0]);
		for (const auto &connection : caoc::strings::split(split[1], ","))
		{
			int other = stoi(connection);

			if (nodes.contains(id)) { nodes[id].edges.emplace_back(other); }
			else { nodes[id] = Node{.id = id, .edges = {other}}; }

			if (nodes.contains(other)) { nodes[other].edges.emplace_back(id); }
			else { nodes[other] = Node{.id = other, .edges = {id}}; }
		}
	}

	const auto [corners, size] = findCorners(nodes);
	unordered_set<int> used	   = {corners[0], corners[1]};

	auto grid = caoc::structs::Grid<int>(size, size, -1);
	grid.set(0, 0, corners[0]);
	grid.set(size - 1, 0, corners[1]);

	auto start = corners[0];
	auto end   = corners[1];

	auto [dist, prev] = caoc::algorithms::findBestPath<int>(start, end,
		[&nodes](int pos) -> vector<tuple<double, int>>
		{
			vector<tuple<double, int>> neighbors;

			for (const auto &edge : nodes.at(pos).edges) { neighbors.push_back({1, edge}); }

			return neighbors;
		});

	auto next = prev[end];

	int pos = size - 2;
	while (next.has_value() && next.value() != start)
	{
		used.emplace(next.value());
		grid.set(pos, 0, next.value());
		pos--;
		next = prev[next.value()];
	}

	for (size_t y = 1; y < grid.height(); ++y)
	{
		for (size_t x = 0; x < grid.width(); ++x)
		{
			for (const auto &edge : nodes[grid.get(x, y - 1)].edges)
			{
				if (!used.contains(edge))
				{
					grid.set(x, y, edge);
					used.emplace(edge);
				}
			}
		}
	}

	return to_string(grid.get(size / 2, size / 2));
}

string Day06_2026::part2(const string &input, bool example)
{
	unordered_map<int, Node> nodes;

	for (const auto &line : caoc::strings::split(input, "\n"))
	{
		auto split = caoc::strings::split(line, "-");

		int id = stoi(split[0]);
		for (const auto &connection : caoc::strings::split(split[1], ","))
		{
			int other = stoi(connection);

			if (nodes.contains(id)) { nodes[id].edges.emplace_back(other); }
			else { nodes[id] = Node{.id = id, .edges = {other}}; }

			if (nodes.contains(other)) { nodes[other].edges.emplace_back(id); }
			else { nodes[other] = Node{.id = other, .edges = {id}}; }
		}
	}

	const auto [corners, size] = findCorners(nodes);
	unordered_set<int> used	   = {corners[0], corners[1]};

	auto grid = caoc::structs::Grid<int>(size, size, -1);
	grid.set(0, 0, corners[0]);
	grid.set(size - 1, 0, corners[1]);

	auto start = corners[0];
	auto end   = corners[1];

	auto [dist, prev] = caoc::algorithms::findBestPath<int>(start, end,
		[&nodes](int pos) -> vector<tuple<double, int>>
		{
			vector<tuple<double, int>> neighbors;

			for (const auto &edge : nodes.at(pos).edges) { neighbors.push_back({1, edge}); }

			return neighbors;
		});

	auto next = prev[end];

	int pos = size - 2;
	while (next.has_value() && next.value() != start)
	{
		used.emplace(next.value());
		grid.set(pos, 0, next.value());
		pos--;
		next = prev[next.value()];
	}

	for (size_t y = 1; y < grid.height(); ++y)
	{
		for (size_t x = 0; x < grid.width(); ++x)
		{
			for (const auto &edge : nodes[grid.get(x, y - 1)].edges)
			{
				if (!used.contains(edge))
				{
					grid.set(x, y, edge);
					used.emplace(edge);
				}
			}
		}
	}

	array<Vector2<int>, 3> lights{Vector2<int>{47, 30}, Vector2<int>{29, 59}, Vector2<int>{56, 35}};

	if (example)
	{
		lights[0] = Vector2<int>(11, 20);
		lights[1] = Vector2<int>(10, 22);
		lights[2] = Vector2<int>(12, 20);
	}

	array<Vector2<int>, 3> positions;

	for (size_t x = 0; x < grid.width(); ++x)
	{
		for (size_t y = 0; y < grid.height(); ++y)
		{
			switch (grid.get(x, y))
			{
			case 1:
				positions[0] = Vector2<int>(x, y);
				break;
			case 2:
				positions[1] = Vector2<int>(x, y);
				break;
			case 3:
				positions[2] = Vector2<int>(x, y);
				break;
			}
		}
	}

	auto center = Vector2<int>(grid.width() / 2, grid.height() / 2);
	array<Vector2<int>, 3> relations;

	for (size_t i = 0; i < positions.size(); ++i) { relations[i] = center - positions[i]; }

	int rotations = 0;
	int flips	  = 0;
	Vector2<int> offset;
	for (; rotations < 4; ++rotations)
	{
		bool matches = true;
		for (; flips < 3; ++flips)
		{
			matches = true;
			// Flip the relations
			if (flips == 1)
			{
				for (auto &relation : relations) { relation = Vector2<int>(-relation.x(), relation.y()); }
			}
			else if (flips == 2)
			{
				for (auto &relation : relations) { relation = Vector2<int>(relation.x(), -relation.y()); }
			}

			auto position = center - relations[0];
			offset		  = lights[0] - position;

			for (size_t j = 1; j < relations.size(); ++j)
			{
				if (lights[j] - offset != center - relations[j]) { matches = false; }
			}

			if (matches) { break; }

			// Unflip the relations
			if (flips == 1)
			{
				for (auto &relation : relations) { relation = Vector2<int>(-relation.x(), relation.y()); }
			}
			else if (flips == 2)
			{
				for (auto &relation : relations) { relation = Vector2<int>(relation.x(), -relation.y()); }
			}
			for (auto &relation : relations) { relation = relation.rotate90(); }
		}

		if (matches) { break; }
	}

	rotations %= 4;
	flips %= 3;

	while (rotations)
	{
		grid.rotate90();
		rotations--;
	}

	if (flips == 1) { grid.flipVertical(); }
	else if (flips == 2) { grid.flipHorizontal(); }

	int meassure = example ? 7 : 2026;

	for (size_t x = 0; x < grid.width(); ++x)
	{
		for (size_t y = 0; y < grid.height(); ++y)
		{
			if (grid.get(x, y) == meassure) { return std::format("{},{}", x + offset.x(), y + offset.y()); }
		}
	}

	return "WARN: light to meassure not found in grid!";
}
