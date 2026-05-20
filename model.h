#include "geometry.h"

#include <cstddef>
#include <optional>
#include <string>
#include <vector>

class Model {
public:
    static std::optional<Model> from_file(const std::string& filename);

    std::size_t nverts() const;  // number of vertices
    std::size_t nfaces() const;  // number of faces
    vec3d vert(const std::size_t iface,
                        const std::size_t ivert) const;  // ith vertex within ith face

private:
    Model() = default;
    std::vector<vec3d> verts_ = {};
    std::vector<vec3i> faces_ = {};
};
