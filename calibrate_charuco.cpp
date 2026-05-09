#include <opencv2/aruco/charuco.hpp>
#include <opencv2/highgui.hpp>
#include <opencv2/imgcodecs.hpp>
#include <opencv2/calib3d.hpp>
#include <opencv2/imgproc.hpp>
#include <iostream>
#include <vector>
#include <string>
#include <filesystem>
namespace fs = std::filesystem;

int main(int argc, char **argv) {
    if (argc < 2) {
        std::cout << "Usage: ./calibrate_charuco <images_folder>" << std::endl;
        return 0;
    }
    std::string folder = argv[1];

    // Параметры платы
    int squaresX = 5, squaresY = 7;
    float squareLength = 40, markerLength = 30;
    cv::Ptr<cv::aruco::Dictionary> dictionary =
        cv::aruco::getPredefinedDictionary(cv::aruco::DICT_4X4_50);

    cv::Ptr<cv::aruco::CharucoBoard> board =
        cv::aruco::CharucoBoard::create(squaresX, squaresY, squareLength, markerLength, dictionary);

    std::vector<std::vector<cv::Point2f>> allCharucoCorners;
    std::vector<std::vector<int>> allCharucoIds;
    cv::Size img_size;

    // Чтение всех изображений из папки
    for (const auto & entry : fs::directory_iterator(folder)) {
        cv::Mat image = cv::imread(entry.path().string());
        if (image.empty()) continue;
        img_size = image.size();

        std::vector<int> markerIds;
        std::vector<std::vector<cv::Point2f>> markerCorners;
        cv::aruco::detectMarkers(image, dictionary, markerCorners, markerIds);

        if(markerIds.size() > 0) {
            std::vector<cv::Point2f> charucoCorners;
            std::vector<int> charucoIds;
            cv::aruco::interpolateCornersCharuco(markerCorners, markerIds, image, board,
                                                 charucoCorners, charucoIds);

            if(charucoIds.size() > 3) {
                allCharucoCorners.push_back(charucoCorners);
                allCharucoIds.push_back(charucoIds);
            }
        }
    }

    if (allCharucoCorners.empty()) {
        std::cout << "Not enough captures for calibration" << std::endl;
        return 0;
    }

    // Калибровка
    cv::Mat cameraMatrix, distCoeffs;
    std::vector<cv::Mat> rvecs, tvecs;

    double rms = cv::aruco::calibrateCameraCharuco(
        allCharucoCorners,
        allCharucoIds,
        board,
        img_size,
        cameraMatrix,
        distCoeffs,
        rvecs,
        tvecs);

    std::cout << "RMS: " << rms << std::endl;
    std::cout << "Camera Matrix: \n" << cameraMatrix << std::endl;
    std::cout << "Distortion Coefficients: \n" << distCoeffs << std::endl;

    // Можно сохранить результат
    cv::FileStorage fs("calibration.yml", cv::FileStorage::WRITE);
    fs << "camera_matrix" << cameraMatrix;
    fs << "distortion_coefficients" << distCoeffs;
    fs.release();
    std::cout << "Calibration saved to calibration.yml" << std::endl;

    return 0;
}
