#include <common-prelude.h>

#include <mlib/platform/os.h>

#ifndef MONGO_C_DRIVER_COMMON_BSON_DSL_PRIVATE_H
#define MONGO_C_DRIVER_COMMON_BSON_DSL_PRIVATE_H

/**
 * @file common-bson-dsl-private.h
 * @brief Define a C-preprocessor DSL for working with BSON objects
 *
 * This file defines an embedded DSL for working with BSON objects consisely and
 * correctly.
 *
 * For more information about using this DSL, refer to `bson-dsl.md`.
 */

#include <bson/bson.h>

#include <mlib/cmp.h>
#include <mlib/platform/attributes.h>
#include <mlib/pp/map.h>
#include <mlib/pp/recurse.h>

enum {
   /// Toggle this value to enable/disable debug output for all bsonDSL
   /// operations (printed to stderr). You can also set a constant
   /// BSON_DSL_DEBUG within the scope of a DSL command to selectively debug
   /// only the commands within that scope.
   BSON_DSL_DEBUG = 0
};

#define _bson_comdat                    \
   MLIB_IF_WIN32(__declspec(selectany)) \
   MLIB_IF_UNIX_LIKE(__attribute__((weak)))

#ifdef __GNUC__
// GCC has a bug handling pragma statements that disable warnings within complex
// nested macro expansions. On any GNU-like compiler, just disable -Wshadow
// outright.
mlib_gnu_warning_disable("-Wshadow");
#endif

// =============================================================================
// 1. Public API
// =============================================================================

// --- 1.1 Building documents ------------------------------------------------

/**
 * @brief Build a new BSON document and assign the value into the given
 * pointer.
 *
 * @param Dst A `bson_t` l-value expression that will be initialized and filled.
 * @param ... Build operations to be applied
 */
#define bsonBuild MLIB_RECURSIVE(_xbsonBuild)
#define _xbsonBuild_root(...) MLIB_RECURSOR(_xbsonBuild, __VA_ARGS__)
#define _xbsonBuild_impl(BSON, ...)                                 \
   _bsonDSL_begin("Build a new document for '%s'", MLIB_STR(BSON)); \
   bson_t *_bbDest = &(BSON);                                       \
   bson_init(_bbDest);                                              \
   bsonBuildAppend(*_bbDest, __VA_ARGS__);                          \
   _bsonDSL_end

/**
 * @brief Declare a variable and build it with the BSON DSL @see bsonBuild
 *
 * @param Var A raw identifier for the newly declared `bson_t`
 * @param ... Build operations to be applied
 */
#define bsonBuildDecl(Variable, ...)   \
   bson_t Variable = BSON_INITIALIZER; \
   bsonBuild(Variable, __VA_ARGS__)

/**
 * @brief Build a BSON document by appending to an existing bson_t document
 *
 * @param Doc An l-value of type `bson_t` to be appended-to
 * @param ... The Document elements to append to the document
 */
#define bsonBuildAppend MLIB_RECURSIVE(_xbsonBuildAppend)
#define _xbsonBuildAppend_root(...) MLIB_RECURSOR(_xbsonBuildAppend, __VA_ARGS__)
#define _xbsonBuildAppend_impl(BSON, ...)                        \
   _bsonDSL_begin("Appending to document '%s'", MLIB_STR(BSON)); \
   _bsonDSL_disableWarnings();                                   \
   /* Save the dsl context */                                    \
   struct _bsonBuildContext_t _bbCtx = {                         \
      .doc = &(BSON),                                            \
      .parent = _bsonBuildContextThreadLocalPtr,                 \
   };                                                            \
   /* Reset the context */                                       \
   _bsonBuildContextThreadLocalPtr = &_bbCtx;                    \
   bsonBuildError = NULL;                                        \
   _bsonBuildAppendWithCurrentContext(__VA_ARGS__);              \
   /* Restore the dsl context */                                 \
   _bsonBuildContextThreadLocalPtr = _bbCtx.parent;              \
   _bsonDSL_restoreWarnings();                                   \
   _bsonDSL_end

/**
 * @brief Build a BSON document with monotonically increasing array element integer keys
 *
 * @param Doc An l-value of type `bson_t` to be appended-to
 * @param ... Array operations to be applied
 */
#define bsonBuildArray MLIB_RECURSIVE(_xbsonBuildArray)
#define _xbsonBuildArray_root(...) MLIB_RECURSOR(_xbsonBuildArray, __VA_ARGS__)
#define _xbsonBuildArray_impl(BSON, ...)                                                         \
   _bsonDSL_begin("bsonBuildArray(%s, %s)", MLIB_STR(BSON), _bsonDSL_strElide(30, __VA_ARGS__)); \
   do {                                                                                          \
      _bsonDSL_disableWarnings();                                                                \
      struct _bsonBuildContext_t _bbCtx = {                                                      \
         .doc = &(BSON),                                                                         \
         .parent = _bsonBuildContextThreadLocalPtr,                                              \
         .index = 0,                                                                             \
      };                                                                                         \
      _bsonBuildContextThreadLocalPtr = &_bbCtx;                                                 \
      _bsonBuildArrayWithCurrentContext(__VA_ARGS__);                                            \
      _bsonBuildContextThreadLocalPtr = _bbCtx.parent;                                           \
      _bsonDSL_restoreWarnings();                                                                \
   } while (0);                                                                                  \
   _bsonDSL_end

// --- 1.2 Parsing and visiting documents ------------------------------------

/**
 * @brief Parse the given BSON document.
 *
 * @param doc A bson_t object to walk. (Not a pointer)
 * @param ... Parse operations to run on the document
 */
#define bsonParse MLIB_RECURSIVE(_xbsonParse)
#define _xbsonParse_root(...) MLIB_RECURSOR(_xbsonParse, __VA_ARGS__)
#define _xbsonParse_impl(Document, ...)                 \
   _bsonDSL_begin("bsonParse(%s)", MLIB_STR(Document)); \
   _bsonDSL_disableWarnings();                          \
   bsonParseError = NULL;                               \
   bool _bvHalt = false;                                \
   const bool _bvContinue = false;                      \
   const bool _bvBreak = false;                         \
   (void)_bvHalt;                                       \
   (void)_bvContinue;                                   \
   (void)_bvBreak;                                      \
   bsonNestedParse((Document), __VA_ARGS__);            \
   _bsonDSL_restoreWarnings();                          \
   _bsonDSL_end

/**
 * @brief Visit each element of a BSON document
 *
 * @param doc a `bson_t` l-value to be visited.
 * @param ... Visit operations that will be applied to each element of the document.
 */
#define bsonVisitEach MLIB_RECURSIVE(_xbsonVisitEach)
#define _xbsonVisitEach_root(...) MLIB_RECURSOR(_xbsonVisitEach, __VA_ARGS__)
#define _xbsonVisitEach_impl(Document, ...)                 \
   _bsonDSL_begin("bsonVisitEach(%s)", MLIB_STR(Document)); \
   _bsonDSL_disableWarnings();                              \
   bool _bvHalt = false;                                    \
   (void)_bvHalt;                                           \
   bsonNestedVisitEach((Document), __VA_ARGS__);            \
   _bsonDSL_restoreWarnings();                              \
   _bsonDSL_end

// --- 1.3 Predicates and element values -------------------------------------

/**
 * @brief Evaluate a DSL predicate against the currently-visited element
 *
 * @param Cond A DSL condition expression that will be applied to the
 * current `bsonVisitIter` element
 */
#define bsonPredicate MLIB_RECURSIVE(_xbsonPredicate)
#define _xbsonPredicate_root(...) MLIB_RECURSOR(_xbsonPredicate, __VA_ARGS__)
#define _xbsonPredicate_impl(P) ext_bsonPredicateCondition_##P

/**
 * @brief Attempt to convert the `bsonVisitIter` element to the given type
 *
 */
#define bsonAs(Type) MLIB_PASTE(_bsonVisitIterAs_, Type)()

// --- 1.4 State available to DSL code ---------------------------------------

/**
 * @brief A l-value of type `bson_iter_t` that refers to the currently-visited
 * element by a `bsonParse` or `bsonVisit` operation.
 */
#define bsonVisitIter (bsonVisitContext.iter)
#define bsonBuildContext (*_bsonBuildContextThreadLocalPtr)
#define bsonVisitContext (*_bsonVisitContextThreadLocalPtr)

/**
 * @brief The most recent error from a bsonBuild() DSL command.
 *
 * If NULL, no error occurred. Users can assign a value to this string to
 * indicate failure.
 */
mlib_thread_local _bson_comdat const char *bsonBuildError = NULL;

/**
 * @brief The most recent error from a buildVisit() or bsonParse() DSL command.
 *
 * If NULL, no error occurred. Users can assign a value to this string to
 * indicate an error.
 *
 * If this string becomes non-NULL, the current bsonVisit()/bsonParse() will
 * halt and return.
 *
 * Upon entering a new bsonVisit()/bsonParse(), this will be reset to NULL.
 */
mlib_thread_local _bson_comdat const char *bsonParseError = NULL;

// =============================================================================
// 2. Operations
// =============================================================================

// --- 2.1 Document items: bsonBuild(), doc() --------------------------------

/// Key-value pair with a C-string
#define ext_bsonDocOperation_kv(String, Element) ext_bsonDocOperation_kvl((String), strlen((String)), Element)

/// key-value pair with explicit key length
#define ext_bsonDocOperation_kvl(String, Len, Element)                       \
   _bsonDSL_begin("\"%s\" => [%s]", String, _bsonDSL_strElide(30, Element)); \
   const char *_bbString = (String);                                         \
   const uint64_t length = (Len);                                            \
   if (mlib_in_range(int, length)) {                                         \
      _bbCtx.key = _bbString;                                                \
      _bbCtx.key_len = (int)length;                                          \
      _bsonValueOperation(Element);                                          \
   } else {                                                                  \
      bsonBuildError = "Out-of-range key string length value";               \
   }                                                                         \
   _bsonDSL_end

/// Execute arbitrary code
#define ext_bsonDocOperation_do(...)                                  \
   _bsonDSL_begin("do(%s)", _bsonDSL_strElide(30, __VA_ARGS__));      \
   do {                                                               \
      __VA_ARGS__;                                                    \
   } while (0);                                                       \
   if (bsonBuildError) {                                              \
      _bsonDSLDebug("do() set bsonBuildError: [%s]", bsonBuildError); \
   }                                                                  \
   _bsonDSL_end

/// Insert the given BSON document into the parent document in-place
#define ext_bsonDocOperation_insert(OtherBSON, Pred)                                               \
   _bsonDSL_begin("Insert other document: [%s]", MLIB_STR(OtherBSON));                             \
   bsonVisitEach(OtherBSON, if (Pred, then(do(ext_bsonDocOperation_iterElement(bsonVisitIter))))); \
   _bsonDSL_end

#define ext_bsonDocOperation_insertFromIter(Iter, Pred)                           \
   _bsonDSL_begin("Insert document from iterator: [%s]", MLIB_STR(Iter));         \
   bson_t _bbDocFromIter = _bson_dsl_iter_as_doc(&(Iter));                        \
   if (_bbDocFromIter.len == 0) {                                                 \
      _bsonDSLDebug("NOTE: Skipping insert of non-document value from iterator"); \
   } else {                                                                       \
      ext_bsonDocOperation_insert(_bbDocFromIter, Pred);                          \
   }                                                                              \
   _bsonDSL_end

#define ext_bsonDocOperation_iterElement(Iter)                                                         \
   _bsonDSL_begin("Insert element from bson_iter_t [%s]", MLIB_STR(Iter));                             \
   bson_iter_t _bbIter = (Iter);                                                                       \
   ext_bsonDocOperation_kvl(bson_iter_key(&_bbIter), bson_iter_key_len(&_bbIter), iterValue(_bbIter)); \
   _bsonDSL_end

// clang-format off
#define ext_bsonDocOperation_if(Condition, ...) \
   _bsonDSL_begin("Conditional append on [%s]", MLIB_STR(Condition)); \
   /* Pick a sub-macro depending on if there are one or two args */ \
   MLIB_IF_ELSE(_mlibHasComma(__VA_ARGS__)) \
         (_bsonDocOperationIfThenElse) \
         (_bsonDocOperationIfThen) \
      (Condition, __VA_ARGS__); \
   _bsonDSL_end

// clang-format on

// --- 2.2 Array elements: bsonBuildArray(), array() -------------------------

/// Insert the given BSON document into the parent array. Keys of the given
/// document are discarded and it is treated as an array of values.
#define ext_bsonArrayOperation_insert(OtherArr, Pred)                                             \
   _bsonDSL_begin("Insert other array: [%s]", MLIB_STR(OtherArr));                                \
   bsonVisitEach(OtherArr, if (Pred, then(do(ext_bsonArrayOperation_iterValue(bsonVisitIter))))); \
   _bsonDSL_end

// clang-format off
#define ext_bsonArrayOperation_if(Condition, ...) \
   _bsonDSL_begin("Conditional value on [%s]", MLIB_STR(Condition)); \
   /* Pick a sub-macro depending on if there are one or two args */ \
   MLIB_IF_ELSE(_mlibHasComma(__VA_ARGS__)) \
         (_bsonArrayOperationIfThenElse) \
         (_bsonArrayOperationIfThen) \
      (Condition, __VA_ARGS__); \
   _bsonDSL_end
// clang-format on

// --- 2.3 Values, each with its array-element form --------------------------

#define ext_bsonArrayOperation_doc(...) _bsonArrayAppendValue(doc(__VA_ARGS__))
#define ext_bsonValueOperation_doc(...)                                                   \
   _bsonDSL_begin("doc(%s)", _bsonDSL_strElide(30, __VA_ARGS__));                         \
   /* Write to this variable as the child: */                                             \
   bson_t _bbChildDoc = BSON_INITIALIZER;                                                 \
   if (!bson_append_document_begin(_bsonBuildAppendArgs, &_bbChildDoc)) {                 \
      bsonBuildError = "Error while initializing child document: " MLIB_STR(__VA_ARGS__); \
   } else {                                                                               \
      bsonBuildAppend(_bbChildDoc, __VA_ARGS__);                                          \
      if (!bsonBuildError) {                                                              \
         if (!bson_append_document_end(bsonBuildContext.doc, &_bbChildDoc)) {             \
            bsonBuildError = "Error while finalizing document: " MLIB_STR(__VA_ARGS__);   \
         }                                                                                \
      }                                                                                   \
   }                                                                                      \
   _bsonDSL_end

#define ext_bsonArrayOperation_array(...) _bsonArrayAppendValue(array(__VA_ARGS__))
#define ext_bsonValueOperation_array(...)                                                  \
   _bsonDSL_begin("array(%s)", _bsonDSL_strElide(30, __VA_ARGS__));                        \
   /* Write to this variable as the child array: */                                        \
   bson_t _bbArray = BSON_INITIALIZER;                                                     \
   if (!bson_append_array_unsafe_begin(_bsonBuildAppendArgs, &_bbArray)) {                 \
      bsonBuildError = "Error while initializing child array: " MLIB_STR(__VA_ARGS__);     \
   } else {                                                                                \
      bsonBuildArray(_bbArray, __VA_ARGS__);                                               \
      if (!bsonBuildError) {                                                               \
         if (!bson_append_array_end(bsonBuildContext.doc, &_bbArray)) {                    \
            bsonBuildError = "Error while finalizing child array: " MLIB_STR(__VA_ARGS__); \
         }                                                                                 \
      } else {                                                                             \
         _bsonDSLDebug("Got bsonBuildError: [%s]", bsonBuildError);                        \
      }                                                                                    \
   }                                                                                       \
   _bsonDSL_end

/// Append a UTF-8 string with an explicit length
#define ext_bsonArrayOperation_utf8_w_len(X) _bsonArrayAppendValue(utf8_w_len(X))
#define ext_bsonValueOperation_utf8_w_len(String, Len)                         \
   if (!bson_append_utf8(_bsonBuildAppendArgs, (String), (int)(Len))) {        \
      bsonBuildError = "Error while appending utf8 string: " MLIB_STR(String); \
   } else                                                                      \
      ((void)0)

/// Append a "cstr" as UTF-8
#define ext_bsonValueOperation_cstr(String) ext_bsonValueOperation_utf8_w_len((String), strlen(String))
#define ext_bsonArrayOperation_cstr(X) _bsonArrayAppendValue(cstr(X))

/// Append an int32
#define ext_bsonValueOperation_int32(Integer)                                \
   if (!bson_append_int32(_bsonBuildAppendArgs, (Integer))) {                \
      bsonBuildError = "Error while appending int32(" MLIB_STR(Integer) ")"; \
   } else                                                                    \
      ((void)0)
#define ext_bsonArrayOperation_int32(X) _bsonArrayAppendValue(int32(X))

/// Append an int64
#define ext_bsonValueOperation_int64(Integer)                                \
   if (!bson_append_int64(_bsonBuildAppendArgs, (Integer))) {                \
      bsonBuildError = "Error while appending int64(" MLIB_STR(Integer) ")"; \
   } else                                                                    \
      ((void)0)
#define ext_bsonArrayOperation_int64(X) _bsonArrayAppendValue(int64(X))

/// Append the value referenced by a given iterator
#define ext_bsonValueOperation_iterValue(Iter)                                \
   if (!bson_append_iter(_bsonBuildAppendArgs, &(Iter))) {                    \
      bsonBuildError = "Error while appending iterValue(" MLIB_STR(Iter) ")"; \
   } else                                                                     \
      ((void)0)
#define ext_bsonArrayOperation_iterValue(X) _bsonArrayAppendValue(iterValue(X))

/// Append the BSON document referenced by the given pointer
#define ext_bsonValueOperation_bson(Doc)                                             \
   if (!bson_append_document(_bsonBuildAppendArgs, &(Doc))) {                        \
      bsonBuildError = "Error while appending subdocument: bson(" MLIB_STR(Doc) ")"; \
   } else                                                                            \
      ((void)0)
#define ext_bsonArrayOperation_bson(X) _bsonArrayAppendValue(bson(X))

/// Append the BSON document referenced by the given pointer as an array
#define ext_bsonValueOperation_bsonArray(Arr)                      \
   if (!bson_append_array(_bsonBuildAppendArgs, &(Arr))) {         \
      bsonBuildError = "Error while appending subdocument array: " \
                       "bsonArray(" MLIB_STR(Arr) ")";             \
   } else                                                          \
      ((void)0)
#define ext_bsonArrayOperation_bsonArray(X) _bsonArrayAppendValue(bsonArray(X))

#define ext_bsonValueOperation_bool(b)                                \
   if (!bson_append_bool(_bsonBuildAppendArgs, (b))) {                \
      bsonBuildError = "Error while appending bool(" MLIB_STR(b) ")"; \
   } else                                                             \
      ((void)0)
#define ext_bsonArrayOperation_boolean(X) _bsonArrayAppendValue(boolean(X))
#define ext_bsonValueOperation_boolean(b) ext_bsonValueOperation_bool(b)

#define ext_bsonValueOperation_oid(o)                                \
   if (!bson_append_oid(_bsonBuildAppendArgs, (o))) {                \
      bsonBuildError = "Error while appending oid(" MLIB_STR(o) ")"; \
   } else                                                            \
      ((void)0)
#define ext_bsonArrayOperation_oid(X) _bsonArrayAppendValue(oid(X))

#define ext_bsonValueOperation_null                    \
   if (!bson_append_null(_bsonBuildAppendArgs)) {      \
      bsonBuildError = "Error while appending a null"; \
   } else                                              \
      ((void)0)
#define ext_bsonArrayOperation_null _bsonArrayAppendValue(null)

#define ext_bsonArrayOperation_value(X) _bsonArrayAppendValue(value(X))

#define ext_bsonValueOperation_value(Value)                                \
   _bsonDSL_begin("value(%s)", MLIB_STR(Value));                           \
   if (!bson_append_value(_bsonBuildAppendArgs, &(Value))) {               \
      bsonBuildError = "Error while appending value(" MLIB_STR(Value) ")"; \
   }                                                                       \
   _bsonDSL_end

#define ext_bsonValueOperation_binary(SubType, Data, Len)                     \
   if (!bson_append_binary(_bsonBuildAppendArgs, (SubType), (Data), (Len))) { \
      bsonBuildError = "Error while appending binary(" MLIB_STR(Data) ")";    \
   } else                                                                     \
      ((void)0)

#define ext_bsonValueOperation_if(Condition, Then, Else)          \
   if ((Condition)) {                                             \
      _bsonDSLDebug("Taking TRUE branch: [%s]", MLIB_STR(Then));  \
      _bsonValueOperationIf_##Then;                               \
   } else {                                                       \
      _bsonDSLDebug("Taking FALSE branch: [%s]", MLIB_STR(Else)); \
      _bsonValueOperationIf_##Else;                               \
   }

// --- 2.4 Visit operations: bsonVisitEach(), visitEach() --------------------

// clang-format off
#define ext_bsonVisitOperation_if(Predicate, ...) \
   _bsonDSL_begin("if(%s)", MLIB_STR(Predicate)); \
   MLIB_IF_ELSE(_mlibHasComma(__VA_ARGS__)) \
         (_bsonVisit_ifThenElse) \
         (_bsonVisit_ifThen) \
      (Predicate, __VA_ARGS__); \
   _bsonDSL_end
// clang-format on

#define ext_bsonVisitOperation_case(...)           \
   _bsonDSL_begin("case:%s", "");                  \
   bool _bvCaseMatched = false;                    \
   (void)_bvCaseMatched;                           \
   MLIB_MAP_MACRO(_bsonVisitCase, ~, __VA_ARGS__); \
   _bsonDSL_end

#define ext_bsonVisitOperation_halt _bvHalt = true

#define ext_bsonVisitOperation_continue _bvContinue = true
#define ext_bsonVisitOperation_break _bvBreak = _bvContinue = true
#define ext_bsonVisitOperation_require(Predicate)                          \
   _bsonDSL_begin("require(%s)", MLIB_STR(Predicate));                     \
   if (!bsonPredicate(Predicate)) {                                        \
      bsonParseError = "Element requirement failed: " MLIB_STR(Predicate); \
   }                                                                       \
   _bsonDSL_end

#define ext_bsonVisitOperation_nop _bsonDSLDebug("[nop]")
#define ext_bsonVisitOperation_parse(...)                                   \
   do {                                                                     \
      const uint8_t *data;                                                  \
      uint32_t len;                                                         \
      bson_type_t typ = bson_iter_type(&bsonVisitIter);                     \
      if (typ == BSON_TYPE_ARRAY)                                           \
         bson_iter_array(&bsonVisitIter, &len, &data);                      \
      else if (typ == BSON_TYPE_DOCUMENT)                                   \
         bson_iter_document(&bsonVisitIter, &len, &data);                   \
      else {                                                                \
         _bsonDSLDebug("Ignoring parse() for non-document/array value");    \
         break;                                                             \
      }                                                                     \
      bson_t inner;                                                         \
      if (!bson_init_static(&inner, data, len)) {                           \
         bsonParseError = "Invalid BSON data: malformed document or array"; \
         break;                                                             \
      }                                                                     \
      bsonNestedParse(inner, __VA_ARGS__);                                  \
   } while (0);

#define ext_bsonVisitOperation_visitEach(...)                                 \
   _bsonDSL_begin("visitEach:%s", "");                                        \
   do {                                                                       \
      const uint8_t *data;                                                    \
      uint32_t len;                                                           \
      bson_type_t typ = bson_iter_type_unsafe(&bsonVisitIter);                \
      if (typ == BSON_TYPE_ARRAY)                                             \
         bson_iter_array(&bsonVisitIter, &len, &data);                        \
      else if (typ == BSON_TYPE_DOCUMENT)                                     \
         bson_iter_document(&bsonVisitIter, &len, &data);                     \
      else {                                                                  \
         _bsonDSLDebug("(Skipping visitEach() of non-array/document value)"); \
         break;                                                               \
      }                                                                       \
      bson_t inner;                                                           \
      if (!bson_init_static(&inner, data, len)) {                             \
         bsonParseError = "Invalid BSON data: malformed document or array";   \
         break;                                                               \
      }                                                                       \
      bsonNestedVisitEach(inner, __VA_ARGS__);                                \
   } while (0);                                                               \
   _bsonDSL_end

#define ext_bsonVisitOperation_storeBool(Dest)      \
   _bsonDSL_begin("storeBool(%s)", MLIB_STR(Dest)); \
   (Dest) = bson_iter_as_bool(&bsonVisitIter);      \
   _bsonDSL_end

#define ext_bsonVisitOperation_storeStrRef(Dest)      \
   _bsonDSL_begin("storeStrRef(%s)", MLIB_STR(Dest)); \
   (Dest) = bson_iter_utf8(&bsonVisitIter, NULL);     \
   _bsonDSL_end

#define ext_bsonVisitOperation_storeStrDup(Dest)      \
   _bsonDSL_begin("storeStrDup(%s)", MLIB_STR(Dest)); \
   (Dest) = bson_iter_dup_utf8(&bsonVisitIter, NULL); \
   _bsonDSL_end

#define ext_bsonVisitOperation_storeDocDup(Dest)      \
   _bsonDSL_begin("storeDocDup(%s)", MLIB_STR(Dest)); \
   bson_t _bvDoc = BSON_INITIALIZER;                  \
   _bson_dsl_iter_as_doc(&_bvDoc, &bsonVisitIter);    \
   if (_bvDoc.len) {                                  \
      bson_copy_to(&_bvDoc, &(Dest));                 \
   }                                                  \
   _bsonDSL_end

#define ext_bsonVisitOperation_storeDocRef(Dest)      \
   _bsonDSL_begin("storeDocRef(%s)", MLIB_STR(Dest)); \
   _bson_dsl_iter_as_doc(&(Dest), &bsonVisitIter);    \
   _bsonDSL_end

#define ext_bsonVisitOperation_storeDocDupPtr(Dest)      \
   _bsonDSL_begin("storeDocDupPtr(%s)", MLIB_STR(Dest)); \
   bson_t _bvDoc = BSON_INITIALIZER;                     \
   _bson_dsl_iter_as_doc(&_bvDoc, &bsonVisitIter);       \
   if (_bvDoc.len) {                                     \
      (Dest) = bson_copy(&_bvDoc);                       \
   }                                                     \
   _bsonDSL_end

#define ext_bsonVisitOperation_storeInt32(Dest)      \
   _bsonDSL_begin("storeInt32(%s)", MLIB_STR(Dest)); \
   (Dest) = bson_iter_int32(&bsonVisitIter);         \
   _bsonDSL_end

#define ext_bsonVisitOperation_do(...)                           \
   _bsonDSL_begin("do: %s", _bsonDSL_strElide(30, __VA_ARGS__)); \
   do {                                                          \
      __VA_ARGS__;                                               \
   } while (0);                                                  \
   _bsonDSL_end

#define ext_bsonVisitOperation_appendTo(BSON)                                                                \
   _bsonDSL_begin("appendTo(%s)", MLIB_STR(BSON));                                                           \
   if (!bson_append_iter(                                                                                    \
          &(BSON), bson_iter_key(&bsonVisitIter), (int)bson_iter_key_len(&bsonVisitIter), &bsonVisitIter)) { \
      bsonParseError = "Error in appendTo(" MLIB_STR(BSON) ")";                                              \
   }                                                                                                         \
   _bsonDSL_end

#define ext_bsonVisitOperation_append(Doc, ...)                                              \
   _bsonDSL_begin("append to [%s] : %s", MLIB_STR(Doc), _bsonDSL_strElide(30, __VA_ARGS__)); \
   bsonBuildAppend(Doc, __VA_ARGS__);                                                        \
   if (bsonBuildError) {                                                                     \
      bsonParseError = bsonBuildError;                                                       \
   }                                                                                         \
   _bsonDSL_end

#define ext_bsonVisitOperation_error(S) bsonParseError = (S)
#define ext_bsonVisitOperation_errorf(S, ...) (bsonParseError = _bson_dsl_errorf(&(S), __VA_ARGS__))
#define ext_bsonVisitOperation_dupPath(S)      \
   _bsonDSL_begin("dupPath(%s)", MLIB_STR(S)); \
   _bson_dsl_dupPath(&(S));                    \
   _bsonDSL_end

// --- 2.5 Parse operations: bsonParse(), parse() ----------------------------

#define ext_bsonParseOperation_find(Predicate, ...)     \
   _bsonDSL_begin("find(%s)", MLIB_STR(Predicate));     \
   _bpFoundElement = false;                             \
   _bsonParseOperationFindImpl(Predicate, __VA_ARGS__); \
   if (!_bpFoundElement && !bsonParseError) {           \
      _bsonDSLDebug("[not found]");                     \
   }                                                    \
   _bsonDSL_end

#define ext_bsonParseOperation_require(Predicate, ...)                            \
   _bsonDSL_begin("require(%s)", MLIB_STR(Predicate));                            \
   _bpFoundElement = false;                                                       \
   _bsonParseOperationFindImpl(Predicate, __VA_ARGS__);                           \
   if (!_bpFoundElement && !bsonParseError) {                                     \
      bsonParseError = "Failed to find a required element: " MLIB_STR(Predicate); \
   }                                                                              \
   _bsonDSL_end

#define ext_bsonParseOperation_visitOthers(...)                                                                    \
   _bsonDSL_begin("visitOthers(%s)", _bsonDSL_strElide(30, __VA_ARGS__));                                          \
   bsonNestedVisitEach(*_bpDoc, if (not(eval(_bsonParseDidVisitNth(bsonVisitContext.index))), then(__VA_ARGS__))); \
   _bsonDSL_end

#define ext_bsonParseOperation_else(...) \
   if (!_bpFoundElement) {               \
      _bsonDSL_begin("else:%s", "");     \
      _bsonParse_applyOps(__VA_ARGS__);  \
      _bsonDSL_end;                      \
   } else                                \
      ((void)0)

// clang-format off
/// Perform conditional parsing
#define ext_bsonParseOperation_if(Condition, ...) \
   _bsonDSL_begin("if(%s)", MLIB_STR(Condition)); \
   /* Pick a sub-macro depending on if there are one or two args */ \
   MLIB_IF_ELSE(_mlibHasComma(__VA_ARGS__)) \
         (_bsonParse_ifThenElse) \
         (_bsonParse_ifThen) \
      (Condition, __VA_ARGS__); \
   _bsonDSL_end
// clang-format on

#define ext_bsonParseOperation_do(...)                           \
   _bsonDSL_begin("do: %s", _bsonDSL_strElide(30, __VA_ARGS__)); \
   do {                                                          \
      __VA_ARGS__;                                               \
   } while (0);                                                  \
   _bsonDSL_end

#define ext_bsonParseOperation_append(Doc, ...)                                              \
   _bsonDSL_begin("append to [%s] : %s", MLIB_STR(Doc), _bsonDSL_strElide(30, __VA_ARGS__)); \
   bsonBuildAppend(Doc, __VA_ARGS__);                                                        \
   if (bsonBuildError) {                                                                     \
      bsonParseError = bsonBuildError;                                                       \
   }                                                                                         \
   _bsonDSL_end

#define ext_bsonParseOperation_halt _bvHalt = true

#define ext_bsonParseOperation_error(S) bsonParseError = (S)
#define ext_bsonParseOperation_errorf(S, ...) (bsonParseError = _bson_dsl_errorf(&(S), __VA_ARGS__))

// --- 2.6 Predicates: bsonPredicate() ---------------------------------------

/// Conjunction
#define ext_bsonPredicateCondition_allOf(...) (1 MLIB_MAP_MACRO(_bsonPredicateAnd, ~, __VA_ARGS__))
/// Disjunction
#define ext_bsonPredicateCondition_anyOf(...) (0 MLIB_MAP_MACRO(_bsonPredicateOr, ~, __VA_ARGS__))
/// Negated disjunction
#define ext_bsonPredicateCondition_not(...) (!bsonPredicate(anyOf(__VA_ARGS__)))

/// Evaluate an arbitrary expression
#define ext_bsonPredicateCondition_eval(X) (X)

/// Test whether the current element has the given key
#define ext_bsonPredicateCondition_key(...) \
   (_bson_dsl_key_is_anyof(                 \
      bson_iter_key(&bsonVisitIter), bson_iter_key_len(&bsonVisitIter), true /* case senstive */, __VA_ARGS__, NULL))

/// Test whether the current element has the given key (case-insensitive)
#define ext_bsonPredicateCondition_iKey(...)                  \
   (_bson_dsl_key_is_anyof(bson_iter_key(&bsonVisitIter),     \
                           bson_iter_key_len(&bsonVisitIter), \
                           false /* case insenstive */,       \
                           __VA_ARGS__,                       \
                           NULL))

/// Test whether the current element has the given type
#define ext_bsonPredicateCondition_type(Type) (bson_iter_type(&bsonVisitIter) == _bsonDSL_Type_##Type)

/// Test whether the current element has the given key and type
#define ext_bsonPredicateCondition_keyWithType(Key, Type) bsonPredicate(allOf(key(Key), type(Type)))

/// Test whether the current element has the given key and type (case-insensitive)
#define ext_bsonPredicateCondition_iKeyWithType(Key, Type) bsonPredicate(allOf(iKey(Key), type(Type)))

/// Test whether the current element's has the given type and is equal to the given value
#define ext_bsonPredicateCondition_eq(Type, Value) (bsonPredicate(type(Type)) && bsonAs(Type) == Value)

/// Test whether the current element is equal to the given string
#define ext_bsonPredicateCondition_strEqual(S) (_bson_dsl_test_strequal(S, true))
/// Test whether the current element is equal to the given string (case-insensitive)
#define ext_bsonPredicateCondition_iStrEqual(S) (_bson_dsl_test_strequal(S, false))

/// Test whether the current element is truthy
#define ext_bsonPredicateCondition_isTrue (bson_iter_as_bool(&bsonVisitIter))
/// Test whether the current element is not truthy
#define ext_bsonPredicateCondition_isFalse (!bson_iter_as_bool(&bsonVisitIter))
/// Test whether the current element is an empty document or array (or is not a document or array)
#define ext_bsonPredicateCondition_empty (_bson_dsl_is_empty_bson(&bsonVisitIter))

/// Test whether the current element is the final element in its document
#define ext_bsonPredicateCondition_lastElement (_bson_dsl_iter_is_last_element(&bsonVisitIter))

/// Test whether the current element is a numeric type
#define ext_bsonPredicateCondition_isNumeric BSON_ITER_HOLDS_NUMBER(&bsonVisitIter)

/// Constand conditions: 1/always, 0/never
#define ext_bsonPredicateCondition_1 1
#define ext_bsonPredicateCondition_0 0
#define ext_bsonPredicateCondition_always true
#define ext_bsonPredicateCondition_never false

// --- 2.7 Type names: type(), keyWithType() ---------------------------------

#define _bsonDSL_Type_double BSON_TYPE_DOUBLE
#define _bsonDSL_Type_utf8 BSON_TYPE_UTF8
#define _bsonDSL_Type_doc BSON_TYPE_DOCUMENT
#define _bsonDSL_Type_array BSON_TYPE_ARRAY
#define _bsonDSL_Type_binary BSON_TYPE_BINARY
#define _bsonDSL_Type_undefined BSON_TYPE_UNDEFINED
#define _bsonDSL_Type_oid BSON_TYPE_OID
// Use `boolean`, not `bool`. `bool` may be defined as a macro to `_Bool` or `int`:
#define _bsonDSL_Type_boolean BSON_TYPE_BOOL
#define _bsonDSL_Type_date_time BSON_TYPE_DATE_TIME
#define _bsonDSL_Type_null BSON_TYPE_NULL
#define _bsonDSL_Type_regex BSON_TYPE_REGEX
#define _bsonDSL_Type_dbpointer BSON_TYPE_DBPOINTER
#define _bsonDSL_Type_code BSON_TYPE_CODE
#define _bsonDSL_Type_codewscope BSON_TYPE_CODEWSCOPE
#define _bsonDSL_Type_int32 BSON_TYPE_INT32
#define _bsonDSL_Type_timestamp BSON_TYPE_TIMESTAMP
#define _bsonDSL_Type_int64 BSON_TYPE_INT64
#define _bsonDSL_Type_decimal128 BSON_TYPE_DECIMAL128

#define _bsonDSL_Type_string __NOTE__No_type_named__string__did_you_mean__utf8

// =============================================================================
// 3. Implementation machinery
// =============================================================================

// --- 3.1 Scoping, warnings and debugging -----------------------------------

#define _bsonDSL_disableWarnings()          \
   if (1) {                                 \
      mlib_diagnostic_push();               \
      mlib_gnu_warning_disable("-Wshadow"); \
      mlib_msvc_warning(disable : 4456);    \
   } else                                   \
      ((void)0)

#define _bsonDSL_restoreWarnings() mlib_diagnostic_pop()

/// Begin any function-like macro by opening a new scope and writing a debug
/// message.
#define _bsonDSL_begin(Str, ...)       \
   if (true) {                         \
      _bsonDSLDebug(Str, __VA_ARGS__); \
   ++_bson_dsl_indent

/// End a function-like macro scope.
#define _bsonDSL_end   \
   --_bson_dsl_indent; \
   }                   \
   else((void)0)

#define _bsonDSLDebug(...) _bson_dsl_debug(BSON_DSL_DEBUG, __FILE__, __LINE__, BSON_FUNC, __VA_ARGS__)

#define _bsonDSL_strElide(MaxLen, ...) (strlen(MLIB_STR(__VA_ARGS__)) > (MaxLen) ? "[...]" : MLIB_STR(__VA_ARGS__))

// --- 3.2 Building ----------------------------------------------------------

struct _bsonBuildContext_t {
   /// The document that is being built
   bson_t *doc;
   /// The key that is pending an append
   const char *key;
   /// The length of the string given in 'key'
   int key_len;
   /// The index of the array being built (if applicable)
   size_t index;
   /// A buffer for formatting key strings
   char index_key_str[16];
   /// The parent context (if building a sub-document)
   struct _bsonBuildContext_t *parent;
};

/// A pointer to the current thread's bsonBuild context
mlib_thread_local _bson_comdat struct _bsonBuildContext_t *_bsonBuildContextThreadLocalPtr = NULL;

/**
 * @brief Expands to a call to bson_append_{Kind}, with the three first
 * arguments filled in by the DSL context variables.
 */
#define _bsonBuildAppendArgs bsonBuildContext.doc, bsonBuildContext.key, bsonBuildContext.key_len

#define _bsonBuildAppendWithCurrentContext MLIB_RECURSIVE(_xbsonBuildAppendWithCurrentContext)
#define _xbsonBuildAppendWithCurrentContext_root(...) MLIB_RECURSOR(_xbsonBuildAppendWithCurrentContext, __VA_ARGS__)
#define _xbsonBuildAppendWithCurrentContext_impl(...) MLIB_MAP_MACRO(_bsonDocOperation, ~, __VA_ARGS__)

#define _bsonBuildArrayWithCurrentContext MLIB_RECURSIVE(_xbsonBuildArrayWithCurrentContext)
#define _xbsonBuildArrayWithCurrentContext_root(...) MLIB_RECURSOR(_xbsonBuildArrayWithCurrentContext, __VA_ARGS__)
#define _xbsonBuildArrayWithCurrentContext_impl(...) MLIB_MAP_MACRO(_bsonArrayOperation, ~, __VA_ARGS__)

/**
 * The ext_bsonDocOperation_XYZ macros handle the top-level bsonBuild()
 * items, and any nested doc() items, with XYZ being the doc-building
 * subcommand.
 */
#define _bsonDocOperation(Command, _ignore, _count)                                   \
   if (!bsonBuildError) {                                                             \
      ext_bsonDocOperation_##Command;                                                 \
      if (bsonBuildError) {                                                           \
         _bsonDSLDebug("Stopping doc() due to bsonBuildError: [%s]", bsonBuildError); \
      }                                                                               \
   }

/// Handle an element of array()
#define _bsonArrayOperation(Element, _nil, _count) \
   if (!bsonBuildError) {                          \
      ext_bsonArrayOperation_##Element;            \
   }

#define _bsonArrayAppendValue(ValueOperation)                                                          \
   _bsonDSL_begin("[%d] => [%s]", (int)bsonBuildContext.index, _bsonDSL_strElide(30, ValueOperation)); \
   /* Set the doc key to the array index as a string: */                                               \
   _bsonBuild_setKeyToArrayIndex(bsonBuildContext.index);                                              \
   /* Append a value: */                                                                               \
   ext_bsonValueOperation_##ValueOperation;                                                            \
   /* Increment the array index: */                                                                    \
   ++_bbCtx.index;                                                                                     \
   _bsonDSL_end

#define _bsonBuild_setKeyToArrayIndex(Idx)                                                                     \
   _bbCtx.key_len = bson_snprintf(_bbCtx.index_key_str, sizeof _bbCtx.index_key_str, "%d", (int)_bbCtx.index); \
   _bbCtx.key = _bbCtx.index_key_str

#define _bsonValueOperation(P) ext_bsonValueOperation_##P

#define _bsonDocOperationIfThen_then _bsonBuildAppendWithCurrentContext
#define _bsonDocOperationIfElse_else _bsonBuildAppendWithCurrentContext

#define _bsonDocOperationIfThenElse(Condition, Then, Else)        \
   if ((Condition)) {                                             \
      _bsonDSLDebug("Taking TRUE branch: [%s]", MLIB_STR(Then));  \
      _bsonDocOperationIfThen_##Then;                             \
   } else {                                                       \
      _bsonDSLDebug("Taking FALSE branch: [%s]", MLIB_STR(Else)); \
      _bsonDocOperationIfElse_##Else;                             \
   }

#define _bsonDocOperationIfThen(Condition, Then)                 \
   if ((Condition)) {                                            \
      _bsonDSLDebug("Taking TRUE branch: [%s]", MLIB_STR(Then)); \
      _bsonDocOperationIfThen_##Then;                            \
   }

#define _bsonArrayOperationIfThen_then _bsonBuildArrayWithCurrentContext
#define _bsonArrayOperationIfElse_else _bsonBuildArrayWithCurrentContext

#define _bsonArrayOperationIfThenElse(Condition, Then, Else)      \
   if ((Condition)) {                                             \
      _bsonDSLDebug("Taking TRUE branch: [%s]", MLIB_STR(Then));  \
      _bsonArrayOperationIfThen_##Then;                           \
   } else {                                                       \
      _bsonDSLDebug("Taking FALSE branch: [%s]", MLIB_STR(Else)); \
      _bsonArrayOperationIfElse_##Else;                           \
   }

#define _bsonArrayOperationIfThen(Condition, Then)               \
   if ((Condition)) {                                            \
      _bsonDSLDebug("Taking TRUE branch: [%s]", MLIB_STR(Then)); \
      _bsonArrayOperationIfThen_##Then;                          \
   }

#define _bsonValueOperationIf_then(X) ext_bsonValueOperation_##X
#define _bsonValueOperationIf_else(X) ext_bsonValueOperation_##X

// --- 3.3 Visiting ----------------------------------------------------------

struct _bsonVisitContext_t {
   const bson_t *doc;
   bson_iter_t iter;
   const struct _bsonVisitContext_t *parent;
   size_t index;
};

/// A pointer to the current thread's bsonVisit/bsonParse context
mlib_thread_local _bson_comdat struct _bsonVisitContext_t const *_bsonVisitContextThreadLocalPtr = NULL;

#define bsonNestedVisitEach MLIB_RECURSIVE(_xbsonNestedVisitEach)
#define _xbsonNestedVisitEach_root(...) MLIB_RECURSOR(_xbsonNestedVisitEach, __VA_ARGS__)
#define _xbsonNestedVisitEach_impl(Doc, ...)                                             \
   _bsonDSL_begin("visitEach(%s)", MLIB_STR(Doc));                                       \
   do {                                                                                  \
      /* Reset the context */                                                            \
      struct _bsonVisitContext_t _bvCtx = {                                              \
         .doc = &(Doc),                                                                  \
         .parent = _bsonVisitContextThreadLocalPtr,                                      \
         .index = 0,                                                                     \
      };                                                                                 \
      _bsonVisitContextThreadLocalPtr = &_bvCtx;                                         \
      bsonParseError = NULL;                                                             \
      /* Iterate over each element of the document */                                    \
      if (!bson_iter_init(&_bvCtx.iter, &(Doc))) {                                       \
         bsonParseError = "Invalid BSON data [a]";                                       \
      }                                                                                  \
      bool _bvBreak = false;                                                             \
      bool _bvContinue = false;                                                          \
      (void)_bvBreak;                                                                    \
      (void)_bvContinue;                                                                 \
      while (bson_iter_next(&_bvCtx.iter) && !_bvHalt && !bsonParseError && !_bvBreak) { \
         _bvContinue = false;                                                            \
         _bsonVisit_applyOps(__VA_ARGS__);                                               \
         ++_bvCtx.index;                                                                 \
      }                                                                                  \
      if (bsonVisitIter.err_off) {                                                       \
         bsonParseError = "Invalid BSON data [b]";                                       \
      }                                                                                  \
      /* Restore the dsl context */                                                      \
      _bsonVisitContextThreadLocalPtr = _bvCtx.parent;                                   \
   } while (0);                                                                          \
   _bsonDSL_end

#define _bsonVisit_applyOps MLIB_RECURSIVE(_x_bsonVisit_applyOps)
#define _x_bsonVisit_applyOps_root(...) MLIB_RECURSOR(_x_bsonVisit_applyOps, __VA_ARGS__)
#define _x_bsonVisit_applyOps_impl(...)                   \
   do {                                                   \
      MLIB_MAP_MACRO(_bsonVisit_applyOp, ~, __VA_ARGS__); \
   } while (0);

#define _bsonVisit_applyOp(P, _const, _count)            \
   do {                                                  \
      if (!_bvContinue && !_bvHalt && !bsonParseError) { \
         ext_bsonVisitOperation_##P;                     \
      }                                                  \
   } while (0);

#define _bsonVisitCase_when(Pred, ...)           \
   _bsonDSL_begin("when: [%s]", MLIB_STR(Pred)); \
   _bvCaseMatched = bsonPredicate(Pred);         \
   if (_bvCaseMatched) {                         \
      _bsonVisit_applyOps(__VA_ARGS__);          \
   }                                             \
   _bsonDSL_end

#define _bsonVisitCase_else(...)     \
   _bsonDSL_begin("else:%s", "");    \
   _bvCaseMatched = true;            \
   _bsonVisit_applyOps(__VA_ARGS__); \
   _bsonDSL_end

#define _bsonVisitCase(Pair, _nil, _count) \
   if (!_bvCaseMatched) {                  \
      _bsonVisitCase_##Pair;               \
   } else                                  \
      ((void)0);

#define _bsonVisit_ifThenElse(Predicate, Then, Else) \
   if (bsonPredicate(Predicate)) {                   \
      _bsonDSLDebug("then:");                        \
      _bsonVisit_ifThen_##Then;                      \
   } else {                                          \
      _bsonDSLDebug("else:");                        \
      _bsonVisit_ifElse_##Else;                      \
   }

#define _bsonVisit_ifThen(Predicate, Then) \
   if (bsonPredicate(Predicate)) {         \
      _bsonDSLDebug("then:");              \
      _bsonVisit_ifThen_##Then;            \
   } else {                                \
      _bsonDSLDebug("[else nothing]");     \
   }

#define _bsonVisit_ifThen_then _bsonVisit_applyOps
#define _bsonVisit_ifElse_else _bsonVisit_applyOps

// --- 3.4 Parsing -----------------------------------------------------------

#define bsonNestedParse MLIB_RECURSIVE(_xbsonNestedParse)
#define _xbsonNestedParse_root(...) MLIB_RECURSOR(_xbsonNestedParse, __VA_ARGS__)
#define _xbsonNestedParse_impl(Doc, ...)                                         \
   do {                                                                          \
      /* Keep track of which elements have been visited based on their index*/   \
      uint64_t _bpVisitBits_static[4] = {0};                                     \
      const bson_t *_bpDoc = &(Doc);                                             \
      uint64_t *_bpVisitBits = _bpVisitBits_static;                              \
      size_t _bpNumVisitBitInts = sizeof _bpVisitBits_static / sizeof(uint64_t); \
      bool _bpFoundElement = false;                                              \
      (void)_bpDoc;                                                              \
      (void)_bpVisitBits;                                                        \
      (void)_bpNumVisitBitInts;                                                  \
      (void)_bpFoundElement;                                                     \
      _bsonParse_applyOps(__VA_ARGS__);                                          \
      /* We may have allocated for visit bits */                                 \
      if (_bpVisitBits != _bpVisitBits_static) {                                 \
         bson_free(_bpVisitBits);                                                \
      }                                                                          \
   } while (0)

#define _bsonParse_applyOps MLIB_RECURSIVE(_xbsonParse_applyOps)
#define _xbsonParse_applyOps_root(...) MLIB_RECURSOR(_xbsonParse_applyOps, __VA_ARGS__)
#define _xbsonParse_applyOps_impl(...) MLIB_MAP_MACRO(_bsonParse_applyOp, ~, __VA_ARGS__)

/// Parse one entry referrenced by the context iterator
#define _bsonParse_applyOp(P, _nil, Counter) \
   do {                                      \
      if (!_bvHalt && !bsonParseError) {     \
         ext_bsonParseOperation_##P;         \
      }                                      \
   } while (0);

#define _bsonParseMarkVisited(Index)                                                         \
   if (1) {                                                                                  \
      const size_t nth_int = Index / 64u;                                                    \
      const size_t nth_bit = Index % 64u;                                                    \
      while (nth_int >= _bpNumVisitBitInts) {                                                \
         /* Say that five times, fast: */                                                    \
         size_t new_num_visit_bit_ints = _bpNumVisitBitInts * 2u;                            \
         uint64_t *new_visit_bit_ints = BSON_ARRAY_ALLOC0(new_num_visit_bit_ints, uint64_t); \
         memcpy(new_visit_bit_ints, _bpVisitBits, sizeof(uint64_t) * _bpNumVisitBitInts);    \
         if (_bpVisitBits != _bpVisitBits_static) {                                          \
            bson_free(_bpVisitBits);                                                         \
         }                                                                                   \
         _bpVisitBits = new_visit_bit_ints;                                                  \
         _bpNumVisitBitInts = new_num_visit_bit_ints;                                        \
      }                                                                                      \
                                                                                             \
      _bpVisitBits[nth_int] |= (UINT64_C(1) << nth_bit);                                     \
   } else                                                                                    \
      ((void)0)

#define _bsonParseDidVisitNth(Index) _bsonParseDidVisitNth_1(Index / 64u, Index % 64u)
#define _bsonParseDidVisitNth_1(NthInt, NthBit) \
   (NthInt < _bpNumVisitBitInts && (_bpVisitBits[NthInt] & (UINT64_C(1) << NthBit)))

#define _bsonParseOperationFindImpl(Predicate, ...) \
   bsonNestedVisitEach(                             \
      *_bpDoc,                                      \
      if (Predicate,                                \
          then(do(_bsonParseMarkVisited(bsonVisitContext.index); _bpFoundElement = true), __VA_ARGS__, break)));

#define _bsonParse_ifThen_then _bsonParse_applyOps
#define _bsonParse_ifElse_else _bsonParse_applyOps

#define _bsonParse_ifThenElse(Condition, Then, Else) \
   if ((Condition)) {                                \
      _bsonDSLDebug("then:");                        \
      _bsonParse_ifThen_##Then;                      \
   } else {                                          \
      _bsonDSLDebug("else:");                        \
      _bsonParse_ifElse_##Else;                      \
   }

#define _bsonParse_ifThen(Condition, Then) \
   if ((Condition)) {                      \
      _bsonDSLDebug("%s", MLIB_STR(Then)); \
      _bsonParse_ifThen_##Then;            \
   } else {                                \
      _bsonDSLDebug("[else nothing]");     \
   }

// --- 3.5 Predicates --------------------------------------------------------

#define ext_bsonPredicateCondition_ __NOTE__Missing_name_for_a_predicate_expression

#define _bsonPredicateAnd(Pred, _ignore, _ignore1) &&bsonPredicate(Pred)
#define _bsonPredicateOr(Pred, _ignore, _ignore2) || bsonPredicate(Pred)

// --- 3.6 Runtime helpers ---------------------------------------------------

static BSON_INLINE bool
_bson_dsl_test_strequal(const char *string, bool case_sensitive)
{
   bson_iter_t it = bsonVisitIter;
   if (bson_iter_type(&it) == BSON_TYPE_UTF8) {
      uint32_t len;
      const char *s = bson_iter_utf8(&it, &len);
      if (len != (uint32_t)strlen(string)) {
         return false;
      }
      if (case_sensitive) {
         return memcmp(string, s, len) == 0;
      } else {
         return bson_strcasecmp(string, s) == 0;
      }
   }
   return false;
}

static BSON_INLINE bool
_bson_dsl_key_is_anyof(const char *key, const size_t keylen, int case_sensitive, ...)
{
   va_list va;
   va_start(va, case_sensitive);
   const char *str;
   while ((str = va_arg(va, const char *))) {
      size_t str_len = strlen(str);
      if (str_len != keylen) {
         continue;
      }
      if (case_sensitive) {
         if (memcmp(str, key, str_len) == 0) {
            va_end(va);
            return true;
         }
      } else {
         if (bson_strcasecmp(str, key) == 0) {
            va_end(va);
            return true;
         }
      }
   }
   va_end(va);
   return false;
}

static BSON_INLINE void
_bson_dsl_iter_as_doc(bson_t *into, const bson_iter_t *it)
{
   uint32_t len = 0;
   const uint8_t *dataptr = NULL;
   if (BSON_ITER_HOLDS_ARRAY(it)) {
      bson_iter_array(it, &len, &dataptr);
   } else if (BSON_ITER_HOLDS_DOCUMENT(it)) {
      bson_iter_document(it, &len, &dataptr);
   }
   if (dataptr) {
      BSON_ASSERT(bson_init_static(into, dataptr, len));
   }
}

static BSON_INLINE bool
_bson_dsl_is_empty_bson(const bson_iter_t *it)
{
   bson_t d = BSON_INITIALIZER;
   _bson_dsl_iter_as_doc(&d, it);
   return d.len == 5; // Empty documents/arrays have byte-size of five
}

static BSON_INLINE bool
_bson_dsl_iter_is_last_element(const bson_iter_t *it)
{
   bson_iter_t dup = *it;
   return !bson_iter_next(&dup) && dup.err_off == 0;
}

mlib_thread_local _bson_comdat int _bson_dsl_indent = 0;

static BSON_INLINE void BSON_GNUC_PRINTF(5, 6)
   _bson_dsl_debug(bool do_debug, const char *file, int line, const char *func, const char *string, ...)
{
   if (do_debug) {
      fprintf(stderr, "%s:%d: [%s] bson_dsl: ", file, line, func);
      for (int i = 0; i < _bson_dsl_indent; ++i) {
         fputs("  ", stderr);
      }
      va_list va;
      va_start(va, string);
      vfprintf(stderr, string, va);
      va_end(va);
      fputc('\n', stderr);
      fflush(stderr);
   }
}

static BSON_INLINE char *BSON_GNUC_PRINTF(2, 3) _bson_dsl_errorf(char **const into, const char *const fmt, ...)
{
   if (*into) {
      bson_free(*into);
      *into = NULL;
   }
   va_list args;
   va_start(args, fmt);
   *into = bson_strdupv_printf(fmt, args);
   va_end(args);
   return *into;
}

static BSON_INLINE void
_bson_dsl_dupPath(char **into)
{
   if (*into) {
      bson_free(*into);
      *into = NULL;
   }
   char *acc = bson_strdup("");
   for (const struct _bsonVisitContext_t *ctx = &bsonVisitContext; ctx; ctx = ctx->parent) {
      char *prev = acc;
      if (ctx->parent && BSON_ITER_HOLDS_ARRAY(&ctx->parent->iter)) {
         // We're an array element
         acc = bson_strdup_printf("[%d]%s", (int)ctx->index, prev);
      } else {
         // We're a document element
         acc = bson_strdup_printf(".%s%s", bson_iter_key(&ctx->iter), prev);
      }
      bson_free(prev);
   }
   *into = bson_strdup_printf("$%s", acc);
   bson_free(acc);
}

static BSON_INLINE const char *
_bsonVisitIterAs_cstr(void)
{
   return bson_iter_utf8(&bsonVisitIter, NULL);
}

static BSON_INLINE int32_t
_bsonVisitIterAs_int32(void)
{
   return bson_iter_int32(&bsonVisitIter);
}

static BSON_INLINE bool
_bsonVisitIterAs_boolean(void)
{
   return bson_iter_as_bool(&bsonVisitIter);
}

#endif // MONGO_C_DRIVER_COMMON_BSON_DSL_PRIVATE_H
