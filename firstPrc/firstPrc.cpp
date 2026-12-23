#include <iostream>
#include <ranges>
#include <unordered_map>
#include <set>
#include <string>
#include <algorithm>
#include <functional>
#include <numeric>
#include <cassert>
#include <fstream>
//#include <windows.h>
//#include <locale>

#include <nlohmann/json.hpp>

#include "IntroProblems.h"
#include "WorkSpace.h"
#include "Utils.h"
#include "DataTypes.h"

using namespace math;

using json = nlohmann::json;

namespace {
	void validateComplexNumer() {
		auto c1 = ComplexNumer(1, 2);
		auto c2 = ComplexNumer(3, 4);
		auto c3 = c1 + c2;
		assert(c3.real() == 4);
		assert(c3.imag() == 6);

		auto c4 = c1 - c2;
		assert(c4.real() == -2);
		assert(c4.imag() == -2);

		//(a + ib)*(c + id) = (ac - b*d) + i(ad + bc)
		auto c5 = c1 * c2;
		assert(c5.real() == -5);
		assert(c5.imag() == 10);

		auto c6 = c1.powI(0);
		assert(c6.real() == 1);
		assert(c6.imag() == 0);

		auto c7 = c1.powI(2);
		assert(c7.real() == -3);
		assert(c7.imag() == 4);
	}

	void validatePolynom() {
		auto p1 = Polynom<double>({ -1.0,  2.0 });		// -1 +2x
		auto p2 = Polynom<double>({  3.0 ,  -4.0, 1.0  });	// 3 -4x + x^2
		
		auto res = p1(0.0);
		assert(res ==  -1.0);

		res = p1(3.0);
		assert(res ==  5.0);
		assert(p2(0.0) == 3.0);
		assert(p2(1.0) == 0.0);
	}

	void validateDummyOpt() {
		// 4(x-1)(x-3) = 4(x^2 - 4x + 3) = 4x^2 - 16x + 12 = 0
		// f(x) = 4x^2 - 16x + 12 => 
		//	=> f^2(x) \in [0, +inf);  |f(x)| \in [0, +inf) - варианты целевых функций

		auto poly = Polynom<double>({  12.0,  -16.0, 4.0 });

		auto targetSquare = [&](auto x) -> double
			{
				auto val = poly(x);
				return std::abs(val * val);
			};

		auto targetAbs = [&](auto x) -> double { return std::abs(poly(x)); };

		// algorithm optimazer
		// 1) начальное значние х_0
		// 2) шаг h
		// 3) находим f(x_0 - h) и f(x_0 + h)
		// x_1 = min_arg(f(x_0 - h), f(x_0 + h))
		// h *= 0.99
		// 4) повторяем пока h > eps or f(x_i) > eps 

		constexpr double eps = 1e-8, delta = 1e-3, x_0 = 5, alpha = 0.99;
		auto optimize = [&](auto& targetFunction, auto x, auto h)
			{
				for (; h > eps && targetFunction(x) > eps;) {
					auto x_left = x - h, x_right = x + h;
					auto f_left = targetFunction(x_left), f_right = targetFunction(x_right);
					x = (f_left < f_right) ? x_left : x_right;
					h *= alpha;
				}
				return x;
			};

		auto beliveRoot1 = optimize(targetSquare, x_0, 1.0);
		auto beliveRoot2 = optimize(targetAbs, x_0, 1.0);
		assert(poly(beliveRoot1) < delta);
		assert(poly(beliveRoot2) < delta);
	}
	
	// tbd: refactor with dummyOpt
	void validateDummyComplexOpt() {
		auto poly = Polynom<ComplexNumer>({  29,  4, 1  });

		auto targetSquare = [&](auto x) -> double
			{
				auto val = poly(x);
				return (val * val).abs();
			};

		auto targetAbs = [&](auto x) -> double{ return poly(x).abs(); };

		// algorithm optimazer
		// 1) начальное значние х_0
		// 2) шаг h
		// 3) находим f(x_0 - h) и f(x_0 + h)
		// x_1 = min_arg(f(x_0 - h), f(x_0 + h))
		// h *= 0.99
		// 4) повторяем пока h > eps or f(x_i) > eps 

		constexpr double eps = 1e-8, x_0 = 5, y_0 = -7, alpha = 0.99;
		auto optimize = [&](auto& targetFunction, const ComplexNumer& z, auto h)
			{
				// tbd: more optimize with calc
				auto result = z;
				for (; h > eps && targetFunction(result) > eps;) {
					auto h_x = ComplexNumer(h, 0), h_y = ComplexNumer(0, h);
					auto x_left = result - h_x, x_right = result + h_x;
					auto y_left = result - h_y, y_right = result + h_y;

					auto findMinArg = [&](auto& first, auto& second)
						{
							return (targetFunction(first) < targetFunction(second)) ? first : second;
						};

					auto x_min = findMinArg(x_left, x_right);
					auto y_min = findMinArg(y_left, y_right);
					result = findMinArg(x_min, y_min);

					h *= alpha;
				}
				return result;
			};

		auto beliveRoot1 = optimize(targetSquare, ComplexNumer(x_0, y_0), 1.0);
		auto beliveRoot2 = optimize(targetAbs, ComplexNumer(x_0, y_0), 1.0);
	}

	std::optional<json> loadDataFrom(const std::string& path,
		const std::string& key) {

		std::ifstream jsonFile(path);
		if (jsonFile.is_open()) {
			json j;
			jsonFile >> j;
			try {
				return j.at(key);
			}
			catch (const std::exception& e) {
				std::cerr << "Error parsing JSON: " << e.what() << std::endl;
			}
		}
		return std::nullopt;
	}

	void from_json(const json& j, data::BankInfoAboutUser& value) {

		/*
		 "id": 1,
      "age": 25,
      "salary": 30000,
      "credit_history": 0,
      "loan_amount": 15000,
      "employment_years": 1,
      "approved": 0
		*/

		value.id_ = j.at("id").get<unsigned>();
		value.creditHistory_ = j.at("id").get<bool>();
	}

	void from_json(const json& j, data::MarketPlaceUser& value) {
		value.setId(j.at("id").get<long unsigned>());
		value.setAge(j.at("age").get<double>());
		value.setAnnualIncome(j.at("annual_income").get<double>());
		value.setPurchasesPerMonth(j.at("purchases_per_month").get<unsigned>());
		value.setAveragePurchase(j.at("average_purchase").get<double>());
		value.setLoyaltyScore(j.at("loyalty_score").get<unsigned>());
	}


	std::vector<data::MarketPlaceUser> loadUsers()
	{
		constexpr auto pathPrefix = "C:/Users/teronos/source/repos/firstPrc/firstPrc/data_examples/";
		constexpr auto keyData = "data";
		if (auto data = loadDataFrom(
			std::format("{}{}", pathPrefix, "clastering.json"), keyData); data) {
			auto& collect = data.value();
			std::vector<data::MarketPlaceUser> users(collect.size());
			for (auto [index, rawUser] : std::ranges::enumerate_view(collect)) {
				data::MarketPlaceUser user;
				from_json(rawUser, user);
				users[index] = user;
			}
			return users;
		}
		return {};
	}

	void validateMarketPlacePredictAge()
	{
			data::UserWithoutAge tUser{ 16, 60'000, 5, 12'000, 2 };
			std::vector<double> weigts{ 100, 1, 100, 100, 1000 };
			auto users = loadUsers();//tbd: maby option or test empty vector;
			auto age = tUser.predictAge(users, 4, weigts);
			assert(age > 20);
			assert(age < 50);
	}
}

int main()
{
	validateComplexNumer();
	validatePolynom();
	validateDummyOpt();
	validateDummyComplexOpt();
	validateMarketPlacePredictAge();

	constexpr auto pathPrefix = "C:/Users/teronos/source/repos/firstPrc/firstPrc/data_examples/";
	constexpr auto keyData = "data";

	if (auto data = loadDataFrom(std::format("{}{}", pathPrefix, "credits.json"), keyData); data) {
		auto& collect = data.value();
		auto kk = 0;
	}
	

	//SetConsoleOutputCP(CP_UTF8);
	//std::setlocale(LC_ALL, "");

	auto pt1 = GeomPoint{ { 0, 0 } };
	auto pt2 = GeomPoint{ { 1, 1 } };

	auto result = pt1.distanceTo(pt2);
	//auto v = pt2 - pt1;


	WorkSpace::testWorkSpace();
	IntroProblems::runProblemFromCLI();
}