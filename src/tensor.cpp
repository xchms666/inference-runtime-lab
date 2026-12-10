#include "irl/tensor.hpp"

#include <limits>
#include <new>

namespace irl {

Status Tensor::Create(const std::vector<int64_t>& shape, Tensor* out) {
  if (out == nullptr) {
    return Status::InvalidArgument("output tensor pointer must not be null");
  }
  if (shape.empty()) {
    return Status::InvalidArgument("tensor shape must not be empty");
  }

  std::size_t total = 1;
  for (int64_t dim : shape) {
    if (dim <= 0) {
      return Status::InvalidArgument("tensor dimensions must be positive");
    }
    const auto udim = static_cast<std::size_t>(dim);
    if (total > std::numeric_limits<std::size_t>::max() / udim) {
      return Status::OutOfRange("tensor element count overflow");
    }
    total *= udim;
  }

  if (total > std::numeric_limits<std::size_t>::max() / sizeof(float)) {
    return Status::OutOfRange("tensor byte size overflow");
  }

  std::vector<int64_t> strides(shape.size(), 1);
  for (std::size_t i = shape.size(); i > 1; --i) {
    strides[i - 2] = strides[i - 1] * shape[i - 1];
  }

  Tensor candidate;
  try {
    candidate.data_.assign(total, 0.0f);
  } catch (const std::bad_alloc&) {
    return Status::OutOfMemory("failed to allocate tensor buffer");
  }
  candidate.shape_ = shape;
  candidate.strides_ = std::move(strides);

  *out = std::move(candidate);
  return Status::Ok();
}

Status Tensor::ComputeOffset(const std::vector<int64_t>& indices,
                             std::size_t* out_offset) const {
  if (indices.size() != shape_.size()) {
    return Status::InvalidArgument("index rank does not match tensor rank");
  }
  std::size_t offset = 0;
  for (std::size_t i = 0; i < indices.size(); ++i) {
    if (indices[i] < 0 || indices[i] >= shape_[i]) {
      return Status::OutOfRange("tensor index out of bounds");
    }
    offset += static_cast<std::size_t>(indices[i]) *
              static_cast<std::size_t>(strides_[i]);
  }
  *out_offset = offset;
  return Status::Ok();
}

Status Tensor::At(const std::vector<int64_t>& indices, float* out_value) const {
  if (out_value == nullptr) {
    return Status::InvalidArgument("out_value pointer must not be null");
  }
  std::size_t offset = 0;
  Status st = ComputeOffset(indices, &offset);
  if (!st.ok()) {
    return st;
  }
  *out_value = data_[offset];
  return Status::Ok();
}

Status Tensor::Set(const std::vector<int64_t>& indices, float value) {
  std::size_t offset = 0;
  Status st = ComputeOffset(indices, &offset);
  if (!st.ok()) {
    return st;
  }
  data_[offset] = value;
  return Status::Ok();
}

}  // namespace irl
