cmake_minimum_required(VERSION 3.21)
project(holidays-cpp
	VERSION 0.1.0
	DESCRIPTION "Polish public holidays library in C++20"
	LANGUAGES CXX
)

if(PROJECT_IS_TOP_LEVEL AND "${CMAKE_EXPORT_COMPILE_COMMANDS}" STREQUAL "")
	set(CMAKE_EXPORT_COMPILE_COMMANDS ON)
endif()

include(GNUInstallDirs)

option(HOLIDAYS_BUILD_EXAMPLES "Build holidays-cpp examples" ${PROJECT_IS_TOP_LEVEL})
option(HOLIDAYS_BUILD_TESTS "Build holidays-cpp tests" ${PROJECT_IS_TOP_LEVEL})
option(HOLIDAYS_INSTALL "Generate installation targets" ${PROJECT_IS_TOP_LEVEL})
option(HOLIDAYS_ENABLE_WARNINGS "Enable compiler warnings" ${PROJECT_IS_TOP_LEVEL})
option(HOLIDAYS_WARNINGS_AS_ERRORS "Treat compiler warnings as errors" OFF)

function(holidays_configure_target target)
	set_target_properties(${target} PROPERTIES CXX_EXTENSIONS OFF)
	if(HOLIDAYS_ENABLE_WARNINGS)
		target_compile_options(${target} PRIVATE
			$<$<CXX_COMPILER_ID:MSVC>:/W4>
			$<$<NOT:$<CXX_COMPILER_ID:MSVC>>:-Wall -Wextra -Wpedantic>
		)
		if(HOLIDAYS_WARNINGS_AS_ERRORS)
			target_compile_options(${target} PRIVATE
				$<$<CXX_COMPILER_ID:MSVC>:/WX>
				$<$<NOT:$<CXX_COMPILER_ID:MSVC>>:-Werror>
			)
		endif()
	endif()
endfunction()

add_library(holidays-cpp
	src/holidays.cpp
)
add_library(holidays::holidays ALIAS holidays-cpp)

set_target_properties(holidays-cpp PROPERTIES
	EXPORT_NAME holidays
	WINDOWS_EXPORT_ALL_SYMBOLS ON
)
holidays_configure_target(holidays-cpp)

target_compile_features(holidays-cpp PUBLIC cxx_std_20)

target_include_directories(holidays-cpp PUBLIC
	$<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/include>
	$<INSTALL_INTERFACE:${CMAKE_INSTALL_INCLUDEDIR}>
)

if(HOLIDAYS_INSTALL)
	include(CMakePackageConfigHelpers)

	install(TARGETS holidays-cpp
		EXPORT holidaysTargets
		ARCHIVE DESTINATION ${CMAKE_INSTALL_LIBDIR}
		LIBRARY DESTINATION ${CMAKE_INSTALL_LIBDIR}
		RUNTIME DESTINATION ${CMAKE_INSTALL_BINDIR}
	)

	install(DIRECTORY include/
		DESTINATION ${CMAKE_INSTALL_INCLUDEDIR}
		FILES_MATCHING PATTERN "*.hpp"
	)

	set(holidays_cmake_dir "${CMAKE_INSTALL_LIBDIR}/cmake/holidays")

	install(EXPORT holidaysTargets
		FILE holidaysTargets.cmake
		NAMESPACE holidays::
		DESTINATION "${holidays_cmake_dir}"
	)

	configure_package_config_file(
		cmake/holidaysConfig.cmake.in
		"${CMAKE_CURRENT_BINARY_DIR}/holidaysConfig.cmake"
		INSTALL_DESTINATION "${holidays_cmake_dir}"
	)

	write_basic_package_version_file(
		"${CMAKE_CURRENT_BINARY_DIR}/holidaysConfigVersion.cmake"
		VERSION "${PROJECT_VERSION}"
		COMPATIBILITY SameMajorVersion
	)

	install(FILES
		"${CMAKE_CURRENT_BINARY_DIR}/holidaysConfig.cmake"
		"${CMAKE_CURRENT_BINARY_DIR}/holidaysConfigVersion.cmake"
		DESTINATION "${holidays_cmake_dir}"
	)
endif()

if(HOLIDAYS_BUILD_EXAMPLES)
	add_executable(holidays-example
		examples/main.cpp
	)
	holidays_configure_target(holidays-example)
	target_link_libraries(holidays-example PRIVATE holidays::holidays)
endif()

if(HOLIDAYS_BUILD_TESTS)
	include(CTest)
	if(BUILD_TESTING)
		find_package(GTest QUIET)
		if(NOT GTest_FOUND)
			include(FetchContent)
			set(gtest_force_shared_crt ON CACHE BOOL "" FORCE)
			set(INSTALL_GTEST OFF CACHE BOOL "" FORCE)
			set(holidays_gtest_fetch_args "")
			if(CMAKE_VERSION VERSION_GREATER_EQUAL "3.24")
				set(holidays_gtest_fetch_args DOWNLOAD_EXTRACT_TIMESTAMP TRUE)
			endif()
			FetchContent_Declare(
				googletest
				URL https://github.com/google/googletest/archive/refs/tags/v1.15.2.tar.gz
				${holidays_gtest_fetch_args}
			)
			FetchContent_MakeAvailable(googletest)
		endif()

		add_executable(holidays-tests
			tests/holidays_test.cpp
		)
		holidays_configure_target(holidays-tests)
		target_link_libraries(holidays-tests PRIVATE
			holidays::holidays
			GTest::gtest_main
		)

		include(GoogleTest)
		gtest_discover_tests(holidays-tests)
	endif()
endif()
