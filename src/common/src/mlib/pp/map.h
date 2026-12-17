/**
 * @file mlib/pp/map.h
 * @brief A MAP macro
 * @date 2025-10-31
 *
 * @copyright Copyright 2009-present MongoDB, Inc.
 *
 * Licensed under the Apache License, Version 2.0 (the "License");
 * you may not use this file except in compliance with the License.
 * You may obtain a copy of the License at
 *
 *   http://www.apache.org/licenses/LICENSE-2.0
 *
 * Unless required by applicable law or agreed to in writing, software
 * distributed under the License is distributed on an "AS IS" BASIS,
 * WITHOUT WARRANTIES OR CONDITIONS OF ANY KIND, either express or implied.
 * See the License for the specific language governing permissions and
 * limitations under the License.
 */

#ifndef MLIB_PP_MAP_H_INCLUDED
#define MLIB_PP_MAP_H_INCLUDED

#include "./if-else.h"  // if_else
#include "./is-empty.h" // is_empty
#include "./recurse.h"  // recursive macros

/**
 * @brief Perform a "macro map" expansion.
 *
 * Signature:
 *
 *    MLIB_MAP_MACRO(F, K, ...xs)
 *
 * **For each** Nth argument in `xs`, expands to approximately the following:
 *
 *    F(xs[N], K, N)
 *
 * That is, it "applies" the function (or function-like macro) `F` to each
 * argument in `xs`. The list element is passed as the first argument, the
 * argument `K` (the "constant") is always passed as the second argument, and the
 * third argument `N` is the zero-based index of the expansion (the "counter").
 *
 * If the argument `K` is not needed, it is common to pass a bogus token as a
 * placeholder, such as `~` or `@`, and simply ignore it in your definition of
 * `F`.
 *
 * @note The counter argument is not passed as a literal integer, but as a simple
 * series of `+1` that lengthens for each list item, i.e. `(0 + 1 + ... + 1)`.
 *
 * It is most common that `F` is itself another macro name that juggles the
 * argument list into some other form.
 *
 * @note No separator is inserted between the results. The expansions of `F` are
 * simply juxtaposed, so mapping over `a, b, c` yields `F(a…) F(b…) F(c…)` with
 * nothing in between. If you need a comma-separated list (an argument list, an
 * initializer, an enumerator list), `F` must emit the separator itself.
 *
 * `MLIB_MAP_MACRO` is a recursive macro (see `mlib/pp/recurse.h`), so it may be
 * used within the `Action` of another `MLIB_MAP_MACRO`, and `F` may itself be a
 * recursive macro.
 *
 * If `xs` is empty, this expands to nothing — but the empty list must be spelled
 * as an explicit empty argument, with the trailing comma retained:
 *
 *      MLIB_MAP_MACRO(F, K, )   // ✓ Supported: `...` gets one empty argument
 *      MLIB_MAP_MACRO(F, K)     // ✗ Not supported: `...` gets no argument
 *
 * Both *ought* to expand to nothing, but C99 requires the `...` of a variadic
 * macro to receive at least one argument. An argument made of no preprocessing
 * tokens satisfies that; omitting the argument entirely does not, and GCC/Clang
 * diagnose it under `-pedantic`.
 *
 * `xs` may hold at most **63** items. Each item is one level of recursion, and a
 * map nested within another recursive macro shares the recursion limit with it,
 * so a nested map may hold fewer items.
 */
#define MLIB_MAP_MACRO MLIB_RECURSIVE(_mlibMapMacroStart)
#define _mlibMapMacroStart_root(...) MLIB_RECURSOR(_mlibMapMacroStart, __VA_ARGS__)
// clang-format off
#define _mlibMapMacroStart_impl(Func, Const, ...) \
   MLIB_IF_ELSE(MLIB_IS_EMPTY(__VA_ARGS__)) \
      (/* Empty args. Expand to nothing */) \
      /*-
       * The trailing empty argument means that the call for the last item still
       * passes an (empty) argument for `...`.
       */ \
      (_mlibMapMacro(Func, Const, 0, __VA_ARGS__, ))

#define _mlibMapMacro MLIB_RECURSIVE(_x_mlibMapMacro)
#define _x_mlibMapMacro_root(...) MLIB_RECURSOR(_x_mlibMapMacro, __VA_ARGS__)
#define _x_mlibMapMacro_impl(Func, Const, Counter, X, ...) \
   Func(X, Const, (Counter)) \
   MLIB_IF_ELSE(MLIB_IS_EMPTY(__VA_ARGS__))()(_mlibMapMacro(Func, Const, Counter + 1, __VA_ARGS__))
// clang-format on

#endif // MLIB_PP_MAP_H_INCLUDED
