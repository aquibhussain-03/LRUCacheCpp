 #include <iostream>
#include <limits>
#include "LRUCache.h"



static const int DEFAULT_CAPACITY = 3;

void printMenu(const LRUCache& cache) {
    std::cout << "----------- LRU Cache (capacity=" << cache.getCapacity() << ") -----------\n";
    std::cout << "1) Insert (put)\n";
    std::cout << "2) Get\n";
    std::cout << "3) Display current state\n";
    std::cout << "4) Clear cache\n";
    std::cout << "5) Exit\n";
    std::cout << "----------------------------------------------\n";
    std::cout << "Enter choice: ";
}

int main() {
    LRUCache cache(DEFAULT_CAPACITY);
    int choice = 0;
    while (true) {
        printMenu(cache);
        if (!(std::cin >> choice)) {
            std::cin.clear();
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            std::cout << "Invalid input. Try again.\n";
            continue;
        }
        if (choice == 1) {
            int key, value;
            std::cout << "Enter key (int): ";
            std::cin >> key;
            std::cout << "Enter value (int): ";
            std::cin >> value;
            cache.put(key, value);
            std::cout << "OK. Inserted/Updated (" << key << ", " << value << ").\n";
        } else if (choice == 2) {
            int key;
            std::cout << "Enter key to get: ";
            std::cin >> key;
            int val = cache.get(key);
            if (val == -1) {
                std::cout << "Key " << key << " not found.\n";
            } else {
                std::cout << "Value: " << val << "\n";
            }
        } else if (choice == 3) {
            cache.display();
        } else if (choice == 4) {
            cache.clear();
            std::cout << "Cache cleared.\n";
        } else if (choice == 5) {
            std::cout << "Bye!\n";
            break;
        } else {
            std::cout << "Invalid choice. Try again.\n";
        }
        std::cout << "\n";
    }
    return 0;
}