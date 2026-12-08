#include "iris/time_limit.hpp"

namespace iris
{

template <typename F, typename Rep, typename Prd>
std::future<std::invoke_result_t<F>> TimeLimit::invoke_time_limited(
  std::chrono::duration<Rep, Prd> limit_time_ms, F && f)
{
  auto fut = pool_.enqueue(std::forward<F>(f));
  if (!fut.valid()) return {};
  if (fut.wait_for(limit_time_ms) == std::future_status::ready) return fut;
  return {};
}

}  // namespace iris