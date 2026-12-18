#pragma once
#include <ranges>
#include <algorithm>
#include "Utils.h"

using namespace math;

namespace data {

	struct BankInfoUser {
		unsigned id;
		double age;
		double salary;
		bool creditHistory;
		double loanAmount;
		unsigned emplymentYears;
		bool approved;
	};


	class MarketPlaceUser;

	class UserWithoutAge {
	public:
		UserWithoutAge(long unsigned id, double annualIncome,
			unsigned purchasesPerMonth, double averagePurchase,
			unsigned loyaltyScore);

		void setId(long unsigned id);
		void setAnnualIncome(double annualIncome);
		void setPurchasesPerMonth(unsigned purchasesPerMonth);
		void setAveragePurchase(double averagePurchase);
		void setLoyaltyScore(unsigned loyaltyScore);

		GeomPoint toGeomPoint() const;
		double predictAge(const std::vector<MarketPlaceUser>& users,
			size_t numberNeibghor, const std::vector<double>& weights);

	protected:
		long unsigned id_;
		double annualIncome_;
		unsigned purchasesPerMonth_;
		double averagePurchase_;
		unsigned loyaltyScore_;
	};

	class MarketPlaceUser: public UserWithoutAge {
	public:
		MarketPlaceUser(long unsigned id=0, double annualIncome=0,
			unsigned purchasesPerMonth=0, double averagePurchase=0,
			unsigned loyaltyScore=0, double age=0);
		void setAge(double age);
		double age() const;

	private:
		double age_;
	};

};
