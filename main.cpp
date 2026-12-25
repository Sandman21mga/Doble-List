#include "List.hpp"
#include <iostream>
#include <stdexcept>

static void print(const List& l) {
    l.forEach([](int v) { std::cout << v << ' '; });
    std::cout << '\n';
}

static void printRev(const List& l) {
    l.forEachReverse([](int v) { std::cout << v << ' '; });
    std::cout << '\n';
}

int main() {
    List a;
    for (int i = 1; i <= 5; ++i) a.push_back(i);
    std::cout << "a:                 "; print(a);

    List b(a);
    a.push_front(0);
    a.insert(2, 99);

    std::cout << "a после правок:   "; print(a);
    std::cout << "b (копия цела):    "; print(b);
    std::cout << "b вперёд:          "; print(b);
    std::cout << "b назад:           "; printRev(b);

    std::cout << "erase(2) -> " << a.erase(2) << ", a: "; print(a);
    std::cout << "pop_front -> " << a.pop_front()
              << ", pop_back -> " << a.pop_back() << ", a: "; print(a);

    List c;
    c = a;
    std::cout << "c = a:             "; print(c);

    try { List e; e.pop_front(); }
    catch (const std::out_of_range& ex) { std::cout << "исключение: " << ex.what() << '\n'; }
    try { List e; e.pop_back(); }
    catch (const std::out_of_range&) { std::cout << "исключение: список пуст\n"; }

    {
        List big;
        for (int i = 0; i < 100000; ++i) big.push_back(i);
        std::cout << "big: size = " << big.size()
                  << ", empty = " << std::boolalpha << big.empty() << '\n';
        List bigCopy(big);
        std::cout << "bigCopy: size = " << bigCopy.size() << '\n';
    }

    return 0;
}