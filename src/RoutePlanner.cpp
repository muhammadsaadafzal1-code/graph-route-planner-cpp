#include "RoutePlanner.h"

#include <algorithm>
#include <cctype>
#include <functional>
#include <iostream>
#include <limits>
#include <queue>
#include <utility>

namespace {
std::string toLower(std::string text) {
    std::transform(text.begin(), text.end(), text.begin(),
                   [](unsigned char c) {
                       return static_cast<char>(std::tolower(c));
                   });
    return text;
}
}  // namespace

int RoutePlanner::cityIndex(const std::string& name) const {
    std::string wanted = toLower(name);
    for (std::size_t i = 0; i < cities.size(); ++i) {
        if (toLower(cities[i]) == wanted) return static_cast<int>(i);
    }
    return -1;
}

bool RoutePlanner::hasCity(const std::string& name) const {
    return cityIndex(name) != -1;
}

std::size_t RoutePlanner::cityCount() const { return cities.size(); }

int RoutePlanner::roadCount() const {
    int edges = 0;
    for (const auto& neighbours : adjacency) {
        edges += static_cast<int>(neighbours.size());
    }
    return edges / 2;  // each undirected road is stored twice
}

bool RoutePlanner::addCity(const std::string& name) {
    if (name.empty() || hasCity(name)) return false;
    cities.push_back(name);
    adjacency.emplace_back();
    return true;
}

bool RoutePlanner::addRoad(const std::string& from, const std::string& to,
                           int distanceKm) {
    int a = cityIndex(from);
    int b = cityIndex(to);
    if (a == -1 || b == -1 || a == b || distanceKm <= 0) return false;

    auto upsert = [distanceKm](std::vector<std::pair<int, int>>& edges,
                               int neighbour) {
        for (auto& edge : edges) {
            if (edge.first == neighbour) {
                edge.second = distanceKm;
                return;
            }
        }
        edges.emplace_back(neighbour, distanceKm);
    };
    upsert(adjacency[static_cast<std::size_t>(a)], b);
    upsert(adjacency[static_cast<std::size_t>(b)], a);
    return true;
}

std::vector<std::string> RoutePlanner::buildPath(
    const std::vector<int>& parent, int target) const {
    std::vector<std::string> path;
    for (int at = target; at != -1;
         at = parent[static_cast<std::size_t>(at)]) {
        path.push_back(cities[static_cast<std::size_t>(at)]);
    }
    std::reverse(path.begin(), path.end());
    return path;
}

std::pair<int, std::vector<std::string>> RoutePlanner::shortestRoute(
    const std::string& from, const std::string& to) const {
    int start = cityIndex(from);
    int target = cityIndex(to);
    if (start == -1 || target == -1) return {-1, {}};

    const int INF = std::numeric_limits<int>::max();
    std::vector<int> distance(cities.size(), INF);
    std::vector<int> parent(cities.size(), -1);
    distance[static_cast<std::size_t>(start)] = 0;

    // Min-heap of (distance so far, city). Dijkstra's key idea: the
    // city popped with the smallest distance is final, because every
    // road adds a positive distance.
    using Node = std::pair<int, int>;
    std::priority_queue<Node, std::vector<Node>, std::greater<Node>> pending;
    pending.emplace(0, start);

    while (!pending.empty()) {
        auto [dist, city] = pending.top();
        pending.pop();
        if (dist > distance[static_cast<std::size_t>(city)]) continue;
        if (city == target) break;
        for (const auto& [neighbour, km] :
             adjacency[static_cast<std::size_t>(city)]) {
            int next = dist + km;
            if (next < distance[static_cast<std::size_t>(neighbour)]) {
                distance[static_cast<std::size_t>(neighbour)] = next;
                parent[static_cast<std::size_t>(neighbour)] = city;
                pending.emplace(next, neighbour);
            }
        }
    }

    if (distance[static_cast<std::size_t>(target)] == INF) return {-1, {}};
    return {distance[static_cast<std::size_t>(target)],
            buildPath(parent, target)};
}

std::vector<std::string> RoutePlanner::fewestStopsRoute(
    const std::string& from, const std::string& to) const {
    int start = cityIndex(from);
    int target = cityIndex(to);
    if (start == -1 || target == -1) return {};

    // BFS explores in rings of increasing hop count, so the first time
    // it reaches the target it has used the fewest possible roads.
    std::vector<int> parent(cities.size(), -1);
    std::vector<bool> visited(cities.size(), false);
    std::queue<int> pending;
    visited[static_cast<std::size_t>(start)] = true;
    pending.push(start);

    while (!pending.empty()) {
        int city = pending.front();
        pending.pop();
        if (city == target) break;
        for (const auto& [neighbour, km] :
             adjacency[static_cast<std::size_t>(city)]) {
            (void)km;  // BFS counts stops, not kilometres
            if (!visited[static_cast<std::size_t>(neighbour)]) {
                visited[static_cast<std::size_t>(neighbour)] = true;
                parent[static_cast<std::size_t>(neighbour)] = city;
                pending.push(neighbour);
            }
        }
    }

    if (!visited[static_cast<std::size_t>(target)]) return {};
    return buildPath(parent, target);
}

std::vector<std::string> RoutePlanner::exploreFrom(
    const std::string& startName) const {
    int start = cityIndex(startName);
    if (start == -1) return {};

    std::vector<bool> visited(cities.size(), false);
    std::vector<std::string> order;
    std::function<void(int)> dfs = [&](int city) {
        visited[static_cast<std::size_t>(city)] = true;
        order.push_back(cities[static_cast<std::size_t>(city)]);
        for (const auto& [neighbour, km] :
             adjacency[static_cast<std::size_t>(city)]) {
            (void)km;
            if (!visited[static_cast<std::size_t>(neighbour)]) dfs(neighbour);
        }
    };
    dfs(start);
    return order;
}

void RoutePlanner::displayNetwork() const {
    std::cout << "\nRoad network (" << cities.size() << " cities, "
              << roadCount() << " roads):\n";
    for (std::size_t i = 0; i < cities.size(); ++i) {
        std::cout << "  " << cities[i] << " -> ";
        bool first = true;
        for (const auto& [neighbour, km] : adjacency[i]) {
            if (!first) std::cout << ", ";
            std::cout << cities[static_cast<std::size_t>(neighbour)] << " ("
                      << km << " km)";
            first = false;
        }
        if (first) std::cout << "(no roads yet)";
        std::cout << '\n';
    }
}

void RoutePlanner::loadSampleNetwork() {
    cities.clear();
    adjacency.clear();

    for (const char* city :
         {"Karachi", "Hyderabad", "Sukkur", "Multan", "Faisalabad", "Lahore",
          "Islamabad", "Rawalpindi", "Peshawar", "Quetta"}) {
        addCity(city);
    }

    // Approximate road distances in kilometres.
    addRoad("Karachi", "Hyderabad", 165);
    addRoad("Karachi", "Sukkur", 480);
    addRoad("Karachi", "Quetta", 700);
    addRoad("Hyderabad", "Sukkur", 330);
    addRoad("Sukkur", "Multan", 380);
    addRoad("Sukkur", "Quetta", 390);
    addRoad("Quetta", "Multan", 610);
    addRoad("Multan", "Faisalabad", 250);
    addRoad("Multan", "Lahore", 340);
    addRoad("Multan", "Islamabad", 560);
    addRoad("Faisalabad", "Lahore", 130);
    addRoad("Faisalabad", "Islamabad", 300);
    addRoad("Lahore", "Islamabad", 375);
    addRoad("Islamabad", "Rawalpindi", 15);
    addRoad("Islamabad", "Peshawar", 185);
    addRoad("Rawalpindi", "Peshawar", 180);
}
