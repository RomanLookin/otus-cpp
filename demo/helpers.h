#include <istream>
#include <string>

#include <Eigen/Dense>

//#include <mnist/classifier.h>
#include "../include/classifier.h"

namespace mnist{

Eigen::MatrixXf read_mat_from_stream(size_t rows, size_t cols, std::istream& );

Eigen::MatrixXf read_mat_from_file(size_t rows, size_t cols, const std::string&);

bool read_features(std::istream& stream, mnist::Classifier::features_t& features);
bool read_features2(std::istream& stream, mnist::Classifier::features_t& features, size_t& y_true);

std::vector<float> read_vector(std::istream&);

}
