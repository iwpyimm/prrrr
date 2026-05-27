#include <vector>
#include <ranges>
#include <cmath>
#include <iostream>
#include <numeric>
using namespace std;

template<ranges::sized_range Range>
auto geometric_means(const Range& a) 
{
    using ValueType = ranges::range_value_t<Range>;
    
    auto n = ranges::size(a);
    vector<ValueType> b;
    b.reserve(n);
    
    ValueType product = 1;
    
    for (size_t i = 0; i < n; ++i) 
    {
        product *= ranges::begin(a)[i];
        ValueType mean = pow(product, 1.0 / (i + 1));
        b.push_back(mean);
    }
    
    return b;
}


int main()
{
    double a[] {1,2,3,4,5,6,7};
    auto b = geometric_means(a);
    for (auto bi: b)
    {
        std::cout << bi << std::endl;
    }
}