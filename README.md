# Shopping Bill Calculator

CS343L Computer Organization and Assembly Language Lab (BSSE F24)
Momina Waheed Kiani (003085) · Amber Shazad (003837)

A console program that reads a shopping cart and prints an itemized bill.

- **C++ (`main.cpp`)** validates input (1–10 items, price Rs. 1–10,000, quantity 1–100) and prints the receipt.
- **NASM x86-64 (`bill.asm`)** calculates each line total, the subtotal, the discount (10% at Rs. 1,000 or more, fraction dropped) and the final payable amount.

## Files

| File | Purpose |
|---|---|
| `main.cpp` | Input, validation, call to `calculate_bill`, receipt output |
| `bill.asm` | Billing calculation in assembly |
| `GUIDE.md` | How it works, GDB steps, test cases, viva notes |

## Quick start (MSYS2 UCRT64)

```
nasm -f win64 -g -F cv8 bill.asm -o bill.obj
g++ -std=c++17 -Wall -Wextra -g main.cpp bill.obj -o shopping_bill.exe
./shopping_bill.exe
```

## Example

Input `3`, then `200 2`, `300 1`, `150 3` (one value per prompt):

```
Item 1: 200 x 2 = Rs. 400
Item 2: 300 x 1 = Rs. 300
Item 3: 150 x 3 = Rs. 450
Subtotal: Rs. 1150
Discount: Rs. 115
Final payable: Rs. 1035
```

See [GUIDE.md](GUIDE.md) for details.
