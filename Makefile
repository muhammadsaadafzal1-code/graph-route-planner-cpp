CXX = g++
CXXFLAGS = -std=c++17 -Wall -Wextra -O2 -Iinclude

route_planner: src/main.cpp src/RoutePlanner.cpp include/RoutePlanner.h
	$(CXX) $(CXXFLAGS) -o route_planner src/main.cpp src/RoutePlanner.cpp

run: route_planner
	./route_planner

clean:
	rm -f route_planner
