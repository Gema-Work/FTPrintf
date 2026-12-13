*This activity has been created as part of the 42 curriculum by jbillonn.*

## Description

**ft_printf** is a recreation of the standard C `printf()` function from `<stdio.h>`.
The goal of the project is to learn how **variadic functions** work in C
(`va_start`, `va_arg`, `va_end`) and to build a small, reusable static library,
`libftprintf.a`, that can be linked into future projects.

The prototype is:

```c
int ft_printf(const char *format, ...);
```

It writes the formatted output to the standard output and returns the number
of characters printed, like the original `printf()`.

### Supported conversions

| Conversion | Description                                         |
|------------|-----------------------------------------------------|
| `%c`       | A single character                                  |
| `%s`       | A string (prints `(null)` if the pointer is `NULL`) |
| `%p`       | A `void *` pointer in hexadecimal, prefixed by `0x` (prints `(nil)` if `NULL`) |
| `%d`       | A signed decimal integer                            |
| `%i`       | A signed integer in base 10                         |
| `%u`       | An unsigned decimal integer                         |
| `%x`       | An unsigned integer in lowercase hexadecimal        |
| `%X`       | An unsigned integer in uppercase hexadecimal        |
| `%%`       | A literal percent sign                              |

### Algorithm and design choices

The format string is read **one character at a time**:

1. Ordinary characters are written directly with `write()`.
2. When a `%` is found, the next character is sent to `printformat()`, which
   acts as a dispatcher: it fetches the next argument with `va_arg` using the
   right type and calls the matching helper.
3. Each helper returns the number of characters it wrote, and these values are
   added up to build the final return value.

Number conversions are done **recursively**: the function prints `n / base`
first, then the last digit `n % base`. This prints digits in the right order
without needing a buffer or any memory allocation. A single function,
`putunsignedhexa()`, handles both lowercase and uppercase hexadecimal by
switching between the bases `"0123456789abcdef"` and `"0123456789ABCDEF"`.
`%d` / `%i` values are passed as `long` to `ft_putnbr()` so that `INT_MIN`
can be negated safely.

### File structure

| File          | Content                                                        |
|---------------|----------------------------------------------------------------|
| `ft_printf.h` | Prototypes and includes (`<stdarg.h>`, `<unistd.h>`)            |
| `ft_printf.c` | `ft_printf()`, the conversion dispatcher and `%p` handling     |
| `ft_put.c`    | Output helpers: numbers, unsigned numbers, strings, hexadecimal |
| `libft.c`     | Small utility functions (`ft_strlen`, `ft_toupper`)            |
| `Makefile`    | Builds `libftprintf.a`                                         |

## Instructions

### Compilation

```sh
make        # build libftprintf.a
make clean  # remove object files
make fclean # remove object files and the library
make re     # rebuild everything from scratch
```

Sources are compiled with `cc -Wall -Wextra -Werror`.

### Usage

Include the header in your code and link against the library:

```c
#include "ft_printf.h"

int main(void)
{
	int	len;

	len = ft_printf("Hello %s! %d in hex is %x\n", "world", 42, 42);
	ft_printf("%d characters printed\n", len);
	return (0);
}
```

```sh
cc -Wall -Wextra -Werror main.c -L. -lftprintf -o test
./test
```

### Testing

A commented-out `main()` at the end of `ft_printf.c` compares the output of
`ft_printf()` with the real `printf()` for every conversion, including negative
numbers and `NULL` values. To use it, uncomment it and compile it directly:

```sh
cc -Wall -Wextra -Werror ft_printf.c ft_put.c libft.c -o test && ./test
```

## Resources

- [zestedesavoir.com – Les fonctions à nombre variable d'arguments](https://zestedesavoir.com/tutoriels/755/le-langage-c-1/notions-avancees/les-fonctions-a-nombre-variable-darguments)
- `man 3 printf` and `man 3 stdarg`
- Google AI Search overviews

### AI usage

- **Google AI Search overviews** were used to look up how variadic functions
  and the `va_*` macros work.
- **Claude** was used to help write this README from the project's source
  code. All the code was written by me.
