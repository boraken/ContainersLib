# s21_containers

Header-only C++20 reimplementation of the core C++ standard template containers, built inside the `s21` namespace without copying the STL implementation.

## Overview

The library reproduces the standard container interface — constructors, element access, capacity checks, modifiers and iterators — while following STL semantics for bounds checking, memory management and error handling. Associative containers are backed by a red–black tree; the list is a true linked-list structure (not an array).

## Containers

**`s21_containers.h`** — `list`, `map`, `queue`, `set`, `stack`, `vector`
**`s21_containersplus.h`** — `array`, `multiset`

Every container is a template class and exposes the standard iterator API (`begin()`, `end()`, `*`, `++`, `--`, `==`, `!=`).

### `insert_many`

Variadic modifiers (`Args&&... args`) are provided per the standard:

| Method | Behavior | Containers |
|---|---|---|
| `iterator insert_many(const_iterator pos, Args&&...)` | Insert before `pos` | list, vector |
| `void insert_many_back(Args&&...)` | Append to the end | list, vector, queue, stack |
| `void insert_many_front(Args&&...)` | Prepend to the front | list |
| `vector<std::pair<iterator,bool>> insert_many(Args&&...)` | Insert into the container | map, set, multiset |

## Requirements

- C++20, GCC
- GTest (for the test suite)
- Valgrind (used by the `test` target)

## Build & Test

```sh
cd src
make test     # build and run unit tests under Valgrind
make clean     # remove build artifacts
make rebuild   # clean + rebuild
```

## Project Layout

```
src/
├── s21_containers.h        # aggregate header (part 1)
├── s21_containersplus.h    # aggregate header (part 2)
├── s21_*.h                 # per-container implementations
├── rbtree/                 # red–black tree backing map/set/multiset
└── test/                   # GTest unit tests per container
```

## Conventions

Google C++ Style. Full unit-test coverage via GTest. No STL implementation is copied.
