#include <iostream>
#include <map>
#include <string>

using Inventory = std::map<std::string, int>;

void add_product(Inventory& inventory, const std::string& name, int quantity) {
    inventory[name] += quantity;
}

bool update_quantity(Inventory& inventory, const std::string& name, int quantity) {
    auto product = inventory.find(name);
    if (product == inventory.end()) {
        return false;
    }

    product->second = quantity;
    return true;
}

bool remove_product(Inventory& inventory, const std::string& name) {
    return inventory.erase(name) != 0;
}

void print_inventory(const Inventory& inventory) {
    for (const auto& [name, quantity] : inventory) {
        std::cout << name << " — " << quantity << " шт.\n";
    }
}

int main() {
    Inventory inventory;

    add_product(inventory, "Чай", 5);
    add_product(inventory, "Кофе", 3);
    std::cout << "После добавления:\n";
    print_inventory(inventory);

    update_quantity(inventory, "Чай", 8);
    std::cout << "\nПосле обновления количества чая:\n";
    print_inventory(inventory);

    remove_product(inventory, "Кофе");
    std::cout << "\nПосле удаления кофе:\n";
    print_inventory(inventory);
}