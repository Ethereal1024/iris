#include "iris/tensorrt_backend.hpp"

#include <NvOnnxParser.h>

#include <filesystem>
#include <fstream>

namespace iris
{

void TensorrtLogger::log(Severity severity, const char * msg) noexcept
{
  if (severity <= Severity::kINFO) {
    const char * level = "";
    switch (severity) {
      case Severity::kERROR:
        level = "[ ERROR ]";
        break;
      case Severity::kWARNING:
        level = "[ WARN ] ";
        break;
      case Severity::kINFO:
        level = "[ INFO ] ";
        break;
      case Severity::kVERBOSE:
        level = "[ VERB ] ";
        break;
      default:
        break;
    }
    std::cerr << "[ TensorRT ] " << level << " " << msg << std::endl;
  }
}

TensorrtBackend::TensorrtBackend(const std::string & path)
{
  namespace fs = std::filesystem;

  std::ifstream file(path, std::ios::binary | std::ios::ate);
  std::streamsize size = file.tellg();
  file.seekg(0, std::ios::beg);

  std::vector<char> buffer(size);
  file.read(buffer.data(), size);

  runtime_ = nvinfer1::createInferRuntime(logger_);
  engine_ = runtime_->deserializeCudaEngine(buffer.data(), size);
  context_ = engine_->createExecutionContext();

  const char * input_name = nullptr;
  const char * output_name = nullptr;

  const int nb_io_tensors = engine_->getNbIOTensors();
  for (int i = 0; i < nb_io_tensors; ++i) {
    const char * name = engine_->getIOTensorName(i);
    if (engine_->getTensorIOMode(name) == nvinfer1::TensorIOMode::kINPUT) {
      input_name = name;
    } else {
      output_name = name;
    }
  }

  auto in_dims = engine_->getTensorShape(input_name);
  auto out_dims = engine_->getTensorShape(output_name);

  input_bytes_ = sizeof(float);
  for (int i = 0; i < in_dims.nbDims; ++i) input_bytes_ *= in_dims.d[i];

  output_bytes_ = sizeof(float);
  for (int i = 0; i < out_dims.nbDims; ++i) {
    output_shape_.push_back(static_cast<int>(out_dims.d[i]));
    output_bytes_ *= out_dims.d[i];
  }
  host_output_.resize(output_bytes_ / sizeof(float));

  cudaMalloc(&device_input_, input_bytes_);
  cudaMalloc(&device_output_, output_bytes_);
  cudaStreamCreate(&stream_);

  context_->setTensorAddress(input_name, device_input_);
  context_->setTensorAddress(output_name, device_output_);
}

void TensorrtBackend::infer(const cv::Mat & blob, std::vector<cv::Mat> & outputs)
{
  cudaMemcpyAsync(device_input_, blob.ptr<float>(), input_bytes_, cudaMemcpyHostToDevice, stream_);
  context_->enqueueV3(stream_);
  cudaMemcpyAsync(
    host_output_.data(), device_output_, output_bytes_, cudaMemcpyDeviceToHost, stream_);
  cudaStreamSynchronize(stream_);

  outputs.clear();
  outputs.emplace_back(output_shape_.size(), output_shape_.data(), CV_32F, host_output_.data());
}

TensorrtBackend::~TensorrtBackend()
{
  if (device_input_) cudaFree(device_input_);
  if (device_output_) cudaFree(device_output_);
  if (stream_) cudaStreamDestroy(stream_);
  if (context_) delete context_;
  if (engine_) delete engine_;
  if (runtime_) delete runtime_;
}

}  // namespace iris
