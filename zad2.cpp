#include <iostream>
#include <set>
#include <string>
#include <vector>

int main() {
    const std::vector<std::string> ips = {
        "192.168.1.1", "10.0.0.5", "192.168.1.1",
        "172.16.0.1", "10.0.0.5", "8.8.8.8"
    };

    const std::set<std::string> unique_ips(ips.begin(), ips.end());

    std::cout << "Уникальные IP:\n";
    for (const auto& ip : unique_ips) {
        std::cout << ip << '\n';
    }
}