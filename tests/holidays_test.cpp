#include <holidays_cxx/holidays.hpp>
#include <gtest/gtest.h>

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
