#include <holidays_cxx/holidays.hpp>

#include <chrono>
#include <iomanip>
#include <iostream>
#include <stdexcept>

namespace {
void printDate(std::chrono::year_month_day date) {
	std::cout << static_cast<int>(date.year()) << '-'
	          << std::setw(2) << std::setfill('0') << static_cast<unsigned>(date.month()) << '-'
	          << std::setw(2) << std::setfill('0') << static_cast<unsigned>(date.day());
}
} // namespace

int main() {
	using namespace std::chrono;

	const auto year = 2026y;
	std::cout << "Święta w " << static_cast<int>(year) << " roku:\n";
	for (const auto holiday : holidays::getHolidays(year)) {
		std::cout << "  - ";
		printDate(holiday);
		std::cout << '\n';
	}

	const auto checkDate = 2026y/May/3;
	std::cout << "\nData ";
	printDate(checkDate);
	std::cout << ": święto=" << std::boolalpha << holidays::isHoliday(checkDate)
	          << ", weekend=" << holidays::isWeekend(checkDate) << '\n';

	try {
		(void)holidays::isHoliday(2026y/February/30);
	} catch (const std::invalid_argument& err) {
		std::cout << "Błędna data odrzucona zgodnie z oczekiwaniami: " << err.what() << '\n';
	}

	return 0;
}
