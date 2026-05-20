#pragma once
#include <cassert>

template <std::size_t n, typename T> struct vec {
    T data[n] = {0};
    T& operator[](const std::size_t i) {
        assert(i >= 0 && i < n);
        return data[i];
    }
    T operator[](const std::size_t i) const {
        assert(i >= 0 && i < n);
        return data[i];
    }
};

using vec2i = vec<2, int>;
using vec3i = vec<3, int>;
using vec2d = vec<2, double>;
using vec3d = vec<3, double>;
using vec4d = vec<4, double>;
