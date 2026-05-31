#include <iostream>
#include "otsu.hpp"

int main(int argc, char** argv) {
    if (argc != 2) {
        std::cout << "Uso: ./otsu_demo <ruta_a_la_imagen>" << std::endl;
        return -1;
    }

    cv::Mat image = cv::imread(argv[1], cv::IMREAD_GRAYSCALE);
    if (image.empty()) {
        std::cerr << "Error: No se pudo leer la imagen." << std::endl;
        return -1;
    }

    int threshold1 = OtsuThresholding::calculateThresholdWithinClassVariance(image);
    std::cout << "Umbral (Minimizar Varianza Intra-clase): " << threshold1 << std::endl;

    int threshold2 = OtsuThresholding::calculateThresholdBetweenClassVariance(image);
    std::cout << "Umbral (Maximizar Varianza Entre-clases): " << threshold2 << std::endl;

    cv::Mat result1 = OtsuThresholding::applyThreshold(image, threshold1);
    cv::Mat result2 = OtsuThresholding::applyThreshold(image, threshold2);
    
    cv::Mat result_cv;
    double threshold_cv = cv::threshold(image, result_cv, 0, 255, cv::THRESH_BINARY | cv::THRESH_OTSU);
    std::cout << "Umbral (Implementación interna de OpenCV): " << threshold_cv << std::endl;

    cv::imwrite("resultado_intra_clase.png", result1);
    cv::imwrite("resultado_entre_clases.png", result2);
    cv::imwrite("resultado_opencv.png", result_cv);

    std::cout << "Resultados guardados exitosamente en el directorio actual." << std::endl;

    return 0;
}
