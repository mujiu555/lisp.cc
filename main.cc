#include <iostream>
#include <type_traits>
#include <utility>

using None = struct {};
template <typename T, typename E> using Pair = std::pair<T, E>;

template <typename... Ts> struct ListImpl;
template <> struct ListImpl<> {
  using type = std::nullptr_t;
};
template <typename T, typename... Ts> struct ListImpl<T, Ts...> {
  using type = Pair<T, typename ListImpl<Ts...>::type>;
};
template <typename... Ts> using List = typename ListImpl<Ts...>::type;

// helper for a nicer error message on empty/invalid input
template <typename> struct always_false : std::false_type {};

// car: primary template triggers a static_assert (for invalid/empty lists)
template <typename L> struct CarImpl {
  static_assert(always_false<L>::value,
                "car requires a non-empty List (a Pair<Head, Tail>)");
};
template <template <typename...> class Cons, typename Head, typename Tail>
struct CarImpl<Cons<Head, Tail>> {
  using type = Head;
};

template <typename L> using Car = typename CarImpl<L>::type;

// car: primary template triggers a static_assert (for invalid/empty lists)
template <typename L> struct CdrImpl {
  static_assert(always_false<L>::value,
                "car requires a non-empty List (a Pair<Head, Tail>)");
};
template <template <typename...> class Cons, typename Head, typename Tail>
struct CdrImpl<Cons<Head, Tail>> {
  using type = Tail;
};

template <typename L> using Cdr = typename CdrImpl<L>::type;

template <typename T, typename E> auto cons(T t, E e) {
  return Pair<T, E>{t, e};
}

template <typename L> constexpr auto car(L l) { return l.first; }
template <typename L> constexpr auto cdr(L l) { return l.second; }

template <typename L> constexpr bool is_null() {
  return std::is_same_v<L, std::nullptr_t>;
}

template <typename L> constexpr int len(L l) {
  if constexpr (is_null<L>()) {
    return 0;
  } else {
    return 1 + len(cdr(l));
  }
}

int main(int argc, char *argv[]) {
  List<int, double, char> l1 = {1, {1.0, {'a', nullptr}}}, l2;
  Car<typeof(l1)> x = car(l1);
  Cdr<typeof(l1)> y = cdr(l1);
  std::cout << "Length: " << len(l1) << "\n"; // prints "Length: 3"
  return 0;
}
