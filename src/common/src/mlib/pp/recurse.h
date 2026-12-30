/**
 * @file mlib/pp/recurse.h
 * @brief A generic recursive macro definition system
 * @date 2023-12-15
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
 *
 * @details
 *
 * C99 (6.10.3.4p2) disables ("paints blue") any macro while its replacement
 * list is being rescanned, and permanently marks non-replaceable any token
 * naming a disabled macro encountered during that rescan. A function-like macro
 * therefore cannot call itself directly.
 *
 * This header builds a recursion engine from five progressive layers:
 *
 * 1. Elementary primitives: deferrable token pasting (`_mlibRecPasteImpl`) and
 *    single-scan call deferral (`MLIB_DEFERRED`).
 * 2. Expansion windows and disablement detection: macros whose active
 *    replacement-list rescan scope tracks the current evaluation phase
 *    (`_mlibRecRootExpansionWindow`, `_mlibRecExpansionWindowA`, `_mlibRecExpansionWindowB`)
 *    and argument-shifting selectors that branch on whether a window is
 *    disabled (`_mlibRecSelectIfDisabled`). Throughout this file, a window is *open*
 *    (or *active*) while its window macro is *disabled* during its
 *    replacement-list rescan, and *closed* (or *inactive*) while its window
 *    macro is *enabled*.
 * 3. Alternating two-window driver (`_mlibRecEval`): a fixed pipeline of sequential
 *    `B -> A -> B -> A ...` window passes where each window closes completely
 *    before the next opens.
 * 4. Deferred identifier synthesis: pending thunks that hold a macro's `Stem`
 *    without uttering `Stem_impl` until the target window (`A` or `B`, opposite
 *    the currently active phase) opens--when any enclosing `Stem_impl` from the
 *    preceding phase is guaranteed to have finished and re-enabled--so `_impl`
 *    bodies themselves need no wrapper macro.
 * 5. Public entry points (`MLIB_RECURSIVE` and `MLIB_RECURSOR`): an object-like facade and
 *    root dispatcher that launch the driver on outermost calls and schedule
 *    nested or callback calls into the active driver.
 */
#ifndef MLIB_PP_RECURSE_H_INCLUDED
#define MLIB_PP_RECURSE_H_INCLUDED

#include "./basic.h" // MLIB_DEFERRED, MLIB_NOTHING

// -----------------------------------------------------------------------------
// 1. Elementary primitives
// -----------------------------------------------------------------------------

/**
 * @internal
 * Simple token-pasting macro (`L##R`). Wrapping `##` in a function-like macro
 * gives it a name that `MLIB_DEFERRED(_mlibRecPasteImpl)(L, R)` can defer to a later
 * scan (and lets callers paste already-prescanned parameters where direct `##`
 * would suppress prescan).
 *
 * This macro is defined separately from `MLIB_PASTE` because we want to isolate
 * macros that could accidentally become blue-painted without our control.
 */
#define _mlibRecPasteImpl(L, R) L##R

// Determine whether we are working with the "traditional" (i.e. very broken)
// MSVC preprocessor, which requires a few additional workarounds.
#if defined(_MSC_VER) && !defined(__clang__) && (!defined(_MSVC_TRADITIONAL) || _MSVC_TRADITIONAL)
#define _mlibRecIsOldBrokenMSVCPreprocessor() 1
#else
#define _mlibRecIsOldBrokenMSVCPreprocessor() 0
#endif

// -----------------------------------------------------------------------------
// 2. Expansion windows and disablement detection
// -----------------------------------------------------------------------------

/**
 * @internal
 * Expansion-window markers used to track evaluation state via C99 macro
 * disablement:
 *
 * - `_mlibRecRootExpansionWindow`: disabled throughout an active outermost
 *   `_mlibRecEval` driver run; probed by `MLIB_RECURSIVE` and `MLIB_RECURSOR` to distinguish
 *   top-level calls from in-driver calls.
 * - `_mlibRecExpansionWindowA` and `_mlibRecExpansionWindowB`: alternating phases
 *   disabled one at a time by `_mlibRecEval` so deferred calls can wait until all
 *   `_impl` bodies from the preceding phase have finished and re-enabled.
 *
 * All three windows are plain pass-through macros. Their argument is prescanned
 * *before* the window opens, so anything that must run inside a window has to
 * survive that prescan unexpanded:
 *
 * - `_mlibRecRootLaunch` passes `MLIB_DEFERRED(_mlibRecEval)(MLIB_DEFERRED(Stem##_impl)(args))`.
 *   During the prescan each `MLIB_DEFERRED`red name is followed by `MLIB_NOTHING()`
 *   rather than `(`, so neither `_mlibRecEval` nor `Stem_impl` is invoked. During
 *   the root window's rescan, `_mlibRecEval (Stem_impl (args))` is invoked, and its
 *   own argument prescan runs `Stem_impl` with the root window already disabled.
 *   Every invocation in the argument must be deferred this way: deferring only
 *   `_mlibRecEval` would let `Stem_impl(args)` expand during the prescan, outside the
 *   root window.
 * - Expansion windows A and B rely on the prescan instead: when nested as
 *   `_mlibRecExpansionWindowA(_mlibRecExpansionWindowB(expr))`, normal argument
 *   prescan runs the inner `_mlibRecExpansionWindowB(expr)` completely (closing
 *   Window B and re-enabling every `_impl` macro that expanded inside it) before
 *   `_mlibRecExpansionWindowA` enters its own replacement-list rescan, where
 *   Window A becomes disabled.
 *
 * The basic operating principle behind the alternating expansion windows is this:
 * If we schedule the utterance and expansion of macro M until window A is disabled, then
 * we know that the expansion (and thus disablement) of M will be strictly within
 * the disablement of window A. Within window A, any potential utterance of macro M
 * will be deferred until window B becomes disabled. Because window A and window B
 * can never be simultaneously disabled and any disablement of macro M is strictly
 * bounded to the window in which it was uttered, we know that while window B is
 * opened, any expansion of M from window A has already completed and M will
 * therefore not be disabled. The same logic applies in both directions between
 * A and B.
 */
#define _mlibRecRootExpansionWindow(...) _mlibRecExpandRoot(__VA_ARGS__)
#define _mlibRecExpansionWindowA(...) _mlibRecExpandA(__VA_ARGS__)
#define _mlibRecExpansionWindowB(...) _mlibRecExpandB(__VA_ARGS__)
// Needed for broken MSVC preprocessor:
#define _mlibRecExpandRoot(...) __VA_ARGS__
#define _mlibRecExpandA(...) __VA_ARGS__
#define _mlibRecExpandB(...) __VA_ARGS__

/**
 * @internal
 * Select `IfDisabled` if expansion window `W` (`_mlibRecRootExpansionWindow`,
 * `_mlibRecExpansionWindowA`, or `_mlibRecExpansionWindowB`) is currently
 * disabled (open), or `IfEnabled` if `W` is enabled (closed).
 *
 * `W(~, ~)` must expand to `~, ~` when `W` is enabled. Because `IfDisabled` and
 * `IfEnabled` are prescanned as normal macro arguments before selection, pass
 * unapplied macro names here and place their `(args)` outside
 * `_mlibRecSelectIfDisabled(...)(args)`. Reports `W`'s state at the scan where
 * `_mlibRecSelectIfDisabled` expands (during `W`'s replacement-list rescan, not
 * during `W`'s initial argument prescan before `W` opens).
 */
// clang-format off
#define _mlibRecSelectIfDisabled(W, IfDisabled, IfEnabled) \
   /*-
    * Probe `W` by argument shifting during `_mlibRecPickThird`'s argument prescan:
    * - If `W` is enabled, `W(~, ~)` expands to `~, ~` (two arguments), shifting
    *   `IfEnabled` into the 3rd argument slot of `_xmlibRecPickThird`.
    * - If `W` is disabled, `W(~, ~)` stays a single unexpanded argument,
    *   keeping `IfDisabled` in the 3rd argument slot.
    * Forwarding through `_mlibRecPickThird` re-splits after prescan, and the
    * trailing `~` ensures `_xmlibRecPickThird(a, b, c, ...)` always receives at
    * least one variadic argument after `c` (C99 6.10.3p4).
    */ \
   _mlibRecPickThird(W(~, ~), IfEnabled, IfDisabled)
// clang-format on
/// @internal Expand arguments before positional splitting in `_xmlibRecPickThird`, then return the 3rd argument.
#define _mlibRecPickThird(...) _mlibRecExpandPickThird(_xmlibRecPickThird(__VA_ARGS__, ~))
#define _xmlibRecPickThird(a, b, c, ...) c
// Workaround broken binding of preprocessor arguments on MSVC:
#define _mlibRecExpandPickThird(...) __VA_ARGS__

// -----------------------------------------------------------------------------
// 3. Alternating two-window rescan driver
// -----------------------------------------------------------------------------

/**
 * @internal
 * Top-level alternating-window rescan driver invoked inside
 * `_mlibRecRootExpansionWindow` by `_mlibRecRootLaunch` to step pending recursive calls
 * through alternating `B` and `A` windows, up to the recursion budget described at
 * `MLIB_RECURSIVE`.
 */
// clang-format off
#define _mlibRecEvalChain(...) \
   /*-
    * Chains eight `_mlibRecEval2` stages (`8 * 8 = 64` alternating window passes:
    * `B, A, B, A, ..., B, A`). `_mlibRecRootLaunch` runs the outermost
    * `Stem_impl(__VA_ARGS__)` (depth 0) during `_mlibRecEval`'s initial argument
    * prescan, scheduling any depth-1 calls for Window A; those skip the first
    * `B` pass, fire in the first `A` pass (window #2), and leave 62 further
    * `B`/`A` transitions (supporting up to 64 sequential `_impl` evaluations in
    * total). Unwindowed outer prescans on `_mlibRecEval2` / `_mlibRecExpansionWindowB`
    * simply re-defer pending calls, and once no pending calls remain, further
    * passes scan plain tokens unchanged.
    */ \
   _mlibRecEval2(_mlibRecEval2(_mlibRecEval2(_mlibRecEval2( \
   _mlibRecEval2(_mlibRecEval2(_mlibRecEval2(_mlibRecEval2(__VA_ARGS__))))))))
#if _mlibRecIsOldBrokenMSVCPreprocessor()
// The traditional MSVC preprocessor does not pick up `(args)` that follow a
// replacement list, so a recursion step needs more than one window pass before
// `Stem_impl` is invoked (measured: between two and three, depending on the
// shape of the body). Run three copies of the pipeline so the 64-step recursion
// budget still holds.
#define _mlibRecEval(...) _mlibRecEvalChain(_mlibRecEvalChain(_mlibRecEvalChain(__VA_ARGS__)))
#else
#define _mlibRecEval(...) _mlibRecEvalChain(__VA_ARGS__)
#endif

#define _mlibRecEval2(...) \
   /*-
    * Base 8-window unit: inner-to-outer argument prescans step sequentially
    * through `B -> A -> B -> A -> B -> A -> B -> A` (8 alternating window
    * passes), with each inner window finishing its replacement-list rescan
    * before the enclosing window opens.
    */ \
   _mlibRecExpansionWindowA(_mlibRecExpansionWindowB( \
   _mlibRecExpansionWindowA(_mlibRecExpansionWindowB( \
   _mlibRecExpansionWindowA(_mlibRecExpansionWindowB( \
   _mlibRecExpansionWindowA(_mlibRecExpansionWindowB(__VA_ARGS__))))))))
// clang-format on


// -----------------------------------------------------------------------------
// 4. Deferred identifier synthesis and window scheduling
// -----------------------------------------------------------------------------

/**
 * @internal
 * Schedule the identifier `Stem_impl` to be synthesized in the next alternating
 * expansion window (the opposite window from whichever phase is currently active).
 *
 * Because the driver strictly alternates `B` and `A` via
 * `_mlibRecExpansionWindowA`/`B`, scheduling into the opposite window
 * guarantees that every `_impl` macro currently expanding in the active window
 * has finished its replacement-list rescan and re-enabled before `Stem_impl` is
 * pasted. Pasting `Stem_impl` any earlier (while an enclosing activation of
 * `Stem_impl` was still disabled) would permanently blue-paint the resulting
 * identifier token even without following parentheses (C99 6.10.3.4p2).
 */
// clang-format off
#define _mlibRecCreateDeferredImplementationName(Stem) \
   /*-
    * Pick which deferral macro to invoke based on which window is currently
    * active:
    * - `_mlibRecExpansionWindowA` disabled (expanding inside Window A): defer until
    *   Window B opens (`_mlibRecDeferImplementationUntilWindowB`).
    * - `_mlibRecExpansionWindowA` enabled (expanding inside Window B, or in
    *   `_mlibRecEval`'s initial prescan before any window opens): defer until
    *   Window A opens (`_mlibRecDeferImplementationUntilWindowA`).
    * Apply the chosen scheduler to `(Stem)` outside `_mlibRecSelectIfDisabled(...)`
    * so only the selected branch runs while leaving any call-site `(args)`
    * untouched in the following token stream.
    */ \
   _mlibRecSelectIfDisabled(_mlibRecExpansionWindowA, \
                            _mlibRecDeferImplementationUntilWindowB, \
                            _mlibRecDeferImplementationUntilWindowA)(Stem)
// clang-format on

// clang-format off
/**
 * @internal
 * Hold `Stem` in a pending call that polls on each scan until
 * `_mlibRecExpansionWindowA` (respectively `_mlibRecExpansionWindowB`) is disabled,
 * then pastes `Stem_impl` so it consumes the call site's `(args)` from the
 * following tokens.
 *
 * Two hazards require this two-macro (`_mlibRecDeferImplementationUntilWindowA` /
 * `_mlibRecDeferImplementationUntilWindow_check_A`, and likewise for `B`)
 * deferred-paste loop:
 *
 * 1. Premature rescans before the target window opens: An intermediate macro
 *    inside a body (such as `ID(foo(x))`) or an unwindowed `_mlibRecEval2` /
 *    `_mlibRecExpansionWindow*` argument prescan may rescan the pending call before
 *    the target window opens. `_mlibRecDeferImplementationUntilWindow_check_A`
 *    therefore probes `_mlibRecExpansionWindowA` via `_mlibRecSelectIfDisabled` on
 *    every scan and re-defers while `_mlibRecExpansionWindowA` is still enabled.
 * 2. Self-blue-painting when re-deferring: While
 *    `_mlibRecDeferImplementationUntilWindow_check_A(Stem)` is re-deferring,
 *    `_mlibRecDeferImplementationUntilWindow_check_A` itself is currently disabled.
 *    Uttering `MLIB_DEFERRED(_mlibRecDeferImplementationUntilWindow_check_A)(Stem)`
 *    directly inside `_mlibRecDeferImplementationUntilWindowA` would scan that
 *    identifier while disabled and paint it blue forever. Instead,
 *    `_mlibRecDeferImplementationUntilWindowA` emits
 *    `MLIB_DEFERRED(_mlibRecPasteImpl)(_mlibRecDeferImplementationUntilWindow_check_, A)(Stem)`:
 *    `_mlibRecPasteImpl` is not disabled, and
 *    `_mlibRecDeferImplementationUntilWindow_check_A`'s identifier is not pasted
 *    back together until the *next* scan--after
 *    `_mlibRecDeferImplementationUntilWindow_check_A` has finished and re-enabled.
 *
 * For example, given `#define ID(...) __VA_ARGS__` and
 * `#define _evalPredicate_impl(...) _evalPredicateCondition_##__VA_ARGS__`
 * (`_evalPredicateCondition_is42(X)` -> `(X == 42)`), tracing
 * `_mlibRecExpansionWindowB(_mlibRecExpansionWindowA(MLIB_DEFERRED(ID)(_mlibRecDeferImplementationUntilWindowB(_evalPredicate)(is42(n)))))`
 * (`pp-trace --skip-over _mlibRecSelectIfDisabled --skip-over MLIB_DEFERRED`, abridged)
 * shows a pending call surviving an early `ID(...)` rescan inside Window A and
 * firing once Window B opens:
 *
 * ```text
 * // Enter Window A's replacement-list rescan (_mlibRecExpansionWindowA is now disabled):
 * 10   Replace _mlibRecExpansionWindowA(...) -> __VA_ARGS__
 *        _mlibRecExpansionWindowB(ID(_mlibRecPasteImpl(_mlibRecDeferImplementationUntilWindow_check_, B)(_evalPredicate)(is42(n))))
 *
 * // Rescanned early by ID(...) while still in Window A (Window B is enabled):
 * 12     Replace _mlibRecPasteImpl(L, R) -> L##R
 *          Paste _mlibRecDeferImplementationUntilWindow_check_ ## B -> _mlibRecDeferImplementationUntilWindow_check_B
 * 14     Expand _mlibRecSelectIfDisabled (details skipped).
 *          _mlibRecExpansionWindowB(ID(_mlibRecDeferImplementationUntilWindowB(_evalPredicate)(is42(n))))
 * 19   Replace ID(...) -> __VA_ARGS__
 *        _mlibRecExpansionWindowB(_mlibRecPasteImpl(_mlibRecDeferImplementationUntilWindow_check_, B)(_evalPredicate)(is42(n)))
 * 25   Finish rescan of _mlibRecDeferImplementationUntilWindowB (token state or spacing changed).
 *        _mlibRecExpansionWindowB([[_mlibRecPasteImpl(_mlibRecDeferImplementationUntilWindow_check_, B)(_evalPredicate)(is42(n))]])
 *
 * // Window A closes; Window B opens (_mlibRecExpansionWindowB{blue} is disabled):
 * 27 Replace _mlibRecExpansionWindowB(...) -> __VA_ARGS__
 * 28 Replace _mlibRecPasteImpl(L, R) -> L##R
 *      Paste _mlibRecDeferImplementationUntilWindow_check_ ## B -> _mlibRecDeferImplementationUntilWindow_check_B
 * 33 Expand _mlibRecSelectIfDisabled (details skipped).
 *      _mlibRecCreateImplementationName(_evalPredicate)(is42(n))
 * 34 Replace _mlibRecCreateImplementationName(Stem) -> Stem##_impl
 *      Paste _evalPredicate ## _impl -> _evalPredicate_impl
 * 36 Replace _evalPredicateCondition_is42(X) -> (X == 42)
 *      (n == 42)
 * ```
 */
#define _mlibRecDeferImplementationUntilWindowA(Stem) \
   /*-
    * Delay pasting `_mlibRecDeferImplementationUntilWindow_check_` + `A` until the
    * next scan via `MLIB_DEFERRED(_mlibRecPasteImpl)`. Neither `Stem_impl` nor
    * `_mlibRecDeferImplementationUntilWindow_check_A` appears as a single token
    * during this rescan, so neither can be painted blue if currently disabled.
    */ \
   MLIB_DEFERRED(_mlibRecPasteImpl)(_mlibRecDeferImplementationUntilWindow_check_, A)(Stem)

#define _mlibRecDeferImplementationUntilWindow_check_A(Stem) \
   /*-
    * `_mlibRecExpansionWindowA` disabled (Window A is open): paste `Stem_impl` now
    * so it consumes `(args)` from the following tokens. Otherwise (in Window B
    * or in an unwindowed prescan): re-emit the deferred paste for the next
    * scan. Apply the chosen macro to `(Stem)` outside `_mlibRecSelectIfDisabled(...)`
    * so `_mlibRecCreateImplementationName` is never prescanned prematurely.
    */ \
   _mlibRecSelectIfDisabled(_mlibRecExpansionWindowA, \
                            _mlibRecCreateImplementationName, \
                            _mlibRecDeferImplementationUntilWindowA)(Stem)

#define _mlibRecDeferImplementationUntilWindowB(Stem) \
   MLIB_DEFERRED(_mlibRecPasteImpl)(_mlibRecDeferImplementationUntilWindow_check_, B)(Stem)
#define _mlibRecDeferImplementationUntilWindow_check_B(Stem) \
   _mlibRecSelectIfDisabled(_mlibRecExpansionWindowB, \
                            _mlibRecCreateImplementationName, \
                            _mlibRecDeferImplementationUntilWindowB)(Stem)
// clang-format on
#if _mlibRecIsOldBrokenMSVCPreprocessor()
#define _mlibRecCreateImplementationName(Stem) Stem##_impl MLIB_NOTHING()
#else
#define _mlibRecCreateImplementationName(Stem) Stem##_impl
#endif

// -----------------------------------------------------------------------------
// 5. Public API (`MLIB_RECURSIVE` and `MLIB_RECURSOR`)
// -----------------------------------------------------------------------------

/**
 * @brief Replacement list for defining an object-like macro `foo` that is
 * invoked as a recursive function-like macro `foo(args)`.
 *
 * The macro's implementation may invoke `foo` itself or any other macro defined
 * with `MLIB_RECURSIVE` (including mutually recursive ones), and nested invocations
 * are expanded within a fixed recursion budget (see below).
 *
 * Define a recursive macro `foo` with three companion definitions sharing an
 * identifier prefix `SOME_PREFIX`:
 *
 * ```c
 * #define foo MLIB_RECURSIVE(SOME_PREFIX)
 * #define SOME_PREFIX_root(...) MLIB_RECURSOR(SOME_PREFIX, __VA_ARGS__)
 * #define SOME_PREFIX_impl(...) <implementation>
 * ```
 *
 * Requirements on these definitions:
 *
 * - `SOME_PREFIX` may be any identifier prefix used identically in all three
 *   places. It must not itself be defined as a macro, and the names
 *   `SOME_PREFIX_root` and `SOME_PREFIX_impl` are reserved for the companion
 *   definitions above.
 * - `SOME_PREFIX_root` must be defined with `(...)` and expand to
 *   `MLIB_RECURSOR(SOME_PREFIX, __VA_ARGS__)` exactly as written above.
 * - `SOME_PREFIX_impl` is an ordinary function-like macro with any parameter
 *   list (variadic `(...)`, zero-argument `()`, or fixed parameters) and
 *   replacement list `<implementation>`. Note that call-site arguments are
 *   macro-expanded before `SOME_PREFIX_impl` is invoked, so `#` and `##`
 *   applied to parameters inside `SOME_PREFIX_impl` operate on already-expanded
 *   arguments rather than raw call-site tokens.
 *
 * Recursion budget:
 *
 * A top-level use of a recursive macro expands in a fixed number of steps.
 * Each `_impl` expansion takes one step, and calls that a body makes run in a
 * later step than the body itself. Calls that are pending at the same time,
 * such as several recursive calls made by one body, share their step. The
 * budget therefore limits the longest chain of `_impl` expansions in which each
 * is called from the body of the one before it, counting the outermost call,
 * rather than the total number of calls. That chain may be at most 64 steps.
 * Recursive uses inside the body of another recursive macro do not start a new
 * budget: they extend the chain of the outermost use.
 *
 * Exceeding the budget leaves unexpanded internal tokens (such as
 * `_mlibRecDeferImplementationUntilWindow_check_B`) in the output, which
 * usually causes compile errors at the use site. The exact number of steps is
 * an implementation detail; uses should stay well below it.
 *
 * Callbacks and limitations:
 *
 * - `foo` is defined as an object-like macro, so a bare `foo` expands even when
 *   not followed by `(` (it is meaningful only when eventually followed by
 *   `(args)`, either directly or after being passed as a callback).
 * - `foo` may be passed by bare name as a callback to another macro--both at
 *   top level and inside recursive bodies (including passing `foo` to another
 *   recursive macro such as `MAP(foo, ...)` inside `foo`'s own body)--except
 *   that `foo` cannot be passed by bare name as an argument to an invocation of
 *   `foo` itself (for example `foo(foo, x)`).
 * - While an enclosing recursive macro body is still expanding, a nested
 *   `foo(...)` call in that body is still an unexpanded pending call rather
 *   than its final replacement tokens, so the enclosing body cannot stringize
 *   (`#`), token-paste (`##`), or pattern-match on the nested call's result
 *   directly.
 * - Relies on GCC and Clang re-enabling a finished macro before expanding a
 *   function-like call whose name ends that macro's expansion and whose `(`
 *   comes from the following tokens--a point ISO C leaves unclear (C99 6.10.3.4;
 *   C11 6.10.3.4p4 example; DR 017).
 */
// clang-format off
#define MLIB_RECURSIVE(Stem) \
   /*-
    * Probe `_mlibRecRootExpansionWindow` via `_mlibRecSelectIfDisabled` to check
    * whether a `_mlibRecEval` driver is already running:
    * - Disabled (inside an active driver): return
    *   `_mlibRecCreateDeferredImplementationName`, which consumes `(Stem)` and
    *   emits a window-scheduled thunk while leaving any following `(args)`
    *   untouched for the next window pass (or standing alone as a callback
    *   thunk when `foo` is passed bare).
    * - Enabled (outside any driver): return `_mlibRecCreateRootName`, which
    *   consumes `(Stem)` and pastes `Stem##_root` at the end of `MLIB_RECURSIVE`'s
    *   expansion; `MLIB_RECURSIVE` and `foo` then finish and re-enable before
    *   `Stem_root` consumes `(args)` from the following tokens.
    * Apply the chosen helper to `(Stem)` outside `_mlibRecSelectIfDisabled(...)`
    * so only the selected branch runs. Because `Stem` is a normal (non-`#`/`##`)
    * parameter of `MLIB_RECURSIVE`, `Stem` is prescanned on entry--which is why the
    * caller's prefix must not itself be a macro.
    */ \
   _mlibRecSelectIfDisabled(_mlibRecRootExpansionWindow, \
                            _mlibRecCreateDeferredImplementationName, \
                            _mlibRecCreateRootName)(Stem)
// clang-format on
#if _mlibRecIsOldBrokenMSVCPreprocessor()
#define _mlibRecCreateRootName(Stem) Stem##_root MLIB_NOTHING()
#else
#define _mlibRecCreateRootName(Stem) Stem##_root
#endif

/**
 * @brief Entry-point helper used to define the companion `SOME_PREFIX_root`
 * macro for a `MLIB_RECURSIVE` macro:
 *
 * ```c
 * #define SOME_PREFIX_root(...) MLIB_RECURSOR(SOME_PREFIX, __VA_ARGS__)
 * ```
 *
 * Forwards the identifier prefix `SOME_PREFIX` and call-site arguments into the
 * recursive evaluation engine to invoke `SOME_PREFIX_impl`. Each recursive
 * macro needs this per-macro function-like wrapper because `foo` itself is
 * object-like (`MLIB_RECURSIVE(SOME_PREFIX)` consumes `(SOME_PREFIX)` before the
 * call site's `(args)` are read, so `SOME_PREFIX_root` carries `SOME_PREFIX`
 * forward while capturing `(args)`). @see MLIB_RECURSIVE for the full declaration
 * pattern and requirements.
 */
// clang-format off
#define MLIB_RECURSOR \
   /*-
    * `MLIB_RECURSOR` is object-like so `_mlibRecSelectIfDisabled(...)` returns
    * `_mlibRecRootDefer` or `_mlibRecRootLaunch` to consume `(Stem, __VA_ARGS__)` after
    * `MLIB_RECURSOR` and `_mlibRecSelectIfDisabled` have finished and re-enabled. That
    * re-enabling is essential when a top-level callback such as `MAP(foo, ...)`
    * invokes `Stem_root(x)` inside the driver started by `_mlibRecRootLaunch`:
    * `Stem_root(x)` expands `MLIB_RECURSOR` a second time inside the active driver,
    * which would be painted blue if `MLIB_RECURSOR` were function-like and still
    * disabled.
    *
    * Re-check `_mlibRecRootExpansionWindow` when `(Stem, __VA_ARGS__)` arrive
    * rather than assuming every `Stem_root` call is outermost:
    * - Disabled (`_mlibRecRootDefer`): `foo` was passed by bare name to a top-level
    *   call such as `MAP(foo, ...)`. During `_MAP_root`'s argument prescan,
    *   `_mlibRecRootExpansionWindow` had not opened yet, so `foo` resolved to
    *   `Stem_root`; `MAP` is now invoking `Stem_root(x)` inside `MAP`'s running
    *   driver, so schedule `Stem_impl(x)` into the next window of that existing
    *   driver.
    * - Enabled (`_mlibRecRootLaunch`): normal outermost call `foo(args)`--open
    *   `_mlibRecRootExpansionWindow` and launch `_mlibRecEval`.
    */ \
   _mlibRecSelectIfDisabled(_mlibRecRootExpansionWindow, _mlibRecRootDefer, _mlibRecRootLaunch)

#define _mlibRecRootLaunch(Stem, ...) \
   /*-
    * Defer both `_mlibRecEval` and `Stem_impl` so neither is invoked during
    * `_mlibRecRootExpansionWindow`'s argument prescan; `_mlibRecRootExpansionWindow` is
    * thus already disabled before `Stem_impl` or `_mlibRecEval` runs, and remains
    * disabled for the entire driver run. (`__VA_ARGS__` is prescanned again,
    * which is harmless: it was already fully expanded as `Stem_root`'s
    * arguments.) Because no `_impl` macro is active yet on an outermost call,
    * `Stem_impl(__VA_ARGS__)` can be invoked directly here: it expands at depth
    * 0 during `_mlibRecEval`'s initial argument prescan (before Window A or B
    * opens), and any nested recursive calls it emits schedule themselves into
    * the first Window A pass.
    */ \
   _mlibRecRootExpansionWindow(MLIB_DEFERRED(_mlibRecEval)(MLIB_DEFERRED(Stem##_impl)(__VA_ARGS__)))

#define _mlibRecRootDefer(Stem, ...) \
   /*-
    * Reached when a top-level-resolved callback `Stem_root` is invoked inside
    * an already-running driver (`_mlibRecRootExpansionWindow` disabled). Because an
    * enclosing activation of `Stem_impl` may currently be disabled in the
    * active window, schedule `Stem` for the opposite window rather than pasting
    * `Stem##_impl` directly; `(__VA_ARGS__)` have already been prescanned as
    * arguments to `Stem_root` and `_mlibRecRootDefer` and sit parenthesized after
    * the thunk until that target window pastes `Stem_impl` to consume them.
    */ \
   _mlibRecCreateDeferredImplementationName(Stem)(__VA_ARGS__)
// clang-format on

#endif // MLIB_PP_RECURSE_H_INCLUDED
