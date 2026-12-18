#include <iostream>
#include <map>
#include <utility>

#include "pool_allocator.hpp"
#include "my_list.hpp"

static int factorial(int n) {
    int result = 1;
    for (int i = 2; i <= n; ++i) result *= i;
    return result;
}

template <typename Map>
void printMap(const Map& m, const char* title) {
    std::cout << "\n== " << title << " ==\n";
    for (const auto& kv : m)
        std::cout << kv.first << ' ' << kv.second << '\n';
}

template <typename List>
void printList(const List& lst, const char* title) {
    std::cout << "\n== " << title << " ==\n";
    for (const auto& x : lst)
        std::cout << x << ' ';
    std::cout << '\n';
}

int main() {
    std::map<int, int> mapDefault;

    for (int i = 0; i < 10; ++i)
        mapDefault.emplace(i, factorial(i));

    printMap(mapDefault, "std::map, std::allocator");

    using Pair = std::pair<const int, int>;
    PoolAllocator<Pair, 10> poolAlloc(10);
    std::map<int, int, std::less<int>, PoolAllocator<Pair, 10>> mapCustom(poolAlloc);

    for (int i = 0; i < 10; ++i)
        mapCustom.emplace(i, factorial(i));

    printMap(mapCustom, "std::map, PoolAllocator(10)");

    std::cout << "\n[диагностика аллокатора] блоков: " << poolAlloc.chunks()
              << ", зарезервировано слотов: " << poolAlloc.reserved()
              << ", свободно: " << poolAlloc.freeSlots() << '\n';

    MyList<int> listDefault;

    for (int i = 0; i < 10; ++i)
        listDefault.push_back(i);

    printList(listDefault, "MyList, std::allocator");

    MyList<int, PoolAllocator<int, 10>> listCustom(PoolAllocator<int, 10>(10));

    for (int i = 0; i < 10; ++i)
        listCustom.push_back(i);

    printList(listCustom, "MyList, PoolAllocator(10)");

    return 0;
}
