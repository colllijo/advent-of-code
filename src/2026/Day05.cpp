#include "2026/Day05.hpp"
#include "coll-aoc-runner/strings/Format.hpp"
#include <functional>
#include <numeric>
#include <unordered_set>
#include <vector>

// AI code
template <typename T> std::vector<std::vector<T>> generate(const std::vector<T> &values, int n)
{
	std::vector<std::vector<T>> result;
	std::vector<T> current;

	auto recurse = [&](auto &&self, int remaining) -> void
	{
		result.push_back(current);

		if (remaining == 0) return;

		for (const auto &value : values)
		{
			current.push_back(value);
			self(self, remaining - 1);
			current.pop_back();
		}
	};

	recurse(recurse, n);
	return result;
}

template <typename T, typename Func> void generate(const std::vector<T> &values, int n, Func &&callback)
{
	std::vector<T> current;

	auto recurse = [&](auto &&self, int remaining) -> void
	{
		// Process the current combination
		std::invoke(callback, current);

		if (remaining == 0) return;

		for (const auto &value : values)
		{
			current.push_back(value);
			self(self, remaining - 1);
			current.pop_back();
		}
	};

	recurse(recurse, n);
}
// AI code

Day05_2026::Day05_2026()
{
	exampleInput = "[9] [*9] [/2] [1->9] [oct] [bksp]";
}

enum class Instruction
{
	ADD,
	MULTIPLY,
	DIVIDE,
	EXCHANGE,
	OCTAL,
	BACKSPACE
};

struct Button
{
	Instruction insutrction;
	int value	= 0;
	int operand = 0;
};

int evaluateButton(int value, Button button)
{
	switch (button.insutrction)
	{
	case Instruction::ADD:
		value = (value * 10) + button.value;
		break;
	case Instruction::MULTIPLY:
		value *= button.value;
		break;
	case Instruction::DIVIDE:
		value /= button.value;
		break;
	case Instruction::EXCHANGE:
	{
		if (value == 0 && button.value == 0)
		{
			value = button.operand;
			break;
		}

		int exponent  = 1;
		int exchanged = 0;
		int digit	  = 0;

		while (value > 0)
		{
			digit = value % 10;
			if (digit == button.value) { digit = button.operand; }

			exchanged = exchanged + (exponent * digit);

			value /= 10;
			exponent *= 10;
		}

		value = exchanged;

		break;
	}
	case Instruction::OCTAL:
	{
		int exponent = 1;
		int octal	 = 0;

		while (value > 0)
		{
			octal = octal + (exponent * (value % 8));
			value /= 8;
			exponent *= 10;
		}

		value = octal;

		break;
	}
	case Instruction::BACKSPACE:
		value /= 10;
		break;
	}

	return value;
}

int evaluateInput(vector<Button> buttons)
{
	int value = 0;

	for (const auto &button : buttons) { value = evaluateButton(value, button); }

	return value;
}

vector<Button> parseInput(const string &input)
{
	vector<Button> buttons;

	for (const auto &button : caoc::strings::split(input, " "))
	{
		if (button == "[oct]") { buttons.emplace_back(Button{.insutrction = Instruction::OCTAL}); }
		else if (button == "[bksp]") { buttons.emplace_back(Button{.insutrction = Instruction::BACKSPACE}); }
		else if (button.contains('*')) { buttons.emplace_back(Button{.insutrction = Instruction::MULTIPLY, .value = stoi(button.substr(2, button.size() - 3))}); }
		else if (button.contains('/')) { buttons.emplace_back(Button{.insutrction = Instruction::DIVIDE, .value = stoi(button.substr(2, button.size() - 3))}); }
		else if (!button.contains('>')) { buttons.emplace_back(Button{.insutrction = Instruction::ADD, .value = stoi(button.substr(1, button.size() - 2))}); }
		else
		{
			auto vals = caoc::strings::split(button.substr(1, button.size() - 2), "->");
			buttons.emplace_back(Button{.insutrction = Instruction::EXCHANGE, .value = stoi(vals[0]), .operand = stoi(vals[1])});
		}
	}

	return buttons;
}

string Day05_2026::part1(const string &input, bool example)
{
	auto buttons = parseInput(input);

	unordered_set<int> unique_values;
	generate(buttons, 3, [&](const vector<Button> &series) { unique_values.emplace(evaluateInput(series)); });

	return to_string(std::accumulate(unique_values.begin(), unique_values.end(), 0, std::plus<int>()));
}

struct State
{
	int value;
	Button next;
};

string Day05_2026::part2(const string &input, bool example)
{
	vector<State> states;
	auto buttons = parseInput(input);

	for (const auto &button : buttons) { states.emplace_back(State{.value = 0, .next = button}); }

	unordered_set<int> unique_values;
	while (!states.empty())
	{
		vector<State> newStates;

		for (const auto &state : states)
		{
			int result = evaluateButton(state.value, state.next);

			if (result < 10000)
			{
				if (unique_values.emplace(result).second)
				{
					for (const auto &button : buttons) { newStates.emplace_back(State{.value = result, .next = button}); }
				}
			}
		}

		states = newStates;
	}

	return to_string(std::accumulate(unique_values.begin(), unique_values.end(), 0, std::plus<int>()));
}
