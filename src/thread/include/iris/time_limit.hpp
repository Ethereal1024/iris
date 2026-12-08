#pragma once

#include <chrono>
#include <cstddef>

#include "iris/thread_pool.hpp"

namespace iris
{

class TimeLimit
{
public:
  explicit TimeLimit(size_t n);

  template <typename F, typename Rep, typename Prd>
  std::future<std::invoke_result_t<F>> invoke_time_limited(
    std::chrono::duration<Rep, Prd> limit_time_ms, F && f);

private:
  ThreadPool pool_;
};

}  // namespace iris

#include "iris/time_limit.tpp"