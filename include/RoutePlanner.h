#pragma once

#include <string>
#include <utility>
#include <vector>

// A weighted undirected graph of cities and roads, with the three
// classic graph searches applied to real questions:
//   * Dijkstra -> shortest route by distance (km)
//   * BFS      -> route with the fewest stops
//   * DFS      -> explore every reachable city
class RoutePlanner {
private:
    std::vector<std::string> cities;
    // adjacency[i] = list of (neighbour index, distance in km)
    std::vector<std::vector<std::pair<int, int>>> adjacency;

    int cityIndex(const std::string& name) const;
    std::vector<std::string> buildPath(const std::vector<int>& parent,
                                       int target) const;

public:
    bool addCity(const std::string& name);
    // Adds a road, or updates its distance if the road already exists.
    // Returns false when either city is unknown.
    bool addRoad(const std::string& from, const std::string& to,
                 int distanceKm);

    bool hasCity(const std::string& name) const;
    std::size_t cityCount() const;
    int roadCount() const;

    // {total km, path of city names}; distance is -1 when unreachable
    // or when either city is unknown.
    std::pair<int, std::vector<std::string>> shortestRoute(
        const std::string& from, const std::string& to) const;

    // Path with the fewest intermediate stops (empty when unreachable).
    std::vector<std::string> fewestStopsRoute(const std::string& from,
                                              const std::string& to) const;

    // Every city reachable from `start`, in DFS visit order.
    std::vector<std::string> exploreFrom(const std::string& start) const;

    void displayNetwork() const;
    void loadSampleNetwork();
};
