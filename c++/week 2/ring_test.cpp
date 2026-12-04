#include "ring_buffer.h"
#include <cassert>
#include <iostream>

int main() {
    RingBuffer<double, 5> rb1;
    rb1.push(1.0);
    rb1.push(2.0);
    rb1.push(3.0);
    rb1.push(4.0);
    rb1.push(5.0);
    rb1.push(6.0);
    rb1.push(7.0);
    rb1.push(8.0);

    std::cout << "double";
    for (std::size_t i = 0; i < rb1.size(); ++i) {
        std::cout << ' ' << rb1[i];
    }
    std::cout << '\n';

    RingBuffer<int, 3> rb2;
    rb2.push(10);
    rb2.push(20);
    assert(rb2.size() == 2);
    rb2.push(30);
    rb2.push(40);

    std::cout << "int";
    for (std::size_t i = 0; i < rb2.size(); ++i) {
        std::cout << ' ' << rb2[i];
    }
    std::cout << '\n';

    std::cout << "all RingBuffer tests passed";
}