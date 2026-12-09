cmake_minimum_required(VERSION 3.16)
project(FoodPandaHW5 LANGUAGES CXX)
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

add_library(Core STATIC
    lib/Core/DeliveryApp.cpp
    lib/Core/GetRestaurantData.cpp
    lib/Core/Restaurant/RestaurantData.cpp
    lib/Core/Panel/Panel.cpp
    lib/Core/Panel/Component/Border.cpp
    lib/Core/Panel/Component/CenteredText.cpp
    lib/Core/Panel/Component/Title.cpp
    lib/Core/Panel/Component/StatusBar.cpp
    lib/Core/Panel/Component/CommandBar.cpp
    lib/Core/Panel/Restaurant/RestaurantList.cpp
    lib/Core/Panel/Restaurant/RestaurantPanel.cpp
)
target_include_directories(Core
    PUBLIC ${CMAKE_CURRENT_SOURCE_DIR}/include
    PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/lib/Core
)

add_executable(main tools/cli/main.cpp)
target_include_directories(main PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/lib/Core)
target_link_libraries(main PRIVATE Core)
