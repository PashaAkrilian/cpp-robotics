#include <cstddef>
#include <iostream>
#include <utility>
#include "myvector.hpp"
#include "mysmartptr.hpp"

int main() {
    MyVector<int> v;
    for (int i = 1; i <= 5; ++i) {
        v.push_back(i * 10);
    }

    for (std::size_t i = 0; i < v.size(); ++i) {
        std::cout << v[i] << " ";
    }
    std::cout << "\nsize=" << v.size() << " capacity=" << v.capacity() << "\n";

    MyVector<int> a;
    a.push_back(1);

    MyVector<int> b = a;
    b[0] = 99;
    std::cout << a[0] << " " << b[0] << "\n";

    MyVector<int> c = std::move(b);
    std::cout << c[0] << " size=" << c.size() << " b.size=" << b.size() << "\n";
    
    MySmartPtr<int> p(new int(42));
    std::cout << *p << "\n";

    MySmartPtr<int> q = std::move(p);
    std::cout << (p ? "p ada" : "p kosong") << " " << *q << "\n";

    return 0;
}