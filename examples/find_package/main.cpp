#include <holidays_cxx/holidays.hpp>

#include <chrono>
#include <iostream>

int main() {
	using namespace std::chrono;

	const auto christmas = 2026y/December/25;
	std::cout << "2026-12-25 isHoliday: " << std::boolalpha << holidays::isHoliday(christmas) << '\n';
	std::cout << "Holidays in 2026: " << holidays::getHolidays(2026y).size() << '\n';

	return 0;
}
