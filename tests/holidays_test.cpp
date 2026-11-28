#include <holidays_cxx/holidays.hpp>
#include <gtest/gtest.h>
#include <array>

TEST(isWeekend, weekend) {
	using namespace std::chrono;

	const auto sunday = 2026y/11/29;
	ASSERT_TRUE(holidays::isWeekend(sunday));

	const auto saturday = 2026y/11/28;
	ASSERT_TRUE(holidays::isWeekend(saturday));
}

TEST(isWeekend, working_day) {
	using namespace std::chrono;
	const auto monday = 2026y/11/23;
	ASSERT_FALSE(holidays::isWeekend(monday));
}

TEST(isWeekend, invalidDate) {
	using namespace std::chrono;
	const auto monday = 2026y/02/31;
	EXPECT_THROW(holidays::isWeekend(monday), std::invalid_argument);
}

TEST(isHoliday, fixed) {
	using namespace std::chrono;

	const std::array dates {
	    January/1,
	    January/6,
	    May/1,
	    May/3,
	    August/15,
	    November/1,
	    November/11,
	    December/25,
	    December/26,
	};
	for (const auto date : dates) {
		auto day = year_month_day(2026y, date.month(), date.day());
		ASSERT_TRUE(holidays::isHoliday(day));
	}
}

TEST(isHoliday, workingDay) {
	using namespace std::chrono;
	const auto secondDayOfTheYear = 2026y/1/2;
	ASSERT_FALSE(holidays::isHoliday(secondDayOfTheYear));
}

TEST(isHoliday, invalidDate) {
	using namespace std::chrono;
	const auto invalidDay = 2026y/02/31;
	EXPECT_THROW(holidays::isHoliday(invalidDay), std::invalid_argument);
}

TEST(isHoliday, easterAcrossCenturies) {
	using namespace std::chrono;
	const std::array easter {
		1700y/April/11,
		1700y/April/12,
		1800y/April/13,
		1800y/April/14,
		1900y/April/15,
		1900y/April/16,
		2000y/April/23,
		2000y/April/24,
		2024y/March/31,
		2024y/April/1,
	};

	for (const auto easterDay : easter) {
		EXPECT_TRUE(holidays::isHoliday(easterDay))
			<< "Expected " << int(easterDay.year()) << '-' << unsigned(easterDay.month())
			<< '-' << unsigned(easterDay.day()) << " to be holiday";
	}
}

TEST(isHoliday, pentecostSunday) {
	using namespace std::chrono;
	const auto pentecostSunday = 2023y/May/28;
	EXPECT_TRUE(holidays::isHoliday(pentecostSunday));
}

TEST(isHoliday, corpusChristi) {
	using namespace std::chrono;
	const auto corpusChristi = 2023y/June/8;
	EXPECT_TRUE(holidays::isHoliday(corpusChristi));
}
