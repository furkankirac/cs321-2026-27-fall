// C: union, C++: std::variant
// std::pair, std::tuple, std::get

#include <iostream>
#include <vector>
#include <string>

using namespace std;

auto adder = [](auto& acc, const auto& item) { return acc + item; };
auto multiplier = [](auto& acc, const auto& item) { return acc * item; };

void print(const auto& item) {
    cout << item << endl;
}

template<typename T>
void print(const std::vector<T>& container) {
    for(const auto& item : container)
        cout << item << ", ";
    cout << endl;
}

template<typename Container, typename Func>
[[nodiscard]] Container transform(const Container& container, Func func) {
    auto cont_new = container; // copy constructor
    for(auto& item : cont_new)
        item = func(item);
    return cont_new;
}

template<typename Container, typename T, typename Callable>
auto accumulate(const Container& cont, T init, Callable callable) {
    auto acc = init;
    for(const auto& item : cont) {
        acc = callable(acc, item);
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
    return [how_to_transform](auto& container) {
        return transform(container, how_to_transform);
    };
}

auto accumulator(auto how_to_accumulate, auto init) {
    return [how_to_accumulate, init](const auto& container) {
        return accumulate(container, init, how_to_accumulate);
    };
}

template<typename LEFT, typename RIGHT>
auto operator|(const LEFT& container, const RIGHT& callable) {
    return callable(container);
}

auto compose(auto func1, auto func2) {
    return [func1, func2](auto x) {
        return func2(func1(x));
    };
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


auto filterer(auto callable) {
    return [callable](const auto& container) {
        return filter(container, callable);
    };
}

int main() {
    auto v = std::vector<float>{1.1f, -2.2f, 3.5f};
    // auto v = std::vector<string>{"hi", "there"};

    auto add5 = [](const auto& item) { return item + 5; };
    auto mul2 = [](const auto& item) { return item * 2; };
    // auto add5mul2 = [](auto& item) { item = (item + 5) * 2; };
    auto add5mul2 = compose(add5, mul2); // add5 | mul2

    auto greater_or_equal_10 = []<typename T>(const T& item) {
        // if constexpr(std::is_same_v<T, int>) {

        // } else {

        // }
        return item >= 10;
    };

    // int last_idx = v.size() - 1;
    // for(int i=last_idx; i>last_idx-2; i--) {

    // }

    v
        | PRINTER()
        | transformer(add5mul2)
        | PRINTER()
        | filterer(greater_or_equal_10)
        | PRINTER()
        | accumulator(adder, 0.0f)
        | PRINTER();

    return 0;
}
