#pragma once
#include <opencv2/opencv.hpp>

class OtsuThresholding {
public:
    static int calculateThresholdWithinClassVariance(const cv::Mat& image);
    static int calculateThresholdBetweenClassVariance(const cv::Mat& image);
    static cv::Mat applyThreshold(const cv::Mat& image, int threshold);
};

