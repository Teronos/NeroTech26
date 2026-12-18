#pragma once
#include <vector>
#include <cmath>
#include <optional>
#include <ranges>
#include <algorithm>
#include <functional>

namespace math
{
	class Double{
	public:
		Double(double value = 0) : value_(value) {}
		Double operator+(const Double& other) const {
			return Double{ value_ + other.value_ };
		}

		Double operator*(const Double& other) const {
			return Double{ value_ * other.value_ };
		}
		
		Double powI(unsigned pow) const {
			return Double{ std::pow(value_, pow) };
		}

		bool operator==(double other) const {
			return value_ == other;
		}

		bool operator<=(double other) const {
			return value_ <= other;
		}

		bool operator==(const Double& other) const {
			return value_ == other.value_;
		}

		double abs() const {
			return std::abs(value_);
		}
		
	private:
		double value_;
	};

	class ComplexNumer {
	public:
		ComplexNumer(double real = 0, double imag = 0);

		ComplexNumer operator+(const ComplexNumer& other) const;
		ComplexNumer operator-(const ComplexNumer& other) const;
		ComplexNumer operator*(const ComplexNumer& other) const;
		ComplexNumer operator*(double scalar) const;

		ComplexNumer powI(unsigned pow) const;
		double abs() const;
		const double& real() const;
		const double& imag() const;

	private:
		double real_;
		double imag_;
	};

	template <typename T>
	concept Number = requires(T num) {
		{ T{} } -> std::same_as<T>;
		{ num + num } -> std::same_as<T>;
		{ num* num } -> std::same_as<T>;
	};

	template <Number T>
	class Polynom {
	public:
		Polynom(const std::vector<double>& coeffs): coeffs_(coeffs) {}

		T operator()(const T& x) const {
			std::function<T(size_t)> pow;
			if constexpr (std::is_same_v<T, double>)
				pow = [&](size_t index) { return std::pow(x, index); };
			else
				pow = [&](size_t index) { return x.powI(index); };

			return std::ranges::fold_left(
				std::views::enumerate(coeffs_),
				T{},
				[&](auto acc, auto couple)
				{
					auto& [index, coeff] = couple;
					return acc + pow(index) * coeff;
				}
			);
		}

	private:
		std::vector<double> coeffs_;
	};


	/*
	1) Сделать класс геометричеких  точек, для точен нужна поддержка растояния между ними
	и точки находятся в n-мерном прстранстве +-
	2) Геомтерический вектр: причем вектора могут складыватсья, умножение на скаляр и сложение с точкой
	*/

	class GeomVector;

	class GeomPoint {
	public:
		GeomPoint(const std::vector<double>& cords);

		GeomVector operator-(this const auto& self, const GeomPoint& other);

		double unsafeDistanceTo(const GeomPoint& other, std::vector<double> weights) const;
		double unsafeDistanceTo(const GeomPoint& other) const;

		std::optional<double> distanceTo(const GeomPoint& other) const;

	private:
		std::vector<double> cords_;
	};

	class GeomVector : public std::vector<double> {
	public:
		GeomVector operator+(this const auto& self, const GeomVector& other) {
			//
		}
		/*operator*(double scalar) {

		}*/

		// geom len vector need
	};
}