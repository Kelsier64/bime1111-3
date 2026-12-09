CXX ?= g++
CXXFLAGS ?= -std=c++17 -O2 -Wall -Wextra -pedantic
CPPFLAGS += -Iinclude -Ilib/Core
SOURCES = tools/cli/main.cpp \
          lib/Core/DeliveryApp.cpp \
          lib/Core/GetRestaurantData.cpp \
          lib/Core/Restaurant/RestaurantData.cpp \
          lib/Core/Panel/Panel.cpp \
          lib/Core/Panel/Component/Border.cpp \
          lib/Core/Panel/Component/CenteredText.cpp \
          lib/Core/Panel/Component/Title.cpp \
          lib/Core/Panel/Component/StatusBar.cpp \
          lib/Core/Panel/Component/CommandBar.cpp \
          lib/Core/Panel/Restaurant/RestaurantList.cpp \
          lib/Core/Panel/Restaurant/RestaurantPanel.cpp
HEADERS = $(wildcard include/*.h include/*/*.h include/*/*/*.h) lib/Core/GetRestaurantData.h
all: main
main: $(SOURCES) $(HEADERS)
	$(CXX) $(CPPFLAGS) $(CXXFLAGS) $(SOURCES) -o main
run: main
	./main
clean:
	rm -f main
.PHONY: all run clean
