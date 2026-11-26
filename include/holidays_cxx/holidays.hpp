#ifndef _HOLIDAYS_HPP_
#define _HOLIDAYS_HPP_

#include <chrono>
#include <vector>

namespace holidays {
	std::vector<std::chrono::year_month_day> getHolidays( std::chrono::year year);
	bool isHolidday(std::chrono::year_month_day date);
	bool isWeekend(std::chrono::year_month_day date);
}

#endif // _HOLIDAYS_HPP_
