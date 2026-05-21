#include "geometry.h"
#include "model.h"
#include "tgaimage.h"

#include <cmath>
#include <iostream>
#include <utility>

constexpr int width = 1024;
constexpr int height = 1024;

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

vec2i project2d(const vec3d& v) {
    return vec2i{static_cast<int>((v[0] + 1.0f) * width / 2.0f),
                 static_cast<int>((v[1] + 1.0f) * height / 2.0f)};
}

bbox<vec2i> get_bounding_box(const vec2i& a, const vec2i& b, const vec2i& c) {
    int min_x = std::min(a[0], std::min(b[0], c[0]));
    int min_y = std::min(a[1], std::min(b[1], c[1]));
    int max_x = std::max(a[0], std::max(b[0], c[0]));
    int max_y = std::max(a[1], std::max(b[1], c[1]));

    return bbox<vec2i>{.bl = vec2i{min_x, min_y}, .tr = vec2i{max_x, max_y}};
}

double signed_triangle_area(const vec2i& a, const vec2i& b, const vec2i& c) {
    return ((b[0] - a[0]) * (c[1] - a[1]) - (c[0] - a[0]) * (b[1] - a[1])) / 2.0;
}

void triangle(
    const vec2i& a, const vec2i& b, const vec2i& c, TGAImage& framebuffer, TGAColor color) {
    double total_area = signed_triangle_area(a, b, c);
    if (total_area < 1)
        return;

    bbox<vec2i> bb = get_bounding_box(a, b, c);
    vec2i p;

    for (int x = bb.bl[0]; x < bb.tr[0]; x++) {
        for (int y = bb.bl[1]; y < bb.tr[1]; y++) {
            p[0] = x;
            p[1] = y;

            double l1 = signed_triangle_area(p, b, c) / total_area;
            double l2 = signed_triangle_area(a, p, c) / total_area;
            double l3 = signed_triangle_area(a, b, p) / total_area;

            if (l1 >= 0 && l2 >= 0 && l3 >= 0)
                framebuffer.set(x, y, color);
        }
    }
}

void render_model(Model& m, TGAImage& framebuffer) {
    vec3d ar;
    vec3d br;
    vec3d cr;

    for (size_t iface = 0; iface < m.nfaces(); iface++) {
        ar = m.vert(iface, 0);
        br = m.vert(iface, 1);
        cr = m.vert(iface, 2);

        vec2i a = project2d(ar);
        vec2i b = project2d(br);
        vec2i c = project2d(cr);

        TGAColor rnd;
        for (int c = 0; c < 3; c++)
            rnd[c] = std::rand() % 255;

        triangle(a, b, c, framebuffer, rnd);
    }
}

int main(int argc, char** argv) {
    TGAImage framebuffer(width, height, TGAImage::RGB);

    auto m = Model::from_file("obj/diablo3_pose/diablo3_pose.obj");
    if (!m) {
        std::cerr << "couldn't load model\n";
        return 1;
    }

    render_model(*m, framebuffer);

    // triangle(vec2i{7, 45}, vec2i{35, 100}, vec2i{45, 60}, framebuffer, red);
    // triangle(vec2i{120, 35}, vec2i{90, 5}, vec2i{45, 110}, framebuffer, white);
    // triangle(vec2i{115, 83}, vec2i{80, 90}, vec2i{85, 120}, framebuffer, green);

    framebuffer.write_tga_file("framebuffer.tga");

    return 0;
}
