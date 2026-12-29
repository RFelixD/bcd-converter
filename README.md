# BCD-Converter

Lightweight, header-only C/C++ library for ESP-IDF to convert non-negative integers into packed Binary Coded Decimal (BCD).

## Features

- **Header-only:** Defined as `static inline` in a single header (`BCD-Converter.h`), allowing compiler inlining and constant folding with no separate `.c` file.
- **C and C++ compatible:** Wrapped with `#pragma once` and `extern "C"` guards.
- **Overflow guard:** Safely returns `0` for inputs above 8 decimal digits (`99,999,999`) on 32-bit systems instead of triggering bit-shift undefined behavior.

## Compatibility

- **Tested on:** ESP-IDF v6.0.2
- **Dependencies:** None (standard C/C++, no ESP-IDF API dependencies)
- **Declared minimum:** `idf >= 4.1.0`

## Installation

### Via ESP Component Registry

```bash
idf.py add-dependency "rfelixd/bcd-converter^0.1.0"
```

### As a Local Component

1. Copy the `BCD-Converter/` directory into your project's `components/` folder.
2. Add it to your caller component's `CMakeLists.txt`:

```cmake
idf_component_register(
    SRCS "main.c"
    INCLUDE_DIRS "."
    PRIV_REQUIRES BCD-Converter
)
```

> Use `REQUIRES BCD-Converter` instead of `PRIV_REQUIRES` if `BCD-Converter.h` is included inside one of your component's public header files.

## Usage

```c
#include <stdio.h>
#include "BCD-Converter.h"

void app_main(void)
{
    unsigned int value = 188;
    unsigned int bcd = to_bcd(value);

    printf("%u in packed BCD = 0x%X\n", value, bcd); // 188 in packed BCD = 0x188
}
```

## API Reference

```c
static inline unsigned int to_bcd(unsigned int number);
```

- **Parameter:** `number` — Non-negative integer in range `0` to `99,999,999` (maximum 8 decimal digits on 32-bit systems).
- **Return:** Packed BCD representation (4 bits per decimal digit), or `0` if `number > 99999999`.

### Example Outputs

| Decimal Input | Packed BCD (Hex) | Binary (Grouped by Nibble) |
| :--- | :--- | :--- |
| `0` | `0x0` | `0000` |
| `25` | `0x25` | `0010 0101` |
| `188` | `0x188` | `0001 1000 1000` |
| `642` | `0x642` | `0110 0100 0010` |
| `99999999` | `0x99999999` | `1001 1001 ... 1001` |
| `100000000` | `0x0` | Overflow guard (returns `0`) |

## Author

Reginald Felix Danendra — [GitHub (@RFelixD)](https://github.com/RFelixD)

## License

This project is licensed under the [MIT License](LICENSE).