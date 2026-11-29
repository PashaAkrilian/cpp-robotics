#pragma once
#include <map>
#include <optional>
#include <string>
#include <vector>
#include "xf/transform.hpp"

namespace xf {

class FrameGraph {
public:
    // T mengubah titik dari frame child ke frame parent
    void add(const std::string& parent, const std::string& child, const Transform& T);

    // Transform yang mengubah titik dari frame 'from' ke frame 'to'.
    // Mengembalikan std::nullopt kalau kedua frame tidak terhubung.
    std::optional<Transform> lookup(const std::string& from, const std::string& to) const;

private:
    struct Edge {
        std::string to;
        Transform T;  // mengubah titik dari node asal ke frame 'to'
    };

    std::map<std::string, std::vector<Edge>> edges_;
};

}  // namespace xf