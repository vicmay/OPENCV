#ifndef OPENCV_TCL_HANDLES_H
#define OPENCV_TCL_HANDLES_H

#include <opencv2/opencv.hpp>
#include <opencv2/videoio.hpp>
#include <string>
#include <unordered_map>
#include <memory>

// Handle system for cv::Mat, VideoCapture, VideoWriter
namespace opencv_tcl {

// Opaque handle types
using MatHandle = std::string;
using VideoCaptureHandle = std::string;
using VideoWriterHandle = std::string;

// Storage
extern std::unordered_map<MatHandle, std::shared_ptr<cv::Mat>> mat_handles;
extern std::unordered_map<VideoCaptureHandle, std::shared_ptr<cv::VideoCapture>> videocap_handles;
extern std::unordered_map<VideoWriterHandle, std::shared_ptr<cv::VideoWriter>> videowriter_handles;

// Handle creation
MatHandle new_mat_handle(std::shared_ptr<cv::Mat> mat);
VideoCaptureHandle new_videocap_handle(std::shared_ptr<cv::VideoCapture> cap);
VideoWriterHandle new_videowriter_handle(std::shared_ptr<cv::VideoWriter> writer);

// Handle lookup
std::shared_ptr<cv::Mat> get_mat(const MatHandle& handle);
std::shared_ptr<cv::VideoCapture> get_videocap(const VideoCaptureHandle& handle);
std::shared_ptr<cv::VideoWriter> get_videowriter(const VideoWriterHandle& handle);

// Handle release
void release_mat(const MatHandle& handle);
void release_videocap(const VideoCaptureHandle& handle);
void release_videowriter(const VideoWriterHandle& handle);

// Register a mat handle with a specific name
void register_mat_handle(const std::string& name, std::shared_ptr<cv::Mat> mat);

} // namespace opencv_tcl

#endif // OPENCV_TCL_HANDLES_H 