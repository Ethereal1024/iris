#pragma once

#include <opencv2/core.hpp>
#include <opencv2/core/utils/filesystem.hpp>
#include <string>

namespace iris
{
template <typename T>
bool save(const std::string & path, const T & obj, const std::string & key = "data")
{
  namespace fs = cv::utils::fs;
  auto parent = fs::getParent(path);
  if (!parent.empty() && !fs::createDirectories(parent)) return false;

  cv::FileStorage storage(path, cv::FileStorage::WRITE);
  if (!storage.isOpened()) return false;

  storage << key << obj;
  return true;
}

template <typename T>
bool load(const std::string & path, T & obj, const std::string & key = "data")
{
  cv::FileStorage storage(path, cv::FileStorage::READ);
  if (!storage.isOpened()) return false;

  cv::FileNode node = storage[key];
  node >> obj;
  return true;
}

template <typename T>
void field(cv::FileStorage & fs, const char * key, const T & obj)
{
  fs << key << obj;
}

template <typename T>
void field(const cv::FileNode & node, const char * key, T & obj)
{
  node[key] >> obj;
}

template <typename T>
void write(cv::FileStorage & storage, const std::string & name, const T & obj)
{
  storage.startWriteStruct(name, cv::FileNode::MAP, cv::String());
  serialize(storage, obj, &obj);
  storage.endWriteStruct();
}

template <typename T>
void read(const cv::FileNode & node, T & obj, const T & default_value)
{
  if (node.empty()) {
    obj = default_value;
    return;
  }
  serialize(node, obj, &obj);
}

// the second and third param in serailize() aim to solve the difference between const ref and raw ref.

#define IRIS_SERIALIZE_ELEMENT(element_name)    \
  do {                                          \
    field(st, #element_name, obj.element_name); \
  } while (0)

#define IRIS_SERIALIZE_DEF(obj_type, elements)            \
  template <typename Storage, typename T>                 \
  void serialize(Storage & st, T & obj, const obj_type *) \
  {                                                       \
    elements                                              \
  }

}  // namespace iris
