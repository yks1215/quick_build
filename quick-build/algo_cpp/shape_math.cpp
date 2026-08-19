#include "shape_math.h"
#include <cmath>
#include <cctype>

namespace {

inline void add_block(Blocks& blocks, int x, int y, int z) {
    blocks.insert(Block{x, y, z});
}

inline void add_cylinder_point(Blocks& blocks, Axis3 axis, int axial, int r1, int r2) {
    if (axis == Axis3::Y) {
        add_block(blocks, r1, axial, r2);
    } else if (axis == Axis3::X) {
        add_block(blocks, axial, r1, r2);
    } else {
        add_block(blocks, r1, r2, axial);
    }
}

inline void add_cone_point(Blocks& blocks, Dir6 dir, int axial, int r1, int r2) {
    if (dir == Dir6::YP) {
        add_block(blocks, r1, axial, r2);
    } else if (dir == Dir6::YN) {
        add_block(blocks, r1, -axial, r2);
    } else if (dir == Dir6::XP) {
        add_block(blocks, axial, r1, r2);
    } else if (dir == Dir6::XN) {
        add_block(blocks, -axial, r1, r2);
    } else if (dir == Dir6::ZP) {
        add_block(blocks, r1, r2, axial);
    } else {
        add_block(blocks, r1, r2, -axial);
    }
}

std::string normalize_token(const std::string& s) {
    std::string out;
    out.reserve(s.size());
    for (char ch : s) {
        unsigned char u = static_cast<unsigned char>(ch);
        if (std::isalnum(u) || ch == '+' || ch == '-') {
            out.push_back(static_cast<char>(std::tolower(u)));
        }
    }
    return out;
}

}  // namespace

Blocks gen_cube(int size, bool hollow) {
    Blocks blocks;
    int hw = size / 2;

    for (int x = -hw; x < size - hw; x++) {
        for (int y = -hw; y < size - hw; y++) {
            for (int z = -hw; z < size - hw; z++) {
                if (!hollow) {
                    add_block(blocks, x, y, z);
                    continue;
                }

                bool on_face =
                    x == -hw || x == size - hw - 1 ||
                    y == -hw || y == size - hw - 1 ||
                    z == -hw || z == size - hw - 1;
                if (on_face) add_block(blocks, x, y, z);
            }
        }
    }
    return blocks;
}

Blocks gen_sphere(int radius, bool hollow) {
    Blocks blocks;

    const int r2 = radius * radius;
    const int inner = (radius - 1) * (radius - 1);

    for (int x = -radius; x <= radius; x++) {
        for (int y = -radius; y <= radius; y++) {
            for (int z = -radius; z <= radius; z++) {
                const int d2 = x * x + y * y + z * z;
                if (d2 <= r2 && (!hollow || d2 > inner)) {
                    add_block(blocks, x, y, z);
                }
            }
        }
    }
    return blocks;
}

Blocks gen_cylinder(int radius, int height, bool hollow, Axis3 axis) {
    Blocks blocks;

    const int r2 = radius * radius;
    const int inner = (radius - 1) * (radius - 1);
    int hh = height / 2;

    for (int y = -hh; y < height - hh; y++) {
        for (int x = -radius; x <= radius; x++) {
            for (int z = -radius; z <= radius; z++) {
                const int d2 = x * x + z * z;
                if (d2 > r2) continue;

                if (!hollow || d2 > inner || y == -hh || y == height - hh - 1) {
                    add_cylinder_point(blocks, axis, y, x, z);
                }
            }
        }
    }
    return blocks;
}

Blocks gen_cone(int radius, int height, bool hollow, Dir6 apex_dir) {
    Blocks blocks;
    if (height <= 0 || radius < 0) return blocks;

    for (int y = 0; y < height; y++) {
        int rr = radius;
        if (height > 1) {
            const double t = 1.0 - static_cast<double>(y) / static_cast<double>(height - 1);
            rr = static_cast<int>(std::lround(radius * t));
            if (rr < 0) rr = 0;
        }

        const int r2 = rr * rr;
        const int inner = (rr - 1) * (rr - 1);

        for (int x = -rr; x <= rr; x++) {
            for (int z = -rr; z <= rr; z++) {
                const int d2 = x * x + z * z;
                if (d2 > r2) continue;

                if (!hollow || d2 > inner || y == 0) {
                    add_cone_point(blocks, apex_dir, y, x, z);
                }
            }
        }
    }
    return blocks;
}

Axis3 parse_axis3(const std::string& axis_text, Axis3 default_axis) {
    const std::string t = normalize_token(axis_text);
    if (t == "x" || t == "+x" || t == "-x" || t == "east" || t == "west") return Axis3::X;
    if (t == "y" || t == "+y" || t == "-y" || t == "up" || t == "down") return Axis3::Y;
    if (t == "z" || t == "+z" || t == "-z" || t == "south" || t == "north") return Axis3::Z;
    return default_axis;
}

Dir6 parse_dir6(const std::string& dir_text, Dir6 default_dir) {
    const std::string t = normalize_token(dir_text);
    if (t == "xp" || t == "+x" || t == "east" || t == "right") return Dir6::XP;
    if (t == "xn" || t == "-x" || t == "west" || t == "left") return Dir6::XN;
    if (t == "yp" || t == "+y" || t == "up" || t == "top") return Dir6::YP;
    if (t == "yn" || t == "-y" || t == "down" || t == "bottom") return Dir6::YN;
    if (t == "zp" || t == "+z" || t == "south" || t == "forward") return Dir6::ZP;
    if (t == "zn" || t == "-z" || t == "north" || t == "back") return Dir6::ZN;
    return default_dir;
}

