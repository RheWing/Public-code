#include <iostream>
#include <random>

int main() {
    std::random_device rd;
    std::mt19937 gen(rd());
    
    std::uniform_int_distribution<int> distrib(0, 1);

    int random_bit = distrib(gen);
    std::string ans = (random_bit == 1 ? "Emilija" : "Nina");
    std::cout << ans;

    return 0;
}