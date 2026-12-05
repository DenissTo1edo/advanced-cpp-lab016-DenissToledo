#include "project/graph.h"

#include <algorithm>
#include <queue>
#include <stack>
#include <unordered_set>

Graph::Graph() = default;

bool Graph::empty() const noexcept {
    return adjacency_.empty();
}

std::size_t Graph::vertexCount() const noexcept {
    return adjacency_.size();
}

std::size_t Graph::edgeCount() const noexcept {
    std::size_t count = 0;
    for (const auto& [vertex, neighbors] : adjacency_) {
        (void)vertex;
        count += neighbors.size();
    }
    return count;
}

bool Graph::addVertex(const Vertex& vertex) {
    if (adjacency_.find(vertex) != adjacency_.end()) {
        return false;
    }
    adjacency_.emplace(vertex, std::unordered_map<Vertex, int>{});
    return true;
}

bool Graph::addEdge(const Vertex& from, const Vertex& to, int weight) {
    addVertex(from);
    addVertex(to);

    auto& neighbors = adjacency_.at(from);
    if (neighbors.find(to) != neighbors.end()) {
        return false;
    }
    neighbors.emplace(to, weight);
    return true;
}

bool Graph::removeVertex(const Vertex& vertex) {
    if (adjacency_.find(vertex) == adjacency_.end()) {
        return false;
    }

    adjacency_.erase(vertex);
    for (auto& [from, neighbors] : adjacency_) {
        (void)from;
        neighbors.erase(vertex);
    }
    return true;
}

bool Graph::removeEdge(const Vertex& from, const Vertex& to) {
    if (adjacency_.find(from) == adjacency_.end()) {
        return false;
    }
    return adjacency_.at(from).erase(to) > 0;
}

bool Graph::containsVertex(const Vertex& vertex) const {
    return adjacency_.find(vertex) != adjacency_.end();
}

bool Graph::containsEdge(const Vertex& from, const Vertex& to) const {
    if (adjacency_.find(from) == adjacency_.end()) {
        return false;
    }
    return adjacency_.at(from).find(to) != adjacency_.at(from).end();
}

std::vector<Graph::Vertex> Graph::neighbors(const Vertex& vertex) const {
    std::vector<Vertex> result;
    if (adjacency_.find(vertex) == adjacency_.end()) {
        return result;
    }

    for (const auto& [neighbor, weight] : adjacency_.at(vertex)) {
        (void)weight;
        result.push_back(neighbor);
    }
    std::sort(result.begin(), result.end());
    return result;
}

int Graph::weight(const Vertex& from, const Vertex& to) const {
    if (adjacency_.find(from) == adjacency_.end()) {
        return 0;
    }
    const auto& neighbors = adjacency_.at(from);
    const auto it = neighbors.find(to);
    return it == neighbors.end() ? 0 : it->second;
}

std::size_t Graph::inDegree(const Vertex& vertex) const {
    if (adjacency_.find(vertex) == adjacency_.end()) {
        return 0;
    }

    std::size_t count = 0;
    for (const auto& [from, neighbors] : adjacency_) {
        (void)from;
        if (neighbors.find(vertex) != neighbors.end()) {
            ++count;
        }
    }
    return count;
}

std::size_t Graph::outDegree(const Vertex& vertex) const {
    if (adjacency_.find(vertex) == adjacency_.end()) {
        return 0;
    }
    return adjacency_.at(vertex).size();
}

std::vector<Graph::Vertex> Graph::vertices() const {
    std::vector<Vertex> result;
    for (const auto& [vertex, neighbors] : adjacency_) {
        (void)neighbors;
        result.push_back(vertex);
    }
    std::sort(result.begin(), result.end());
    return result;
}

std::vector<std::pair<Graph::Vertex, Graph::Vertex>> Graph::edges() const {
    std::vector<std::pair<Vertex, Vertex>> result;
    for (const auto& [from, neighbors] : adjacency_) {
        for (const auto& [to, weight] : neighbors) {
            (void)weight;
            result.emplace_back(from, to);
        }
    }
    std::sort(result.begin(), result.end());
    return result;
}

std::vector<Graph::Vertex> Graph::bfs(const Vertex& start) const {
    std::vector<Vertex> result;
    if (adjacency_.find(start) == adjacency_.end()) {
        return result;
    }

    std::unordered_set<Vertex> visited;
    std::queue<Vertex> pending;
    visited.insert(start);
    pending.push(start);

    while (!pending.empty()) {
        Vertex current = pending.front();
        pending.pop();
        result.push_back(current);

        for (const Vertex& neighbor : neighbors(current)) {
            if (visited.find(neighbor) == visited.end()) {
                visited.insert(neighbor);
                pending.push(neighbor);
            }
        }
    }
    return result;
}

std::vector<Graph::Vertex> Graph::dfs(const Vertex& start) const {
    if (adjacency_.find(start) == adjacency_.end()) {
        return {};
    }

    std::unordered_map<Vertex, bool> visited;
    return dfsVisit(start, visited);
}

bool Graph::hasPath(const Vertex& from, const Vertex& to) const {
    if (adjacency_.find(from) == adjacency_.end() || adjacency_.find(to) == adjacency_.end()) {
        return false;
    }

    std::unordered_set<Vertex> visited;
    std::stack<Vertex> pending;
    pending.push(from);

    while (!pending.empty()) {
        Vertex current = pending.top();
        pending.pop();
        if (current == to) {
            return true;
        }
        if (!visited.insert(current).second) {
            continue;
        }

        for (const Vertex& neighbor : neighbors(current)) {
            if (visited.find(neighbor) == visited.end()) {
                pending.push(neighbor);
            }
        }
    }
    return false;
}

std::vector<Graph::Vertex> Graph::shortestPath(const Vertex& from, const Vertex& to) const {
    std::vector<Vertex> result;
    if (adjacency_.find(from) == adjacency_.end() || adjacency_.find(to) == adjacency_.end()) {
        return result;
    }

    std::unordered_map<Vertex, Vertex> predecessor;
    std::unordered_set<Vertex> visited;
    std::queue<Vertex> pending;
    visited.insert(from);
    pending.push(from);

    while (!pending.empty()) {
        Vertex current = pending.front();
        pending.pop();

        if (current == to) {
            break;
        }

        for (const Vertex& neighbor : neighbors(current)) {
            if (visited.insert(neighbor).second) {
                predecessor[neighbor] = current;
                pending.push(neighbor);
            }
        }
    }

    if (visited.find(to) == visited.end()) {
        return result;
    }

    for (Vertex current = to; ; current = predecessor.at(current)) {
        result.push_back(current);
        if (current == from) {
            break;
        }
    }
    std::reverse(result.begin(), result.end());
    return result;
}

std::vector<std::vector<Graph::Vertex>> Graph::stronglyConnectedComponents() const {
    std::vector<std::vector<Vertex>> components;
    if (adjacency_.empty()) {
        return components;
    }

    std::unordered_map<Vertex, bool> visited;
    std::vector<Vertex> finishOrder;

    for (const Vertex& start : vertices()) {
        if (visited[start]) {
            continue;
        }

        std::stack<std::pair<Vertex, bool>> pending;
        pending.push({start, false});

        while (!pending.empty()) {
            auto [current, finishing] = pending.top();
            pending.pop();

            if (finishing) {
                finishOrder.push_back(current);
                continue;
            }
            if (visited[current]) {
                continue;
            }

            visited[current] = true;
            pending.push({current, true});

            std::vector<Vertex> adjacent = neighbors(current);
            for (auto it = adjacent.rbegin(); it != adjacent.rend(); ++it) {
                if (!visited[*it]) {
                    pending.push({*it, false});
                }
            }
        }
    }

    Graph reversed = transpose();
    std::unordered_map<Vertex, bool> assigned;

    for (auto it = finishOrder.rbegin(); it != finishOrder.rend(); ++it) {
        const Vertex& start = *it;
        if (assigned[start]) {
            continue;
        }

        std::vector<Vertex> component;
        std::stack<Vertex> pending;
        pending.push(start);
        assigned[start] = true;

        while (!pending.empty()) {
            Vertex current = pending.top();
            pending.pop();
            component.push_back(current);

            for (const Vertex& neighbor : reversed.neighbors(current)) {
                if (!assigned[neighbor]) {
                    assigned[neighbor] = true;
                    pending.push(neighbor);
                }
            }
        }

        std::sort(component.begin(), component.end());
        components.push_back(std::move(component));
    }

    std::sort(components.begin(), components.end());
    return components;
}

bool Graph::isStronglyConnected() const {
    if (adjacency_.empty()) {
        return false;
    }

    auto components = stronglyConnectedComponents();
    return components.size() == 1 && components[0].size() == adjacency_.size();
}

std::vector<Graph::Vertex> Graph::dfsVisit(
    const Vertex& vertex,
    std::unordered_map<Vertex, bool>& visited) const {

    std::vector<Vertex> result;
    if (adjacency_.find(vertex) == adjacency_.end() || visited[vertex]) {
        return result;
    }

    visited[vertex] = true;
    result.push_back(vertex);

    for (const Vertex& neighbor : neighbors(vertex)) {
        if (!visited[neighbor]) {
            std::vector<Vertex> subtree = dfsVisit(neighbor, visited);
            result.insert(result.end(), subtree.begin(), subtree.end());
        }
    }
    return result;
}

std::vector<Graph::Vertex> Graph::topologicalOrder() const {
    std::unordered_map<Vertex, std::size_t> indegree;
    std::vector<Vertex> zero;

    for (const Vertex& vertex : vertices()) {
        indegree[vertex] = inDegree(vertex);
        if (indegree[vertex] == 0) {
            zero.push_back(vertex);
        }
    }

    std::vector<Vertex> order;
    while (!zero.empty()) {
        std::sort(zero.begin(), zero.end());
        Vertex current = zero.back();
        zero.pop_back();
        order.push_back(current);

        for (const Vertex& neighbor : neighbors(current)) {
            if (--indegree[neighbor] == 0) {
                zero.push_back(neighbor);
            }
        }
    }

    return order.size() == adjacency_.size() ? order : std::vector<Vertex>{};
}

Graph Graph::transpose() const {
    Graph reversed;
    for (const Vertex& vertex : vertices()) {
        reversed.addVertex(vertex);
    }
    for (const auto& [from, to] : edges()) {
        reversed.addEdge(to, from, weight(from, to));
    }
    return reversed;
}
