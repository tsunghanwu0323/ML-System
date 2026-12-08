cmake_minimum_required(VERSION 3.20)
project(week3 CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
add_compile_options(-Wall -Wextra -g)

# 預設開 AddressSanitizer 與 UndefinedBehaviorSanitizer
# ThreadSanitizer 不能和它們同時開，要另外建一個資料夾：cmake -B build-tsan -DSANITIZE=OFF -DTSAN=ON
option(SANITIZE "AddressSanitizer + UndefinedBehaviorSanitizer" ON)
option(TSAN "ThreadSanitizer" OFF)
if(SANITIZE AND TSAN)
    message(FATAL_ERROR "SANITIZE 和 TSAN 不能同時開")
endif()
if(SANITIZE)
    add_compile_options(-fsanitize=address,undefined -fno-omit-frame-pointer)
    add_link_options(-fsanitize=address,undefined)
endif()
if(TSAN)
    add_compile_options(-fsanitize=thread)
    add_link_options(-fsanitize=thread)
endif()

add_executable(tests
    tests/test_main.cpp
    tests/test_probe.cpp
    tests/test_vector.cpp
    tests/test_smart_ptr.cpp
    tests/test_cycle.cpp)
target_include_directories(tests PRIVATE ${CMAKE_CURRENT_SOURCE_DIR})

# 步驟 5：擴容策略的效能比較（要用 Release 建置才有意義，見 check.sh）
add_executable(growth_bench growth_bench.cpp)
target_include_directories(growth_bench PRIVATE ${CMAKE_CURRENT_SOURCE_DIR})
