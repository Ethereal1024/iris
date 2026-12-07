#include "iris/hik_camera.hpp"

#include "MvCameraControl.h"

HikCamera::HikCamera(float exposure_ms, float gain) {
  MV_CC_DEVICE_INFO_LIST deviceList;
  MV_CC_EnumDevices(MV_USB_DEVICE, &deviceList);
  MV_CC_CreateHandle(&handle_, deviceList.pDeviceInfo[0]);
  MV_CC_OpenDevice(handle_, MV_ACCESS_Exclusive, 0);

  MV_CC_SetEnumValue(handle_, "BalanceWhiteAuto",
                     MV_BALANCEWHITE_AUTO_CONTINUOUS);
  MV_CC_SetEnumValue(handle_, "ExposureAuto", MV_EXPOSURE_AUTO_MODE_OFF);
  MV_CC_SetEnumValue(handle_, "GainAuto", MV_GAIN_MODE_OFF);
  MV_CC_SetFloatValue(handle_, "ExposureTime", exposure_ms * 1e3);
  MV_CC_SetFloatValue(handle_, "Gain", gain);

  MV_CC_StartGrabbing(handle_);
}

void HikCamera::read(cv::Mat& img,
                     std::chrono::steady_clock::time_point& timestamp) {
  MV_FRAME_OUT outFrame;
  MV_CC_GetImageBuffer(handle_, &outFrame, 100);
  auto ts = std::chrono::steady_clock::now();
  cv::Mat cvImg(
      cv::Size(outFrame.stFrameInfo.nWidth, outFrame.stFrameInfo.nHeight),
      CV_8U, outFrame.pBufAddr);
  cv::Mat dstImg;

  auto pixel_type = outFrame.stFrameInfo.enPixelType;
  const static std::unordered_map<MvGvspPixelType, cv::ColorConversionCodes>
      type_map = {{PixelType_Gvsp_BayerGR8, cv::COLOR_BayerGR2RGB},
                  {PixelType_Gvsp_BayerRG8, cv::COLOR_BayerRG2RGB},
                  {PixelType_Gvsp_BayerGB8, cv::COLOR_BayerGB2RGB},
                  {PixelType_Gvsp_BayerBG8, cv::COLOR_BayerBG2RGB}};
  cv::cvtColor(cvImg, dstImg, type_map.at(pixel_type));

  img = dstImg;
  timestamp = ts;
  MV_CC_FreeImageBuffer(handle_, &outFrame);
}

HikCamera::~HikCamera() {
  MV_CC_StopGrabbing(handle_);
  MV_CC_CloseDevice(handle_);
  MV_CC_DestroyHandle(handle_);
}