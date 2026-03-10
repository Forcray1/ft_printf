*This project has been created as part of the 42 curriculum by mlorenzo.*

---

# ft_printf

## Description

`ft_printf` is a partial reimplementation of the C standard library function `printf`. The goal of the project is to understand variadic functions, type formatting, and low-level output handling by rebuilding the core formatting logic from scratch — without relying on the real `printf` at all.

The project produces a static library, `libftprintf.a`, that can be linked into any C project as a drop-in replacement for the supported subset of `printf`. It handles the parsing of a format string, dispatches each conversion specifier to a dedicated helper, and returns the total number of characters written, mirroring the behaviour of the original function.

---

## Features

| Specifier | Description |
|-----------|-------------|
| `%c` | Prints a single character |
| `%s` | Prints a string (`(null)` if the pointer is NULL) |
| `%p` | Prints a pointer address in hexadecimal (`0x...`; `(nil)` if NULL) |
| `%d` / `%i` | Prints a signed decimal integer |
| `%u` | Prints an unsigned decimal integer |
| `%x` | Prints an unsigned integer in lowercase hexadecimal |
| `%X` | Prints an unsigned integer in uppercase hexadecimal |
| `%%` | Prints a literal `%` character |

All handlers return the number of bytes written, which `ft_printf` accumulates and returns as its result.

---

## Instructions

### Requirements

- A C compiler supporting C99 or later (`cc` / `gcc` / `clang`)
- GNU `make`
- A Unix-like system (Linux, macOS)

### Compilation

Clone or copy the source files into your project, then build the static library:

```bash
make
```

This compiles all `.c` files with the flags `-Wall -Wextra -Werror` and archives them into `libftprintf.a`.

### Cleaning build artifacts

```bash
make clean      # removes object files
make fclean     # removes object files and libftprintf.a
make re         # fclean + all
```

### Linking with your project

Once `libftprintf.a` is built, include the header and link against the library:

```bash
cc -Wall -Wextra -Werror your_file.c -L. -lftprintf -o your_program
```

---

## Usage Examples

```c
#include "ft_printf.h"

int main(void)
{
    int printed;

    ft_printf("Hello, %s!\n", "world");            // Hello, world!
    ft_printf("Char: %c\n", 'A');                  // Char: A
    ft_printf("Integer: %d\n", -42);               // Integer: -42
    ft_printf("Unsigned: %u\n", 4294967295U);      // Unsigned: 4294967295
    ft_printf("Hex lower: %x\n", 255);             // Hex lower: ff
    ft_printf("Hex upper: %X\n", 255);             // Hex upper: FF
    ft_printf("Pointer: %p\n", (void *)main);      // Pointer: 0x...
    ft_printf("Percent: 100%%\n");                 // Percent: 100%

    printed = ft_printf("Count me: %d\n", 7);
    ft_printf("Characters written: %d\n", printed);

    return (0);
}
```

---

## Algorithm Choices and Implementation Strategy

### Variadic argument handling

`ft_printf` uses the `<stdarg.h>` macros (`va_list`, `va_start`, `va_arg`, `va_end`) to iterate over a variable number of arguments. A pointer to the `va_list` is passed to `write_arg` so the same list is consumed across all calls without being copied.

### Format string parsing

The main loop in `ft_printf` advances character by character through the format string. When a `%` is encountered and a following character exists, the next character is passed to `write_arg` as the specifier, and the pointer advances by two positions. Every other character is written directly with `write(1, s, 1)` and the byte count is incremented. This keeps the core loop minimal and easy to reason about.

### Dispatcher (`write_arg`)

`write_arg` is a static function that maps each specifier character to its dedicated handler via a chain of `if / else if` statements. Returning early with `0` for unrecognised specifiers ensures the byte count is never corrupted by invalid input.

### Integer output (`ft_putnbr`, `write_u`)

Both signed and unsigned integer printers use **recursion** to avoid reversing digits manually. The function divides the number by 10, recurses until it reaches a single digit, then writes the digit on the way back up. `ft_putnbr` handles the `INT_MIN` edge-case explicitly (`-2147483648`) because negating it would overflow a 32-bit signed integer.

### Hexadecimal output (`print_hex`)

`print_hex` follows the same recursive digit-extraction pattern, using the string `"0123456789abcdef"` as a lookup table. A case flag (`'x'` or `'X'`) determines whether a small static helper (`ft_toupper`) uppercases each letter digit, avoiding a second lookup table.

### Pointer output (`write_p`)

`write_p` casts the `void *` to `unsigned long` to safely hold any pointer width on 64-bit platforms. A NULL pointer short-circuits to printing `(nil)`. Otherwise, the `0x` prefix is written first, and the address is printed digit-by-digit with the same recursive hex function used for integers.

### String and character output (`write_s`, `write_c`)

`write_s` guards against a NULL pointer by printing `(null)` instead of crashing, then delegates to a single `write` syscall sized by `ft_strlen`. `write_c` wraps a single-byte `write` call and is the shared primitive used by every numeric printer to emit individual digits.

### Return value

Every helper returns the exact number of bytes it wrote. `ft_printf` accumulates these values in a single `int` counter and returns it, faithfully replicating the contract of the standard `printf`.

---

## Output Formatting and User Experience

Although `ft_printf` is a library rather than an interactive program, its output formatting directly shapes how developers perceive and debug the programs that link against it. Several deliberate choices improve clarity:

- **Pointer display** — addresses are always prefixed with `0x`, matching the universally recognised hexadecimal notation and making them immediately distinguishable from plain integers.
- **NULL safety** — printing `(null)` for a NULL string and `(nil)` for a NULL pointer gives a readable signal in output rather than a segmentation fault or garbage bytes, making debugging far quicker.
- **Case-sensitive hex** — supporting both `%x` (lowercase) and `%X` (uppercase) lets callers choose the convention that fits their context (e.g., lowercase for addresses, uppercase for bitmask documentation).
- **Byte-accurate return value** — returning the precise character count allows callers to track output width, build formatted buffers, or implement their own alignment logic on top of `ft_printf`.

---

## Project Structure

```
ft_printf/
├── ft_printf.h      # Header: includes, prototypes
├── ft_printf.c      # Core loop + write_arg dispatcher
├── write_c.c        # %c — single character
├── write_s.c        # %s — string
├── write_p.c        # %p — pointer address
├── ft_putnbr.c      # %d / %i — signed integer
├── write_u.c        # %u — unsigned integer
├── print_hex.c      # %x / %X — hexadecimal
├── ft_strlen.c      # Helper: string length
└── makefile         # Build rules → libftprintf.a
```

---

## Resources

### Documentation

- [C Standard Library — `printf` specification (cppreference)](https://en.cppreference.com/w/c/io/fprintf)
- [GNU libc manual — Formatted Output](https://www.gnu.org/software/libc/manual/html_node/Formatted-Output.html)
- [stdarg.h and variadic functions (cppreference)](https://en.cppreference.com/w/c/variadic)
- [Linux `write` syscall — man page](https://man7.org/linux/man-pages/man2/write.2.html)
- [42 Norm — coding standard enforced in evaluations](https://github.com/42School/norminette)

### Articles & Tutorials

- *How printf works* — understanding format strings and va_list iteration
- *Recursive digit extraction in C* — explaining the divide-and-recurse pattern for integer printing
- *Static libraries in C: ar and ranlib* — building and linking `.a` archives

### AI Usage

AI was **not** used during the implementation of the C source files. All logic — the format string parser, the variadic dispatcher, the recursive printers, and the NULL-safety guards — was written independently.
