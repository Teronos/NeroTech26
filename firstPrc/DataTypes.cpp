#include "DataTypes.h"

namespace data
{
	UserInfo::UserInfo(unsigned id, double age, double salary, bool creditHistory,
		double loanAmount, unsigned empYears) : id_(id), age_(age), salary_(salary),
		creditHistory_(creditHistory), loanAmount_(loanAmount), empYears_(empYears) {
	}

	GeomPoint UserInfo::toGeomPoint() const {
		return GeomPoint({ age_, salary_, (double)creditHistory_,
			loanAmount_, (double)empYears_ });
	}


	UserWithoutAge::UserWithoutAge(long unsigned id, double annualIncome,
		unsigned purchasesPerMonth, double averagePurchase,
		unsigned loyaltyScore) : id_(id), annualIncome_(annualIncome),
		purchasesPerMonth_(purchasesPerMonth), averagePurchase_(averagePurchase),
		loyaltyScore_(loyaltyScore) {
	}

	void UserWithoutAge::setId(long unsigned id) {
		id_ = id;
	}	

	void UserWithoutAge::setAnnualIncome(double annualIncome) {
		annualIncome_ = annualIncome;
	}

	void UserWithoutAge::setPurchasesPerMonth(unsigned purchasesPerMonth) {
		purchasesPerMonth_ = purchasesPerMonth;
	}

	void UserWithoutAge::setAveragePurchase(double averagePurchase) {
		averagePurchase_ = averagePurchase;
	}

	void UserWithoutAge::setLoyaltyScore(unsigned loyaltyScore) {
		loyaltyScore_ = loyaltyScore;
	}

	GeomPoint UserWithoutAge::toGeomPoint() const {
		return GeomPoint({ annualIncome_, static_cast<double>(purchasesPerMonth_),
			averagePurchase_, static_cast<double>(loyaltyScore_) });
	}

	double UserWithoutAge::predictAge(const std::vector<MarketPlaceUser>& users,
		size_t numberNeibghor, const std::vector<double>& weights) {

		auto basicPoint = toGeomPoint();
		std::vector<std::pair<double, double>> distanceAndAges(users.size());
		for (auto [index, user] : std::ranges::enumerate_view(users)) {
			distanceAndAges[index] = { basicPoint.unsafeDistanceTo(user.toGeomPoint(), weights), user.age() };
		}
		//std::vector<double> ages;
		//ages.reserve(numberNeibghor);
		//tbd: more perform whiout sort
		std::ranges::sort(distanceAndAges, [](auto& l, auto& r) { return l.first < r.first; });
		double result = 0;
		for (auto& [_, age] : distanceAndAges | std::views::take(numberNeibghor)) {
			result += age;
		}

		return result / numberNeibghor;
	}

	MarketPlaceUser::MarketPlaceUser(long unsigned id, double annualIncome,
		unsigned purchasesPerMonth, double averagePurchase,
		unsigned loyaltyScore, double age) : UserWithoutAge(id, annualIncome,
			purchasesPerMonth, averagePurchase, loyaltyScore), age_(age) {
	}

	void MarketPlaceUser::setAge(double age) {
		age_ = age;
	}

	double MarketPlaceUser::age() const {
		return age_;
	}
}