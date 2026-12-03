#include <iostream>
#include <numeric>
#include <vector>

int main() {
    std::vector<int> values = {1, 2, 3, 4, 5};
    int total = std::accumulate(values.begin(), values.end(), 0);

    std::cout << "GitHub connection test succeeded! Sum = " << total << '\n';
    return 0;
}
