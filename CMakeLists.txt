cmake_minimum_required(VERSION 3.10)
project(EcommerceAnalytics)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

add_executable(
    test_runner
    test.cpp

    box_optimizer.cpp
    cart_analysis.cpp
    customer_loyalty.cpp
    api_monitor.cpp
)
