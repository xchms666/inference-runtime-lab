#pragma once

#include <cstddef>
#include <cstdint>
#include <vector>

#include "irl/status.hpp"

namespace irl {

class Tensor {
 public:
  Tensor() = default;

  // Factory method: validates shape (non-empty, all dims > 0, no overflow)
  // and allocates zero-initialized contiguous float32 storage.
  static Status Create(const std::vector<int64_t>& shape, Tensor* out);

  const std::vector<int64_t>& shape() const noexcept { return shape_; }
  const std::vector<int64_t>& strides() const noexcept { return strides_; }
  std::size_t ndim() const noexcept { return shape_.size(); }
  std::size_t numel() const noexcept { return data_.size(); }
  std::size_t bytes() const noexcept { return data_.size() * sizeof(float); }
  bool empty() const noexcept { return data_.empty(); }

  float* data() noexcept { return data_.data(); }
  const float* data() const noexcept { return data_.data(); }

  Status At(const std::vector<int64_t>& indices, float* out_value) const;
  Status Set(const std::vector<int64_t>& indices, float value);

 private:
  Status ComputeOffset(const std::vector<int64_t>& indices,
                       std::size_t* out_offset) const;

  std::vector<int64_t> shape_;
  std::vector<int64_t> strides_;
  std::vector<float> data_;
};

}  // namespace irl
