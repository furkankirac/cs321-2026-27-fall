#include <iostream>
#include <string>

// function objects
// lambda functions
// transform, filter, accumulate

using namespace std;

// function object
struct FibonacciGenerator {
    int a;
    int b;

    FibonacciGenerator() : a(0), b(1) { } // default c-tor
    ~FibonacciGenerator() { }

    auto operator()() {
        auto nextval = a + b;
        auto prevval = b;
        a = b;
        b = nextval;
        return prevval;
    }
};

template<typename Func>
void run_many_10(Func& fg) {
    for(int i=0; i<10; i++)
        cout << fg() << " ";
}

template<int count, typename Func>
void run_many(Func& fg) {
    for(int i=0; i<count; i++)
        cout << fg() << " ";
}

template<typename Func>
void run_many(int count, Func& fg) {
    for(int i=0; i<count; i++)
        cout << fg() << " ";
}


void run_many_10_FibonacciGenerator(FibonacciGenerator& fg) {
    for(int i=0; i<10; i++)
        cout << fg() << " ";
}

// void run_many_10_whatevercompilerused(whatever& fg) {
//     for(int i=0; i<10; i++)
//         cout << fg() << " ";
// }

// 1 1 2 3 5 8 13 ...

// auto execute(const Callable& c) {
//     cout << "I am getting called" << endl;
// }

int main() {
    // Callable callable; // old way of doing it
    // almost always auto
    auto callable = FibonacciGenerator();
    // run_many_10<FibonacciGenerator>(callable);
    // run_many_10(callable);
    // run_many<3>(callable);
    run_many(3, callable);
    // execute(callable);
    // callable.operator()();
    // for(int i=0; i<10; i++)
    //     cout << callable() << " ";

    auto fib_gen = [a=0, b=1]() mutable {
        auto nextval = a + b;
        auto prevval = b;
        a = b;
        b = nextval;
        return prevval;
    };

    // for(int i=0; i<10; i++)
    //     cout << fib_gen() << " ";

    // run_many_10<decltype(fib_gen)>(fib_gen);
    run_many_10(fib_gen);

    // auto lambda_callable = [a=0, b=1]() {
    //     cout << "I am getting called (a lambda I am)" << endl;
    // };

    // lambda_callable();

    return 0;
}
