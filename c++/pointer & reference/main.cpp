#include <iostream>

int main() {
    int x = 10;
    int* p = &x;
    int** pp = &p;
    int& r = x;
    std::cout << "x=" << x << " &x=" << &x << '\n'; // x=10 &x=address of x
    std::cout << "p=" << p << " *p=" << *p << " &p=" << &p << '\n'; // p=address of x *p=10 &p=address of p
    std::cout << "pp=" << pp << " *pp=" << *pp << " **pp=" << **pp << '\n'; // pp=address of p *pp=address of x **p=10
    std::cout << "&r=" << &r << '\n';   // 和 &x 一樣：參考沒有自己的位址
    **pp = 99;
    std::cout << "x=" << x << '\n'; // x=99
}