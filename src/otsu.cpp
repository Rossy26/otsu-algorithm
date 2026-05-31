#include "otsu.hpp"
#include <vector>
#include <numeric>
#include <cmath>
#include <limits>

int OtsuThresholding::calculateThresholdWithinClassVariance(const cv::Mat& image) {
    cv::Mat gray;
    if (image.channels() == 3) {
        cv::cvtColor(image, gray, cv::COLOR_BGR2GRAY);
    } else {
        gray = image.clone();
    }

    std::vector<int> histogram(256, 0);
    for (int y = 0; y < gray.rows; ++y) {
        for (int x = 0; x < gray.cols; ++x) {
            histogram[gray.at<uchar>(y, x)]++;
        }
    }

    int totalPixels = gray.rows * gray.cols;
    double minWithinClassVariance = std::numeric_limits<double>::max();
    int optimalThreshold = 0;

    for (int t = 0; t < 256; ++t) {
        double weightBackground = 0;
        double weightForeground = 0;
        double meanBackground = 0;
        double meanForeground = 0;
        double varBackground = 0;
        double varForeground = 0;

        for (int i = 0; i <= t; ++i) {
            weightBackground += histogram[i];
            meanBackground += i * histogram[i];
        }
        if (weightBackground == 0) continue;
        meanBackground /= weightBackground;
        
        for (int i = 0; i <= t; ++i) {
            varBackground += ((i - meanBackground) * (i - meanBackground) * histogram[i]);
        }
        varBackground /= weightBackground;

        for (int i = t + 1; i < 256; ++i) {
            weightForeground += histogram[i];
            meanForeground += i * histogram[i];
        }
        if (weightForeground == 0) continue;
        meanForeground /= weightForeground;

        for (int i = t + 1; i < 256; ++i) {
            varForeground += ((i - meanForeground) * (i - meanForeground) * histogram[i]);
        }
        varForeground /= weightForeground;

        weightBackground /= totalPixels;
        weightForeground /= totalPixels;

        double withinClassVariance = (weightBackground * varBackground) + (weightForeground * varForeground);

        if (withinClassVariance < minWithinClassVariance) {
            minWithinClassVariance = withinClassVariance;
            optimalThreshold = t;
        }
    }

    return optimalThreshold;
}

int OtsuThresholding::calculateThresholdBetweenClassVariance(const cv::Mat& image) {
    cv::Mat gray;
    if (image.channels() == 3) {
        cv::cvtColor(image, gray, cv::COLOR_BGR2GRAY);
    } else {
        gray = image.clone();
    }

    std::vector<int> histogram(256, 0);
    for (int y = 0; y < gray.rows; ++y) {
        for (int x = 0; x < gray.cols; ++x) {
            histogram[gray.at<uchar>(y, x)]++;
        }
    }

    int totalPixels = gray.rows * gray.cols;

    double sumTotal = 0;
    for (int i = 0; i < 256; ++i) {
        sumTotal += i * histogram[i];
    }

    double maxBetweenClassVariance = 0;
    int optimalThreshold = 0;

    double weightBackground = 0;
    double sumBackground = 0;

    for (int t = 0; t < 256; ++t) {
        weightBackground += histogram[t];
        if (weightBackground == 0) continue;

        double weightForeground = totalPixels - weightBackground;
        if (weightForeground == 0) break;

        sumBackground += t * histogram[t];
        
        double meanBackground = sumBackground / weightBackground;
        double meanForeground = (sumTotal - sumBackground) / weightForeground;

        double probBackground = weightBackground / totalPixels;
        double probForeground = weightForeground / totalPixels;

        double betweenClassVariance = probBackground * probForeground * std::pow(meanBackground - meanForeground, 2);

        if (betweenClassVariance > maxBetweenClassVariance) {
            maxBetweenClassVariance = betweenClassVariance;
            optimalThreshold = t;
        }
    }

    return optimalThreshold;
}

cv::Mat OtsuThresholding::applyThreshold(const cv::Mat& image, int threshold) {
    cv::Mat gray, result;
    if (image.channels() == 3) {
        cv::cvtColor(image, gray, cv::COLOR_BGR2GRAY);
    } else {
        gray = image.clone();
    }
    
    cv::threshold(gray, result, threshold, 255, cv::THRESH_BINARY);
    return result;
}
