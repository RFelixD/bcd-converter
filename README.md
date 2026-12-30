# BCD-Converter

Lightweight, header-only C/C++ library for ESP-IDF to convert non-negative integers into packed Binary Coded Decimal (BCD) in-place, with structured error reporting and bulk conversion support.

## Features

- **Header-only:** Defined as `static inline` in a single header (`BCD-Converter.h`), with no separate `.c` file required.
- **C and C++ compatible:** Wrapped with `#pragma once` and `extern "C"` guards.
- **Structured error reporting:** Returns `BCDConverter_function_response` containing `message`, `status` (`esp_err_t`), and `index_error` instead of silently returning `0`.
- **Safe validation & overflow guard:** Rejects `NULL` pointers, invalid ranges/sizes, and inputs above 8 decimal digits (`99,999,999`) on 32-bit systems without mutating input data.
- **Bulk & range conversion:** Supports converting an entire array of pointers (`to_bcd_bulk`) or a specific half-open index range `[from_index, to_index)` (`to_bcd_bulk_from_index`) with all-or-nothing pre-validation.

## Compatibility

- **Tested on:** ESP-IDF v6.0.2
- **Dependencies:** Standard C headers (`<stddef.h>`, `<stdio.h>`) and ESP-IDF's `<esp_err.h>`
- **Declared minimum:** `idf >= 4.1.0`

## Installation

### Via ESP Component Registry

```bash
idf.py add-dependency "rfelixd/bcd-converter^1.0.0"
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

### Single Value Conversion (`to_bcd`)

```c
#include <stdio.h>
#include "esp_err.h"
#include "BCD-Converter.h"

void app_main(void)
{
    unsigned int value = 188;
    BCDConverter_function_response res = to_bcd(&value);

    if (res.status == ESP_OK) {
        printf("Result: 0x%X (%s)\n", value, res.message); // Result: 0x188 (Success convert number to BCD)
    } else {
        printf("Error: %s\n", res.message);
    }
}
```

### Bulk Conversion (`to_bcd_bulk`)

```c
#include <stdio.h>
#include "esp_err.h"
#include "BCD-Converter.h"

void app_main(void)
{
    unsigned int sec = 59, min = 45, hour = 23;
    unsigned int *rtc[] = { &sec, &min, &hour };

    BCDConverter_function_response res = to_bcd_bulk(rtc, 3);

    if (res.status == ESP_OK) {
        printf("RTC BCD: 0x%X 0x%X 0x%X\n", hour, min, sec); // RTC BCD: 0x23 0x45 0x59
    } else {
        printf("Error at index %d: %s\n", res.index_error, res.message);
    }
}
```

### Range Conversion (`to_bcd_bulk_from_index`)

```c
#include <stdio.h>
#include "esp_err.h"
#include "BCD-Converter.h"

void app_main(void)
{
    unsigned int a = 12, b = 34, c = 56, d = 78;
    unsigned int *arr[] = { &a, &b, &c, &d };

    /* Converts indices [1, 3) -> only b and c are modified; a and d stay decimal */
    BCDConverter_function_response res = to_bcd_bulk_from_index(arr, 1, 3);

    if (res.status == ESP_OK) {
        printf("a=%u b=0x%X c=0x%X d=%u\n", a, b, c, d); // a=12 b=0x34 c=0x56 d=78
    } else {
        printf("Error at index %d: %s\n", res.index_error, res.message);
    }
}
```

## API Reference

### Response Struct

```c
typedef struct {
    char message[96];
    esp_err_t status;
    int index_error;
} BCDConverter_function_response;
```

- **`message`:** Null-terminated status or error description.
- **`status`:** `ESP_OK` on success, `ESP_ERR_INVALID_ARG` on invalid input.
- **`index_error`:** Index of the failing element for bulk/range errors, or `-1` if no element-specific error occurred.

### Functions

#### `to_bcd`

```c
static inline BCDConverter_function_response to_bcd(unsigned int* number);
```

- **Parameter:** `number` — Pointer to a non-negative integer in range `0` to `99,999,999` (maximum 8 decimal digits on 32-bit systems). Modified in-place to its packed BCD representation on success; untouched on error.
- **Return:** `BCDConverter_function_response` (`index_error` is always `-1`).

#### `to_bcd_bulk_from_index`

```c
static inline BCDConverter_function_response to_bcd_bulk_from_index(
    unsigned int* data[],
    int from_index,
    int to_index
);
```

- **Parameters:**
  - `data` — Array of pointers to `unsigned int` values to be converted in-place.
  - `from_index` — Inclusive start index (must be `>= 0`).
  - `to_index` — Exclusive end index (must be `> from_index` and `<=` array length).
- **Behavior:** Validates all elements in the half-open range `[from_index, to_index)` before converting. If any element is `NULL` or exceeds `99,999,999`, no elements are modified and `index_error` reports the failing index.
- **Return:** `BCDConverter_function_response`.
- **Note:** All pointers within `[from_index, to_index)` are assumed to be unique (no duplicates) and not modified concurrently during conversion.

#### `to_bcd_bulk`

```c
static inline BCDConverter_function_response to_bcd_bulk(unsigned int* data[], int size);
```

- **Parameters:**
  - `data` — Array of pointers to `unsigned int` values to be converted in-place.
  - `size` — Number of elements in the array (must be `> 0`).
- **Behavior:** Validates `size > 0` and delegates to `to_bcd_bulk_from_index(data, 0, size)`.
- **Return:** `BCDConverter_function_response`.

### Example Outputs

| Decimal Input | Packed BCD (Hex) | Binary (Grouped by Nibble) | Status |
| :--- | :--- | :--- | :--- |
| `0` | `0x0` | `0000` | `ESP_OK` |
| `25` | `0x25` | `0010 0101` | `ESP_OK` |
| `188` | `0x188` | `0001 1000 1000` | `ESP_OK` |
| `642` | `0x642` | `0110 0100 0010` | `ESP_OK` |
| `99999999` | `0x99999999` | `1001 1001 ... 1001` | `ESP_OK` |
| `100000000` | unchanged | — | `ESP_ERR_INVALID_ARG` |

## Breaking Changes in v1.0.0

- `to_bcd()` now takes a pointer (`unsigned int* number`), converts the value in-place, and returns `BCDConverter_function_response` instead of `unsigned int`.
- Added `BCDConverter_function_response` with `char message[96]`, `esp_err_t status`, and `int index_error`.
- Added `to_bcd_bulk()` and `to_bcd_bulk_from_index()` for bulk and range conversions.
- Added dependency on ESP-IDF's `<esp_err.h>`.

## Author

Reginald Felix Danendra — [GitHub (@RFelixD)](https://github.com/RFelixD)

## License

This project is licensed under the [MIT License](LICENSE).