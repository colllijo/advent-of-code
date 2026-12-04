#include "2026/Day04.hpp"
#include "coll-aoc-runner/strings/Format.hpp"
#include <bitset>
#include <print>

Day04_2026::Day04_2026()
{
	// exampleInput = "rgbrgbrgbr\n"
	// 			   "?rv\n"
	// 			   "o??v???y\n"
	// 			   "??bg?v??\n"
	// 			   "??b?????\n"
	// 			   "???";

	exampleInput = "rro??\n"
				   "?g\n"
				   "?g???\n"
				   "??r?????\n"
				   "??g?\n"
				   "??\n"
				   "yy?v?o\n"
				   "???v\n"
				   "b?g??\n"
				   "?y??v?or\n"
				   "????r?o\n"
				   "??\n"
				   "?????\n"
				   "?r??v?r";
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
	bool log = barcode == "?rv";

	bitset<8> unique;
	for (const auto &chr : barcode)
	{
		if (chr == '?') { continue; }
		unique.set(COLORS.find(chr));
	}

	int windowSize = unique.count();
	if (windowSize == 0) return 1;

	while (windowSize < barcode.size())
	{
		for (size_t i = 0; i <= barcode.size() - windowSize; ++i)
		{
			string pattern = barcode.substr(i, windowSize);
			// Find future question mark positions
			for (size_t j = 0; j < windowSize; ++j)
			{
				if (pattern[j] != '?') { continue; }

				for (size_t mul = 1; i + j + (mul * windowSize) < barcode.size(); ++mul)
				{
					if (barcode[i + j + (mul * windowSize)] == '?') { continue; }
					pattern[j] = barcode[i + j + (mul * windowSize)];
					break;
				}
			}

			if (log) { std::println("{}", pattern); }
			if (validatePattern(barcode, pattern)) { return windowSize; }
		}

		++windowSize;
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
