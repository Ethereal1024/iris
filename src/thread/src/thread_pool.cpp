#include "iris/thread_pool.hpp"

namespace iris
{

ThreadPool::ThreadPool(size_t num_workers, int max_waiting) : max_waiting_(max_waiting), stop_(false)
{
  for (size_t i = 0; i < num_workers; ++i) {
    workers_.emplace_back(std::thread([this] {
      while (true) {
        std::function<void()> task;
        {
          std::unique_lock<std::mutex> lk(mtx_);
          cond_var_.wait(lk, [this] { return stop_ || !tasks_.empty(); });
          if (stop_ && tasks_.empty()) return;
          task = std::move(tasks_.front());
          tasks_.pop();
        }
        task();
      }
    }));
  }
}

ThreadPool::~ThreadPool()
{
  {
    std::lock_guard<std::mutex> lk(mtx_);
    stop_ = true;
  }
  cond_var_.notify_all();
  for (size_t i = 0; i < workers_.size(); ++i) workers_[i].join();
}

}  // namespace iris