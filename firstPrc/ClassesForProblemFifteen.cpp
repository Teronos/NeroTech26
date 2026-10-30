#include "ClassesForProblemFifteen.h"


namespace IntroProblems {

Promise::Promise(unsigned id, double salary) : id_(id), salary_(salary),
isSalaryFilled_(false) {}

double Promise::salary() const {
	return salary_;
}

bool Promise::isSalaryFilled() const {
	return isSalaryFilled_;
}

void Promise::setSalaryFilled(bool value) /*const*/ {
	isSalaryFilled_ = value;
}

unsigned Promise::id() const {
	return id_;
}

Employee::Employee(const std::string& firstName, const std::string& secondName,
	unsigned id, double salary) : firstName_(firstName),
	secondName_(secondName), id_(id), promise_(id, salary) {
}

Promise& Employee::promise() {
	return promise_;
}

Director::Director(const std::string& firstName, const std::string& secondName,
	unsigned id, double salary, std::vector<unsigned>& debts) :
	Employee(firstName, secondName, id, salary), debts_(debts) {}

bool Director::checkPromises() const {
	return promise_.isSalaryFilled() && debts_.get().empty();
}

void Director::addDebt(unsigned id) {
	debts_.get().push_back(id);
}


Company::Company(double balance) : balance_(balance) {}

bool Company::createDirector(const std::string& firstName, const std::string& secondName,
	unsigned id, double salary) {
	if (director_)
		return false;

	director_ = { firstName, secondName, id, salary, debts_ };
	return true;
}

void Company::createEmployee(const std::string& firstName, const std::string& second_name,
	unsigned id, double salary) {
	employees_.push_back({ firstName, second_name, id, salary });
}

std::optional<Director>& Company::director() {
	return director_;
}

void Company::setProfit(double profit) {
	balance_ += profit;
}

bool Company::fulfillPromise() {
	auto isPromisesDone{ true };
	auto existDirector = director_.has_value();
	auto salaryPayment = [&](auto& employee)
		{
			auto s = employee.promise().salary();
			auto allRight = balance_ >= s;
			if (allRight) {
				balance_ -= s;
			}
			else {
				debts_.push_back(employee.promise().id());
				isPromisesDone = false;
			}
			employee.promise().setSalaryFilled(allRight);
		};

	if (existDirector)
		salaryPayment(director_.value());

	for (auto& e : employees_)
		salaryPayment(e);

	return isPromisesDone;
}

}
