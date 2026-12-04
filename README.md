# 🧮 Arbitrary Precision Calculator in C

A command-line calculator that works on **numbers of any length**: add, subtract, multiply and divide integers with hundreds of digits, with no overflow and no libraries.

A normal `int` or `long long` in C tops out at about 19 digits. This project gets past that limit by storing every number as a **doubly linked list, one digit per node**, and doing the maths the way we learned it in school: digit by digit, with carry and borrow.

```bash
$ ./apc 12345678901234567890 + 98765432109876543210
111111111011111111100

$ ./apc 99999999999999999999 x 99999999999999999999
9999999999999999999800000000000000000001
```

---

## Features

- Addition, subtraction, multiplication and division of integers of any length
- Positive and negative operands (`-50 + 20`, `7 - -3`, `-4 x 5`)
- Operators: `+`  `-`  `x`  `*`  `/`
- Input validation (rejects letters and symbols inside numbers)
- Division by zero is caught with a clear message
- All memory is freed at the end

> **Shell tip:** `*` is expanded by the shell, so write `"*"` in quotes, or just use `x`.

---

## Build and run

```bash
gcc main_1.c dll.c operations.c storing_operands.c -o apc

./apc <operand1> <operator> <operand2>

./apc 123456789123456789 + 987654321987654321
./apc 1000000000000 - 1
./apc 25 x 4
./apc 1000000000000000000000 / 7
```

Division returns the **quotient** (whole number part).

---

## How it works

### 1. Storing a number

Each digit becomes one node. The head is the most significant digit and the tail is the least significant digit.

```
"4096"   ->   NULL <- [4] <-> [0] <-> [9] <-> [6] -> NULL
                      ^head                  ^tail
```

Why a **doubly** linked list? Arithmetic starts at the *rightmost* digit, so I walk backwards from the tail using `prev`. The result is built from the right by pushing each new digit to the *front* with `dl_insert_first`. A singly linked list would need awkward reversing.

### 2. The four operations

| Operation | Approach |
|---|---|
| **Addition** | Walk both lists from the tail, add digit + digit + carry, push `sum % 10` to the front of the result. Leftover carry becomes a new first digit. |
| **Subtraction** | Always subtract the smaller from the larger. Walk from the tail with a borrow (add 10 when a digit goes negative). Leading zeros are stripped. |
| **Multiplication** | School method. Multiply the first number by each digit of the second, add zeros on the right for the position, and add each partial product to a running total using `addition()`. |
| **Division** | Long division. Bring digits down one at a time into a working list; while it is `>=` the divisor, subtract and count. That count is the next digit of the quotient. |

### 3. Deciding the sign

The magnitude is calculated on positive digits, then the sign is worked out separately:

- `a + b` with different signs becomes a subtraction of the smaller magnitude from the larger.
- `a - b` with different signs becomes an addition.
- For `x` and `/`, the result is negative only if the signs differ (and the result isn't zero).

`list_compare()` makes the comparisons possible: more digits means bigger, and if the lengths are equal, compare digit by digit from the left.

---

## Project structure

```
.
├── main_1.c            # parses arguments, handles signs, calls the right operation
├── dll.h               # Dlist node struct and all function prototypes
├── dll.c               # dl_insert_first / dl_insert_last
├── storing_operands.c  # turns the input string into a linked list
└── operations.c        # validate, compare, add, subtract, multiply, divide, print, delete
```

---

## Challenges I faced (and what I learned)

This was my own project, with no tutorial to copy from, and these were the real hurdles.

**1. Choosing the data structure.**
My first thought was an array of digits, but that means guessing a maximum size. A linked list grows exactly as needed. *Learned:* the right data structure makes the algorithm simple, so choose it before writing code.

**2. Pointer-to-pointer (`Dlist **`) confusion.**
Functions like `dl_insert_first` need to change the caller's `head`, and passing a plain pointer only changes a copy. It took a few segmentation faults before I really understood why `**head` is needed. *Learned:* draw boxes and arrows for pointers on paper. It helps more than staring at code.

**3. Off-by-one thinking with carry and borrow.**
The classic bug was losing the last carry (`99 + 1` printing `00`). The fix was to check for leftover carry after the loop ends. *Learned:* always test edge cases like `99+1`, `1000-1` and `0+0`, not just easy numbers.

**4. Numbers of different lengths.**
`12345 + 9` means one list runs out first, so the loop must handle three situations: both lists remain, only list 1 remains, only list 2 remains. *Learned:* write the loop condition around the *longer* input, not the shorter one.

**5. Comparing big numbers.**
You can't use `>` on two lists. I learned to compare the lengths first, then the digits from the left. This also decides which number to subtract from which. *Learned:* break "compare" into smaller rules.

**6. Leading zeros.**
Long division and subtraction produce results like `000345`. I had to strip them before printing, while still keeping a single `0` when the answer is actually zero. *Learned:* the "empty" and "zero" cases always need special handling.

**7. Memory leaks.**
Every operation creates new lists, and multiplication creates many temporary ones. I wrote a `delete()` function and had to decide, for each list, who frees it and when. *Learned:* think about ownership as you write the code, and use `valgrind` to check.

**8. Signs made everything more complex.**
`-5 + 3`, `5 - -3` and `-5 x -3` each follow different rules. Handling the sign separately from the digit arithmetic made it manageable. *Learned:* split a big problem into layers (magnitude first, sign second).

---

## Known limitations and next steps

Being upfront about what I'd fix next:

- **Subtraction sign bug:** when both numbers have the same sign and the first is *smaller* in magnitude (like `5 - 8`), the sign of the result is chosen wrongly. The fix is to flip the result sign for that case.
- **Printing frees nodes:** `print_list()` frees leading-zero nodes, but the caller's head pointer still points at the freed node. This leads to undefined behaviour at cleanup. Fix: strip zeros in the calculation step and keep `print_list` read-only.
- **Argument check order:** the operator is read from `argv[2]` before `argc` is checked, so `./apc 5` can crash. The check should come first. The usage text should also say it takes three arguments.
- **Inputs with leading zeros** (like `007`) can confuse the length-based comparison. Stripping them when storing the operand would solve it.
- Only **integers**, and division gives the quotient only (no remainder or decimals).
- Each digit uses a full node (about 24 bytes on a 64-bit system) and division works by repeated subtraction, so very large divisions are slow. Packing several digits per node would be faster and use less memory.
- **Ideas:** a `%` modulus operator, decimals, factorial and power functions, and unit tests with known answers.

---

## Skills this project practised

`C programming` · `doubly linked lists` · `pointers and pointer-to-pointer` · `dynamic memory management` · `algorithm design` · `modular code with headers` · `input validation` · `debugging with gdb / valgrind`

---

## About

Built by **Samala Lokesh** while training for embedded and firmware roles. Feedback and suggestions are welcome. Feel free to open an issue.
