#include "model.h"

#include "geometry.h"

#include <fstream>
#include <iostream>
#include <optional>
#include <sstream>
#include <string>

std::optional<Model> Model::from_file(const std::string& filename) {
    std::ifstream in(filename);
    if (!in) {
        std::cerr << "Failed to open " << filename << '\n';
        return std::nullopt;
    }

    Model m;
    std::string line;
    while (std::getline(in, line)) {
        std::istringstream iss(line);
        std::string tag;
        iss >> tag;

        if (tag == "v") {
            vec3d v;
            iss >> v[0] >> v[1] >> v[2];
            m.verts_.push_back(v);
        } else if (tag == "f") {
            vec3i f;
            char slash;
            std::size_t tex, norm;
            iss >> f[0] >> slash >> tex >> slash >> norm >> f[1] >> slash >> tex >> slash >> norm >>
                f[2] >> slash >> tex >> slash >> norm;
            f[0] -= 1;
            f[1] -= 1;
            f[2] -= 1;
            m.faces_.push_back(f);
        }
    }

    if (m.verts_.empty() || m.faces_.empty()) {
        std::cerr << "Model file appears empty or malformed: " << filename << '\n';
        return std::nullopt;
    }

    return m;
}

std::size_t Model::nverts() const {
    return verts_.size();
}

std::size_t Model::nfaces() const {
    return faces_.size();
}

vec3d Model::vert(const std::size_t iface, const std::size_t ivert) const {
    return verts_[faces_[iface][ivert]];
}
