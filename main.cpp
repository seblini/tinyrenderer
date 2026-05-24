#include "geometry.h"
#include "model.h"
#include "tgaimage.h"

#include <algorithm>
#include <cmath>
#include <iostream>
#include <limits>
#include <utility>

constexpr int width = 512;
constexpr int height = 512;

constexpr TGAColor white = {255, 255, 255, 255};  // attention, BGRA order
constexpr TGAColor green = {0, 255, 0, 255};
constexpr TGAColor red = {0, 0, 255, 255};
constexpr TGAColor blue = {255, 128, 64, 255};
constexpr TGAColor yellow = {0, 200, 255, 255};

void line(vec2i a, vec2i b, TGAImage& framebuffer, TGAColor color) {
    bool steep = std::abs(a[0] - b[0]) < std::abs(a[1] - b[1]);
    if (steep) {  // if the line is steep, we transpose the image
        std::swap(a[0], a[1]);
        std::swap(b[0], b[1]);
    }
    if (a[0] > b[0]) {  // make it left−to−right
        std::swap(a[0], b[0]);
        std::swap(a[1], b[1]);
    }
    int y = a[1];
    int ierror = 0;
    for (int x = a[0]; x <= b[0]; x++) {
        if (steep)  // if transposed, de−transpose
            framebuffer.set(y, x, color);
        else
            framebuffer.set(x, y, color);
        ierror += 2 * std::abs(b[1] - a[1]);
        if (ierror > b[0] - a[0]) {
            y += b[1] > a[1] ? 1 : -1;
            ierror -= 2 * (b[0] - a[0]);
        }
    }
}

template <std::size_t n, typename T>
bbox<vec<n, int>> get_bounding_box(const vec<n, T>& a, const vec<n, T>& b, const vec<n, T>& c) {
    static_assert(n > 1);
    int min_x = static_cast<int>(std::floor(std::min({a[0], b[0], c[0]})));
    int min_y = static_cast<int>(std::floor(std::min({a[1], b[1], c[1]})));
    int max_x = static_cast<int>(std::ceil (std::max({a[0], b[0], c[0]})));
    int max_y = static_cast<int>(std::ceil (std::max({a[1], b[1], c[1]})));
    return bbox<vec<n, int>>{.bl = vec<n, int>{min_x, min_y}, .tr = vec<n, int>{max_x, max_y}};
}

template <std::size_t n>
double signed_area(const vec<n, double>& a, const vec<n, double>& b, const vec<n, double>& c) {
    static_assert(n > 1);
    return ((b[0] - a[0]) * (c[1] - a[1]) - (c[0] - a[0]) * (b[1] - a[1])) / 2.0;
}

template <std::size_t n>
double signed_area2(const vec<n, double>& a, const vec<n, double>& b, const vec<n, double>& c) {
    static_assert(n > 1);
    return (b[0] - a[0]) * (c[1] - a[1]) - (c[0] - a[0]) * (b[1] - a[1]);
}

void triangle(const vec3d& a,
              const vec3d& b,
              const vec3d& c,
              TGAImage& framebuffer,
              std::vector<double>& zbuffer,
              TGAColor color) {
    double total_area = signed_area(a, b, c);
    if (total_area < 1)
        return;

    bbox<vec3i> bb = get_bounding_box(a, b, c);

    int x_lo = std::max(0, bb.bl[0]);
    int y_lo = std::max(0, bb.bl[1]);
    int x_hi = std::min(width - 1, bb.tr[0]);
    int y_hi = std::min(height - 1, bb.tr[1]);

    vec3d p{0};

    double l1;
    double l2;
    double l3;

    double z;
    double oz;

    for (int y = y_lo; y <= y_hi; y++) {
        for (int x = x_lo; x <= x_hi; x++) {
            p[0] = x;
            p[1] = y;

            l1 = signed_area(p, b, c) / total_area;
            l2 = signed_area(a, p, c) / total_area;
            l3 = signed_area(a, b, p) / total_area;

            z = l1 * a[2] + l2 * b[2] + l3 * c[2];
            oz = zbuffer[x + (width * y)];

            if (l1 >= 0 && l2 >= 0 && l3 >= 0 && z >= oz) {
                zbuffer[x + (width * y)] = z;
                framebuffer.set(x, y, color);
            }
        }
    }
}

vec3d project(const vec3d& v) {
    return vec3d{
        (v[0] + 1.0f) * width / 2.0f,
        (v[1] + 1.0f) * height / 2.0f,
        v[2],
    };
}

vec3d rotY(const vec3d& v, const double& theta) {
    mat3d Ry;
    Ry[0] = {std::cos(theta), 0.0, std::sin(theta)};
    Ry[1] = {0.0, 1.0, 0.0};
    Ry[2] = {-std::sin(theta), 0.0, std::cos(theta)};
    return Ry * v;
}

vec3d persp(const vec3d& v, const double& distZ) {
    return v / (1 - v[2] / distZ);
}

void render_model(Model& m, TGAImage& framebuffer, std::vector<double>& zbuffer) {
    vec3d a;
    vec3d b;
    vec3d c;

    constexpr double theta = M_PI / 6;

    for (size_t iface = 0; iface < m.nfaces(); iface++) {
        a = m.vert(iface, 0);
        b = m.vert(iface, 1);
        c = m.vert(iface, 2);

        a = project(persp(rotY(a, theta), 3.0f));
        b = project(persp(rotY(b, theta), 3.0f));
        c = project(persp(rotY(c, theta), 3.0f));

        TGAColor rnd;
        for (int channel = 0; channel < 3; channel++)
            rnd[channel] = std::rand() % 255;

        triangle(a, b, c, framebuffer, zbuffer, rnd);
    }
}

void zbuffer_to_tga(const std::vector<double>& zbuffer, TGAImage& out) {
    constexpr double background = -std::numeric_limits<double>::max();

    double lo = std::numeric_limits<double>::max();
    double hi = std::numeric_limits<double>::lowest();
    for (double v : zbuffer) {
        if (v == background)
            continue;
        lo = std::min(lo, v);
        hi = std::max(hi, v);
    }
    double range = (hi > lo) ? (hi - lo) : 1.0;

    for (std::size_t y = 0; y < height; y++) {
        for (std::size_t x = 0; x < width; x++) {
            double v = zbuffer[x + (width * y)];
            unsigned char z =
                (v == background) ? 0 : static_cast<unsigned char>(255.0 * (v - lo) / range);
            out.set(x, y, {z});
        }
    }
}

int main(int argc, char** argv) {
    TGAImage framebuffer(width, height, TGAImage::RGB);
    TGAImage zbuffer_tga(width, height, TGAImage::GRAYSCALE);

    auto m = Model::from_file("obj/diablo3_pose/diablo3_pose.obj");
    if (!m) {
        std::cerr << "couldn't load model\n";
        return 1;
    }

    std::vector zbuffer(height * width, -std::numeric_limits<double>::max());

    render_model(*m, framebuffer, zbuffer);

    zbuffer_to_tga(zbuffer, zbuffer_tga);

    framebuffer.write_tga_file("framebuffer.tga");
    zbuffer_tga.write_tga_file("zbuffer.tga");

    return 0;
}
