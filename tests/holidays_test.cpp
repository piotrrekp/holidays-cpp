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

TEST(getHolidays, year2030) {
	using namespace std::chrono;
	const std::vector<year_month_day> expected {
		2030y/January/1,
		2030y/January/6,
		2030y/April/21,
		2030y/April/22,
		2030y/May/1,
		2030y/May/3,
		2030y/June/9,
		2030y/June/20,
		2030y/August/15,
		2030y/November/1,
		2030y/November/11,
		2030y/December/25,
		2030y/December/26,
	};

	EXPECT_EQ(holidays::getHolidays(2030y), expected);
}

TEST(getHolidays, year1410) {
	using namespace std::chrono;
	const std::vector<year_month_day> expected {
		1410y/January/1,
		1410y/January/6,
		1410y/April/1,
		1410y/April/2,
		1410y/May/1,
		1410y/May/3,
		1410y/May/20,
		1410y/May/31,
		1410y/August/15,
		1410y/November/1,
		1410y/November/11,
		1410y/December/25,
		1410y/December/26,
	};

	EXPECT_EQ(holidays::getHolidays(1410y), expected);
}

TEST(getHolidays, year_as_int2030) {
	using namespace std::chrono;
	const std::vector<year_month_day> expected {
		2030y/January/1,
		2030y/January/6,
		2030y/April/21,
		2030y/April/22,
		2030y/May/1,
		2030y/May/3,
		2030y/June/9,
		2030y/June/20,
		2030y/August/15,
		2030y/November/1,
		2030y/November/11,
		2030y/December/25,
		2030y/December/26,
	};

	EXPECT_EQ(holidays::getHolidays(int{2030}), expected);
}

TEST(getHolidays, year_as_int1410) {
	using namespace std::chrono;
	const std::vector<year_month_day> expected {
		1410y/January/1,
		1410y/January/6,
		1410y/April/1,
		1410y/April/2,
		1410y/May/1,
		1410y/May/3,
		1410y/May/20,
		1410y/May/31,
		1410y/August/15,
		1410y/November/1,
		1410y/November/11,
		1410y/December/25,
		1410y/December/26,
	};

	EXPECT_EQ(holidays::getHolidays(int{1410}), expected);
}
