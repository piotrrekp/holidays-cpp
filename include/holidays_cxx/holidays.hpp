#ifndef HOLIDAYS_CXX_HOLIDAYS_HPP
#define HOLIDAYS_CXX_HOLIDAYS_HPP

#include <chrono>
#include <vector>

namespace holidays {
	std::vector<std::chrono::year_month_day> getHolidays(std::chrono::year year);
	std::vector<std::chrono::year_month_day> getHolidays(int year);
	bool isHoliday(std::chrono::year_month_day date);
	bool isWeekend(std::chrono::year_month_day date);
}

#endif // HOLIDAYS_CXX_HOLIDAYS_HPP
