#include "geometry.h"
#include "model.h"
#include "tgaimage.h"

#include <cmath>
#include <iostream>

constexpr int width = 1024;
constexpr int height = 1024;

constexpr TGAColor white = {255, 255, 255, 255};  // attention, BGRA order
constexpr TGAColor green = {0, 255, 0, 255};
constexpr TGAColor red = {0, 0, 255, 255};
constexpr TGAColor blue = {255, 128, 64, 255};
constexpr TGAColor yellow = {0, 200, 255, 255};

void line(int ax, int ay, int bx, int by, TGAImage& framebuffer, TGAColor color) {
    bool steep = std::abs(ax - bx) < std::abs(ay - by);
    if (steep) {  // if the line is steep, we transpose the image
        std::swap(ax, ay);
        std::swap(bx, by);
    }
    if (ax > bx) {  // make it left−to−right
        std::swap(ax, bx);
        std::swap(ay, by);
    }
    int y = ay;
    int ierror = 0;
    for (int x = ax; x <= bx; x++) {
        if (steep)  // if transposed, de−transpose
            framebuffer.set(y, x, color);
        else
            framebuffer.set(x, y, color);
        ierror += 2 * std::abs(by - ay);
        if (ierror > bx - ax) {
            y += by > ay ? 1 : -1;
            ierror -= 2 * (bx - ax);
        }
    }
}

vec2i project2d(vec3d v) {
    return vec2i{static_cast<int>((v[0] + 1.0f) * width / 2.0f),
                       static_cast<int>((v[1] + 1.0f) * height / 2.0f)};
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

        line(a[0], a[1], b[0], b[1], framebuffer, red);
        line(b[0], b[1], c[0], c[1], framebuffer, red);
        line(c[0], c[1], a[0], a[1], framebuffer, red);

        framebuffer.set(a[0], a[1], white);
        framebuffer.set(b[0], b[1], white);
        framebuffer.set(c[0], c[1], white);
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

    framebuffer.write_tga_file("framebuffer.tga");

    return 0;
}
