#include <cassert>
#include <vector>

#include "sensor_buffer.h"

int main() {
    std::puts("test1: put two buffers into a vector");
    std::vector<SensorBuffer> buffers;
    buffers.push_back(SensorBuffer(3));
    buffers[0].push(1.0);
    buffers.push_back(SensorBuffer(3));
    buffers[1].push(2.0);
    assert(buffers[0][0] == 1.0 && buffers[1][0] == 2.0);

    std::puts("test2: move transfers ownership");
    SensorBuffer a(5);
    a.push(9.9);
    SensorBuffer b(std::move(a));
    assert(!a.owns_memory() && a.empty());
    assert(b.size() == 1 && b[0] == 9.9);

    std::puts("test3: copy is independent");
    SensorBuffer c(3);
    c.push(1.0);
    SensorBuffer d(c);
    d.push(2.0);
    assert(c.size() == 1 && d.size() == 2);

    std::puts("test4: self-assignment is safe");
    SensorBuffer& alias = c; // 直接寫 c = c; 會被 clang 的 -Wall 警告
    c = alias;
    assert(c.size() == 1 && c[0] == 1.0);

    std::puts("all SensorBuffer tests passed");
}