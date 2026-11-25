THRESHOLD    equ 1000
DIVISOR      equ 10
SUBTOTAL_OFF equ 40
DISCOUNT_OFF equ 44
PAYABLE_OFF  equ 48

section .text
global calculate_bill
global bill_loop
global bill_done

; Windows x64 arguments:
; RCX = prices, RDX = quantities, R8D = count, R9 = bill
calculate_bill:
    xor r10d, r10d             ; index = 0
    xor r11d, r11d             ; subtotal = 0

bill_loop:
    cmp r10d, r8d
    jge bill_discount          ; stop before reading past the last item

    mov eax, [rcx + r10*4]     ; prices[index]
    imul eax, [rdx + r10*4]    ; EAX = price * quantity
    mov [r9 + r10*4], eax      ; bill->itemTotals[index]
    add r11d, eax              ; subtotal += item total
    inc r10d
    jmp bill_loop

bill_discount:
    xor eax, eax               ; default discount = 0
    cmp r11d, THRESHOLD
    jl bill_store              ; below Rs. 1000: keep zero

    mov eax, r11d              ; low half of dividend
    xor edx, edx               ; high half of dividend = 0
    mov r8d, DIVISOR           ; count is no longer needed
    div r8d                    ; quotient EAX, remainder EDX

bill_store:
    mov [r9 + SUBTOTAL_OFF], r11d
    mov [r9 + DISCOUNT_OFF], eax
    mov r8d, r11d
    sub r8d, eax
    mov [r9 + PAYABLE_OFF], r8d

bill_done:
    ret
