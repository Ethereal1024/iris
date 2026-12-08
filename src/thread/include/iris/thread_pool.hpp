#pragma once

#include <cstddef>
#include <future>
#include <queue>
#include <type_traits>
#include <vector>
#include <thread>
#include <functional>
#include <mutex>
#include <condition_variable>
#include <stdexcept>
#include <utility>

namespace iris
{

class ThreadPool
{
public:
  explicit ThreadPool(size_t num_workers, int max_waiting = -1);
  ~ThreadPool();

  template <typename F>
  std::future<std::invoke_result_t<F>> enqueue(F && f);

private:
  std::queue<std::function<void()>> tasks_;
  std::vector<std::thread> workers_;
  std::mutex mtx_;
  std::condition_variable cond_var_;
  bool stop_;
  int max_waiting_;
};

}  // namespace iris

#include "thread_pool.tpp"