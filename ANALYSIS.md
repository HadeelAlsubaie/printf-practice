# Task 3 - Analysis and Critique of AI Feedback

## Method
I did not accept the AI review as true by default. I checked
each claim against the source code, ran small test programs
outside the repository, and read the official stdarg(3)
manual page. The code itself was not modified.

## General observations about the AI review
- Every point was marked "High" confidence, even points the
  AI could not verify without running the code. This is
  overconfidence.
- Most of the review confirms things that already work. It
  is useful as a check, but it rarely goes deep.
- The response ended with a section called "Important Points
  for Task 3". This goes beyond the reviewer role I asked for.
- There were no unsafe recommendations, but this is probably
  because my prompt forbade the AI from suggesting fixes.

## Classification of the AI feedback

| # | AI claim | Category | My evaluation |
|---|----------|----------|---------------|
| 1 | NULL format returns -1 | Correct and useful | Verified in _printf.c (format == NULL check). |
| 2 | NULL string prints (null) | Correct and useful | Verified in print_string. |
| 3 | Lone % at the end returns -1 | Correct but incomplete | My test shows "abc" is printed before -1 is returned. The AI did not mention that output is already written when the error is reported. |
| 4 | Unknown specifier is printed as-is | Correct | This matches the behavior of the standard printf. |
| 5 | INT_MIN is handled without overflow | Correct and useful | -(n + 1) is safe, then + 1 is done in unsigned int. |
| 6 | Zero is printed correctly | Correct | When n is 0, n / 10 is 0, so no recursion, and '0' is printed. |
| 7 | write errors are not checked consistently | Correct but incomplete | See the detailed critique below. |
| 8 | Missing arguments cause undefined behavior | Superficial or generic | True, but no variadic function can detect missing arguments. This applies to every printf, not to this code specifically. |
| 9 | Recursion depth is limited "because the input is unsigned" | Incorrect or misleading | The depth is limited because unsigned int has a fixed size (32 bits), not because it is unsigned. |
| 10 | One write call per character | Superficial | True, but buffering is not required by the project. |
| 11 | Betty compliance cannot be confirmed | Correct | Honest statement of what cannot be verified. |

## Deep critique: Error Handling & Edge Cases

### write failure handling (AI point 7)
The AI said write errors are "not checked consistently", but
it did not explain where the behavior differs. I tested this
by redirecting stdout to /dev/full, where every write fails.

Normal run:   Hi: 2 | %c: 1  | %s: 2 | abc%: -1
/dev/full:    Hi: 2 | %c: -1 | %s: 2 | abc%: -1

Nothing was printed in the second run, but:
- Plain text and %s still returned 2, as if printing worked.
- %c returned -1, because print_char returns the result of
  _putchar directly.

So the same failure produces different results depending on
the specifier. The AI identified the general problem but
missed this inconsistency and did not test it.

### Incomplete specifier (AI point 3)
The AI said returning -1 is correct error handling. The
check works, but the characters before the % are already
printed when -1 is returned. The caller receives "error"
even though output was produced.

## Issues the AI missed

### 1. va_list passed to other functions (most important)
In _printf, args is passed to handle_specifier, which passes
it to functions that call va_arg. Then _printf keeps using
args for the next specifier.

The stdarg(3) manual says: "If ap is passed to a function
that uses va_arg(ap,type), then the value of ap is undefined
after the return of that function."

The code works in my sandbox (Linux x86-64), where va_list
behaves like a pointer. The C standard does not guarantee
this, and the manual says va_list is implemented differently
on some systems. The AI did not mention this at all, even
though it reviewed the va_arg usage.

### 2. Negative values with %b and %u
_printf("%b", -5) printed 11111111111111111111111111111011
and _printf("%u", -5) printed 4294967291. This matches the
standard printf in practice. However, reading a negative int
with va_arg(args, unsigned int) is a grey area in the
standard.

## What I could not verify
- I could not test the va_list issue on a system where it
  actually fails. I am confident it is not guaranteed by the
  standard, but I could not show a failure.
- I am not fully sure whether the %b / %u case with negative
  values is undefined behavior or allowed. My result matches
  the standard printf.

## Conclusion
The AI was correct on the simple edge cases, but it was
overconfident, it missed the most important low-level issue
(va_list), and it described write errors without the detail
needed to understand the real behavior. Testing the code
myself was necessary to find these gaps.
