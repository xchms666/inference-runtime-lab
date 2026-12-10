#include "irl/tensor.hpp"

#include <cmath>
#include <iostream>
#include <limits>
#include <string>

namespace {

int g_failures = 0;

void Expect(bool cond, const std::string& expr, int line) {
  if (!cond) {
    std::cerr << "[FAIL] line " << line << ": " << expr << "\n";
    ++g_failures;
  }
}

#define EXPECT_TRUE(x) Expect((x), #x, __LINE__)

void TestCreateAndIndexingNormal() {
  irl::Tensor t;
  irl::Status st = irl::Tensor::Create({2, 3, 4}, &t);
  EXPECT_TRUE(st.ok());
  EXPECT_TRUE(t.ndim() == 3);
  EXPECT_TRUE(t.numel() == 24);
  EXPECT_TRUE(t.bytes() == 24 * sizeof(float));
  EXPECT_TRUE(t.strides().size() == 3);
  EXPECT_TRUE(t.strides()[0] == 12);
  EXPECT_TRUE(t.strides()[1] == 4);
  EXPECT_TRUE(t.strides()[2] == 1);

  EXPECT_TRUE(t.Set({1, 2, 3}, 42.5f).ok());
  float val = 0.0f;
  EXPECT_TRUE(t.At({1, 2, 3}, &val).ok());
  EXPECT_TRUE(std::fabs(val - 42.5f) < 1e-6f);
  EXPECT_TRUE(std::fabs(t.data()[23] - 42.5f) < 1e-6f);
}

void TestCreateErrorCases() {
  irl::Tensor t;
  EXPECT_TRUE(irl::Tensor::Create({2, 2}, nullptr).code() ==
              irl::StatusCode::kInvalidArgument);
  EXPECT_TRUE(irl::Tensor::Create({}, &t).code() ==
              irl::StatusCode::kInvalidArgument);
  EXPECT_TRUE(irl::Tensor::Create({2, 0, 3}, &t).code() ==
              irl::StatusCode::kInvalidArgument);
  EXPECT_TRUE(irl::Tensor::Create({2, -1}, &t).code() ==
              irl::StatusCode::kInvalidArgument);

  const int64_t huge = std::numeric_limits<int64_t>::max();
  EXPECT_TRUE(irl::Tensor::Create({huge, 2}, &t).code() ==
              irl::StatusCode::kOutOfRange);
}

void TestIndexingErrorCases() {
  irl::Tensor t;
  EXPECT_TRUE(irl::Tensor::Create({2, 3}, &t).ok());

  float val = 0.0f;
  EXPECT_TRUE(t.At({0, 0}, nullptr).code() == irl::StatusCode::kInvalidArgument);
  EXPECT_TRUE(t.At({0}, &val).code() == irl::StatusCode::kInvalidArgument);
  EXPECT_TRUE(t.At({-1, 0}, &val).code() == irl::StatusCode::kOutOfRange);
  EXPECT_TRUE(t.At({2, 0}, &val).code() == irl::StatusCode::kOutOfRange);
  EXPECT_TRUE(t.Set({0, 3}, 1.0f).code() == irl::StatusCode::kOutOfRange);
}

}  // namespace

int main() {
  TestCreateAndIndexingNormal();
  TestCreateErrorCases();
  TestIndexingErrorCases();

  if (g_failures == 0) {
    std::cout << "[PASS] All tensor tests passed.\n";
    return 0;
  }
  std::cerr << "[FAIL] Total failures: " << g_failures << "\n";
  return 1;
}
