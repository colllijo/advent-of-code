#include "2026/Day03.hpp"
#include "coll-aoc-runner/structs/Grid.hpp"
#include "coll-aoc-runner/structs/Vector2.hpp"
#include <vector>

Day03_2026::Day03_2026()
{
	// exampleInput = "#...#..\n"
	// 			   ".......\n"
	// 			   "..#...#\n"
	// 			   ".......\n"
	// 			   "#...#..\n"
	// 			   ".......\n"
	// 			   "..#...#";

	// exampleInput = "#.#.#\n"
	// 			   ".....\n"
	// 			   "#.#.#\n"
	// 			   ".....\n"
	// 			   "#.#.#";

	// exampleInput = "....#..\n"
	// 			   ".......\n"
	// 			   "#......\n"
	// 			   ".......\n"
	// 			   "......#\n"
	// 			   ".......\n"
	// 			   "..#....";

	// exampleInput = "#..#..#\n"
	// 			   ".......\n"
	// 			   ".......\n"
	// 			   "#..#..#\n"
	// 			   ".......\n"
	// 			   ".......\n"
	// 			   "#..#..#";

	// exampleInput = "#.###\n"
	// 			   ".##.#\n"
	// 			   "##.##\n"
	// 			   ".#.#.\n"
	// 			   ".##.#";

	exampleInput = "#######\n"
				   "#######\n"
				   "#######\n"
				   "#######\n"
				   "#######\n"
				   "#######\n"
				   "#######";
}

string Day03_2026::part1(const string &input, bool example)
{
	caoc::structs::Grid<char> forest(input);

	long result = 0;

	for (size_t x = 0; x < forest.width(); ++x)
	{
		for (size_t y = 0; y < forest.height(); ++y)
		{
			if (forest.get(x, y) == '#')
			{
				for (size_t i = x + 1; i < forest.width(); ++i)
				{
					if (forest.get(i, y) == '#')
					{
						if (forest.inBounds(x, y + (i - x)) && forest.get(x, y + (i - x)) == '#' && forest.inBounds(i, y + (i - x)) && forest.get(i, y + (i - x)) == '#')
						{
							result++;
						}
					}
				}
			}
		}
	}

	return to_string(result);
}

string Day03_2026::part2(const string &input, bool example)
{
	caoc::structs::Grid<char> forest(input);
	vector<caoc::structs::Vector2<int>> trees{};

	for (size_t x = 0; x < forest.width(); ++x)
	{
		for (size_t y = 0; y < forest.height(); ++y)
		{
			if (forest.get(x, y) == '#') { trees.push_back({static_cast<int>(x), static_cast<int>(y)}); }
		}
	}

	long result = 0;

	for (size_t i = 0; i < trees.size() - 1; ++i)
	{
		for (size_t j = i + 1; j < trees.size(); ++j)
		{
			auto distance = trees[j] - trees[i];

			if (distance.x() < 0) { continue; }
			if (distance.x() == 0 && distance.y() < 0) { continue; }

			auto rotated = caoc::structs::Vector2<int>(distance.y(), -distance.x());

			if (forest.inBounds(trees[i] + rotated) && forest.get(trees[i] + rotated) == '#' && forest.inBounds(trees[i] + rotated + distance) &&
				forest.get(trees[i] + rotated + distance) == '#')
			{
				result++;
			}
		}
	}

	return to_string(result >> 1);
}
