#include <opencv2/opencv.hpp>
#include <opencv2/aruco.hpp>
#include <opencv2/aruco/charuco.hpp>
#include <iostream>
#include <fstream>

static bool readImageList(const std::string& filename, std::vector<std::string>& images)
{
    std::ifstream file(filename);
    if (!file.is_open()) {
        return false;
    }

    images.clear();
    std::string line;
    while (std::getline(file, line)) {
        if (!line.empty()) {
            images.push_back(line);
        }
    }

    return !images.empty();
}

int main(int argc, char** argv)
{
    if (argc < 2) {
        std::cout << "Usage: " << argv[0] << " image_list.txt\n";
        return 1;
    }

    // Параметры доски
    const int squaresX = 5;
    const int squaresY = 7;
    const float squareLength = 0.04; // м
    const float markerLength = 0.02; // м

    auto dictionary = cv::aruco::getPredefinedDictionary(cv::aruco::DICT_6X6_250);

    cv::Ptr<cv::aruco::CharucoBoard> board =
        cv::aruco::CharucoBoard::create(
            squaresX,
            squaresY,
            squareLength,
            markerLength,
            dictionary);

    auto detectorParams = cv::aruco::DetectorParameters::create();

    std::vector<std::string> imageFiles;
    if (!readImageList(argv[1], imageFiles)) {
        std::cerr << "Failed to read image list from " << argv[1] << "\n";
        return 1;
    }

    std::vector<cv::Mat> allCharucoCorners;
    std::vector<cv::Mat> allCharucoIds;

    cv::Size imageSize;
    int usedFrames = 0;

    for (const auto& filename : imageFiles) {
        cv::Mat image = cv::imread(filename);
        if (image.empty()) {
            std::cerr << "Cannot read image: " << filename << "\n";
            continue;
        }

        if (imageSize == cv::Size()) {
            imageSize = image.size();
        }

        std::vector<int> markerIds;
        std::vector<std::vector<cv::Point2f>> markerCorners, rejected;

        cv::aruco::detectMarkers(image, dictionary, markerCorners, markerIds, detectorParams, rejected);

        if (markerIds.empty()) {
            std::cout << "No markers in " << filename << "\n";
            continue;
        }

        cv::Mat charucoCorners, charucoIds;
        cv::aruco::interpolateCornersCharuco(
            markerCorners,
            markerIds,
            image,
            board,
            charucoCorners,
            charucoIds);

        // Нужно хотя бы несколько углов
        if (charucoIds.total() < 4) {
            std::cout << "Not enough ChArUco corners in " << filename << "\n";
            continue;
        }

        allCharucoCorners.push_back(charucoCorners);
        allCharucoIds.push_back(charucoIds);
        usedFrames++;

        // Для контроля визуализация
        cv::Mat vis = image.clone();
        cv::aruco::drawDetectedMarkers(vis, markerCorners, markerIds);
        cv::aruco::drawDetectedCornersCharuco(vis, charucoCorners, charucoIds);
        cv::imshow("charuco detections", vis);
        cv::waitKey(50);
    }

    if (usedFrames < 5) {
        std::cerr << "Not enough valid frames for calibration\n";
        return 1;
    }

    cv::Mat cameraMatrix = cv::Mat::eye(3, 3, CV_64F);
    cv::Mat distCoeffs = cv::Mat::zeros(8, 1, CV_64F);
    std::vector<cv::Mat> rvecs, tvecs;

    double reprojectionError = cv::aruco::calibrateCameraCharuco(
        allCharucoCorners,
        allCharucoIds,
        board,
        imageSize,
        cameraMatrix,
        distCoeffs,
        rvecs,
        tvecs);

    std::cout << "\nCalibration finished\n";
    std::cout << "Used frames: " << usedFrames << "\n";
    std::cout << "Reprojection error: " << reprojectionError << "\n";
    std::cout << "Camera matrix:\n" << cameraMatrix << "\n";
    std::cout << "Distortion coeffs:\n" << distCoeffs << "\n";

    // Сохраняем
    cv::FileStorage fs("camera_calibration_charuco.yaml", cv::FileStorage::WRITE);
    fs << "image_width" << imageSize.width;
    fs << "image_height" << imageSize.height;
    fs << "camera_matrix" << cameraMatrix;
    fs << "distortion_coefficients" << distCoeffs;
    fs << "reprojection_error" << reprojectionError;
    fs.release();

    std::cout << "Saved calibration to camera_calibration_charuco.yaml\n";

    return 0;
}
