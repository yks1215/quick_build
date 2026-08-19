#include <iostream>
#include "shape_math.h"
using namespace std;
 
int main() {
    auto s1 = gen_sphere(2, false);
    auto s2 = gen_sphere(2, true);
    auto s3 = gen_cylinder(2, 4, true);
    auto s4 = gen_cylinder(2, 4, false);
    auto s5 = gen_cone(3, 5, false);
    auto s6 = gen_cone(3, 5, true);
    auto s7 = gen_cylinder(2, 4, false, Axis3::X);
    auto s8 = gen_cone(3, 5, false, Dir6::ZN);
    auto s9 = gen_cylinder(2, 4, false, parse_axis3("west"));
    auto s10 = gen_cone(3, 5, false, parse_dir6("up"));
    std::cout << "gen_sphere(2,false) size=" << s1.size() << "\n";
    std::cout << "gen_sphere(2,true)  size=" << s2.size() << "\n";

    std::cout << "gen_cube(4,false) size=" << gen_cube(4, false).size() << "\n";

    std::cout << "gen_cylinder(2,4,false) size=" << s4.size() << "\n";
    std::cout << "gen_cylinder(2,4,true)  size=" << s3.size() << "\n";
    std::cout << "gen_cone(3,5,false) size=" << s5.size() << "\n";
    std::cout << "gen_cone(3,5,true)  size=" << s6.size() << "\n";
    std::cout << "gen_cylinder(2,4,false,Axis3::X) size=" << s7.size() << "\n";
    std::cout << "gen_cone(3,5,false,Dir6::ZN) size=" << s8.size() << "\n";
    std::cout << "gen_cylinder(2,4,false,parse_axis3(\"west\")) size=" << s9.size() << "\n";
    std::cout << "gen_cone(3,5,false,parse_dir6(\"up\")) size=" << s10.size() << "\n";

    return 0;
}

