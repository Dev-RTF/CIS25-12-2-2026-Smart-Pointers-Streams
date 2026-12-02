#include <iostream>
#include <string>

// this is basically what a smart pointer is
template <typename T>
class SmartPointer {
    T* ptr;
    SmartPointer(T* ptrArgument) : ptr(ptrArgument) {}
    ~SmartPointer() {
        delete ptr; // we've guaranteed that as soon as the SmartPointer object goes out of scope, it gets deleted
    }
};

// // structs are like wrappers/containers for data; "beans" in java
// struct Lamp {
//     std::string name;
//     Lamp(const std::string& n) : name(n) { std::cout << name << " created\n"; }
//     ~Lamp() { std::cout << name << " destroyed\n"; } // destructors run when the object goes out of scope
// };

// void check(int watts) {
//     Lamp* lamp = new Lamp("desk"); // made on the heap
//     if (watts > 60) {
//         std::cout << "Too bright\n";
//         return;
//     }
//     std::cout << "Fine\n";
//     delete lamp; // if watts > 60, we never reach this delete despite lamp being out of scope by this point, so there's a memory leak: program holds memory that it isn't using
// }

#include <memory>

struct Lamp {
    std::string name;
    Lamp(const std::string& n) : name(n) { std::cout << name << " created\n"; }
    ~Lamp() { std::cout << name << " destroyed\n"; }
};

void check(int watts) {
    std::unique_ptr<Lamp> lamp(new Lamp("desk")); // the smart pointer takes the pointer
    if (watts > 60) {
        std::cout << "Too bright\n";
        return;
    }
    std::cout << lamp->name << " has " << (*lamp).name.size() << " letters\n"; // (*lamp).name can be written as lamp->name
}

int main() {
    // check(40);
    // check(100);

    // shared_ptr: pointer that can have multiple owners
    std::shared_ptr<Lamp> a = std::make_shared<Lamp>("desk");
    std::cout << "owners: " << a.use_count() << "\n";
    
    // artificial scope
    {
        std::shared_ptr<Lamp> b = a;
        std::cout << "owners: " << a.use_count() << "\n";
    }
    std::cout << "owners: " << a.use_count() << "\n";
    std::cout << "end of main\n";
}