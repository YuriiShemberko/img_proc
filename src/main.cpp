#include "utils.h"

void processCommonColorCalculation(const cv::Mat& mask_img, const cv::Mat& color_img, cv::Mat& result)
{
    // Конвертуємо зображення маски у відтінки сірого, щоб залишити лише 1 канал
    cv::Mat mask_gray, mask_bin;
    cv::cvtColor(mask_img, mask_gray, cv::COLOR_BGR2GRAY);

    // Використовуємо high threshold, умовно кажемо що все що не біле - чорне, щоб контури фігур не "губились"
    // на виході отримуємо бінарну матрицю де є тільки чорний та білий
    cv::threshold(mask_gray, mask_bin, 254, 255, cv::THRESH_BINARY);

    // Проходимося по бінарній матриці під-матрицями розміром(3, 3)
    // Ерозія перевіряє кожен з 9 пікселів, і центральний піксель (-1, -1) перефарбовує в той колір, який "найменший"
    // Так як матриця бінарна, то найменшим буде чорний. Таким чином ми "наводимо" контури фігур
    cv::Mat mask_bin_eroded;
    cv::Mat element = cv::getStructuringElement(cv::MORPH_RECT, cv::Size(3, 3));
    cv::erode(mask_bin, mask_bin_eroded, element, cv::Point(-1, -1), 1);

    // Сюди ми збережемо контури наших фігур у вигляді вектора векторів точок
    std::vector<std::vector<cv::Point>> contours;

    // Шукаємо контури. Ієрархія чи деревовидне представлення в контексті задачі не треба.
    // Метод "спрощення" включаємо, оскільки в нас є багато прямих ліній, це трішки "полегшить" дані
    // у порівнянні з тим щоб зберігати всі точки попіксельно кожної фігури
    cv::findContours(mask_bin_eroded, contours, cv::RETR_EXTERNAL, cv::CHAIN_APPROX_SIMPLE);

    // Тут буде інфа про про primary колір для кожного полігону
    std::vector<Stats> all_stats(contours.size());

    // Шукаємо найпопулярніший колір всередині кожного контору
    processAllContours(color_img, mask_bin, contours, all_stats);

    // Замальовуємо кожен полігон з обчисленим кольором
    for (int i = 0; i < contours.size(); i++) {
      cv::Scalar color = hexToScalar(all_stats[i].primary_color_int);
      drawContours(result, contours, i, color, cv::FILLED, cv::LINE_4);
    }
}

int main()
{
    // Завантаження зображення
    cv::Mat mask_img = cv::imread(MASK_IMAGE_PATH, cv::IMREAD_COLOR);
    cv::Mat color_img = cv::imread(COLOR_IMAGE_PATH, cv::IMREAD_COLOR);

    // Якщо файлів немає - завершуємо
    if (mask_img.empty() || color_img.empty()) {
      std::cout << "Cannot find data file(s)" << std::endl;
      return -1;
    }

    // Початок вимірювання швидкості роботи
    auto start = std::chrono::high_resolution_clock::now();

    cv::Mat result(color_img.size(), color_img.type());
    processCommonColorCalculation(mask_img, color_img, result);

    // Рахуємо різницю в мілісекундах і визначаємо час роботи основного алгоритму
    auto end = std::chrono::high_resolution_clock::now();
    auto duration = std::chrono::duration_cast<std::chrono::milliseconds>(end - start);

    std::cout << "Image processing took " << duration.count() << " ms." << std::endl;
    std::cout << "The resulting image filename is <" << std::string(OUTPUT_IMAGE_PATH) << ">." << std::endl;

    cv::imwrite(OUTPUT_IMAGE_PATH, result);

    return 0;
}
