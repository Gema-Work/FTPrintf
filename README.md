*This activity has been created as part of the 42 curriculum by jbillonn.*

## Description

**ft_printf** is a recreation of the standard C `printf()` function from `<stdio.h>`.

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

## Instructions

### Compilation

```sh
make        # build libftprintf.a
make clean  # remove object files
make fclean # remove object files and the library
make re     # rebuild everything from scratch
```

Sources are compiled with `cc -Wall -Wextra -Werror`.

## Resources

- [zestedesavoir.com – Les fonctions à nombre variable d'arguments](https://zestedesavoir.com/tutoriels/755/le-langage-c-1/notions-avancees/les-fonctions-a-nombre-variable-darguments)
- `man 3 printf` and `man 3 stdarg`
- Google AI Search overviews

### AI usage

- **Claude** was used to help write this README from the project's source
  code. All the code was written by me.
