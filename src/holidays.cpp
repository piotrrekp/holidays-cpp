#include <holidays_cxx/holidays.hpp>
#include <stdexcept>

namespace holidays {
std::vector<std::chrono::year_month_day> getHolidays(std::chrono::year year) {
	return {};
}

bool isHolidday(std::chrono::year_month_day date) {
	return false;
}

bool isWeekend(std::chrono::year_month_day date) {
	if (!date.ok()) {
		throw std::invalid_argument("Invalid date");
	}
	const auto weekday = std::chrono::weekday(date);
	return weekday.iso_encoding() == 6 || weekday.iso_encoding() == 7;
}
} //namespace holidays
