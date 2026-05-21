#pragma once
#include <cassert>
#include <ostream>

template <std::size_t n, typename T> struct vec {
    T data[n]{0};
    T& operator[](const std::size_t i) {
        assert(i >= 0 && i < n);
        return data[i];
    }
    const T& operator[](const std::size_t i) const {
        assert(i >= 0 && i < n);
        return data[i];
    }
};

template <std::size_t n, typename T>
T operator*(const vec<n, T>& lhs, const vec<n, T>& rhs) {  // dot product
    T ret{0};
    for (std::size_t i = 0; i < n; i++)
        ret += lhs[i] * rhs[i];
    return ret;
}

template <std::size_t n, typename T>
vec<n, T>& operator+=(vec<n, T>& lhs, const vec<n, T>& rhs) {  // element-wise addition
    for (std::size_t i = 0; i < n; i++)
        lhs[i] += rhs[i];
    return lhs;
}

template <std::size_t n, typename T>
vec<n, T> operator+(vec<n, T> lhs, const vec<n, T>& rhs) {  // element-wise addition
    lhs += rhs;
    return lhs;
}

template <std::size_t n, typename T>
vec<n, T>& operator-=(vec<n, T>& lhs, const vec<n, T>& rhs) {  // element-wise subtraction
    for (std::size_t i = 0; i < n; i++)
        lhs[i] -= rhs[i];
    return lhs;
}

template <std::size_t n, typename T>
vec<n, T> operator-(vec<n, T> lhs, const vec<n, T>& rhs) {  // element-wise subtraction
    lhs -= rhs;
    return lhs;
}

template <std::size_t n, typename VT, typename ST>
vec<n, VT>& operator*=(vec<n, VT>& lhs, const ST& rhs) {  // vector * scalar
    for (std::size_t i = 0; i < n; i++)
        lhs[i] *= rhs;
    return lhs;
}

template <std::size_t n, typename VT, typename ST>
vec<n, VT> operator*(vec<n, VT> lhs, const ST& rhs) {  // vector * scalar
    lhs *= rhs;
    return lhs;
}

template <std::size_t n, typename VT, typename ST>
vec<n, VT> operator*(const ST& lhs, const vec<n, VT>& rhs) {  // scalar * vector
    return rhs * lhs;
}

template <std::size_t n, typename VT, typename ST>
vec<n, VT>& operator/=(vec<n, VT>& lhs, const ST& rhs) {  // vector / scalar
    for (std::size_t i = 0; i < n; i++)
        lhs[i] /= rhs;
    return lhs;
}

template <std::size_t n, typename VT, typename ST>
vec<n, VT> operator/(vec<n, VT> lhs, const ST& rhs) {  // vector / scalar
    lhs /= rhs;
    return lhs;
}

template <std::size_t n, typename T>
std::ostream& operator<<(std::ostream& out, const vec<n, T>& v) {  // print vector
    for (std::size_t i = 0; i < n; i++)
        out << v[i] << " ";
    return out;
}

using vec2i = vec<2, int>;
using vec3i = vec<3, int>;
using vec2d = vec<2, double>;
using vec3d = vec<3, double>;
using vec4d = vec<4, double>;

template <typename V> struct bbox {
    V bl{};
    V tr{};
};
