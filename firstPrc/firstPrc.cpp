#include <iostream>
#include <ranges>
#include <unordered_map>
#include <set>
#include <string>
#include <algorithm>
#include <functional>
#include <numeric>
#include <cassert>
//#include <windows.h>
//#include <locale>

#include "IntroProblems.h"
#include "WorkSpace.h"

namespace {

	/*
	1) Сделать класс геометричеких  точек, для точен нужна поддержка растояния между ними
	и точки находятся в n-мерном прстранстве +-
	2) Геомтерический вектр: причем вектора могут складыватсья, умножение на скаляр и сложение с точкой
	*/

	class GeomVector;

	class GeomPoint {
	public:
		GeomPoint(const std::vector<double>& cords) : cords_(cords) {}

		GeomVector operator-(this const auto& self, const GeomPoint& other) {
			//unsafe version

			auto dim = self.cords_.size();
			auto vec = GeomVector();
			vec.resize(dim);

			for (auto i = 0; i < dim; i++)
				vec[i] = other.cords_[i] - self.cords_[i];
			return vec;
		}

		/*size_t dim() const {
			return cords_.size();
		}*/

		double unsafeDistanceTo(this const auto& self, const GeomPoint& other) {
			//for (auto[self_cord, other_cord] : std::ranges::zip_view(self.cords_, other.cords_ ))
			auto sqSum = 0.0;
			for (auto i = 0; i < self.cords_.size(); i++) {
				auto delta = self.cords_[i] - other.cords_[i];
				sqSum += delta * delta;// need use std::pow
			}

			return std::sqrt(sqSum);
		}

		std::optional<double> distanceTo(this const auto& self, const GeomPoint& other) {
			if (self.cords_.size() != other.cords_.size())
				return std::nullopt;
			return self.unsafeDistanceTo(other);
		}

	private:
		std::vector<double> cords_;
	};

	class GeomVector: public std::vector<double> {
	public:
		//GeomVector operator+(this const auto& self, const GeomVector& other) {
			//
		//}
		/*operator*(double scalar) {

		}*/

		// geom len vector need
	};
}

namespace {

	class ComplexNumer {
	public:
		ComplexNumer(double real=0, double imag=0) : real_(real), imag_(imag) {}

		ComplexNumer operator+(const ComplexNumer& other) const {
			return ComplexNumer(real_ + other.real_, imag_ + other.imag_);
		}

		ComplexNumer operator-(const ComplexNumer& other) const {
			return ComplexNumer(real_ - other.real_, imag_ - other.imag_);
		}

		ComplexNumer operator*(const ComplexNumer& other) const {
			return ComplexNumer(
				real_ * other.real_ - imag_ * other.imag_,
				real_ * other.imag_ + imag_ * other.real_
			);
		}

		ComplexNumer operator*(double scalar) const {
			return ComplexNumer(
				real_ * scalar,
				imag_ * scalar
			);
		}

		ComplexNumer powI(unsigned pow) const {
			ComplexNumer result(1, 0);// tdb more fp using
			for (auto i = 0; i < pow; i++) {
				result = result * *this;
			}
			return result;
		}

		double abs() const {
			return std::sqrt(real_ * real_ + imag_ * imag_);
		}

		const double& real() const { return real_; }
		const double& imag() const { return imag_; }

	private:
		double real_;
		double imag_;
	};

	class Polynom {
	public:
		Polynom(const std::vector<double>& coeffs) : coeffs_(coeffs) {}

		//tbd: using with templates for double, ComplexNumer, etc
		ComplexNumer operator()(const ComplexNumer& x) const {
			return std::ranges::fold_left(
				std::ranges::enumerate_view(coeffs_),
				ComplexNumer(0,0),
				[&](auto acc, auto couple)
				{
					auto& [index, coeff] = couple;
					return acc + x.powI(index) * coeff;
				}
			);
		}

		double operator()(double x) const {
			return operator()(ComplexNumer(x, 0)).real();
		}
		

	private:
		std::vector<double> coeffs_;
	};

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
		auto p1 = Polynom({ -1, 2 });		// -1 +2x
		auto p2 = Polynom({ 3, -4, 1 });	// 3 -4x + x^2
		
		auto res = p1(0);
		assert(res == -1);

		res = p1(3);
		assert(res == 5);
		assert(p2(0) == 3);
		assert(p2(1) == 0);
	}

	void validateDummyOpt() {
		// 4(x-1)(x-3) = 4(x^2 - 4x + 3) = 4x^2 - 16x + 12 = 0
		// f(x) = 4x^2 - 16x + 12 => 
		//	=> f^2(x) \in [0, +inf);  |f(x)| \in [0, +inf) - варианты целевых функций

		auto poly = Polynom({ 12, -16, 4 });

		auto targetSquare = [&](auto x)
			{
				auto val = poly(x);
				return val * val;
			};

		auto targetAbs = [&](auto x) { return std::abs(poly(x)); };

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
		assert(std::abs(poly(beliveRoot1)) < delta);
		assert(std::abs(poly(beliveRoot2)) < delta);
	}
}

int main()
{
	validateComplexNumer();
	validatePolynom();
	validateDummyOpt();
	// 4(x-1)(x-3) = 4(x^2 - 4x + 3) = 4x^2 - 16x + 12 = 0
	// f(x) = 4x^2 - 16x + 12 => 
	//	=> f^2(x) \in [0, +inf);  |f(x)| \in [0, +inf) - варианты целевых функций
	
	auto poly = Polynom({ 29, 4, 1 }); //Polynom({ 12, -16, 4 });

	auto targetSquare = [&](auto x)
		{
			auto val = poly(x);
			return (val * val).abs();
		};

	auto targetAbs = [&](auto x) { return poly(x).abs(); };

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

				auto x_min =  findMinArg(x_left, x_right);
				auto y_min  = findMinArg(y_left, y_right);
				result = findMinArg(x_min, y_min);

				h *= alpha;
			}
			return result;
		};

	auto beliveRoot1 = optimize(targetSquare, ComplexNumer(x_0, y_0), 1.0);
	auto beliveRoot2 = optimize(targetAbs, ComplexNumer(x_0, y_0), 1.0);

	auto kk = 0;



	//SetConsoleOutputCP(CP_UTF8);
	//std::setlocale(LC_ALL, "");

	auto pt1 = GeomPoint{ { 0, 0 } };
	auto pt2 = GeomPoint{ { 1, 1 } };

	auto result = pt1.distanceTo(pt2);
	auto v = pt2 - pt1;


	WorkSpace::testWorkSpace();
	IntroProblems::runProblemFromCLI();
}