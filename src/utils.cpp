#include "utils.h"

uint scalarToHex(const cv::Vec3b& color)
{
    uchar blue = static_cast<uchar>(color[0]);
    uchar green = static_cast<uchar>(color[1]);
    uchar red = static_cast<uchar>(color[2]);

    uint intColor = (red << 16) | (green << 8) | blue;
    return intColor;
}

cv::Scalar hexToScalar(uint hexValue)
{
    int r = (hexValue >> 16) & 0xFF;
    int g = (hexValue >> 8) & 0xFF;
    int b = hexValue & 0xFF;
    return cv::Scalar(b, g, r);
}

void processAllContours(
  const cv::Mat& image,
  const cv::Mat& mask_bin,
  const std::vector<std::vector<cv::Point>>& contours,
  std::vector<Stats>& all_stats
)
{
    // Створюємо матрицю міток
    cv::Mat labels = cv::Mat::zeros(mask_bin.size(), CV_16U);
    for (int i = 0; i < contours.size(); i++)
    {
        // Відмальовуємо кожен контур і заповнюємо його "пікселі" з індексом замість кольору
        // Починаємо з 0, щоб розуміти де залишились "кордони" між полігонами
        cv::drawContours(labels, contours, i, cv::Scalar(i + 1), cv::FILLED);
    }

    // Проходимо по матриці з мітками
    for (int y = 0; y < labels.rows; ++y) {
        for (int x = 0; x < labels.cols; ++x) {

            // Значення пікселя на позиції x, y - це індекс полігону до якого він відноситься
            ushort object_id = labels.at<ushort>(y, x);
            // Так як зображення однакового розміру
            // По тим же координатам знаходимо піксель, але вже з кольорового зображення
            cv::Vec3b pixel = image.at<cv::Vec3b>(y, x);

            // Не забуваємо, що 0 - це "розмежування" полігонів
            if (object_id > 0 && object_id <= contours.size()) {
                // Конвертуємо 3-канальний колір у число, щоб використовувати його в якості ключа
                uint color_int = scalarToHex(pixel);
                // Враховуємо початок відліку +1 на початку
                // Інкрементуємо лічильник кольору для контуру з ID contourId
                all_stats[(int)object_id - 1].color_appearance_map[color_int]++;
            }
        }
    }

    // Тепер треба пройтись по вектору з підрахованими кольорами і визначити той, який найчастіше зустрічається
    // для кожного із полігонів
    for (int i = 0; i < all_stats.size() - 1; ++i) {
      const std::map<uint, uint>& color_appearance_map = all_stats[i + 1].color_appearance_map;

      // Тут зберігатимемо максимальний лічильник
      uint max_count = 0;
      // Це "найпопулярніший" колір, для якого був найбільшим лічильник
      uint primary_color_int = 0;

      // Для кожного контура перебираємо мапу частоти кольорів
      for (auto it = color_appearance_map.begin(); it != color_appearance_map.end(); it++) {
        // Визначаємо який найчастіше зустрічається
        if (it->second > max_count) {
          primary_color_int = it->first;
          max_count = it->second;
        }
      }
      // Кладемо поруч тепер уже обислене значення у 32-бітному числовому представленні
      all_stats[i + 1].primary_color_int = primary_color_int;
    }
}
