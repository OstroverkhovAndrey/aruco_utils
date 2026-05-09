#include <opencv2/aruco/charuco.hpp>
#include <opencv2/highgui.hpp>
#include <opencv2/imgcodecs.hpp>
#include <iostream>

int main(int argc, char** argv) {
    // Параметры платы
    int squaresX = 5;          // количество квадратов по X
    int squaresY = 7;          // количество квадратов по Y
    float squareLength = 40;   // длина стороны квадрата в мм
    float markerLength = 30;   // длина стороны метки в мм

    // Вызов стандартного словаря
    cv::Ptr<cv::aruco::Dictionary> dictionary = cv::aruco::getPredefinedDictionary(cv::aruco::DICT_4X4_50);

    // Создание платы ChArUco
    cv::Ptr<cv::aruco::CharucoBoard> board =
        cv::aruco::CharucoBoard::create(squaresX, squaresY, squareLength, markerLength, dictionary);

    // Рисуем плату в изображение
    cv::Mat boardImage;
    int width = 600;
    int height = 900;
    board->draw(cv::Size(width, height), boardImage, 10, 1);

    // Сохраняем в файл
    cv::imwrite("charuco_board.png", boardImage);
    std::cout << "ChArUco board image saved: charuco_board.png" << std::endl;

    // Показываем изображение
    cv::imshow("ChArUco Board", boardImage);
    cv::waitKey(0);

    return 0;
}
