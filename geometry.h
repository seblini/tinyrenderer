#pragma once
#include <cassert>
#include <cstddef>
#include <optional>
#include <ostream>

template <typename V> struct bbox {
    V bl{};
    V tr{};
};

template <std::size_t n, typename T> struct vec {
    T data_[n]{0};
    T& operator[](const std::size_t i) {
        assert(i < n);
        return data_[i];
    }
    const T& operator[](const std::size_t i) const {
        assert(i < n);
        return data_[i];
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

template <std::size_t m, std::size_t n, typename U> struct mat {
    vec<n, U> data_[m];
    vec<n, U>& operator[](const std::size_t i) {
        assert(i < m);
        return data_[i];
    }
    const vec<n, U>& operator[](const std::size_t i) const {
        assert(i < m);
        return data_[i];
    }
    mat<n, m, U> T() const {  // transpose
        mat<n, m, U> ret;
        for (std::size_t i = 0; i < m; i++)
            for (std::size_t j = 0; j < n; j++)
                ret[j][i] = data_[i][j];
        return ret;
    }
    U cof(std::size_t not_i, std::size_t not_j) const {  // cofactor
        static_assert(m == n);
        mat<n - 1, n - 1, U> minor;

        for (std::size_t i = 0; i < n - 1; i++)
            for (std::size_t j = 0; j < n - 1; j++)
                minor[i][j] = data_[i + static_cast<std::size_t>(i >= not_i)]
                                   [j + static_cast<std::size_t>(j >= not_j)];

        return minor.det() * ((not_i + not_j) & 1 ? -1 : 1);
    }
    U det() const {  // determinant
        static_assert(m == n);
        if constexpr (n == 1) {
            return data_[0][0];
        } else {
            U ret = 0;

            for (std::size_t j = 0; j < n; j++)
                ret += data_[0][j] * this->cof(0, j);

            return ret;
        }
    }
    mat<n, n, double> inv() const {  // inverse
        static_assert(m == n, "inverse requires a square matrix");
        double d = static_cast<double>(this->det());
        if (d == 0.0)
            throw std::runtime_error("singular matrix");
        mat<n, n, double> inv;
        for (std::size_t i = 0; i < n; i++)
            for (std::size_t j = 0; j < n; j++)
                inv[i][j] = static_cast<double>(cof(j, i)) / d;
        return inv;
    }
};

template <std::size_t m, std::size_t n, std::size_t p, typename T>
mat<m, p, T> operator*(const mat<m, n, T>& lhs, const mat<n, p, T>& rhs) {  // matrix * matrix
    mat<m, p, T> ret;
    for (std::size_t i = 0; i < m; i++)
        for (std::size_t k = 0; k < n; k++)
            for (std::size_t j = 0; j < p; j++)
                ret[i][j] += lhs[i][k] * rhs[k][j];
    return ret;
}

template <std::size_t m, std::size_t n, typename T>
vec<m, T> operator*(const mat<m, n, T>& lhs, const vec<n, T>& rhs) {  // matrix * col-vec
    vec<m, T> ret;
    for (std::size_t i = 0; i < m; i++)
        ret[i] = lhs[i] * rhs;
    return ret;
}

template <std::size_t m, std::size_t n, typename T>
vec<n, T> operator*(const vec<m, T>& lhs, const mat<m, n, T>& rhs) {  // row-vec * matrix
    vec<n, T> ret;
    for (std::size_t j = 0; j < n; j++)
        for (std::size_t i = 0; i < m; i++)
            ret[j] += lhs[i] * rhs[i][j];
    return ret;
}

template <std::size_t m, std::size_t n, typename MT, typename ST>
mat<m, n, MT> operator*(const mat<m, n, MT>& lhs, const ST& rhs) {  // matrix * scalar
    mat<m, n, MT> ret;
    for (std::size_t i = 0; i < m; i++)
        ret[i] = lhs[i] * rhs;
    return ret;
}

template <std::size_t m, std::size_t n, typename MT, typename ST>
mat<m, n, MT> operator*(const ST& lhs, const mat<m, n, MT>& rhs) {  // scalar * matrix
    return rhs * lhs;
}

template <std::size_t m, std::size_t n, typename MT, typename ST>
mat<m, n, MT> operator/(const mat<m, n, MT>& lhs, const ST& rhs) {  // matrix / scalar
    mat<m, n, MT> ret;
    for (std::size_t i = 0; i < m; i++)
        ret[i] = lhs[i] / rhs;
    return ret;
}

template <std::size_t m, std::size_t n, typename T>
mat<m, n, T> operator+(const mat<m, n, T>& lhs, const mat<m, n, T>& rhs) {  // matrix + matrix
    mat<m, n, T> ret;
    for (std::size_t i = 0; i < m; i++)
        ret[i] = lhs[i] + rhs[i];
    return ret;
}

template <std::size_t m, std::size_t n, typename T>
mat<m, n, T> operator-(const mat<m, n, T>& lhs, const mat<m, n, T>& rhs) {  // matrix - matrix
    mat<m, n, T> ret;
    for (std::size_t i = 0; i < m; i++)
        ret[i] = lhs[i] - rhs[i];
    return ret;
}

template <std::size_t m, std::size_t n, typename T>
std::ostream& operator<<(std::ostream& out, const mat<m, n, T>& mr) {  // print matrix
    for (std::size_t i = 0; i < m; i++)
        out << mr[i] << "\n";
    return out;
}

using mat1d = mat<1, 1, double>;
using mat2d = mat<2, 2, double>;
using mat3d = mat<3, 3, double>;
using mat4d = mat<4, 4, double>;
