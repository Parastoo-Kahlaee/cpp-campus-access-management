# Campus Access Management

A C++ command-line simulation of membership requests and role management. It tracks users with administrator, mentor, and member roles, and handles registration, approval queues, rejected requests, role changes, and status queries.

## Build and run

```bash
g++ -std=c++17 src/campus_access.cpp -o college-access
./college-access
```

The first input line gives the number of commands. Enter one uppercase command per line. The program accepts `REGISTER`, `APPROVE`, `REJECT`, `QUEUE`, `CHANGEROLE`, and `STATUS`. It starts with a built-in administrator named `ADMIN`.

The alternate sources show a parser prototype and a version that buffers command responses. [Variants](variants/)

The repository also includes a small example for string operations. [Example](examples/string_operations.cpp)
