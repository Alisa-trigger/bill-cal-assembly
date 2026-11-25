#include <cstddef>
#include <cstdint>
#include <cstdlib>
#include <iostream>
#include <sstream>
#include <string>

constexpr int MAX_ITEMS = 10;

struct Bill {
    std::int32_t itemTotals[MAX_ITEMS];
    std::int32_t subtotal;
    std::int32_t discount;
    std::int32_t payable;
};

static_assert(offsetof(Bill, subtotal) == 40, "subtotal offset");
static_assert(offsetof(Bill, discount) == 44, "discount offset");
static_assert(offsetof(Bill, payable) == 48, "payable offset");

extern "C" void calculate_bill(const std::int32_t* prices,
                              const std::int32_t* quantities,
                              std::int32_t count, Bill* bill);

int readWhole(const std::string& label, int low, int high) {
    while (true) {
        std::cout << label << " (" << low << "-" << high << "): ";
        std::string line;
        if (!std::getline(std::cin, line)) {
            std::cerr << "\nInput ended. Bill cancelled.\n";
            std::exit(EXIT_FAILURE);
        }

        std::istringstream input(line);
        int value;
        char extra;
        if ((input >> value) && !(input >> extra) &&
            value >= low && value <= high) {
            return value;
        }
        std::cout << "Enter one whole number in the given range.\n";
    }
}

int main() {
    std::int32_t prices[MAX_ITEMS]{};
    std::int32_t quantities[MAX_ITEMS]{};
    Bill bill{};

    const int count = readWhole("Number of items", 1, MAX_ITEMS);
    for (int i = 0; i < count; ++i) {
        std::cout << "\nItem " << i + 1 << '\n';
        prices[i] = readWhole("Unit price in Rs.", 1, 10000);
        quantities[i] = readWhole("Quantity", 1, 100);
    }

    calculate_bill(prices, quantities, count, &bill);

    std::cout << "\nShopping Bill\n";
    for (int i = 0; i < count; ++i) {
        std::cout << "Item " << i + 1 << ": " << prices[i] << " x "
                  << quantities[i] << " = Rs. " << bill.itemTotals[i]
                  << '\n';
    }
    std::cout << "Subtotal: Rs. " << bill.subtotal << '\n'
              << "Discount: Rs. " << bill.discount << '\n'
              << "Final payable: Rs. " << bill.payable << '\n';
    return 0;
}
