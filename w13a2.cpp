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

// auto reverse_demanding_random_array_access(const auto& container, auto func) {
//     auto new_cont = container;
//     auto sz = container.size();
//     for(size_t i=0; i<sz / 2; i++) {
//         auto t = container[i];
//         container[i] = container[sz-i-1];
//         container[sz-i-1] = t;
//     }
//     return new_cont;
// }

template<typename TYPE>
auto SWAP(TYPE& value1, TYPE& value2) {
    // TYPE t = value1;
    auto t = value1;
    value1 = value2;
    value2 = t;
}

auto reverse(const auto& container) {
    auto new_cont = container;
    auto it1 = new_cont.begin();
    auto it2 = new_cont.end();
    it2--;

    while(it1 < it2) {
        SWAP(*it1, *it2);
        // auto t = *it1;
        // *it1 = *it2;
        // *it2 = t;
        it1++;
        it2--;
    }
    return new_cont;
}

auto reverser() {
    return [](const auto& container) {
        return reverse(container);
    };
}

auto bubble_sort_ascending(const auto& container) {
    auto new_cont = container;
    auto n = new_cont.size();
    for(size_t i=0; i<n-1; i++) { // do it n-1 times for worst case
        auto swapped = false;
        for(size_t j=0; j<n-1; j++) {
            if(new_cont[j] > new_cont[j+1]) {
                swapped = true;
                SWAP(new_cont[j], new_cont[j+1]);
            }
        }
        if(!swapped)
            break;
    }
    return new_cont;
}

auto sorter() {
    return [](const auto& container) {
        return bubble_sort_ascending(container);
    };
}


template<typename Container>
auto take_first_x_items(const Container& container, std::size_t count) {
    auto new_cont = Container();
    auto it = container.begin();
    for(size_t i=0; i<count; i++) {
        new_cont.push_back(*it++);
        // it++;
    }
    return new_cont;
}

auto taker_first_x_items(std::size_t count) {
    return [count](const auto& container) {
        return take_first_x_items(container, count);
    };
}


template<std::size_t count, typename Container>
auto take_first_x_items_compiletime(const Container& container) {
    auto new_cont = Container();
    auto it = container.begin();
    for(size_t i=0; i<count; i++) {
        new_cont.push_back(*it++);
        // it++;
    }
    return new_cont;
}

template<size_t count>
auto taker_first_x_items_compiletime() {
    return [](const auto& container) {
        return take_first_x_items_compiletime<count>(container);
    };
}



int main() {
    auto v = std::vector<float>{5.5f, 1.1f, -2.2f, 3.5f, 10.5f};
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

    // print(v);
    // auto v_reversed = reverse(v);
    // print(v_reversed);

    v
        | PRINTER()
        | transformer(add5mul2)
        | PRINTER()
        | filterer(greater_or_equal_10)
        | PRINTER()
        | sorter()
        | PRINTER()
        | reverser()
        | PRINTER()
        // | taker_first_x_items(3)
        | taker_first_x_items_compiletime<3>()
        | PRINTER()
        | accumulator(adder, 0.0f)
        | PRINTER();

    return 0;
}
