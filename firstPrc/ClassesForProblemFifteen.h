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

	class Promise {
	public:
		Promise(unsigned id, double salary);
		double salary() const;
		bool isSalaryFilled() const;
		void setSalaryFilled(bool value);
		unsigned id() const;

	private:
		unsigned id_;
		double salary_;
		/*mutable*/ bool isSalaryFilled_;
	};

	class Employee {
	public:
		Employee(const std::string& firstName, const std::string& secondName,
			unsigned id, double salary);
		//tbd: deduction this need using
		Promise& promise();

	protected:
		std::string firstName_;
		std::string secondName_;
		unsigned id_;
		Promise promise_;
	};

	class Director : public Employee {
	public:
		Director(const std::string& firstName, const std::string& secondName,
			unsigned id, double salary, std::vector<unsigned>* debts);
		bool checkPromises() const;
		void addDebt(unsigned id);

	private:
		std::vector<unsigned>* debts_; // tbd: std::reference_wrapper
	};

	class Company {
	public:
		Company(double balance);

		bool createDirector(const std::string& firstName, const std::string& secondName,
			unsigned id, double salary);
		void createEmployee(const std::string& firstName, const std::string& second_name,
			unsigned id, double salary);

		std::optional<Director>& director();
		void setProfit(double profit);
		bool fulfillPromise();

	private:
		double balance_;
		std::optional<Director> director_{ std::nullopt };
		std::vector<Employee> employees_;
		std::vector<unsigned> debts_;
	};
}