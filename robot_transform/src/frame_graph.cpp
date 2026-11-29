#include "xf/frame_graph.hpp"

#include <queue>

namespace xf {

void FrameGraph::add(const std::string& parent, const std::string& child, const Transform& T) {
    edges_[child].push_back({parent, T});
    edges_[parent].push_back({child, T.inverse()});
}

std::optional<Transform> FrameGraph::lookup(const std::string& from, const std::string& to) const {
    if (from == to) return Transform();
    if (edges_.find(from) == edges_.end()) return std::nullopt;

    // reach[f] = transform dari frame 'from' ke frame f
    std::map<std::string, Transform> reach;
    reach.emplace(from, Transform());

    std::queue<std::string> frontier;
    frontier.push(from);

    while (!frontier.empty()) {
        const std::string node = frontier.front();
        frontier.pop();

        const Transform current = reach.at(node);
        for (const Edge& e : edges_.at(node)) {
            if (reach.count(e.to) > 0) continue;

            reach.emplace(e.to, e.T * current);
            if (e.to == to) return reach.at(e.to);
            frontier.push(e.to);
        }
    }

    return std::nullopt;
}

}  // namespace xf