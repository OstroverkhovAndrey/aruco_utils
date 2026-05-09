#include <opencv2/opencv.hpp>
#include <opencv2/aruco.hpp>
#include <iostream>
#include <string>

int main(int argc, char** argv)
{
    if (argc < 3) {
        std::cout << "Usage: " << argv[0] << " <marker_id> <output_file>\n";
        return 1;
    }

    const int markerId = std::stoi(argv[1]);
    const std::string outputFile = argv[2];

    // Параметры
    const int pixelsPerCm = 57;
    const int markerSizeCm = 5;
    const int whiteBorderCm = 1;

    const int markerSizePx = markerSizeCm * pixelsPerCm;       // 325 px
    const int whiteBorderPx = whiteBorderCm * pixelsPerCm;     // 65 px
    const int totalSizePx = markerSizePx + 2 * whiteBorderPx;  // 455 px

    // Словарь ArUco
    cv::Ptr<cv::aruco::Dictionary> dictionary =
        cv::aruco::getPredefinedDictionary(cv::aruco::DICT_6X6_250);

    // Проверка диапазона ID
    if (markerId < 0 || markerId >= dictionary->bytesList.rows) {
        std::cerr << "Invalid marker id: " << markerId
                  << ". Allowed range: [0, " << dictionary->bytesList.rows - 1 << "]\n";
        return 1;
    }

    // Генерация маркера
    cv::Mat markerImage;
    cv::aruco::drawMarker(dictionary, markerId, markerSizePx, markerImage, 1);

    // Итоговое изображение: белый фон
    cv::Mat outputImage(totalSizePx, totalSizePx, CV_8UC1, cv::Scalar(255));

    // Вставка маркера в центр
    cv::Rect roi(whiteBorderPx, whiteBorderPx, markerSizePx, markerSizePx);
    markerImage.copyTo(outputImage(roi));

    // Чёрная рамка толщиной 1 пиксель вокруг всей белой области
    cv::rectangle(
        outputImage,
        cv::Point(0, 0),
        cv::Point(totalSizePx - 1, totalSizePx - 1),
        cv::Scalar(0),
        1
    );

    // Сохранение
    if (!cv::imwrite(outputFile, outputImage)) {
        std::cerr << "Failed to save file: " << outputFile << "\n";
        return 1;
    }

    std::cout << "Marker " << markerId << " saved to " << outputFile << "\n";
    std::cout << "Dictionary: DICT_6X6_250\n";
    std::cout << "Marker size: " << markerSizePx << " x " << markerSizePx << " px\n";
    std::cout << "White border: " << whiteBorderPx << " px\n";
    std::cout << "Total image size: " << totalSizePx << " x " << totalSizePx << " px\n";

    return 0;
}
