# order-matching-engine
First CPP project.

Tooling:

```bash
sudo apt install build-essential cmake ninja-build gdb clang clang-format clang-tidy
```

- `build-essential` : Pulls in GCC (`gcc`, `g++`), `make`, `libc` headers.

- `cmake` : A cross-platform, software development tool for building applications
via compiler independent instructions. It's a __build system generator__, you describe
targets and dependencies in `CMakeLists.txt` and CMake produces the actual build
files for another tool (Make, Ninja, etc.)

- `ninja-build` : A fast build executor. CMake generates instructions and Ninja
runs them. It does the same job as `make` but with faster incremental builds and
cleaner output.

- `gdb` : The GNU debugger. Breakpoints, stepping, inspecting memory, and examining
core dumps.

- `clang` : Is LLVM's C/C++ compiler, an alternative to GCC. It's worth having for 
two reasons.

- `clang-format` : An auto-formatter. Unlike Go there's no single canonical style.

- `clang-tidy` : A static-analyser/linter. It catches bugs and suggest modern C++
idioms.

> [!NOTE]
> C Standard Library (libc) is the standard library for the C programming language.

# Limit Order Book (LOB Notes):

From the traders side. The LOB is a **replica**, not an authority.

- Operations are facts, not requests. A message on the feed has already happened.
- No matching logic.
- Sequence matters (messages carry sequence numbers).

Three main operations a LOB has to implement:

- `add()` : Places an order at the end of a list of orders to be executed at a particular limit
price.
- `cancel()` : Removes an order from anywhere in the order book.
- `execute()` : Removes an order from the inside of the book.


> [NOTE!]
> The **inside of the book** is defined as the oldest buy order at the highest buying price
> and the oldest sell order at the lowest selling price.

> The vast majority of market activity in a book is usually made up of add, and cancel
> operations as market makers jockey for position, with executions a distant third.

Each of these operations is keyed by an ID number, making a hash table a natural structure for
tracking them:

`map[IDNumber]-> *Order`

The idea is to have a binary tree of Limit objects sorted by `limitPrice`, each of which is itself, a double linked list of `Order` objects.

Each side of the book, the buy `Limit` and the sell `Limit`, should be in separate trees so 
that the inside of the book corresponds to the end and beginning of the buy Limit tree and sell
limit tree respectively.




