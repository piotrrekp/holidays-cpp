#include <array>
#include <holidays_cxx/holidays.hpp>
#include <stdexcept>
#include <algorithm>

namespace holidays {
namespace {
constexpr std::array fixedHolidays{
    std::chrono::January/1,
    std::chrono::January/6,
    std::chrono::May/1,
    std::chrono::May/3,
    std::chrono::August/15,
    std::chrono::November/1,
    std::chrono::November/11,
    std::chrono::December/25,
    std::chrono::December/26,
};

void checkDate(std::chrono::year_month_day date) {
	if (!date.ok()) {
		throw std::invalid_argument("Invalid date");
	}
}
} //namespace

std::vector<std::chrono::year_month_day> getHolidays(std::chrono::year year) {
	return {};
}

bool isHoliday(std::chrono::year_month_day date) {
	checkDate(date);
	return std::ranges::find(fixedHolidays, std::chrono::month_day(date.month(), date.day())) != fixedHolidays.end();
}

bool isWeekend(std::chrono::year_month_day date) {
	checkDate(date);
	const auto weekday = std::chrono::weekday(date);
	return weekday.iso_encoding() == 6 || weekday.iso_encoding() == 7;
}
} //namespace holidays
