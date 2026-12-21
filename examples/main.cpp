#include "../cl.h"
#include <iostream>

int main() {
    auto coin = cl::sfx("coin");
    auto jump = cl::sfx("jump");
    cl::write_wav("coin.wav", coin);
    cl::write_wav("jump.wav", jump);
    std::cout << "Generated coin.wav & jump.wav using cl.h\n";
    return 0;
}
