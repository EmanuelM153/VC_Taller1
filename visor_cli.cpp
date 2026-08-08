#include <opencv2/core.hpp>
#include <opencv2/highgui.hpp>
#include <opencv2/imgcodecs.hpp>
#include <opencv2/imgproc.hpp>

#include <filesystem>
#include <iostream>
#include <stdexcept>
#include <string>

namespace fs = std::filesystem;

std::string mat_type(const cv::Mat& image) {
    const int depth = image.depth();
    const char* depth_name = "User";

    switch (depth) {
        case CV_8U: depth_name = "8U"; break;
        case CV_8S: depth_name = "8S"; break;
        case CV_16U: depth_name = "16U"; break;
        case CV_16S: depth_name = "16S"; break;
        case CV_32S: depth_name = "32S"; break;
        case CV_32F: depth_name = "32F"; break;
        case CV_64F: depth_name = "64F"; break;
        default: break;
    }

    return std::string(depth_name) + "C" + std::to_string(image.channels());
}

int main(int argc, char* argv[]) {
    if (argc < 3 || argc > 4) {
        std::cerr
            << "Uso: visor_cli <entrada> <salida> [--no-gui]\n";
        return 2;
    }

    try {
        const fs::path input_path(argv[1]);
        const fs::path output_path(argv[2]);

        const bool no_gui = argc == 4;

        const cv::Mat input = cv::imread(
            input_path.string(),
            cv::IMREAD_COLOR
        );
        if (input.empty()) {
            throw std::runtime_error(
                "No se pudo leer la imagen: " + input_path.string()
            );
        }

        std::cout << "Entrada: " << fs::absolute(input_path) << '\n'
                  << "Matriz: " << input.rows << " x " << input.cols
                  << ", tipo=" << mat_type(input)
                  << ", canales=" << input.channels() << '\n';

        cv::Mat output = input.clone();
        cv::cvtColor(input, output, cv::COLOR_BGR2GRAY);

        if (!output_path.parent_path().empty()) {
            fs::create_directories(output_path.parent_path());
        }

        cv::imwrite(output_path.string(), output);

        if (!no_gui) {
            cv::imshow("Entrada", input);
            cv::imshow("Salida", output);
            cv::waitKey(0);
        }

        std::cout << "Salida: " << fs::absolute(output_path) << '\n';
        return 0;
    } catch (const cv::Exception& error) {
        std::cerr << "Error de OpenCV: " << error.what() << '\n';
        return 4;
    } catch (const std::exception& error) {
        std::cerr << "Error: " << error.what() << '\n';
        return 5;
    }
}
