// SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception
// Copyright (c) 2026 clang-retro contributors
//
// C++26 test for NeXTSTEP: libc++ (ranges, format, print, containers,
// strings, streams, file system), coroutines, exceptions and RTTI, and
// some C++26 language features. Build it with clang++ -std=c++2c.
// It writes "cxxtest: FAIL ..." for each failed check and
// "cxxtest: N checks passed" at the end.
#include <algorithm>
#include <any>
#include <array>
#include <charconv>
#include <coroutine>
#include <cstdio>
#include <exception>
#include <expected>
#include <filesystem>
#include <format>
#include <fstream>
#include <functional>
#include <map>
#include <memory>
#include <numeric>
#include <optional>
#include <print>
#include <ranges>
#include <span>
#include <sstream>
#include <stdexcept>
#include <string>
#include <string_view>
#include <typeinfo>
#include <utility>
#include <variant>
#include <vector>

namespace {

int checks = 0;
int failures = 0;

/// Records one check. Writes a FAIL line with what if ok is false.
void check(bool ok, std::string_view what) {
  ++checks;
  if (!ok) {
    ++failures;
    std::println("cxxtest: FAIL {}", what);
  }
}

/// A global object with a constructor and a destructor. The start code
/// runs the constructor before main, and exit runs the destructor.
struct Global {
  int value;
  Global() : value(42) {}
  ~Global() { std::puts("cxxtest: global destructor ran"); }
};
Global global;

// ---- Exceptions and RTTI ----

struct Base {
  virtual ~Base() = default;
  virtual int id() const { return 1; }
};
struct Derived : Base {
  int id() const override { return 2; }
};

struct MyError : std::runtime_error {
  int code;
  explicit MyError(int c) : std::runtime_error("my error"), code(c) {}
};

int destroyed = 0;
/// Counts its destructions, to check that unwinding runs destructors.
struct Guard {
  ~Guard() { ++destroyed; }
};

/// Throws MyError(depth) after depth nested calls, each with a Guard.
[[gnu::noinline]] int thrower(int depth) {
  Guard g;
  if (depth == 0)
    throw MyError(7);
  return thrower(depth - 1) + 1;
}

void test_exceptions() {
  destroyed = 0;
  try {
    thrower(5);
    check(false, "no exception");
  } catch (const std::runtime_error &e) {
    check(std::string_view(e.what()) == "my error", "what()");
    check(dynamic_cast<const MyError *>(&e) != nullptr, "dynamic_cast");
    check(dynamic_cast<const MyError &>(e).code == 7, "exception value");
  }
  check(destroyed == 6, "destructors ran during unwinding");

  // Rethrow, nested catch blocks and std::exception_ptr.
  std::exception_ptr ep;
  try {
    try {
      throw 42;
    } catch (int) {
      throw;
    }
  } catch (...) {
    ep = std::current_exception();
  }
  try {
    std::rethrow_exception(ep);
  } catch (int v) {
    check(v == 42, "rethrow_exception");
  }

  // Library exceptions.
  try {
    std::vector<int> v(3);
    (void)v.at(10);
    check(false, "vector::at did not throw");
  } catch (const std::out_of_range &) {
    check(true, "out_of_range");
  }
  try {
    std::any a = 1;
    (void)std::any_cast<std::string>(a);
    check(false, "any_cast did not throw");
  } catch (const std::bad_any_cast &) {
    check(true, "bad_any_cast");
  }

  // RTTI.
  std::unique_ptr<Base> b = std::make_unique<Derived>();
  const Base &r = *b;
  check(typeid(r) == typeid(Derived), "typeid");
  check(b->id() == 2, "virtual call");
}

// ---- Coroutines ----

/// A small generator of values of T, made with the coroutine machinery.
template <class T> struct Generator {
  struct promise_type {
    T value;
    Generator get_return_object() {
      return Generator{std::coroutine_handle<promise_type>::from_promise(*this)};
    }
    std::suspend_always initial_suspend() noexcept { return {}; }
    std::suspend_always final_suspend() noexcept { return {}; }
    std::suspend_always yield_value(T v) {
      value = v;
      return {};
    }
    void return_void() {}
    void unhandled_exception() { throw; }
  };
  std::coroutine_handle<promise_type> h;
  explicit Generator(std::coroutine_handle<promise_type> c) : h(c) {}
  Generator(Generator &&o) noexcept : h(std::exchange(o.h, {})) {}
  ~Generator() {
    if (h)
      h.destroy();
  }
  /// Resumes the coroutine. Returns false when it has finished.
  bool next() {
    h.resume();
    return !h.done();
  }
  T value() const { return h.promise().value; }
};

/// Yields the Fibonacci numbers below limit.
Generator<long> fibonacci(long limit) {
  long a = 0, b = 1;
  while (a < limit) {
    co_yield a;
    a = std::exchange(b, a + b);
  }
}

/// Yields 1, 2, then throws.
Generator<int> failing() {
  co_yield 1;
  co_yield 2;
  throw std::logic_error("coroutine error");
}

void test_coroutines() {
  std::vector<long> fib;
  auto g = fibonacci(100);
  while (g.next())
    fib.push_back(g.value());
  check(fib.size() == 12 && fib.back() == 89, "coroutine generator");

  auto f = failing();
  int got = 0;
  try {
    while (f.next())
      got += f.value();
    check(false, "coroutine did not throw");
  } catch (const std::logic_error &e) {
    check(got == 3 && std::string_view(e.what()) == "coroutine error",
          "exception from a coroutine");
  }
}

// ---- Ranges, format and containers ----

void test_ranges_format() {
  std::vector<int> v{5, 3, 8, 1, 9, 2};
  std::ranges::sort(v);
  check(std::ranges::is_sorted(v), "ranges::sort");

  auto squares = v | std::views::filter([](int x) { return x % 2; }) |
                 std::views::transform([](int x) { return x * x; });
  std::vector<int> sq(squares.begin(), squares.end());
  check(sq == std::vector<int>{1, 9, 25, 81}, "views::filter and transform");

  check(std::ranges::fold_left(v, 0, std::plus{}) == 28, "ranges::fold_left");

  std::string joined;
  for (auto [i, x] : std::views::enumerate(std::views::iota(10, 13)))
    joined += std::format("{}:{} ", i, x);
  check(joined == "0:10 1:11 2:12 ", "views::enumerate");

  std::vector<int> runs{1, 2, 3, 2, 3, 1};
  auto chunks = runs | std::views::chunk_by(std::ranges::less{});
  check(std::ranges::distance(chunks) == 3, "views::chunk_by");

  std::vector<std::string> words{"NeXT", "cube", "68040"};
  check(std::format("{}", words) == R"(["NeXT", "cube", "68040"])",
        "format of a range");
  check(std::format("{:>8.3f}|{:#x}|{:<5}|", 3.14159, 255, "ab") ==
            "   3.142|0xff|ab   |",
        "format specifications");
  check(std::format("{}", 1e100) == "1e+100", "format of a double");
  check(std::to_string(-1234567) == "-1234567", "to_string");

  std::map<std::string, int> m{{"a", 1}, {"b", 2}};
  check(std::format("{}", m) == R"({"a": 1, "b": 2})", "format of a map");

  std::expected<int, std::string> e = std::unexpected("no");
  check(!e && e.error() == "no", "expected");
  std::optional<int> o = 3;
  check(o.transform([](int x) { return x * 2; }) == 6, "optional::transform");

  std::variant<int, std::string> var = std::string("text");
  check(std::visit([](auto &&x) { return sizeof(x) > 0; }, var), "variant");

  std::ostringstream os;
  os << "stream " << 12 << ' ' << 2.5;
  check(os.str() == "stream 12 2.5", "ostringstream");
}

// ---- C++26 language features ----

/// Returns the first element of a pack (pack indexing).
template <class... Ts> constexpr auto first(Ts... xs) { return xs...[0]; }

/// A deleted function with a reason.
void old_function() = delete("use first() in its place");

void test_cxx26() {
  static_assert(first(4, 5, 6) == 4);
  check(first(9, 'x') == 9, "pack indexing");

  // Placeholder variables: _ can be declared more than one time.
  auto [_, second, _] = std::array{1, 2, 3};
  check(second == 2, "placeholder variables");

  // A structured binding declaration as a condition.
  if (auto [ptr, ec] = std::to_chars(nullptr, nullptr, 0); ec != std::errc{})
    check(true, "to_chars");

  static_assert(__cplusplus > 202302L, "C++26 mode");
#if defined(__cpp_pack_indexing)
  check(true, "__cpp_pack_indexing");
#endif
}

// ---- File system ----

void test_filesystem() {
  namespace fs = std::filesystem;
  fs::path p = "/tmp/../tmp/./cxxtest.txt";
  check(p.filename() == "cxxtest.txt", "path::filename");
  check(p.lexically_normal() == "/tmp/cxxtest.txt", "path::lexically_normal");
  check(fs::path("a/b.tar.gz").extension() == ".gz", "path::extension");
}

} // namespace

int main() {
  check(global.value == 42, "global constructor");
  test_exceptions();
  test_coroutines();
  test_ranges_format();
  test_cxx26();
  test_filesystem();
  std::println("cxxtest: {} checks passed, {} failed", checks - failures,
               failures);
  return failures ? 1 : 0;
}
