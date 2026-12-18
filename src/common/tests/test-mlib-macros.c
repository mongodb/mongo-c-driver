#include <mlib/platform/attributes.h>
#include <mlib/pp/args.h>
#include <mlib/pp/basic.h>
#include <mlib/pp/boolean.h>
#include <mlib/pp/is-empty.h>
#include <mlib/pp/map.h>
#include <mlib/pp/recurse.h>
#include <mlib/static_assert.h>

#ifdef __GNUC__
#pragma GCC diagnostic ignored "-Wredundant-decls"
#endif

/// Define a simple static assert that does not depend on our preprocessor machinery
#define SUPER_SIMPLE_STATIC_ASSERT(Name, ...) \
   extern int _static_assertion__##Name##_lineno_##__LINE__[(__VA_ARGS__) ? 1 : -1]

// basic.h
SUPER_SIMPLE_STATIC_ASSERT(trivial, 1);
SUPER_SIMPLE_STATIC_ASSERT(unequal, 2 != 5);
SUPER_SIMPLE_STATIC_ASSERT(nothing_is_empty, 1 == MLIB_NOTHING() 1);
SUPER_SIMPLE_STATIC_ASSERT(nothing_is_empty, 1 == MLIB_NOTHING(one_arg) 1);
SUPER_SIMPLE_STATIC_ASSERT(nothing_is_empty, 1 == MLIB_NOTHING("content", "ignored") 1);
SUPER_SIMPLE_STATIC_ASSERT(just_is_simple, 1 == MLIB_JUST(1));
SUPER_SIMPLE_STATIC_ASSERT(just_is_simple, 1 == MLIB_JUST(/* empty */) 1);
SUPER_SIMPLE_STATIC_ASSERT(first_arg, 1 == MLIB_FIRST_ARG(1, 2, 3));
SUPER_SIMPLE_STATIC_ASSERT(first_arg_empty, 1 == MLIB_FIRST_ARG() 1);
SUPER_SIMPLE_STATIC_ASSERT(first_arg_single, 9 == MLIB_FIRST_ARG(9));

// MLIB_PASTE performs the paste *after* expanding its arguments. Both operands
// here are macros, so a naive `##` would produce `PASTE_LHSPASTE_RHS`; MLIB_PASTE
// must instead expand them to `lhs` and `_rhs`, paste to `lhs_rhs`, and rescan
// that into its value.
#define PASTE_LHS lhs
#define PASTE_RHS _rhs
#define lhs_rhs 123
SUPER_SIMPLE_STATIC_ASSERT(paste_expands_args, MLIB_PASTE(PASTE_LHS, PASTE_RHS) == 123);
// The 3/4/5-token paste variants (operands here are not macros, so they paste
// literally into a name that then expands):
#define abc 7
#define abcd 8
#define abcde 9
SUPER_SIMPLE_STATIC_ASSERT(paste_3, MLIB_PASTE_3(a, b, c) == 7);
SUPER_SIMPLE_STATIC_ASSERT(paste_4, MLIB_PASTE_4(a, b, c, d) == 8);
SUPER_SIMPLE_STATIC_ASSERT(paste_5, MLIB_PASTE_5(a, b, c, d, e) == 9);

// MLIB_STR stringizes *after* expansion. We can't compare strings in an array-size
// constant expression, but sizeof (== string length + 1) lets us prove the
// argument was expanded: the result matches the expansion's length and differs
// from the length of the unexpanded spelling.
#define STR_ME the_expanded_macro
SUPER_SIMPLE_STATIC_ASSERT(str_expands_arg, sizeof(MLIB_STR(STR_ME)) == sizeof("the_expanded_macro"));
SUPER_SIMPLE_STATIC_ASSERT(str_not_verbatim, sizeof(MLIB_STR(STR_ME)) != sizeof("STR_ME"));
SUPER_SIMPLE_STATIC_ASSERT(str_empty, sizeof(MLIB_STR()) == sizeof(""));

// boolean.h
SUPER_SIMPLE_STATIC_ASSERT(bool_true, MLIB_BOOLEAN(1));
SUPER_SIMPLE_STATIC_ASSERT(bool_false, !MLIB_BOOLEAN(0));
// NOTE: MLIB_BOOLEAN/MLIB_NEGATE also accept the `true` and `false` word
// spellings, but we deliberately do not test them here: a standard library may
// #define `true`/`false` to a non-trivial token sequence (e.g. a `(_Bool)` cast
// in some C99 <stdbool.h> implementations), which would defeat the required
// token-paste and make such a test unreliable across toolchains.
SUPER_SIMPLE_STATIC_ASSERT(bool_negate, !MLIB_NEGATE(1));
SUPER_SIMPLE_STATIC_ASSERT(bool_negate, MLIB_NEGATE(0));
// The empty spelling normalizes to `0`:
SUPER_SIMPLE_STATIC_ASSERT(bool_empty, !MLIB_BOOLEAN());
SUPER_SIMPLE_STATIC_ASSERT(bool_negate_empty, MLIB_NEGATE());
SUPER_SIMPLE_STATIC_ASSERT(bool_or, MLIB_OR(0, 1));
SUPER_SIMPLE_STATIC_ASSERT(bool_or, MLIB_OR(1, 0));
SUPER_SIMPLE_STATIC_ASSERT(bool_or, MLIB_OR(1, 1));
SUPER_SIMPLE_STATIC_ASSERT(bool_or, !MLIB_OR(0, 0));
SUPER_SIMPLE_STATIC_ASSERT(bool_and, !MLIB_AND(0, 1));
SUPER_SIMPLE_STATIC_ASSERT(bool_and, !MLIB_AND(1, 0));
SUPER_SIMPLE_STATIC_ASSERT(bool_and, MLIB_AND(1, 1));
SUPER_SIMPLE_STATIC_ASSERT(bool_and, !MLIB_AND(0, 0));
SUPER_SIMPLE_STATIC_ASSERT(bool_xor, !MLIB_XOR(0, 0));
SUPER_SIMPLE_STATIC_ASSERT(bool_xor, MLIB_XOR(1, 0));
SUPER_SIMPLE_STATIC_ASSERT(bool_xor, MLIB_XOR(0, 1));
SUPER_SIMPLE_STATIC_ASSERT(bool_xor, !MLIB_XOR(1, 1));
// Empty operands normalize to `0`, exercising the empty spelling through the
// binary operators:
SUPER_SIMPLE_STATIC_ASSERT(bool_or_empty, !MLIB_OR(, ));
SUPER_SIMPLE_STATIC_ASSERT(bool_or_empty, MLIB_OR(, 1));
SUPER_SIMPLE_STATIC_ASSERT(bool_and_empty, !MLIB_AND(, 1));
SUPER_SIMPLE_STATIC_ASSERT(bool_xor_empty, MLIB_XOR(, 1));

// if-else.h
SUPER_SIMPLE_STATIC_ASSERT(if_else_1, MLIB_IF_ELSE(1)(1)(0));
SUPER_SIMPLE_STATIC_ASSERT(if_else_0, !MLIB_IF_ELSE(0)(1)(0));
// The condition accepts every spelling that MLIB_BOOLEAN does. The empty
// spelling is falsey. (The `true`/`false` word spellings are intentionally
// untested here for the same reason noted in the boolean.h section above.)
SUPER_SIMPLE_STATIC_ASSERT(if_else_empty, !MLIB_IF_ELSE()(1)(0));
// Branches may be arbitrary token sequences, not just single tokens:
SUPER_SIMPLE_STATIC_ASSERT(if_else_multi, MLIB_IF_ELSE(1)(2 + 3 + 4)(0) == 9);
// The unused branch is discarded entirely: `1 / 0` would be a hard compile
// error (division by zero in a constant expression) if it ever reached the
// compiler, so these pass only if the branch is truly dropped.
SUPER_SIMPLE_STATIC_ASSERT(if_else_drops_else, MLIB_IF_ELSE(1)(7)(1 / 0) == 7);
SUPER_SIMPLE_STATIC_ASSERT(if_else_drops_then, MLIB_IF_ELSE(0)(1 / 0)(7) == 7);
SUPER_SIMPLE_STATIC_ASSERT(if, MLIB_IF(1)(1));
SUPER_SIMPLE_STATIC_ASSERT(if, 42 == MLIB_IF(0)("discarded tokens") 42);
// Empty condition is falsey, so MLIB_IF expands to nothing (dropping `1 / 0`):
SUPER_SIMPLE_STATIC_ASSERT(if_empty, 5 == MLIB_IF()(1 / 0) 5);
SUPER_SIMPLE_STATIC_ASSERT(unless, 1 == MLIB_UNLESS(0)(1));
SUPER_SIMPLE_STATIC_ASSERT(unless, 1 == MLIB_UNLESS(1)() 1);
// Empty condition is falsey, so MLIB_UNLESS expands its content:
SUPER_SIMPLE_STATIC_ASSERT(unless_empty, 42 == MLIB_UNLESS()(42));

// is-empty.h
SUPER_SIMPLE_STATIC_ASSERT(is_empty, MLIB_IS_EMPTY());
SUPER_SIMPLE_STATIC_ASSERT(is_empty, !MLIB_IS_EMPTY(a));
SUPER_SIMPLE_STATIC_ASSERT(is_empty, !MLIB_IS_EMPTY(a, b));
SUPER_SIMPLE_STATIC_ASSERT(is_empty, !MLIB_IS_EMPTY(()));
SUPER_SIMPLE_STATIC_ASSERT(is_not_empty, !MLIB_IS_NOT_EMPTY());
SUPER_SIMPLE_STATIC_ASSERT(is_not_empty, MLIB_IS_NOT_EMPTY(a));
SUPER_SIMPLE_STATIC_ASSERT(is_not_empty, MLIB_IS_NOT_EMPTY(a, ));
SUPER_SIMPLE_STATIC_ASSERT(is_not_empty, MLIB_IS_NOT_EMPTY(()));
SUPER_SIMPLE_STATIC_ASSERT(if_not_empty, MLIB_IF_NOT_EMPTY(a)(1) == 1);
SUPER_SIMPLE_STATIC_ASSERT(if_not_empty, MLIB_IF_NOT_EMPTY()(1) 4 == 4);
SUPER_SIMPLE_STATIC_ASSERT(if_not_empty_multi, MLIB_IF_NOT_EMPTY(a, b, c)(1) == 1);
SUPER_SIMPLE_STATIC_ASSERT(if_not_empty_paren, MLIB_IF_NOT_EMPTY(())(1) == 1);

// MLIB_OPT_COMMA expands to a single comma when non-empty, and to nothing when
// empty. Feeding the result into MLIB_ARG_COUNT proves whether a separating
// comma was produced: `a , b` counts as 2 arguments, `a b` as 1.
SUPER_SIMPLE_STATIC_ASSERT(opt_comma_nonempty, MLIB_ARG_COUNT(a MLIB_OPT_COMMA(x) b) == 2);
SUPER_SIMPLE_STATIC_ASSERT(opt_comma_empty, MLIB_ARG_COUNT(a MLIB_OPT_COMMA() b) == 1);

// MLIB_IS_PARENTHESIZED detects only whether the *first* token is an opening
// parenthesis; trailing tokens are ignored.
SUPER_SIMPLE_STATIC_ASSERT(is_paren_group, MLIB_IS_PARENTHESIZED((a, b)));
SUPER_SIMPLE_STATIC_ASSERT(is_paren_single, MLIB_IS_PARENTHESIZED((foo)));
SUPER_SIMPLE_STATIC_ASSERT(is_paren_trailing, MLIB_IS_PARENTHESIZED((a)b c));
SUPER_SIMPLE_STATIC_ASSERT(is_paren_not, !MLIB_IS_PARENTHESIZED(foo));
// `foo(bar)` does not begin with a parenthesis, so it is not parenthesized:
SUPER_SIMPLE_STATIC_ASSERT(is_paren_call, !MLIB_IS_PARENTHESIZED(foo(bar)));

// args.h
SUPER_SIMPLE_STATIC_ASSERT(arg_count, MLIB_ARG_COUNT() == 0);
SUPER_SIMPLE_STATIC_ASSERT(arg_count, MLIB_ARG_COUNT(a) == 1);
SUPER_SIMPLE_STATIC_ASSERT(arg_count, MLIB_ARG_COUNT(a, b) == 2);
SUPER_SIMPLE_STATIC_ASSERT(arg_count, MLIB_ARG_COUNT(, ) == 2);
SUPER_SIMPLE_STATIC_ASSERT(arg_count, MLIB_ARG_COUNT(()) == 1);
SUPER_SIMPLE_STATIC_ASSERT(arg_count, MLIB_ARG_COUNT((a, b)) == 1);
SUPER_SIMPLE_STATIC_ASSERT(arg_count_ten, MLIB_ARG_COUNT(a, b, c, d, e, f, g, h, i, j) == 10);
// clang-format off
// The documented maximum of 63 arguments (bounded by _mlibPick64th):
SUPER_SIMPLE_STATIC_ASSERT(arg_count_max,
                           MLIB_ARG_COUNT(1, 1, 1, 1, 1, 1, 1, 1, 1, 1, //  10
                                          1, 1, 1, 1, 1, 1, 1, 1, 1, 1, //  20
                                          1, 1, 1, 1, 1, 1, 1, 1, 1, 1, //  30
                                          1, 1, 1, 1, 1, 1, 1, 1, 1, 1, //  40
                                          1, 1, 1, 1, 1, 1, 1, 1, 1, 1, //  50
                                          1, 1, 1, 1, 1, 1, 1, 1, 1, 1, //  60
                                          1, 1, 1) == 63);              //  63
// clang-format on

// MLIB_ARGC_PASTE forms the `<prefix>_argc_<N>` token without invoking it. Here
// it forms `argc_paste_helper_argc_2` (2 arguments), which we define to a value.
#define argc_paste_helper_argc_2 55
SUPER_SIMPLE_STATIC_ASSERT(argc_paste, MLIB_ARGC_PASTE(argc_paste_helper, x, y) == 55);

#define foo_argc_0() 1729
#define foo_argc_1(A) (42 + A)
#define foo(...) MLIB_ARGC_PICK(foo, __VA_ARGS__)
SUPER_SIMPLE_STATIC_ASSERT(pick, foo() == 1729);
SUPER_SIMPLE_STATIC_ASSERT(pick, foo(8) == 50);

mlib_extern_c_begin();
mlib_diagnostic_push();
mlib_diagnostic_pop();
mlib_extern_c_end();

#define DECLARE_VAR(Name, _nil, Counter) int Name = Counter;
MLIB_MAP_MACRO(DECLARE_VAR, @, foo, bar, baz)

#define SUM(N, _nil, _counter) +N
SUPER_SIMPLE_STATIC_ASSERT(sum, MLIB_MAP_MACRO(SUM, ~, 1, 2, 1) == 4);

// An empty list expands to nothing at all, so the surrounding tokens are left
// adjacent: `7 == 7`.
//
// Note the trailing comma: the empty list must be spelled as an explicit empty
// *argument* (`SUM, ~, `) rather than by omitting it (`SUM, ~`). C99 requires
// that the `...` of a variadic macro receive at least one argument; an argument
// consisting of no preprocessing tokens satisfies that, whereas omitting it
// entirely does not, and GCC/Clang reject the omitted form under `-pedantic
// -Werror`. See MLIB_MAP_MACRO for the supported empty-list spelling.
SUPER_SIMPLE_STATIC_ASSERT(map_empty, 7 == MLIB_MAP_MACRO(SUM, ~, ) 7);
// A single-element list still applies the action exactly once:
SUPER_SIMPLE_STATIC_ASSERT(map_single, MLIB_MAP_MACRO(SUM, ~, 5) == 5);

// The "constant" (second) argument is forwarded unchanged to every invocation
// of the action, as the second parameter. Here it multiplies each element:
#define TIMES_K(N, K, _counter) +(N * K)
SUPER_SIMPLE_STATIC_ASSERT(map_constant, MLIB_MAP_MACRO(TIMES_K, 3, 1, 2, 3) == 18);

// The "counter" (third) argument is the zero-based index of each element. For
// four elements the indices are 0, 1, 2, 3, which sum to 6. This also exercises
// the documented representation of the counter as a parenthesized `(0 + 1 ...)`.
#define COUNTER(_n, _k, Counter) +Counter
SUPER_SIMPLE_STATIC_ASSERT(map_counter, MLIB_MAP_MACRO(COUNTER, ~, a, b, c, d) == 6);

// Nested maps: MLIB_MAP_MACRO may be used within the action of another
// MLIB_MAP_MACRO. Here the outer map iterates {3, 4}; for each outer element the inner map runs over the fixed
// list {p, q} with the outer element as its constant, emitting `+(K)` twice.
// Result: (3 + 3) + (4 + 4) == 14.
#define INNER_ADD(_item, K, _counter) +(K)
#define OUTER_MAP(Elem, _k, _counter) MLIB_MAP_MACRO(INNER_ADD, Elem, p, q)

SUPER_SIMPLE_STATIC_ASSERT(map_nested, MLIB_MAP_MACRO(OUTER_MAP, ~, 3, 4) == 14);

// Singleton maps use the final helper immediately, including at nested levels.
#define OUTER_MAP_ONE(Elem, _k, _counter) MLIB_MAP_MACRO(INNER_ADD, Elem, p)
SUPER_SIMPLE_STATIC_ASSERT(map_nested_single, MLIB_MAP_MACRO(OUTER_MAP_ONE, ~, 3) == 3);

// Exercise mapping, not just argument counting, at the documented 63-item limit.
// Summing the indices also checks that the final item is expanded exactly once.
#define MAP_MAX_ITEMS                                                                                                \
   1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, \
      1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1
SUPER_SIMPLE_STATIC_ASSERT(map_max_count, MLIB_MAP_MACRO(SUM, ~, MAP_MAX_ITEMS) == 63);
SUPER_SIMPLE_STATIC_ASSERT(map_max_counter, MLIB_MAP_MACRO(COUNTER, ~, MAP_MAX_ITEMS) == 1953);

// A nested map continues the recursion budget of the map that encloses it
// rather than starting a new one: `n` outer and `m` inner items fit if
// `n + m + 2 <= 64`. Within a two-element outer map, an inner map can have up
// to 60 elements.
#define MAP_NESTED_MAX_ITEMS                                                                                         \
   1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, \
      1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1
SUPER_SIMPLE_STATIC_ASSERT(map_nested_max_count, MLIB_ARG_COUNT(MAP_NESTED_MAX_ITEMS) == 60);
#define OUTER_MAP_MAX(Elem, _k, _counter) MLIB_MAP_MACRO(INNER_ADD, Elem, MAP_NESTED_MAX_ITEMS)
SUPER_SIMPLE_STATIC_ASSERT(map_nested_max, MLIB_MAP_MACRO(OUTER_MAP_MAX, ~, 3, 4) == 420);

// recurse.h
//
// EVAL_PRED is a recursive macro that dispatches on the name of its argument:
// `EVAL_PRED(foo(args))` expands `evalPredCond_foo(args)`, and some conditions
// use EVAL_PRED again. None of the uses below wrap EVAL_PRED in an evaluator or
// defer it by hand.
#define EVAL_PRED MLIB_RECURSIVE(evalPred)
#define evalPred_root(...) MLIB_RECURSOR(evalPred, __VA_ARGS__)
#define evalPred_impl(...) evalPredCond_##__VA_ARGS__
#define evalPredCond_is42(X) (X == 42)
#define evalPredCond_not(X) (!EVAL_PRED(X))
#define evalPredCond_and(A, B) (EVAL_PRED(A) && EVAL_PRED(B))
SUPER_SIMPLE_STATIC_ASSERT(recursive_flat, EVAL_PRED(is42(42)));
SUPER_SIMPLE_STATIC_ASSERT(recursive_flat, !EVAL_PRED(is42(41)));
SUPER_SIMPLE_STATIC_ASSERT(recursive_nested, EVAL_PRED(not(is42(41))));
SUPER_SIMPLE_STATIC_ASSERT(recursive_nested, EVAL_PRED(not(not(not(is42(41))))));
// Several nested uses in one body, each with its own nesting:
SUPER_SIMPLE_STATIC_ASSERT(recursive_siblings, EVAL_PRED(and(is42(42), not(and(is42(42), is42(1))))));
// Independent uses within the same expression each run their own evaluation:
SUPER_SIMPLE_STATIC_ASSERT(recursive_repeated, EVAL_PRED(is42(42)) && EVAL_PRED(not(is42(1))));

// A use that appears inside another macro's expansion, rather than directly in
// the source, is evaluated in the same way:
SUPER_SIMPLE_STATIC_ASSERT(recursive_in_expansion, MLIB_JUST(MLIB_JUST(EVAL_PRED(not(is42(1))))));

// Ordinary macros in a body may rescan a nested use before the body has
// finished expanding. The nested use must wait for the body to finish rather
// than expand early (which would leave the nested use unexpanded).
#define evalPredCond_viaJust(X) MLIB_JUST(MLIB_JUST(EVAL_PRED(X)))
SUPER_SIMPLE_STATIC_ASSERT(recursive_body_rescan, EVAL_PRED(viaJust(not(viaJust(is42(1))))));
// A body may also use the iterative MLIB_MAP_MACRO, whose actions use EVAL_PRED:
#define ANY_PRED(P, _k, _counter) || EVAL_PRED(P)
#define evalPredCond_any(...) (0 MLIB_MAP_MACRO(ANY_PRED, ~, __VA_ARGS__))
SUPER_SIMPLE_STATIC_ASSERT(recursive_body_map, EVAL_PRED(not(any(is42(1), not(any(is42(2), is42(42)))))));
// ...and MLIB_MAP_MACRO actions may begin new top-level uses:
SUPER_SIMPLE_STATIC_ASSERT(recursive_in_map, 0 MLIB_MAP_MACRO(ANY_PRED, ~, is42(1), not(is42(2))));

// Nesting is limited by the recursion budget, currently 64 steps: here, 63
// `not` levels and the `is42` they wrap. An odd number of `not` levels negates
// the result:
#define NOT_9(X) not(not(not(not(not(not(not(not(not(X)))))))))
SUPER_SIMPLE_STATIC_ASSERT(recursive_max_depth, !EVAL_PRED(NOT_9(NOT_9(NOT_9(NOT_9(NOT_9(NOT_9(NOT_9(is42(42))))))))));

// Mutual recursion: EVAL_VAL and EVAL_PRED each use the other.
#define EVAL_VAL MLIB_RECURSIVE(evalVal)
#define evalVal_root(...) MLIB_RECURSOR(evalVal, __VA_ARGS__)
#define evalVal_impl(...) evalValOp_##__VA_ARGS__
#define evalValOp_int(N) N
#define evalValOp_neg(V) (-EVAL_VAL(V))
#define evalValOp_cond(P, A, B) (EVAL_PRED(P) ? EVAL_VAL(A) : EVAL_VAL(B))
#define evalPredCond_eq(A, B) (EVAL_VAL(A) == EVAL_VAL(B))
SUPER_SIMPLE_STATIC_ASSERT(recursive_mutual, EVAL_VAL(cond(not(is42(1)), neg(int(3)), int(7))) == -3);
SUPER_SIMPLE_STATIC_ASSERT(recursive_mutual, EVAL_PRED(eq(neg(neg(int(42))), cond(is42(42), int(42), int(0)))));
SUPER_SIMPLE_STATIC_ASSERT(recursive_mutual, EVAL_PRED(is42(EVAL_VAL(neg(neg(int(42)))))));

// A recursive macro whose implementation is an ordinary function-like macro
// rather than a token-paste dispatch. REC_SUM applies the callback `F` to each
// list element and sums the results. A list ends with an empty element, so the
// last recursive call still passes an (empty) argument for `...`.
#define REC_SUM MLIB_RECURSIVE(recSum)
#define recSum_root(...) MLIB_RECURSOR(recSum, __VA_ARGS__)
// The callback result is parenthesized because the traditional MSVC preprocessor
// glues adjacent `+` tokens from separate expansions into `++`.
#define recSum_impl(F, First, ...) +(F(First))MLIB_IF_NOT_EMPTY(__VA_ARGS__)(REC_SUM(F, __VA_ARGS__))
#define TWICE(N) (2 * N)
SUPER_SIMPLE_STATIC_ASSERT(recursive_generic, REC_SUM(TWICE, 1, 2, 3, ) == 12);
// A use of REC_SUM inside a callback that REC_SUM invokes:
#define ROW_SUM(N) REC_SUM(TWICE, N, N, )
SUPER_SIMPLE_STATIC_ASSERT(recursive_generic_nested, REC_SUM(ROW_SUM, 1, 2, ) == 12);

// A recursive macro may be passed by name as a callback, both to an ordinary
// macro and to another recursive macro:
#define APPLY(F, X) F(X)
SUPER_SIMPLE_STATIC_ASSERT(recursive_callback, APPLY(EVAL_PRED, not(is42(1))));
#define evalPredCond_viaApply(X) APPLY(EVAL_PRED, X)
SUPER_SIMPLE_STATIC_ASSERT(recursive_callback_in_body, EVAL_PRED(not(viaApply(not(is42(42))))));
SUPER_SIMPLE_STATIC_ASSERT(recursive_callback_recursive, REC_SUM(EVAL_PRED, is42(42), not(is42(1)), is42(1), ) == 2);
#define evalPredCond_atLeast2(...) (REC_SUM(EVAL_PRED, __VA_ARGS__) >= 2)
SUPER_SIMPLE_STATIC_ASSERT(recursive_callback_recursive_in_body,
                           EVAL_PRED(not(atLeast2(is42(42), is42(1), not(is42(42)), ))));
// A tree walk: TREE_SUM passes its own name to REC_SUM from within its body.
#define TREE_SUM MLIB_RECURSIVE(treeSum)
#define treeSum_root(...) MLIB_RECURSOR(treeSum, __VA_ARGS__)
#define treeSum_impl(Node) treeSumNode_##Node
#define treeSumNode_leaf(N) N
#define treeSumNode_tree(...) (0 REC_SUM(TREE_SUM, __VA_ARGS__))
SUPER_SIMPLE_STATIC_ASSERT(recursive_tree, TREE_SUM(tree(leaf(1), tree(leaf(2), tree(leaf(3), ), ), leaf(4), )) == 10);

/*-
 * Test: Try to use an MLIB_ARGC_PICK macro definition that ultimately expands to
 * the same identifier as the original macro expansion. Macro blue-painting rules
 * state that the final macro should not expand again, but we need to check that
 * here.
 */
int
foo_func(int a)
{
   return a;
}
#define foo_func(...) MLIB_ARGC_PICK(_foo_func, __VA_ARGS__)
#define _foo_func_argc_1(A) foo_func(A)


int
use_argc_func(void)
{
   // Force additional macro expansions, which will detect a faulty ARGC_PICK
   return MLIB_JUST(MLIB_JUST(foo_func(31) == 31));
}

// Recursive macros also work in ordinary (non-constant) code, with runtime values
// as arguments.
int
use_recursive_macro(int a, int b)
{
   int x = EVAL_PRED(not(and(is42(a), not(eq(int(b), neg(int(a))))))) ? 1 : 2;
   return x;
}
