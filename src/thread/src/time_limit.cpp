#include "iris/time_limit.hpp"

namespace iris
{

TimeLimit::TimeLimit(size_t num_workers) : pool_(num_workers, 1) {}

}