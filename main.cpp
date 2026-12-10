#include <iostream>
using namespace std;

// Same layout as in bill.asm: each int is 4 bytes, so don't reorder these
struct Bill {
    int itemTotals[10];
    int subtotal;
    int discount;
    int payable;
};

// Written in assembly (bill.asm)
extern "C" void calculate_bill(int prices[], int quantities[], int count, Bill* bill);

// Keeps asking until the user types a whole number from low to high
int readWhole(const char* label, int low, int high) {
    int value;
    while (true) {
        cout << label << " (" << low << "-" << high << "): ";
        cin >> value;
        if (cin.eof()) exit(1);  // no more input

        bool valid = cin && cin.peek() == '\n' && value >= low && value <= high;
        cin.clear();             // reset after bad input
        cin.ignore(1000, '\n');  // throw away the rest of the line

        if (valid) return value;
        cout << "Enter one whole number in the given range.\n";
    }
}

int main() {
    int prices[10];
    int quantities[10];
    Bill bill;

    int count = readWhole("Number of items", 1, 10);
    for (int i = 0; i < count; i++) {
        cout << "\nItem " << i + 1 << '\n';
        prices[i] = readWhole("Unit price in Rs.", 1, 10000);
        quantities[i] = readWhole("Quantity", 1, 100);
    }

    calculate_bill(prices, quantities, count, &bill);

    cout << "\nShopping Bill\n";
    for (int i = 0; i < count; i++) {
        cout << "Item " << i + 1 << ": " << prices[i] << " x " << quantities[i]
             << " = Rs. " << bill.itemTotals[i] << '\n';
    }
    cout << "Subtotal: Rs. " << bill.subtotal << '\n';
    cout << "Discount: Rs. " << bill.discount << '\n';
    cout << "Final payable: Rs. " << bill.payable << '\n';
}
