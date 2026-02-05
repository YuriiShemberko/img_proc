#ifndef IMGPROC_UTILS
#define IMGPROC_UTILS

#include <opencv2/opencv.hpp>
#include <chrono>

#define MASK_IMAGE_PATH "../data/mask.png"
#define COLOR_IMAGE_PATH "../data/color_mask.png"

#define OUTPUT_IMAGE_PATH "result.png"

// Спеціальна структура для збереження результатів по пошуку найбільіш часто використовуваного кольору
// всередині кожного полігону
// color_appearance_map - мапа, де ключ це колір у 32-бітному 0xRRGGBB представленні
// а значення - це кількість повторень
// primary_color_int - це найбільш повторюваний колір всередині полігону з contourId
struct Stats {
    std::map<uint, uint> color_appearance_map;
    uint primary_color_int;
};

// Конвертує cv::Scalar в числове 32бітне значення у форматі 0xRRGGBB
uint scalarToHex(const cv::Vec3b& color);

// Конвертує числове 32-бітне значення у форматі 0xRRGGBB у cv::Scalar
cv::Scalar hexToScalar(uint hexValue);


// Шукає колір із image який найчастіше повторюється всередині кожного полігону з mask_bin.
// contours - це контури знайдені на mask_bin.
// all_stats - мапа виду { [contour_id] { color_appearance_map, primary_color_int }
void processAllContours(
  const cv::Mat& image,
  const cv::Mat& mask_bin,
  const std::vector<std::vector<cv::Point>>& contours,
  std::vector<Stats>& all_stats
);

#endif // IMGPROC_UTILS
