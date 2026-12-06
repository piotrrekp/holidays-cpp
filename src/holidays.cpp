#include <algorithm>
#include <array>
#include <holidays_cxx/holidays.hpp>
#include <iterator>
#include <stdexcept>

namespace holidays {
using namespace std::chrono;
namespace {
constexpr std::array fixedHolidays{
    January / 1,
    January / 6,
    May / 1,
    May / 3,
    August / 15,
    November / 1,
    November / 11,
    December / 25,
    December / 26,
};

void checkDate(year_month_day date) {
	if (!date.ok()) {
		throw std::invalid_argument("Invalid date");
	}
}

year_month_day getEasterDate(year year) {
	const int a = static_cast<int>(year) % 19;
	const int b = static_cast<int>(year) / 100;
	const int c = static_cast<int>(year) % 100;
	const int d = b / 4;
	const int e = b % 4;
	const int f = (b + 8) / 25;
	const int g = (b - f + 1) / 3;
	const int h = (19 * a + b - d - g + 15) % 30;
	const int i = c / 4;
	const int k = c % 4;
	const int l = (32 + 2 * e + 2 * i - h - k) % 7;
	const int m = (a + 11 * h + 22 * l) / 451;

	const unsigned month = (h + l - 7 * m + 114) / 31;
	const unsigned day = ((h + l - 7 * m + 114) % 31) + 1;

	return {year / month / day};
}

bool isEasterDay(year_month_day date) {
	auto easter = getEasterDate(date.year());
	auto monday = year_month_day(++sys_days(easter));
	return easter == date || monday == date;
}

bool isWhitSunday(year_month_day date) {
	auto easter = getEasterDate(date.year());
	auto whitSunday = year_month_day(sys_days(easter) + days{49});
	return date == whitSunday;
}

bool isCorpusChristi(year_month_day date) {
	auto easter = getEasterDate(date.year());
	auto corpusChristi = year_month_day(sys_days(easter) + days{60});
	return date == corpusChristi;
}

bool isFixedHoliday(year_month_day date) {
	return std::ranges::find(fixedHolidays, month_day(date.month(), date.day())) !=
	       fixedHolidays.end();
}

} // namespace

std::vector<year_month_day> getHolidays(int _year) {
	return getHolidays(year(_year));
}

std::vector<year_month_day> getHolidays(year year) {
	std::vector<year_month_day> holidays;
	std::ranges::transform(fixedHolidays, std::back_inserter(holidays), [year](month_day md) {
		return year / md;
	});

	const auto easter = getEasterDate(year);
	holidays.push_back(easter);
	holidays.push_back(year_month_day(++sys_days(easter)));
	holidays.push_back(year_month_day(sys_days(easter) + days{49}));
	holidays.push_back(year_month_day(sys_days(easter) + days{60}));
	std::ranges::sort(holidays);
	return holidays;
}

bool isHoliday(year_month_day date) {
	checkDate(date);
	return isFixedHoliday(date) || isEasterDay(date) || isWhitSunday(date) || isCorpusChristi(date);
}

bool isWeekend(year_month_day date) {
	checkDate(date);
	const auto wd = weekday(date);
	return wd.iso_encoding() == 6 || wd.iso_encoding() == 7;
}
} // namespace holidays
