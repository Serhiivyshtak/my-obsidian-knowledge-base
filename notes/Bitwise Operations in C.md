# Bitwise Operations in C

Computers store every integer as a row of ***bits***. A bit is a binary digit, either `0` or `1`. For example, the number 7 is stored as `111` and the number 4 as `100`. Most operators, such as `+` or `*`, work on whole numbers. **Bitwise operators** instead work on each bit separately. They only work on integer types (`char`, `short`, `int`, `long`) and are used in low-level programming, embedded systems, and performance-critical code. Few programming languages give this kind of direct access to binary data, which is one reason [[C Programming Language|C]] is often called a ***mid-level language***.

Bit patterns are often written in ***hexadecimal*** (base 16, with the prefix `0x`) because each hex digit stands for exactly 4 bits. For example, `0xFF` is `11111111`, and `0xA` is `1010`.

## The Six Operators

| Operator | Name | Result |
| -------- | ---- | ------ |
| `&` | AND | 1 only if both bits are 1 |
| `\|` | OR | 1 if at least one bit is 1 |
| `^` | XOR (exclusive OR) | 1 if the bits are different |
| `~` | NOT (one's complement) | Flips every bit |
| `<<` | Left shift | Moves bits to the left |
| `>>` | Right shift | Moves bits to the right |

Each operator except `~` also has a ***compound assignment*** form that applies the operation and stores the result back in the variable: `&=`, `|=`, `^=`, `<<=`, and `>>=`. For example, `a >>= 1;` means the same as `a = a >> 1;`.

## AND, OR, and XOR

These operators compare two numbers bit by bit, position by position. **AND** keeps a bit only when it is set (equal to 1) in both numbers. **OR** keeps a bit when it is set in either number. **XOR** sets a bit only when the two bits differ.

```text
      7 = 111         7 = 111         7 = 111
      4 = 100         4 = 100         4 = 100
  AND   = 100 (4)  OR   = 111 (7)  XOR  = 011 (3)
```

AND is often used as a ***mask***, which is a pattern of bits that filters out the bits you don't want. For example, `0xAAAA & 0x00FF` keeps only the lower 8 bits and gives `0x00AA`.

XOR has a useful property: **applying the same value twice restores the original**, so `(a ^ k) ^ k == a`. This is the basis of many XOR tricks and of simple encryption.

**Note:** in many languages `^` means "raise to a power", but in C it is XOR. To calculate powers in C, use the `pow()` function from `<math.h>`.

## NOT

**NOT** (`~`) is a ***unary operator***, which means it takes only one value. It flips every bit of that value, across the whole width of the type (usually 32 bits for `int`), not only the visible digits. Most systems store signed integers in ***two's complement*** form. In that form, flipping every bit of `n` gives `-(n + 1)`, so `~4` equals `-5`.

```text
  4 = 00000000 00000000 00000000 00000100
 ~4 = 11111111 11111111 11111111 11111011  (= -5)
```

## Shift Operators

A ***shift*** moves all bits left or right by a given number of positions. Bits that move past the edge are lost, and the empty positions are filled with zeros. Shifting **left by `n`** multiplies the value by 2 to the power of `n`. Shifting **right by `n`** divides it by 2 to the power of `n` and drops any remainder. For example, `5 << 2` is `20`, `16 >> 2` is `4`, and `15625 >> 1` is `7812`.

```text
  5      = 00000101        16      = 00010000
  5 << 2 = 00010100 (20)   16 >> 2 = 00000100 (4)
```

The following program shows all six operators:

```c
#include <stdio.h>

int main(void)
{
    unsigned int a = 0xAAAA, k = 0x00FF;

    printf("7 & 4  = %d\n", 7 & 4);    /* 4  */
    printf("7 | 4  = %d\n", 7 | 4);    /* 7  */
    printf("7 ^ 4  = %d\n", 7 ^ 4);    /* 3  */
    printf("~4     = %d\n", ~4);       /* -5 */
    printf("5 << 2 = %d\n", 5 << 2);   /* 20 */
    printf("16 >> 2 = %d\n", 16 >> 2); /* 4  */

    printf("mask:   %X\n", a & k);         /* AA   */
    printf("xor:    %X\n", a ^ k);         /* AA55 */
    printf("xor x2: %X\n", (a ^ k) ^ k);   /* AAAA */

    return 0;
}
```

## Practical Uses

**Flags and bit masks.** A single integer can store many on/off settings, with one bit per setting. You set a bit with `|`, clear it with `&` and `~`, toggle it with `^`, and test it with `&`. Unix file permissions and `open()` flags such as `O_RDONLY | O_CREAT` work this way.

```c
#include <stdio.h>

#define FLAG_READ  (1u << 0)
#define FLAG_WRITE (1u << 1)

int main(void)
{
    unsigned int flags = 0;

    flags |= FLAG_READ | FLAG_WRITE;  /* set both  */
    flags &= ~FLAG_READ;              /* clear     */
    flags ^= FLAG_WRITE;              /* toggle    */

    if ((flags & FLAG_WRITE) == 0)    /* test      */
        printf("write flag is off\n");

    return 0;
}
```

**Packing and unpacking data.** Several small values can be stored in one integer and extracted again with shifts and masks. This is common in colour values, network headers, and file formats.

```c
#include <stdio.h>
#include <stdint.h>

int main(void)
{
    uint32_t rgb = 0x3366CC;           /* format: 0xRRGGBB */
    uint8_t r = (rgb >> 16) & 0xFF;    /* 0x33 = 51  */
    uint8_t g = (rgb >> 8)  & 0xFF;    /* 0x66 = 102 */
    uint8_t b =  rgb        & 0xFF;    /* 0xCC = 204 */

    printf("%u %u %u\n", r, g, b);
    return 0;
}
```

**Arithmetic tricks.** For unsigned values:

1. `x & 1` is 1 when `x` is odd.
2. `x & (n - 1)` equals `x % n` when `n` is a power of 2.
3. `(x & (x - 1)) == 0` is true when `x` (not zero) is a power of 2.
4. `x & -x` isolates the lowest set bit.
5. `a + b` always equals `(a | b) + (a & b)`, so `a | b` equals `a + b` when the two numbers share no set bits.

**Finding the unpaired element.** Because `x ^ x` is 0 and `x ^ 0` is `x`, XOR-ing every element of an array cancels out the values that appear an even number of times. Only the value that appears an odd number of times is left.

```c
#include <stdio.h>

int main(void)
{
    int arr[] = {12, 12, 14, 90, 14, 14, 14};
    int n = sizeof(arr) / sizeof(arr[0]);
    int res = 0;

    for (int i = 0; i < n; i++)
        res ^= arr[i];

    printf("%d\n", res);   /* 90 */
    return 0;
}
```

**Other uses.** Bitwise operations are also used to:

- Control hardware by setting single bits in device ***registers***, such as switching on an LED pin.
- Count set bits (***popcount***) in schedulers, memory allocators, and chess engines.
- Build compact ***bitsets*** and ***Bloom filters*** that track set membership.
- Compute checksums (CRC), hash functions, and ciphers.
- Convert ***byte order*** between big-endian and little-endian systems.
- Manipulate pixels and collision masks in graphics and games.

## Pitfalls

1. **Use unsigned types.** Right-shifting a negative signed number gives a result that depends on the compiler. Left-shifting a negative number or into the sign bit, or shifting by a negative amount or by at least the type's width (for example, 32 or more for a 32-bit `int`), is ***undefined behavior***, meaning the C standard does not define what happens.
2. **Watch operator precedence.** Comparison operators run before bitwise operators. `x & mask == 0` is read as `x & (mask == 0)`, so write `(x & mask) == 0` instead.
3. **Don't optimize by hand without a reason.** Modern compilers already turn expressions such as `x * 8` into shifts. Use bitwise operators when you are working with bit-level data or when they make the code clearer, not only for speed.

---

*Sources:*

- *LinkedIn Learning course "Complete Guide to C Programming Foundations" by Dan Gookin.*
- *Wikipedia article [Bitwise operations in C](https://en.wikipedia.org/wiki/Bitwise_operations_in_C)*
- *Geeksforgeeks article [Bitwise Operators in C](https://www.geeksforgeeks.org/c/bitwise-operators-in-c-cpp/)*
