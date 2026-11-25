# Shopping Bill Calculator

CS343L COAL Lab project (BSSE F24) — Momina Waheed Kiani (003085), Amber Shazad (003837).

C++ (`main.cpp`) validates input and prints the receipt. NASM x86-64 (`bill.asm`) calculates line totals, subtotal, 10% discount (at Rs. 1,000 or more, fraction dropped) and payable amount.

## Build and run (MSYS2 UCRT64)

```
nasm -f win64 -g -F cv8 bill.asm -o bill.obj
g++ -std=c++17 -Wall -Wextra -g main.cpp bill.obj -o shopping_bill.exe
./shopping_bill.exe
```

## Test cases

| Case | Items | Subtotal | Discount | Payable |
|---|---|---|---|---|
| Below threshold | 999 x 1 | 999 | 0 | 999 |
| At threshold | 500 x 2 | 1,000 | 100 | 900 |
| Multiple items | 200x2, 300x1, 150x3 | 1,150 | 115 | 1,035 |
| Truncation | 1,009 x 1 | 1,009 | 100 | 909 |
| Minimum | 1 x 1 | 1 | 0 | 1 |
| Maximum | ten of 10,000 x 100 | 10,000,000 | 1,000,000 | 9,000,000 |

## GDB

```
gdb ./shopping_bill.exe
set disassembly-flavor intel
break *calculate_bill
break *bill_done
run
```
