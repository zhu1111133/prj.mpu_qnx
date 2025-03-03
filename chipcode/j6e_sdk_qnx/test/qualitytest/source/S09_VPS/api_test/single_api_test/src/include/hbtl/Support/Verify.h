// HBTL Shape checking

#pragma once
#ifndef HBTL_SUPPORT_VERIFY_H_
#define HBTL_SUPPORT_VERIFY_H_

#include "hbtl/ADT/Optional.h"
#include "hbtl/Support/ADTExtras.h"
#include "hbtl/Support/Compiler.h"
#include "hbtl/Tensor.h"

HBTL_NAMESPACE_BEGIN {

  template <typename... TensorType> bool mustValid(const Tensor &t, const TensorType &...rs) {
    if (!t) {
      return false;
    }
    return mustValid(rs...);
  }

  template <typename... TensorType> bool mustValid(const Tensor &t) { return static_cast<bool>(t); }

  /// check tensors that have specified
  template <typename... TensorType>
  HBTL_MAYBE_UNUSED hbtl::optional<int64_t> unifyRank(int64_t rank, const Tensor &t, const TensorType &...rs) {
    if (t) {
      if (rank != -1) {
        if (rank != t.getRank()) {
          return hbtl::nullopt;
        }
      } else {
        rank = t.getRank();
      }
    }
    return unifyRank(rank, rs...);
  }

  template <typename... TensorType> HBTL_MAYBE_UNUSED hbtl::optional<int64_t> unifyRank(int64_t rank, const Tensor &t) {
    if (t) {
      if (rank != -1) {
        if (rank != t.getRank()) {
          return hbtl::nullopt;
        }
      } else {
        rank = t.getRank();
      }
    }
    return rank;
  }

  template <typename... TensorType>
  HBTL_MAYBE_UNUSED hbtl::optional<int64_t> unifyRank(const Tensor &t, const TensorType &...rs) {
    return unifyRank(-1, t, rs...);
  }

  template <typename... TensorType>
  HBTL_MAYBE_UNUSED hbtl::optional<int64_t> unifyAxis(int64_t dim, int64_t size, const Tensor &t,
                                                      const TensorType &...rs) {
    if (t) {
      if (size != -1) {
        if (t.getSize(dim) != size) {
          return hbtl::nullopt;
        }
      } else {
        size = t.getSize(dim);
      }
    }
    return unifyAxis(dim, size, rs...);
  }

  template <typename... TensorType>
  HBTL_MAYBE_UNUSED hbtl::optional<int64_t> unifyAxis(int64_t dim, int64_t size, const Tensor &t) {
    if (t) {
      if (size != -1) {
        if (t.getSize(dim) != size) {
          return hbtl::nullopt;
        }
      } else {
        size = t.getSize(dim);
      }
    }
    return size;
  }

  template <typename... TensorType>
  HBTL_MAYBE_UNUSED hbtl::optional<int64_t> unifyAxis(int64_t dim, const Tensor &t, const TensorType &...rs) {
    return unifyAxis(dim, -1, t, rs...);
  }

  template <typename... TensorType>
  hbtl::optional<ElementType> unifyElementType(ElementType type, const Tensor &t, const TensorType &...rs) {
    if (t) {
      if (type != ElementType::invalid) {
        if (t.getType() != type) {
          return hbtl::nullopt;
        }
      } else {
        type = t.getType();
      }
    }
    return unifyElementType(type, rs...);
  }

  template <typename... TensorType> hbtl::optional<ElementType> unifyElementType(ElementType type, const Tensor &t) {
    if (t) {
      if (type != ElementType::invalid) {
        if (t.getType() != type) {
          return hbtl::nullopt;
        }
      } else {
        type = t.getType();
      }
    }
    return type;
  }

  template <typename... TensorType>
  HBTL_MAYBE_UNUSED hbtl::optional<ElementType> unifyElementType(const Tensor &t, const TensorType &...rs) {
    return unifyElementType(ElementType::invalid, t, rs...);
  }

  template <typename... TensorType>
  HBTL_MAYBE_UNUSED hbtl::optional<std::vector<int64_t>> unifyShape(std::vector<int64_t> shape, const Tensor &t,
                                                                    const TensorType &...rs) {
    if (t) {
      if (!shape.empty()) {
        if (shape != t.getSizes()) {
          return hbtl::nullopt;
        }
      } else {
        shape = t.getSizes();
      }
    }
    return unifyShape(shape, rs...);
  }

  template <typename... TensorType>
  HBTL_MAYBE_UNUSED hbtl::optional<std::vector<int64_t>> unifyShape(std::vector<int64_t> shape, const Tensor &t) {
    if (t) {
      if (!shape.empty()) {
        if (shape != t.getSizes()) {
          return hbtl::nullopt;
        }
      } else {
        shape = t.getSizes();
      }
    }
    return shape;
  }

  template <typename... TensorType>
  HBTL_MAYBE_UNUSED hbtl::optional<std::vector<int64_t>> unifyShape(const Tensor &t, const TensorType &...rs) {
    return unifyShape(std::vector<int64_t>{}, t, rs...);
  }
}
HBTL_NAMESPACE_END

#endif // HBTL_SUPPORT_VERIFY_H_
