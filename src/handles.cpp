#include "handles.h"
#include <sstream>

namespace opencv_tcl {

std::unordered_map<MatHandle, std::shared_ptr<cv::Mat>> mat_handles;
std::unordered_map<VideoCaptureHandle, std::shared_ptr<cv::VideoCapture>> videocap_handles;
std::unordered_map<VideoWriterHandle, std::shared_ptr<cv::VideoWriter>> videowriter_handles;

static int mat_counter = 0;
static int videocap_counter = 0;
static int videowriter_counter = 0;

MatHandle new_mat_handle(std::shared_ptr<cv::Mat> mat) {
    std::ostringstream oss;
    oss << "mat_" << (++mat_counter);
    MatHandle handle = oss.str();
    mat_handles[handle] = mat;
    return handle;
}

VideoCaptureHandle new_videocap_handle(std::shared_ptr<cv::VideoCapture> cap) {
    std::ostringstream oss;
    oss << "cap_" << (++videocap_counter);
    VideoCaptureHandle handle = oss.str();
    videocap_handles[handle] = cap;
    return handle;
}

VideoWriterHandle new_videowriter_handle(std::shared_ptr<cv::VideoWriter> writer) {
    std::ostringstream oss;
    oss << "writer_" << (++videowriter_counter);
    VideoWriterHandle handle = oss.str();
    videowriter_handles[handle] = writer;
    return handle;
}

void register_mat_handle(const std::string& name, std::shared_ptr<cv::Mat> mat) {
    mat_handles[name] = mat;
}

std::shared_ptr<cv::Mat> get_mat(const MatHandle& handle) {
    auto it = mat_handles.find(handle);
    if (it != mat_handles.end()) return it->second;
    return nullptr;
}

std::shared_ptr<cv::VideoCapture> get_videocap(const VideoCaptureHandle& handle) {
    auto it = videocap_handles.find(handle);
    if (it != videocap_handles.end()) return it->second;
    return nullptr;
}

std::shared_ptr<cv::VideoWriter> get_videowriter(const VideoWriterHandle& handle) {
    auto it = videowriter_handles.find(handle);
    if (it != videowriter_handles.end()) return it->second;
    return nullptr;
}

void release_mat(const MatHandle& handle) {
    mat_handles.erase(handle);
}

void release_videocap(const VideoCaptureHandle& handle) {
    videocap_handles.erase(handle);
}

void release_videowriter(const VideoWriterHandle& handle) {
    videowriter_handles.erase(handle);
}

} // namespace opencv_tcl 