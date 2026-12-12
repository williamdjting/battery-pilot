#include <iostream>
#include <vector>

int main() {
    std::vector<int> v{1, 2, 3};
    std::cout << "Value: " << v[5] << "\n";   // out of bounds!
    return 0;
}