#include <iostream>
#include <string>
#include <vector>

// transform, filter, accumulate
// map,       filter, reduce

using namespace std;


auto adder = [](auto& acc, const auto& item) { acc += item; };
auto multiplier = [](auto& acc, const auto& item) { acc *= item; };

template<typename Container>
void print(const Container& container) {
    for(const auto& item : container)
        cout << item << ", ";
    cout << endl;
}

template<typename Container, typename Func>
[[nodiscard]] Container transform(const Container& container, Func func) {
    auto cont_new = container; // copy constructor
    for(auto& item : cont_new)
        func(item);
    return cont_new;
}

template<typename Container, typename Callable>
auto filter(const Container& container, Callable callable) {
    auto new_cont = Container();
    for(const auto& item : container) {
        if(callable(item))
            new_cont.push_back(item);
    }
    return new_cont;
}

template<typename Container, typename T, typename Callable>
auto accumulate(const Container& cont, T init, Callable callable) {
    auto acc = init;
    for(const auto& item : cont) {
        callable(acc, item);
    }
    return acc;
}

auto PRINTER() {
    return [](const auto& container) {
        print(container);
        return container;
    };
}

template<typename BusinessLogic>
auto transformer(BusinessLogic how_to_transform) {
    return [how_to_transform](const auto& container) {
        return transform(container, how_to_transform);
    };
}

template<typename LEFT, typename RIGHT>
auto operator|(const LEFT& container, const RIGHT& callable) {
    return callable(container);
}

int main() {
    auto v = std::vector<float>{1.1f, 2.2f, 3.5f};
    // print(v);
    // auto v_transformed = transform(v, [](float& item) { item *= 2; });
    // print(v_transformed);

    v   | PRINTER()
        | transformer([](auto& item) { item++; })
        | PRINTER();
        // | accumulator(0.0f, adder)
        // | PRINTER()
        // ;

    return 0;
}
