#include <iostream>
#include <string>

class Collector {
private:
    std::string text;
    int pieces;
public:
    Collector() : pieces(0) {}

    // operator definition
    // when the << operator is followed by a string, do what's in the body
    Collector& operator<<(const std::string& s) {
        text += s;
        pieces++;
        return *this; // return the object
    }

    // when the << operator is followed by an int, do what's in the body
    Collector& operator<<(int n) {
        text += std::to_string(n);
        pieces++;
        return *this;
    }

    void str() const { std::cout << text << std::endl; }
    void count() const { std::cout << pieces << " pieces" << std::endl; }
};

int main() {
    Collector out;
    out << "lamp" << " x" << 3;
    out.str();
    out.count();
}