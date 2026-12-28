#include "helpers.h"

#include <fstream>
#include <sstream>
#include <iterator>

namespace mnist {

Eigen::MatrixXf read_mat_from_stream(size_t rows, size_t cols, std::istream& stream) {
    Eigen::MatrixXf res(rows, cols);
    for (size_t i = 0; i < rows; ++i) {
        for (size_t j = 0; j < cols; ++j) {
            float val;
            stream >> val;
            res(i, j) = val;
        }
    }
    return res;
}

Eigen::MatrixXf read_mat_from_file(size_t rows, size_t cols, const std::string& filepath) {
    std::ifstream stream{filepath};
    return read_mat_from_stream(rows, cols, stream);
}

bool read_features(std::istream& stream, Classifier::features_t& features) {
    std::string line;
    std::getline(stream, line);

    features.clear();
    std::istringstream linestream{line};
    std::string token;
    //double value;
    //while (linestream >> value) {
    while (std::getline(linestream, token, ',')) {
        //features.push_back(value);
        try {
            features.push_back(std::stod(token));
        }
        catch (const std::invalid_argument& e) {
                //std::cerr << "Ошибка формата: '" << input << "' не является числом." << std::endl;
                break;
        }
        catch (const std::out_of_range& e) {
                //std::cerr << "Число вне диапазона типа double: " << e.what() << std::endl;
                break;
        }
        catch (...) {
                //std::cerr << "Неизвестная ошибка при преобразовании." << std::endl;
                break;
        }
    }
    return stream.good();
}

bool read_features2(std::istream& stream, mnist::Classifier::features_t& features, size_t& y_true)
{
    std::string line;
    std::getline(stream, line);

    features.clear();
    std::istringstream linestream{line};
    std::string token;

    std::getline(linestream, token, ',');
    try {
        y_true = std::stod(token);
    }
    catch (const std::invalid_argument& e) {
            //std::cerr << "Ошибка формата: '" << input << "' не является числом." << std::endl;
          return stream.good();
    }
    catch (const std::out_of_range& e) {
            //std::cerr << "Число вне диапазона типа double: " << e.what() << std::endl;
          return stream.good();
    }
    catch (...) {
            //std::cerr << "Неизвестная ошибка при преобразовании." << std::endl;
          return stream.good();
    }
    //double value;
    //while (linestream >> value) {
    while (std::getline(linestream, token, ',')) {
        //features.push_back(value);
        try {
            features.push_back(std::stod(token));
        }
        catch (const std::invalid_argument& e) {
                //std::cerr << "Ошибка формата: '" << input << "' не является числом." << std::endl;
                break;
        }
        catch (const std::out_of_range& e) {
                //std::cerr << "Число вне диапазона типа double: " << e.what() << std::endl;
                break;
        }
        catch (...) {
                //std::cerr << "Неизвестная ошибка при преобразовании." << std::endl;
                break;
        }
    }
    return stream.good();
}

std::vector<float> read_vector(std::istream& stream) {
    std::vector<float> result;

    std::copy(std::istream_iterator<float>(stream),
              std::istream_iterator<float>(),
              std::back_inserter(result));
    return result;
}

}
