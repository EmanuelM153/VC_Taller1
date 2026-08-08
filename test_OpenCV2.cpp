#include "opencv2/highgui.hpp"
#include "opencv2/videoio.hpp"
#include <iostream>

#include <opencv2/opencv.hpp>

int main() {
    constexpr int frameWidth = 640;
    constexpr int frameHeight = 480;
    int initial_brightness = 0;

    cv::VideoCapture cap(0, cv::CAP_V4L);
    if (!cap.isOpened()) {
        std::cerr << "Error: could not open camera 0.\n";
        return 1;
    }

    cap.set(cv::CAP_PROP_FRAME_WIDTH, frameWidth);
    cap.set(cv::CAP_PROP_FRAME_HEIGHT, frameHeight);
    cap.set(cv::CAP_PROP_BRIGHTNESS, initial_brightness);

    cv::Mat img;
    cv::Mat img_converted;

    int beta = 0;
    int alpha = 1;
    std::cout << "Alpha: " << alpha << "\n";
    std::cout << "Beta: " << beta << "\n";
    while (true) {
        if (!cap.read(img) || img.empty()) {
            std::cerr << "Error: could not read a frame from the camera.\n";
            break;
        }

        int key = cv::waitKey(1) & 0xFF;
        if (key == 's') {
            beta += 8;
            std::cout << "Alpha: " << alpha << "\n";
            std::cout << "Beta: " << beta << "\n";
        } else if (key == 'a') {
            beta -= 8;
            std::cout << "Alpha: " << alpha << "\n";
            std::cout << "Beta: " << beta << "\n";
        } else if (key == 'w') {
            alpha += 1;
            std::cout << "Alpha: " << alpha << "\n";
            std::cout << "Beta: " << beta << "\n";
        } else if (key == 'r') {
            alpha -= 1;
            std::cout << "Alpha: " << alpha << "\n";
            std::cout << "Beta: " << beta << "\n";
        } else if (key == 'q') {
            break;
        }

        img.convertTo(img_converted, -1, alpha, beta);
        cv::imshow("Result", img_converted);
    }

    cap.release();
    cv::destroyAllWindows();
    return 0;
}
