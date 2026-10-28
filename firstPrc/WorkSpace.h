#pragma once

#include <iostream>
#include <ranges>
#include <unordered_map>
#include <set>
#include <string>
#include <algorithm>
#include <functional>
#include <numeric>

namespace WorkSpace {
	void testWorkSpace();

	struct Matrix2x2 {
		double a11, a12, a21, a22;
		double det() const;
	};

	// todo:
	// 1) индексация списка( возвращение вершины-элемента)
	// 2) удобное добавление всегда в конец списка
	// 3) удаление элемента по индексу
	struct MyList {
		size_t len;
		double contain;
		std::unique_ptr<MyList> next;

		MyList(double val, std::unique_ptr<MyList> next = nullptr);

		void addElem(double value);
		MyList& getItem(size_t index);
		double& getValue(size_t index);
		void deleteItem(size_t index);
	};
}