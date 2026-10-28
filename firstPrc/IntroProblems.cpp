#include "IntroProblems.h"
#include "ClassesForProblemFifteen.h"

namespace IntroProblems { 

	void runProblemFromCLI() {
		int number;
		std::cin >> number;

		switch (number) {
		case Problems::first:
			std::cout << problem1Another();
			break;
		case Problems::second:
		{
			auto [even, odd] = problem2();
			std::cout << even << odd;
			break;
		}
		case Problems::third:
			std::cout << problem3();
			break;
		case Problems::four:
		{
			auto [acc, count] = problem4();
			if (acc == 0 && count == acc)
				std::cout << -1;
			std::cout << (double)acc / count;
			break;
		}
		case Problems::five:
			std::cout << problem5();
			break;

		case Problems::twelve:
			std::cout << problem12Other();
			break;
		case Problems::thirteen:
			std::cout << problem13();
			break;
		case Problems::fourteen:
			std::cout << problem14();
			break;

		case Problems::fifteen:
			problem15();
			break;
		default:
			std::cout << "не знаю";
		}

	}

	int problem1() {
		int number, result{};
		std::cin >> number;

		for (; number > 0;) {
			// tbd: less aritmetic ops
			result += number % 10;
			number = number / 10;
		}
		return result;
	}

	int problem1Another() {

		std::string numberRepr;
		std::cin >> numberRepr;

		auto result = 0;
		for (auto& symbol : numberRepr)
			result += (symbol - '0');

		return result;
	}

	std::pair<int, int> problem2() {

		std::string numberRepr;
		std::cin >> numberRepr;

		int acc_e = 0, acc_o = 0;
		for (auto [index, symbol] : std::ranges::enumerate_view(numberRepr)) {
			auto number = symbol - '0';
			if (index % 2 == 0)
				acc_e += number;
			else
				acc_o += number;
		}
		return { acc_e, acc_o };
	}


	int problem3() {
		int targetNumber, countNumbers, acc = 0;
		std::cin >> targetNumber >> countNumbers;

		for (auto i = 0; i < countNumbers; i++) {
			int num;
			std::cin >> num;
			if (num == targetNumber)
				acc++;
		}
		return acc;
	}

	std::pair<int, int> problem4() {
		int countNumbers, acc = 0, numbersFiltred = 0;
		std::cin >> countNumbers;

		for (auto i = 0; i < countNumbers; i++) {
			int number;
			std::cin >> number;
			if (number % 3 == 0) {
				acc += number;
				numbersFiltred++;
			}
		}
		return { acc, numbersFiltred };
	}

	int problem5() {
		int countNumbers, minNum, countMinNumbers = 1;
		std::cin >> countNumbers >> minNum;

		for (auto i = 1; i < countNumbers; i++) {
			int num;
			std::cin >> num;
			if (num < minNum) {
				minNum = num;
				countMinNumbers = 1;
			}
			else if (num == minNum) {
				countMinNumbers++;
			}
		}
		return countMinNumbers;
	}

	int problem6() {
		constexpr auto fibNumber = [](auto n)
			{
				constexpr auto helper = [](auto n, auto current, auto next, auto& impl)
					{
						if (n == 0)
							return current;
						return impl(n - 1, next, current + next, impl);
					};

				return helper(n, 0, 1, helper);
			};

		static_assert(fibNumber(7) == 13);

		int value;
		std::cin >> value;

		for (auto i = 0; i < value; i++)
		{
			auto fibVale = fibNumber(i);
			if (fibVale == value)
				return i;
			else if (fibVale > value)
				break;
		}
		return -1;
	}

	int problem7() {
		unsigned a, b;
		std::cin >> a >> b;

		for (auto number = b; number > a; number--) if (!(number % 7))
			return number;
		return -1;
	}
	/*
	std::string problem8() {
		std::unordered_map<std::string, const char*> mapDna{
			{ std::string("T"), "A" },
			{ std::string("A"), "T" },
			{ std::string("C"), "G" },
			{ std::string("G"), "C" },
		};

		std::string dna;
		std::cin >> dna;

		return dna | std::views::transform([&](auto symbol)
			{
				std::string s(1, symbol);
				return mapDna[s];
			}) | std::ranges::to<std::string>();
	}*/

	std::string problem8Other() {
		std::string dna, result;
		std::cin >> dna;

		for (auto& symbol : dna) {
			switch (symbol) {
			case 'T':
				result.push_back('A');
				break;
			case 'A':
				result.push_back('T');
				break;
			case 'C':
				result.push_back('G');
				break;
			case 'G':
				result.push_back('C');
				break;
			}
		}
		return result;
	}

	std::string problem9()
	{
		size_t maxNumber;
		std::cin >> maxNumber;

		constexpr int basic = 2;
		auto result = std::string();
		for (auto num = 1; num <= maxNumber; num *= basic)
			result += std::format("{} ", num);
		return result;
	}

	int problem10() {
		size_t size;
		std::cin >> size;
		std::vector<int> collect(size);

		for (auto& elem : collect)
			std::cin >> elem;
		return std::ranges::max(collect);
	}

	int problem10Other() {
		size_t size;
		std::cin >> size;

		int maxNum, inputNum;
		std::cin >> maxNum;

		for (auto i = 1; i < size; i++) {
			std::cin >> inputNum;
			if (maxNum < inputNum)
				maxNum = inputNum;
		}
		return maxNum;
	}

	int problem11() {
		size_t size;
		std::cin >> size;
		std::vector<int> collect(size);

		for (auto& elem : collect)
			std::cin >> elem;

		auto positive = std::views::filter(collect, [](auto num) { return num > 0; });
		return std::transform_reduce(
			positive.begin(), positive.end(), 0, std::plus{}, [](auto) { return 1; }
		);
	}

	int problem11Other() {
		size_t size;
		std::cin >> size;

		int countPositive = 0, inputNum;
		for (auto i = 0; i < size; i++) {
			std::cin >> inputNum;
			if (inputNum > 0)
				countPositive++;
		}
		return countPositive;
	}

	int problem12() {
		std::string str;
		constexpr auto sep = ' ';
		std::getline(std::cin, str);

		auto beginNumber = 0, sum = 0;
		for (auto index = 0; index < str.length() + 1; index++) {
			if (str[index] != sep && index != str.length())
				continue;

			auto number = std::stoi(str.substr(beginNumber, index));
			auto absNumber = std::abs(number);
			if (absNumber < 100 && absNumber > 9 && number % 8 == 0)
				sum += number;

			beginNumber = index + 1;
		}

		return sum;
	}

	int problem12Other() {
		int number, sum{}, numbers;
		//std::cin >> numbers;
		for (; std::cin >> number;) {
			if (number < 100 && number > 9 && number % 8 == 0)
				sum += number;
		}
		return sum;
	}

	int problem13() {
		int inputNumber, acc{ 1 }, maxNumber;
		std::cin >> maxNumber;
		for (;;) {
			std::cin >> inputNumber;
			if (!inputNumber) {
				break;
			}
			else if (inputNumber == maxNumber) {
				acc++;
			}
			else if (inputNumber > maxNumber) {
				maxNumber = inputNumber;
				acc = 1;
			}
		}
		return acc;
	}

	std::string problem14() {
		std::string number1, number2, result{};
		std::cin >> number1 >> number2;
		for (auto symbol : number1) if (number2.contains(symbol)) {
			result.push_back(symbol);
			result.push_back(' ');
		}
		return result;
	}

	void problem15() {
		auto vk = Company(50);
		vk.createDirector("Владимир", "Кириенко", 1, 15);

		vk.createEmployee("Елена", "Иванова", 2, 8);
		vk.createEmployee("Виктор", "Кузнецов", 3, 6);

		vk.setProfit(145.12);
		vk.fulfillPromise();

		auto& director = vk.director().value();
		director.checkPromises(); // true

		vk.setProfit(-200);
		vk.fulfillPromise();

		director.checkPromises(); // false
	}
}