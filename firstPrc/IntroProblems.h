#pragma once

#include <iostream>
#include <ranges>
#include <unordered_map>
#include <set>
#include <string>
#include <algorithm>
#include <functional>
#include <numeric>

namespace IntroProblems {

	enum Problems {
		first = 1,
		second,
		third,
		four,
		five,
		twelve = 12,
		thirteen,
		fourteen,
		fifteen
	};

	void runProblemFromCLI();

	int problem1();
	int problem1Another();
	std::pair<int, int> problem2();
	int problem3();
	std::pair<int, int> problem4();
	int problem5();
	int problem6();
	int problem7();
	std::string problem8Other();
	std::string problem9();
	int problem10();
	int problem10Other();
	int problem11();
	int problem11Other();
	int problem12();
	int problem12Other();
	int problem13();
	std::string problem14();
	void problem15();
};