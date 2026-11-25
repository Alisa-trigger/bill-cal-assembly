# Shopping Bill Calculator — Guide

CS343L Computer Organization and Assembly Language Lab, BSSE F24
Momina Waheed Kiani (003085), Amber Shazad (003837)

## 1. How the program works

1. **`main.cpp` reads the cart.** `readWhole` reads a full line, accepts exactly one integer inside the allowed range and asks again otherwise (so `0`, `12.5`, `4 5` and `101` are rejected). Prices and quantities go into two `int32` arrays of 10 elements.
2. **`main.cpp` calls `calculate_bill(prices, quantities, count, &bill)`.** On Windows x64 the arguments arrive in registers:

   | Argument | Register | Meaning |
   |---|---|---|
   | prices | RCX | address of `prices[0]` |
   | quantities | RDX | address of `quantities[0]` |
   | count | R8D | number of items (1–10) |
   | bill | R9 | address of the output struct |

3. **`bill.asm` calculates the bill.**
   - `R10` is the item index, `R11D` the running subtotal, both start at 0.
   - Each pass: `mov eax, [rcx + r10*4]` loads the price, `imul eax, [rdx + r10*4]` multiplies by the quantity, the result is stored in `itemTotals[i]` and added to the subtotal. `cmp` / `jge` ends the loop when the index equals the count.
   - If the subtotal is below 1000 (`cmp` + `jl`), the discount is 0. Otherwise `div` by 10 gives the discount and drops any fraction (`edx` is cleared first because `div` divides `EDX:EAX`).
   - Subtotal, discount and payable (subtotal − discount) are written to the struct and the procedure returns.
4. **`main.cpp` prints the receipt** from the struct that assembly filled in.

### Output struct layout (shared by both files)

| Field | Offset from R9 | Bytes |
|---|---|---|
| itemTotals[0..9] | 0 | 40 |
| subtotal | 40 | 4 |
| discount | 44 | 4 |
| payable | 48 | 4 |

`static_assert` checks in `main.cpp` stop compilation if these offsets change.

## 2. Build and run (MSYS2 UCRT64)

Use the **MSYS2 UCRT64** shell, not the plain MSYS one. NASM is installed with
`pacman -S mingw-w64-ucrt-x86_64-nasm`.

```
cd /c/Users/Princess/Desktop/coal-project
nasm -f win64 -g -F cv8 bill.asm -o bill.obj
g++ -std=c++17 -Wall -Wextra -g main.cpp bill.obj -o shopping_bill.exe
./shopping_bill.exe
```

After editing `bill.asm` rerun both build commands; after editing only `main.cpp` rerun the `g++` command.

Example input (one value per prompt): `3`, `200`, `2`, `300`, `1`, `150`, `3`

```
Item 1: 200 x 2 = Rs. 400
Item 2: 300 x 1 = Rs. 300
Item 3: 150 x 3 = Rs. 450
Subtotal: Rs. 1150
Discount: Rs. 115
Final payable: Rs. 1035
```

## 3. Debugging with GDB (for the screenshots)

```
gdb ./shopping_bill.exe
```

At the `(gdb)` prompt:

```
set disassembly-flavor intel
break *calculate_bill
break *bill_done
run
```

Enter the three-item inputs, then at the first stop (`calculate_bill`):

```
info registers rcx rdx r8 r9
x/3dw $rcx
x/3dw $rdx
```

Expect R8 = 3, prices 200 300 150, quantities 2 1 3. Screenshot 1.

```
continue
info registers r10 r11 eax edx r8
x/3dw $r9
x/3dw $r9+40
```

At `bill_done` expect R10 = 3, R11 = 1150, EAX = 115, EDX = 0, R8 = 1035; memory shows 400 300 450 and 1150 115 1035. Screenshot 2. Then `continue` and `quit`.

## 4. Test cases

| Case | Items | Subtotal | Discount | Payable |
|---|---|---|---|---|
| Below threshold | 999 × 1 | 999 | 0 | 999 |
| At threshold | 500 × 2 | 1,000 | 100 | 900 |
| Multiple items | 200×2, 300×1, 150×3 | 1,150 | 115 | 1,035 |
| Truncation | 1,009 × 1 | 1,009 | 100 | 909 |
| Minimum | 1 × 1 | 1 | 0 | 1 |
| Maximum | ten items of 10,000 × 100 | 10,000,000 | 1,000,000 | 9,000,000 |

Retry test: count 0 or 11, price 12.5 and quantity 101 should each repeat the prompt.

## 5. Viva notes

- **Where does the logic run?** In `calculate_bill` in `bill.asm`.
- **What is `[rdx + r10*4]`?** Scaled indexed addressing: RDX is the array base, R10 the index, 4 the element size in bytes.
- **Why stop at index = count?** Valid indexes are 0 to count − 1; `jge` avoids reading past the last item.
- **Why clear EDX before `div`?** A 32-bit `div` divides `EDX:EAX`; the subtotal fits in EAX so the high half must be 0.
- **Why `jl` for the threshold?** It skips only values below 1000, so exactly 1000 falls through to the division and gets the discount.
- **CMP vs SUB?** Both set flags; SUB stores the result, CMP does not.
- **How are results returned?** C++ passes `&bill` in R9 and assembly writes into it, so the function is `void`.
- **Why can GDB show subtotal 0 at `bill_loop`?** The breakpoint hits before the first iteration; check `bill_done` for the final value.
- **Practice change:** set `THRESHOLD` to 2000, rebuild; 1,999 × 1 pays 1,999 and 2,000 × 1 pays 1,800.
