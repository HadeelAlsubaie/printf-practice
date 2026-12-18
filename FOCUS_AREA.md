## Focus Area: Error Handling & Edge Cases

I chose Error Handling & Edge Cases because printf is used by programmers in almost every C program, many times during execution.

If it does not handle unusual input correctly, the result can be a program crash, incorrect output, or undefined behavior.

In my implementation, this area includes:

* Handling NULL string pointers when using %s by printing (null).
* Handling a NULL format string by returning -1.
* Handling incomplete format specifiers, such as % at the end of the format string.

This area is technically relevant because printf handles different data types using format specifiers and variadic arguments. Incorrect input or missing arguments can cause memory errors, unexpected output, or undefined behavior.
