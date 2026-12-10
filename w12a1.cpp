#include <iostream>
#include <vector>
#include <string>

// transform, filter, accumulate
// map,       filter, reduce

using namespace std;

// struct Adder {
//     auto operator() (auto& acc, const auto& item) { acc += item; };
// };
// auto adder = Adder();

auto adder = [](auto& acc, const auto& item) { return acc + item; };
auto multiplier = [](auto& acc, const auto& item) { return acc * item; };

template<typename T>
struct TypeDisplayer; // forward decl.

void print(const auto& item) {
    cout << item << endl;
}

template<typename T>
void print(const std::vector<T>& container) {
    // typedef struct { int a; float b; string s; } MyCombo;
    // struct MyCombo { int a; float b; string s; };
    // MyCombo c;

    // typedef int INT;
    // using INT = int;

    // using Container = decltype(container);
    // TypeDisplayer<Container>();
    // Container a;

    // if constexpr(is_same_v<T, int>) {

    // }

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

auto ITEM_PRINTER() {
    return [](const auto& item) {
        print(item);
        return item;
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


// template<typename FUNC1, typename FUNC2>
// auto compose(FUNC1 func1, FUNC2 func2) {
auto compose(auto func1, auto func2) {
    return [func1, func2](auto x) {
        return func2(func1(x));
    };
}



int main() {
    auto v = std::vector<float>{1.1f, 2.2f, 3.5f};
    // print(v);
    // auto v_transformed = transform(v, [](float& item) { item *= 2; });
    // print(v_transformed);

    // transformer([](auto& item) { item++; })(PRINTER()(v));

    // auto pipeline = PRINTER()
    //                 | transformer([](auto& item) { item++; })
    //                 | PRINTER();

    auto add5 = [](const auto& item) { return item + 5; };
    auto mul2 = [](const auto& item) { return item * 2; };
    // auto add5mul2 = [](auto& item) { item = (item + 5) * 2; };
    auto add5mul2 = compose(add5, mul2); // add5 | mul2

    auto transformer_add5 = transformer(add5);
    auto transformer_mul2 = transformer(mul2);
    print(transformer_add5(v));
    print(transformer_mul2(v));

    print(transformer(add5mul2)(v));
    v
        | transformer(add5mul2)
        | PRINTER()
        | accumulator(adder, 0.0f)
        | ITEM_PRINTER();


    // v   | pipeline;
    // pipeline(v);
        // | accumulator(0.0f, adder)
        // | PRINTER()
        // ;

    return 0;
}
