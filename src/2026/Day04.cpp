#include "2026/Day04.hpp"
#include "coll-aoc-runner/strings/Format.hpp"
#include <bitset>
#include <print>

Day04_2026::Day04_2026()
{
	exampleInput = "rgbrgbrgbr\n"
				   "?rv\n"
				   "o??v???y\n"
				   "??bg?v??\n"
				   "??b?????\n"
				   "???";

	// exampleInput = "rro??\n"
	// 			   "?g\n"
	// 			   "?g???\n"
	// 			   "??r?????\n"
	// 			   "??g?\n"
	// 			   "??\n"
	// 			   "yy?v?o\n"
	// 			   "???v\n"
	// 			   "b?g??\n"
	// 			   "?y??v?or\n"
	// 			   "????r?o\n"
	// 			   "??\n"
	// 			   "?????\n"
	// 			   "?r??v?r";
}

const string COLORS = "roygbv";

bool validatePattern(const string &barcode, const string &pattern)
{
	for (size_t i = 0; i < barcode.size(); ++i)
	{
		if (barcode[i] == '?') { continue; }
		if (barcode[i] == pattern[i % pattern.size()]) { continue; }

		return false;
	}

	return true;
}

int findPattern(const string &barcode)
{
	for (int size = 1; size < barcode.size(); ++size)
	{
		bool matches = true;
		for (int i = 0; matches && i < size; ++i)
		{
			char current = '?';
			for (int j = 0; i + j * size < barcode.size(); ++j)
			{
				if (current == '?')
				{
					current = barcode[i + j * size];
					continue;
				}
				if (barcode[i + j * size] == '?') { continue; }
				if (current != barcode[i + j * size])
				{
					matches = false;
					break;
				}
			}
		}

		if (matches) { return size; }
	}

	return barcode.size();
}

string Day04_2026::part1(const string &input, bool example)
{
	long result = 0;
	for (const auto &barcode : caoc::strings::split(input, "\n")) { result += findPattern(barcode); }

	return to_string(result);
}

string Day04_2026::part2(const string &input, bool example)
{
	string barcode = "";
	for (const auto &chr : input)
	{
		if (chr == '\n') { continue; }
		barcode += chr;
	}

	return to_string(findPattern(barcode));
}
