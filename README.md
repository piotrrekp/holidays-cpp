# holidays-cpp

A C++20 library for determining Polish public holidays and weekends using `<chrono>` calendar types (`std::chrono::year`, `std::chrono::year_month_day`).

## Requirements

- A C++20 compiler with `<chrono>` calendar and `<ranges>` support (e.g., GCC >= 11, Clang >= 14, MSVC >= 19.29)
- CMake >= 3.21
- GoogleTest (`GTest`) — optional in system packages; automatically fetched via `FetchContent` when tests are enabled and `GTest` is not found locally (`HOLIDAYS_BUILD_TESTS=ON` and `BUILD_TESTING=ON`)

## API

Header: `#include <holidays_cxx/holidays.hpp>`, namespace: `holidays`.

- `std::vector<std::chrono::year_month_day> getHolidays(std::chrono::year year)` / `getHolidays(int year)` — returns a sorted list of public holidays in the given year (fixed: Jan 1, Jan 6, May 1, May 3, Aug 15, Nov 1, Nov 11, Dec 25, Dec 26; movable: Easter Sunday, Easter Monday, Pentecost Sunday, Corpus Christi).
- `bool isHoliday(std::chrono::year_month_day date)` — checks whether the date is a public holiday; throws `std::invalid_argument` if `!date.ok()`.
- `bool isWeekend(std::chrono::year_month_day date)` — checks whether the date falls on a Saturday or Sunday; throws `std::invalid_argument` if `!date.ok()`.

A complete usage example can be found in [`examples/main.cpp`](examples/main.cpp).

## Building, Testing, and Running the Example

```bash
cmake -S . -B build
cmake --build build
ctest --test-dir build --output-on-failure
./build/holidays-example
```

Building without tests (e.g., when GoogleTest is not installed):

```bash
cmake -S . -B build -DHOLIDAYS_BUILD_TESTS=OFF
cmake --build build
```

### CMake Options

| Option | Default | Description |
| --- | --- | --- |
| `HOLIDAYS_BUILD_EXAMPLES` | `ON` (top-level) / `OFF` (subproject) | Builds the `holidays-example` target |
| `HOLIDAYS_BUILD_TESTS` | `ON` (top-level) / `OFF` (subproject) | Configures `holidays-tests` (with `CTest`) |
| `HOLIDAYS_INSTALL` | `ON` (top-level) / `OFF` (subproject) | Adds install rules and CMake package config files |
| `HOLIDAYS_ENABLE_WARNINGS` | `ON` (top-level) / `OFF` (subproject) | Enables compiler warnings (`-Wall -Wextra -Wpedantic` / `/W4`) |
| `HOLIDAYS_WARNINGS_AS_ERRORS` | `OFF` | Treats compiler warnings as errors (`-Werror` / `/WX`) |
| `BUILD_SHARED_LIBS` | `OFF` | Builds a shared library instead of a static one |

## Installation and Usage via `find_package`

1. Build and install the library (e.g., into `~/.local` or `/usr/local`):

```bash
cmake -S . -B build -DHOLIDAYS_BUILD_TESTS=OFF
cmake --build build
cmake --install build --prefix ~/.local
```

2. Use the installed `holidays` package in your project (a ready-to-build example is located in [`examples/find_package/`](examples/find_package/)):

```cmake
cmake_minimum_required(VERSION 3.21)
project(holidays-find-package-example LANGUAGES CXX)

find_package(holidays 0.1.0 REQUIRED)

add_executable(app main.cpp)
set_target_properties(app PROPERTIES CXX_EXTENSIONS OFF)
target_link_libraries(app PRIVATE holidays::holidays)
```

Building and running the [`examples/find_package/`](examples/find_package/) example:

```bash
cmake -S examples/find_package -B build-example -DCMAKE_PREFIX_PATH=~/.local
cmake --build build-example
./build-example/app
```

## Using as a Subproject (`add_subdirectory` / `FetchContent`)

When included as a subproject, examples, tests, and install rules are disabled by default (`PROJECT_IS_TOP_LEVEL` is false):

```cmake
add_subdirectory(external/holidays-cpp)
target_link_libraries(my_app PRIVATE holidays::holidays)
```

## License

This project is licensed under the [MIT License](LICENSE).

