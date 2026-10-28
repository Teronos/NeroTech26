#include "WorkSpace.h"

namespace WorkSpace {
	//need more correct tsts for functionality
	void testWorkSpace() {
		auto m = Matrix2x2(1, 2, 2, 4);
		auto mDet = m.det();

		auto customList = MyList(1);
		customList.addElem(64);
		customList.addElem(12);
		customList.addElem(54);

		auto& myValue = customList.getValue(customList.len - 1);
		myValue = 123456789;

		customList.deleteItem(0);
		customList.deleteItem(0);
	}

	double Matrix2x2::det() const {
		return a11 * a22 - a12 * a21;
	}

	MyList::MyList(double val, std::unique_ptr<MyList> _next) :
		contain(val), len(1), next(std::move(_next)) {}

	void MyList::addElem(double value) {
		if (next == nullptr)
		{
			next = std::make_unique<MyList>(value);
			len++;
			return;
		}

		for (auto item = next.get();;)
		{
			if (item->next == nullptr) {
				item->next = std::make_unique<MyList>(value);
				len++;
				break;
			}
			item = item->next.get();
		}
	}

	MyList& MyList::getItem(size_t index) {
		if (index >= len || index == 0)
			return *this; // tbd: не хорошее поведение

		auto pos = 1;
		for (auto item = next.get();;)
		{
			if (pos == index) {
				return *item;
			}
			item = item->next.get();
			pos++;
		}
		return *this;
	}

	double& MyList::getValue(size_t index) {
		return getItem(index).contain;
	}

	void MyList::deleteItem(size_t index) {
		if (index == 0 && next != nullptr) {
			contain = next->contain;
			next = std::move(next->next);
			len--;
			return;
		}

		// tbd: добавить обработку на корректные индексы
		auto& item = getItem(index);
		auto& preItem = getItem(index - 1);
		preItem.next = std::move(item.next);
		len--;
	}

}