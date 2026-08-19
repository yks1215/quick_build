#pragma once

#include <set>
#include <string>
#include <tuple>

using Block = std::tuple<int, int, int>;
using Blocks = std::set<Block>;

enum class Axis3 {
    X,
    Y,
    Z
};

enum class Dir6 {
    XP,
    XN,
    YP,
    YN,
    ZP,
    ZN
};

Blocks gen_cube(int size, bool hollow = false);
Blocks gen_sphere(int radius, bool hollow = false);
Blocks gen_cylinder(int radius, int height, bool hollow = false, Axis3 axis = Axis3::Y);
Blocks gen_cone(int radius, int height, bool hollow = false, Dir6 apex_dir = Dir6::YP);

Axis3 parse_axis3(const std::string& axis_text, Axis3 default_axis = Axis3::Y);
Dir6 parse_dir6(const std::string& dir_text, Dir6 default_dir = Dir6::YP);