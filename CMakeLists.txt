cmake_minimum_required(VERSION 3.21)
project(holidays_cxx)

set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

add_library(holidays_cxx
	src/holidays.cpp
)

target_include_directories(holidays_cxx PUBLIC
	${CMAKE_CURRENT_SOURCE_DIR}/include
)

target_compile_features(holidays_cxx PRIVATE cxx_std_20)

add_executable(example
	examples/main.cpp
)

target_compile_features(example PRIVATE cxx_std_20)


include(CTest)
if (BUILD_TESTING)
	find_package(GTest REQUIRED)

	add_executable(tests
		tests/holidays_test.cpp
	)

	target_compile_features(tests PRIVATE cxx_std_20)

	target_link_libraries(tests PRIVATE
		holidays_cxx
		GTest::gtest_main
	)
	include(GoogleTest)
	gtest_discover_tests(tests)
endif()
