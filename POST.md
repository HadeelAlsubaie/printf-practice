# I Asked an AI to Review My printf in C. Here Is What It Missed.

## Introduction
At Holberton School, one of our first big C projects is to
write our own version of printf, called _printf. My
implementation supports %c, %s, %%, %d, %i, %b, %u, %o, %x
and %X. It uses only write and the stdarg macros, follows
the Betty style, and is compiled with
gcc -Wall -Werror -Wextra -pedantic -std=gnu89.

The code has 7 files. _printf reads the format string
character by character. Normal characters go to _putchar,
which calls write. When it finds a %, it calls
handle_specifier, which sends the argument list to the right
print function. Numbers are printed with small recursive
helpers, and print_base handles bases 8, 10 and 16.

In this project, I did not change the code. Instead, I used
an AI tool as a code reviewer and then checked whether its
review was correct.

## Focus Area: Error Handling & Edge Cases
I chose Error Handling & Edge Cases because printf is used by
programmers in almost every C program, many times during
execution. If it does not handle unusual input correctly,
the result can be a crash, incorrect output, or undefined
behavior.

In my implementation, this area includes:
- A NULL string with %s, which prints (null).
- A NULL format string, which returns -1.
- An incomplete specifier, such as % at the end of the
  format string, which returns -1.
- INT_MIN, which must be printed without signed overflow.
- The return value of write, which can fail.

This area is technically relevant because printf receives
different data types through format specifiers and variadic
arguments. The function cannot check the types or the
number of arguments it receives, so small mistakes can lead
to wrong output or undefined behavior.

## AI Prompt
This is the exact prompt I used. The full codebase was
pasted after it.

    You are acting as a code reviewer for a C implementation
    of printf written for a school project. Your role is
    only to review. Do not rewrite the code, do not optimize
    it, and do not provide corrected versions. Describe each
    issue, explain your reasoning, and point to the file and
    function involved.

    Project constraints:
    - Compiled with gcc -Wall -Werror -Wextra -pedantic -std=gnu89
    - Betty coding style: max 40 lines per function, max 5
      functions per file, no global variables
    - Allowed functions: write, malloc, free, va_start,
      va_end, va_copy, va_arg
    - Must handle: %c %s %% %d %i %b %u %o %x %X
    - Not required: field width, precision, length
      modifiers, flags, buffering

    Please review the code on:
    1. Code structure and readability
    2. Logical correctness
    3. Memory safety and low-level concerns
    4. Edge cases and undefined behavior
    5. Efficiency and architectural decisions

    Please pay special attention to the Error Handling &
    Edge Cases focus area. Do not assume that an issue
    exists without evidence from the actual code. If a case
    is handled correctly, explain why it is correct. If
    information is missing, clearly state what cannot be
    verified.

    For each point, say how confident you are (high,
    medium, low).

    Here is the full codebase:

## Summary of AI Feedback
The AI (ChatGPT) gave a structured review in five sections.
Overall, it said the code is clear and supports all required
specifiers. It confirmed that several edge cases are handled
correctly: the NULL format string, the NULL string argument,
the incomplete % at the end, INT_MIN, and the value zero.

It reported two main weaknesses. First, the return value of
write is not checked consistently, so _printf can return a
wrong character count. Second, missing arguments can cause
undefined behavior, because va_arg cannot know if an
argument exists. It also noted that printing one character
per write call increases the number of system calls.

Every point in the review was marked "High" confidence.

## Critical Evaluation
I did not accept the review as correct by default. I checked
each claim in the source code, ran small test programs
outside the repository, and read the stdarg(3) manual page.

### What the AI got right
The simple edge cases were described correctly. The NULL
format check, the (null) string, zero, and the INT_MIN trick
(computing -(n + 1) and then adding 1 as unsigned int) are
all real and correct. Its statement that Betty compliance
cannot be confirmed without running Betty was also honest.

### Write errors: correct, but incomplete
The AI said write errors are "not checked consistently", but
it did not explain where the behavior changes. I tested this
by sending stdout to /dev/full, where every write fails:

    Normal run:   Hi: 2 | %c: 1  | %s: 2 | abc%: -1
    /dev/full:    Hi: 2 | %c: -1 | %s: 2 | abc%: -1

Nothing was printed in the second run. Still, plain text and
%s returned 2, as if printing succeeded. Only %c returned -1,
because print_char returns the result of _putchar directly.
The same failure gives different results depending on the
specifier. The AI found the general problem, but it missed
this inconsistency.

### Incomplete specifier: correct, but incomplete
The AI called the -1 return for a lone % "correct error
handling". My test shows that "abc" is already printed
before -1 is returned. The caller receives an error code
even though output was produced. The AI did not mention
this.

### Missing arguments: generic
This is true, but it is not specific to my code. No variadic
function can detect a missing argument, including the
standard printf. The point is correct, but it does not help
review this implementation.

### Recursion depth: misleading reason
The AI said the recursion depth is limited "because the
input is an unsigned integer". The depth is limited because
unsigned int has a fixed size (32 bits here), so there are
at most 10 decimal digits or 32 binary digits. Being
unsigned is not the reason.

### The most important issue the AI missed: va_list
In _printf, the va_list args is passed to handle_specifier,
which passes it to functions that call va_arg. After they
return, _printf keeps using args for the next specifier.

The stdarg(3) manual says: "If ap is passed to a function
that uses va_arg(ap,type), then the value of ap is undefined
after the return of that function."

The code works in my sandbox on Linux x86-64, where va_list
behaves like a pointer. The C standard does not guarantee
this, and the manual explains that va_list is implemented
differently on some systems. The AI reviewed the va_arg
usage and did not mention this at all.

### A grey area: negative values with %b and %u
_printf("%b", -5) printed 11111111111111111111111111111011
and _printf("%u", -5) printed 4294967291. This matches the
standard printf in practice, but reading a negative int with
va_arg(args, unsigned int) is a grey area in the standard.
The AI did not mention it.

### What I could not verify
I could not test the va_list issue on a system where it
fails. I am confident the standard does not guarantee it,
but I could not show a failure. I am also not fully sure
whether the negative %b / %u case is undefined behavior.

## Reflection on AI as a Reviewer

### Strengths
- It was fast and well organized.
- It explained correct code clearly, for example the INT_MIN
  trick.
- It respected the project constraints and did not suggest
  forbidden functions.

### Limitations
- It stayed at the surface. It confirmed what was visible in
  the code but did not reason about behavior across
  functions, like the va_list being reused after it was
  passed away.
- It did not test anything. The write inconsistency only
  became clear when I ran the program.
- Its confidence did not match its accuracy. Every point was
  "High", including a misleading explanation.
- It went beyond its role at the end and added advice for my
  assignment instead of only reviewing the code.

### Risks in low-level C code
In C, many bugs are about guarantees, not about visible
output. Code can work on one machine and fail on another.
An AI that only reads the code can confirm that it "looks
correct" and miss undefined behavior. If a student trusts
this kind of review blindly, they can feel safe while the
real problem is still there.

My prompt also shaped the result. Because I asked the AI not
to assume problems without evidence and not to suggest
fixes, the review had fewer false claims, but also fewer
deep findings. The prompt matters, but it does not replace
human checking.

## Conclusion
AI can be a useful first reviewer for systems code. It is
good at quickly confirming common edge cases and explaining
code that is already correct. However, it should not be
trusted as the final reviewer. In this project, it missed
the most important low-level issue, gave a misleading
explanation with high confidence, and described a real bug
without the details needed to understand it.

For C and other systems code, AI review should be combined
with testing, documentation such as man pages, tools like
Valgrind, and human judgment. The AI can help me ask better
questions, but I still need to verify the answers myself.
