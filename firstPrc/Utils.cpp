#include "Utils.h"
#include <ranges>
#include <algorithm>

namespace math
{
	ComplexNumer::ComplexNumer(double real, double imag)
		: real_(real), imag_(imag) {}

	ComplexNumer ComplexNumer::operator+(const ComplexNumer& other) const {
		return ComplexNumer(real_ + other.real_, imag_ + other.imag_);
	}

	ComplexNumer ComplexNumer::operator-(const ComplexNumer& other) const {
		return ComplexNumer(real_ - other.real_, imag_ - other.imag_);
	}

	ComplexNumer ComplexNumer::operator*(const ComplexNumer& other) const {
		return ComplexNumer(
			real_ * other.real_ - imag_ * other.imag_,
			real_ * other.imag_ + imag_ * other.real_
		);
	}

	ComplexNumer ComplexNumer::operator*(double scalar) const {
		return ComplexNumer(
			real_ * scalar,
			imag_ * scalar
		);
	}

	ComplexNumer ComplexNumer::powI(unsigned pow) const {
		ComplexNumer result(1, 0);// tdb more fp using
		for (auto i = 0; i < pow; i++) {
			result = result * *this;
		}
		return result;
	}

	double ComplexNumer::abs() const {
		return std::sqrt(real_ * real_ + imag_ * imag_);
	}

	const double& ComplexNumer::real() const {
		return real_;
	}
	const double& ComplexNumer::imag() const {
		return imag_;
	}

	


	GeomPoint::GeomPoint(const std::vector<double>& cords) : cords_(cords) {}

	GeomVector GeomPoint::operator-(this const auto& self, const GeomPoint& other) {
		//unsafe version

		auto dim = self.cords_.size();
		auto vec = GeomVector();
		vec.resize(dim);

		for (auto i = 0; i < dim; i++)
			vec[i] = other.cords_[i] - self.cords_[i];
		return vec;
	}

	double GeomPoint::unsafeDistanceTo(const GeomPoint& other,
		std::vector<double> weights) const {
		auto sqSum = 0.0;
		for (auto i = 0; i < cords_.size(); i++) {
			auto delta = cords_[i] - other.cords_[i];
			sqSum += weights[i] * delta * delta;// need use std::pow
		}
		return std::sqrt(sqSum);
	}

	double GeomPoint::unsafeDistanceTo(const GeomPoint& other) const {
		return unsafeDistanceTo(other, std::vector<double>(cords_.size(), 1.0));
	}

	std::optional<double> GeomPoint::distanceTo(const GeomPoint& other) const {
		if (cords_.size() != other.cords_.size())
			return std::nullopt;
		return unsafeDistanceTo(other);
	}

}