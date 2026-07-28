# Cpp_practice_projects

## Quick description

I asked claude to give me a list of project in C++ to refresh memories and handle how to code in that language without the help of generative AI.

---
Additionally, I'm trying to make a fully functional wordle and hosting it with my raspberry pi -> word guessing game
---


## Tier 1 — Warm-up (30 min – 2h each)

**1. Number/Word Guessing Game with stats tracking** (~30-45 min)
Patterns: control flow, functions, `<random>`, basic I/O, structs.

**2. RPN Calculator (stack-based)** (~1-1.5h)
Patterns: `std::stack`, string tokenizing, error handling with exceptions, `switch`.

**3. 2D Vector/Matrix class** (~1.5-2h)
Patterns: operator overloading (`+`, `*`, `<<`), const correctness, copy semantics, `constexpr`.

## Tier 2 — Core OOP & STL (2h – 6h each)

**4. Contact/Inventory Manager with persistence** (~2-3h)
Patterns: `std::vector`/`std::map`, `<algorithm>` (sort, find_if), lambdas, file I/O (fstream), simple CSV serialization.

**5. Shape hierarchy / mini plugin system** (~3-4h)
Patterns: inheritance, virtual functions, abstract base classes, `std::unique_ptr` for polymorphic ownership, factory pattern.

**6. Custom generic container (templated ring buffer or singly-linked list)** (~4-6h)
Patterns: templates, custom iterators (satisfying `begin()/end()` for range-for), move semantics, rule of five.

**7. Recursive-descent expression parser (build a mini calculator language)** (~4-6h)
Patterns: recursion, grammars, tokenizer/AST separation, `std::variant` for AST nodes.

## Tier 3 — Systems-level (6h – 15h each)

**8. Thread-safe producer-consumer job queue** (~6-8h)
Patterns: `std::thread`, `std::mutex`, `std::condition_variable`, RAII locks (`lock_guard`/`unique_lock`), thread pool.

**9. Custom memory pool / arena allocator** (~5-7h)
Patterns: manual memory management, placement new, alignment, benchmarking against `new`/`delete` — directly relevant to the low-level work you already do in Rust/C.

**10. Small block cipher implementation from scratch (e.g. a simplified AES or your Camellia work ported to C++)** (~8-12h)
Patterns: bit manipulation, `std::array`, templates for key sizes, and it lets you compare cleanly against your [[camellia-gcm-python]] work and reuse your side-channel intuition when you optimize it later.

**11. TCP echo/chat server** (~10-15h)
Patterns: raw sockets (POSIX) or `asio`, event loop, non-blocking I/O, protocol framing, error handling across a network boundary.

## Capstone (~30-48h)

**12. Stack-based bytecode VM / toy interpreter** — the single project that touches the most patterns at once:
- Lexer + recursive-descent parser → AST
- Tree-walking or bytecode compilation step
- `std::variant`/tagged unions for values, custom exception types for runtime errors
- Templated instruction dispatch or a `switch`-based bytecode loop
- Manual memory management for a simple garbage collector (even a naive mark-sweep) — RAII, smart pointers, custom allocators all converge here
- Optional: multithread the VM for concurrent scripts, or add a REPL with readline-style editing

Alternative capstone if you'd rather stay closer to your hardware security niche: **a mini in-memory key-value store with a TCP interface, WAL-based persistence, and a background compaction thread** — same breadth (parsing a wire protocol, concurrency, custom memory structures, file I/O) but database-shaped instead of language-shaped.

A few notes on how I built this list:
- Each project deliberately forces you to touch a new C++ idiom rather than reusing the last one, so by project 7 you've hit templates, RAII, operator overloading, STL algorithms, exceptions, and polymorphism at least once.
- I skipped GUI/game frameworks since they add library-learning overhead without adding "core C++" patterns.
- No AI use needed anywhere here — everything is designed to be doable from the standard library plus (optionally) `asio` for project 11, which you'd vendor/install once yourself.