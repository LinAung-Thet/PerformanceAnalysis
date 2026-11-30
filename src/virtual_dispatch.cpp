#include <iostream>
#include <vector>
#include <chrono>

struct Base {
    virtual int run(int x) = 0;
};
struct Derived : public Base {
    int run(int x) override {
        return x * 2;
    }
};

int run(int x) {
    return x * 2;
}

int main() {
    Derived* obj = new Derived();
    Derived obj2 = Derived();
    int count = 10'000'000;

    auto start = std::chrono::high_resolution_clock::now();

    for (int i = 0; i <= count; ++i) {
        int result = obj->run(i);
    }

    auto end = std::chrono::high_resolution_clock::now();
    auto duration = std::chrono::duration_cast<std::chrono::milliseconds>(end - start).count();
    std::cout << "Time taken for virtual dispatch: " << duration << " ms" << std::endl;

    delete obj;

    start = std::chrono::high_resolution_clock::now();

    for (int i = 0; i <= count; ++i) {
        int result = obj2.run(i);
    }

    end = std::chrono::high_resolution_clock::now();
    duration = std::chrono::duration_cast<std::chrono::milliseconds>(end - start).count();
    std::cout << "Time taken for non-virtual dispatch: " << duration << " ms" << std::endl;

    start = std::chrono::high_resolution_clock::now();
    for (int i = 0; i <= count; ++i) {
        int result = run(i);
    }

    end = std::chrono::high_resolution_clock::now();
    duration = std::chrono::duration_cast<std::chrono::milliseconds>(end - start).count();
    std::cout << "Time taken for direct function call: " << duration << " ms" << std::endl;

    std::cout << "Virtual dispatch is slower than direct function call due to the overhead of dynamic dispatch, which involves looking up the function pointer in the vtable at runtime. In contrast, direct function calls are resolved at compile time, allowing for optimizations like inlining." << std::endl;

    std::cout << "Virtual calls block inlining, which blocks constant propagation, which blocks vectorization." << std::endl;

    return 0;
}