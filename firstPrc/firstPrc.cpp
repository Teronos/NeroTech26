#include <iostream>
#include <ranges>
#include <unordered_map>
#include <set>
#include <string>
#include <algorithm>
#include <functional>
#include <numeric>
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


int main()
{
	//SetConsoleOutputCP(CP_UTF8);
	//std::setlocale(LC_ALL, "");

	auto pt1 = GeomPoint{ { 0, 0 } };
	auto pt2 = GeomPoint{ { 1, 1 } };

	auto result = pt1.distanceTo(pt2);
	auto v = pt2 - pt1;


	WorkSpace::testWorkSpace();
	IntroProblems::runProblemFromCLI();
}