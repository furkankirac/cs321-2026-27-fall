#include <iostream>
#include <string>
#include <vector>
#include <vector>

// transform, filter, accumulate
// in other languages:
// map, filter, reduce

using namespace std;

template<typename Container, typename Func>
void transform(Container& container, Func func) {
    for(int& item : container)
        func(item);
}


template<typename Container, typename Func>
auto filter(const Container& container, Func func) {
    auto new_cont = Container();
    for(const auto& item : container) {
        if(func(item))
            new_cont.push_back(item);
    }
    return new_cont;
}


template<typename Container>
void print(const Container& container) {
    for(const auto& item : container)
        cout << item << ", ";
    cout << endl;
}


int main() {

    // 1. transform: we want to change values to other values
    // 2. filter: conditional logic is essential (if statement)
    // 3. accumulation:

    auto v = std::vector<int>{1, 10, 20, 45};

    // transform by adding 5
    print(v);
    auto v_filtered = filter(v, [](const int& item) { return item > 15; });
    print(v_filtered);

    // transform(v, [](int& item) { item += 5; });
    // print(v);

    // for(int i=0; i<v.size(); i++)
    //     v[i] += 5;
    // for(auto it=v.begin(); it != v.end(); it++)
    //     *it += 5;
    // for(auto& item : v) // range-for
    //     item += 5;


    // filter and accumulate
    int sum = 0;
    for(int i=0; i<v.size(); i++)
        if(v[i] > 15)
            sum += v[i];

    // filter and accumulate
    int product = 1;
    for(int i=0; i<v.size(); i++)
        if(v[i] > 15)
            product *= v[i];



    // auto a = v.operator[](0);
    // auto a = v[0];


    // auto v = std::vector<int>(4); //{1, 10, 20, 45};
    // v[0] = 1;
    // v[1] = 10;
    // v[2] = 20;
    // v[3] = 45;


    return 0;
}
