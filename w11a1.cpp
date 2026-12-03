#include <iostream>
#include <string>
#include <vector>

// transform, filter, accumulate
// map,       filter, reduce

using namespace std;


auto adder = [](auto& acc, const auto& item) { acc += item; };
auto multiplier = [](auto& acc, const auto& item) { acc *= item; };


template<typename Container, typename Func>
void transform_inline(Container& container, Func func) {
    // for(auto it=container.begin(); it != container.end(); it++)
    //     func(*it);
    for(auto& item : container)
        func(item);
}

template<typename Container, typename Func>
[[nodiscard]] Container transform(const Container& container, Func func) {
    auto cont_new = container; // copy constructor
    for(auto& item : cont_new)
        func(item);
    return cont_new;
}

// duck typing -> type erasure

// HIGHER ORDER FUNCTION
template<typename Container, typename Callable>
auto filter(const Container& container, Callable callable) {
    auto new_cont = Container();
    // goto label;
    for(const auto& item : container) {
        if(callable(item))
            new_cont.push_back(item);
    }
    // label:
    return new_cont;
}


template<typename Container>
void print(const Container& container) {
    for(const auto& item : container)
        cout << item << ", ";
    cout << endl;
}


struct Whatever {
    void operator() (float& item) {
        item *= 2;
    }
};

template<typename Container, typename T, typename Callable>
auto accumulate(const Container& cont, T init, Callable callable) {
    auto acc = init;
    for(const auto& item : cont) {
        callable(acc, item);
        // sum += item;
        // counter++;
    }
    return acc;
}

int main() {
    auto v = std::vector<float>{1.1f, 2.2f, 3.5f};
    print(v);
    // Whatever whatever;
    // auto whatever = Whatever();
    // transform_inline(v, whatever);
    // std::vector<float> C = transform(v, [](float& item) { item *= 2; });
    auto C = transform(v, [](float& item) { item *= 2; });
    print(C);

    // auto avg = 0.0f; // float
    // auto counter = v.size(); // int
    // for(const auto& item : v) {
    //     avg += item;
    //     // counter++;
    // }
    // avg /= counter;

    auto avg = accumulate(v, 0.0f, adder);
    avg /= v.size();
    cout << "average=" << avg << endl;

    auto product = accumulate(v, 1.0f, multiplier);
    cout << "product=" << product << endl;


    return 0;
}
