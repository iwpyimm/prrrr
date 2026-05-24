#include <iostream>
#include <vector>
#include <algorithm>
#include <functional>
using namespace std;

template <typename Range, typename Predicate, typename Compare1, typename Compare2>
void partitionAndSort(Range& range, Predicate pred, Compare1 comp1, Compare2 comp2)
{
    auto pivot = std::partition(std::begin(range), std::end(range), pred);
    std::sort(std::begin(range), pivot, comp1);
    std::sort(pivot, std::end(range), comp2);
}

int main()
{
    std::vector<int> v = { 5, 7, 10, 4, 0, 2, 12, 8, 3, 9 };
    partitionAndSort(v, [](int x) { return x % 2 == 0; }, std::less<int>(), std::greater<int>());
    for (int n : v) std::cout << n << " ";
    return 0;
}