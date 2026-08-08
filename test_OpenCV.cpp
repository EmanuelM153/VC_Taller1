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
    std::cout << "Brillo: " << initial_brightness << "\n";
    while (true) {
        if (!cap.read(img) || img.empty()) {
            std::cerr << "Error: could not read a frame from the camera.\n";
            break;
        }

        cv::imshow("Result", img);

        int key = cv::waitKey(1) & 0xFF;
        if (key == 'n') {
            initial_brightness -= 8;
            cap.set(cv::CAP_PROP_BRIGHTNESS, initial_brightness);
            std::cout << "Brillo: " << initial_brightness << "\n";
        } else if (key == 'p') {
            initial_brightness += 8;
            cap.set(cv::CAP_PROP_BRIGHTNESS, initial_brightness);
            std::cout << "Brillo: " << initial_brightness << "\n";
        } else if (key == 'q'){
            break;
        }
    }

    cap.release();
    cv::destroyAllWindows();
    return 0;
}
