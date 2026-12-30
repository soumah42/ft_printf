*This activity has been created as part of the 42 curriculum by ousoumah.*

# ft_printf

## Description

ft_printf is a project of the 42 Common Core. The goal is to recode `printf()` from the libc
and to discover **variadic functions**: functions that accept a variable number of arguments.

The project produces a static library, `libftprintf.a`, that contains:

```c
int	ft_printf(const char *format, ...);
```

Like the original, `ft_printf` writes the formatted text on the standard output and returns the
number of characters written. As required by the subject, it does not implement the buffer
management of the original `printf()`.

## Instructions

### Compilation

```bash
make        # compiles every .c file and creates libftprintf.a
make clean  # removes the object files (.o)
make fclean # removes the object files and libftprintf.a
make re     # fclean + all
```

The Makefile uses `cc` with the flags `-Wall -Wextra -Werror` and creates the library with `ar rcs`.
It does not relink: running `make` again without any change does nothing.

### Usage

Include the header in your code and link the library when you compile:

```c
#include "ft_printf.h"

int	main(void)
{
	int	len;

	len = ft_printf("%s is %d years old\n", "Bob", 22);
	ft_printf("%d characters written, 255 in hexadecimal is %x\n", len, 255);
	return (0);
}
```

```bash
cc -Wall -Wextra -Werror main.c -L. -lftprintf -o program
./program
```

This prints:

```
Bob is 22 years old
20 characters written, 255 in hexadecimal is ff
```

Keep `-lftprintf` after your source files.

## Supported conversions

| Conversion | Type read | Output |
|---|---|---|
| `%c` | `int`, converted to `char` | A single character |
| `%s` | `char *` | A string, or `(null)` if the pointer is `NULL` |
| `%p` | `void *` | An address in hexadecimal with the `0x` prefix, or `(nil)` if it is `NULL` |
| `%d` `%i` | `int` | A signed number in base 10 |
| `%u` | `unsigned int` | An unsigned number in base 10 |
| `%x` | `unsigned int` | A number in base 16, lowercase |
| `%X` | `unsigned int` | A number in base 16, uppercase |
| `%%` | none | A percent sign |

Flags, field width and precision are not supported: the subject does not ask for them.

## Algorithm and data structure

### How it works

1. `ft_printf` reads the format string one character at a time.
2. A normal character is written directly, and the counter increases by 1.
3. After a `%`, the next letter is sent to `ft_letter`, which reads the argument with the right
   type, calls the matching display function and returns the number of characters written.
4. `ft_printf` adds this number to the counter and moves 2 characters forward in the format.
5. At the end, it returns the counter.

| File | Functions | Role |
|---|---|---|
| `ft_printf.c` | `ft_printf`, `ft_letter` | Reads the format and chooses the conversion |
| `ft_print_text.c` | `ft_put_d`, `ft_put_s`, `ft_put_p` | Special cases: minus sign, `(null)`, `(nil)` and `0x` |
| `ft_print_nbr.c` | `ft_put_char`, `ft_put_str`, `get_nbr_len`, `ft_itoa_b` | Writes characters and strings, converts numbers |

### Why these choices

- **A single pass over the format.** Each character is read once, in order, so there is no need to
  store the format or the arguments.
- **Each function returns the number of characters it wrote.** The total is a simple sum, and the
  position in the format is never mixed up with the number of characters written.
- **One conversion function for every base.** `ft_itoa_b` receives the digits and the size of the
  base, so `%d`, `%i`, `%u`, `%x`, `%X` and `%p` share the same code. It divides the number by the
  base and fills a string from the last digit to the first.
- **`unsigned long` for numbers.** It can hold a 64-bit address for `%p` as well as every
  `unsigned int`. The minus sign of `%d` is handled before the conversion, with a `long`, so that
  `INT_MIN` does not overflow.

### Data structure

The only structure needed is the `va_list`, which works like a cursor on the arguments. It is created
in `ft_printf`, and its address (`va_list *`) is passed to `ft_letter`. This way both functions share
the same cursor, and each `va_arg` moves on to the next argument.

The digits of a number are stored in a string allocated with `malloc`, with the exact size computed by
`get_nbr_len`. It is freed as soon as it is written.

## Good to know

- An unknown conversion is printed as it is: `ft_printf("100% !")` prints `100% !`.
- A single `%` at the end of the format is printed, whereas the original returns `-1`. The C standard
  does not define this case.
- `(null)` and `(nil)` follow the behavior of `printf` on Linux (glibc).
- Write errors are not detected: the original returns `-1` in this case.

## Resources

- The Linux man pages: `man 3 printf`, `man 3 stdarg`, `man 2 write`
- [cppreference - Variadic functions](https://en.cppreference.com/w/c/variadic)
- [GNU Make manual](https://www.gnu.org/software/make/manual/make.html)
- [ar(1) man page](https://man7.org/linux/man-pages/man1/ar.1.html)
- The 42 subject of the project

### AI usage

I used an AI assistant (Claude) during this project, as a tutor:

- **Understanding variadic functions** (main use): what `va_list`, `va_start`, `va_arg` and `va_end` do,
  why a `char` is read as an `int`, and why `ft_letter` receives a `va_list *`.