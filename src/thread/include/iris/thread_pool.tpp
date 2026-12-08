#include "thread_pool.hpp"

namespace iris
{

template <typename F>
std::future<std::invoke_result_t<F>> ThreadPool::enqueue(F && f)
{
  using R = decltype(f());
  auto task = std::make_shared<std::packaged_task<R()>>(std::forward<F>(f));
  std::future<R> fut = task->get_future();
  {
    std::lock_guard<std::mutex> lock(mtx_);
    if (stop_) throw std::runtime_error("enqueue on stopped ThreadPool");
    if (max_waiting_ >= 0 && tasks_.size() >= max_waiting_) return {};
    tasks_.emplace([task]() { (*task)(); });
  }
  cond_var_.notify_one();
  return fut;
}

}  // namespace iris