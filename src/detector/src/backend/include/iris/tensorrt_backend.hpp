#ifndef PINGPONG_TENSORRT_BACKEND
#define PINGPONG_TENSORRT_BACKEND

#include <NvInfer.h>
#include <cuda_runtime.h>

#include "backend.hpp"

namespace iris
{

class TensorrtLogger : public nvinfer1::ILogger
{
public:
  void log(Severity severity, const char * msg) noexcept override;
};

class TensorrtBackend : public Backend
{
public:
  explicit TensorrtBackend(const std::string & engine_path);
  void infer(const cv::Mat & blob, std::vector<cv::Mat> & outputs);
  ~TensorrtBackend() override;

private:
  void build_engine_from_onnx(const std::string & onnx_path, const std::string & engine_path);

  TensorrtLogger logger_;
  nvinfer1::IRuntime * runtime_ = nullptr;
  nvinfer1::ICudaEngine * engine_ = nullptr;
  nvinfer1::IExecutionContext * context_ = nullptr;
  cudaStream_t stream_ = nullptr;

  void * device_input_ = nullptr;
  void * device_output_ = nullptr;
  std::vector<float> host_output_;

  size_t input_bytes_ = 0;
  size_t output_bytes_ = 0;
  std::vector<int> output_shape_;
};
}  // namespace iris

#endif
