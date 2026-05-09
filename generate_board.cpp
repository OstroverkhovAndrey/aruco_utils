#include <opencv2/opencv.hpp>
#include <opencv2/aruco/charuco.hpp>
#include <iostream>

int main(int argc, char** argv)
{
    // Параметры доски
    const int squaresX = 5;          // число клеток по ширине
    const int squaresY = 7;          // число клеток по высоте
    const float squareLength = 0.04; // длина клетки, м
    const float markerLength = 0.02; // длина маркера, м

    const int outWidth = 2000;
    const int outHeight = 2800;
    const int marginSize = 20;
    const int borderBits = 1;

    auto dictionary = cv::aruco::getPredefinedDictionary(cv::aruco::DICT_6X6_250);

    cv::Ptr<cv::aruco::CharucoBoard> board =
        cv::aruco::CharucoBoard::create(
            squaresX,
            squaresY,
            squareLength,
            markerLength,
            dictionary);

    cv::Mat boardImage;
    board->draw(cv::Size(outWidth, outHeight), boardImage, marginSize, borderBits);

    const std::string outputFile = "charuco_board.png";
    if (!cv::imwrite(outputFile, boardImage)) {
        std::cerr << "Failed to save board image\n";
        return 1;
    }

    std::cout << "ChArUco board saved to " << outputFile << std::endl;
    std::cout << "squaresX = " << squaresX << ", squaresY = " << squaresY << std::endl;
    std::cout << "squareLength = " << squareLength << " m\n";
    std::cout << "markerLength = " << markerLength << " m\n";

    return 0;
}
