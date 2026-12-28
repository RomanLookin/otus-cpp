#include <iostream>
#include <fstream>

#include <Eigen/Dense>

//#include <mnist/mlp_classifier.h>
#include "include/mlp_classifier.h"

#include "demo/helpers.h"

using namespace std;


const size_t input_dim = 784;
const size_t hidden_dim = 128;
const size_t output_dim = 10;

using namespace mnist;

double accuracy(const std::vector<int>& y_true, const std::vector<int>& y_pred) {
    if (y_true.size() != y_pred.size()) return 0.0;

    int correct = 0;
    for (size_t i = 0; i < y_true.size(); ++i) {
        if (y_true[i] == y_pred[i]) {
            ++correct;
        }
    }

    return static_cast<double>(correct) / y_true.size() * 100.0;
}

int main(int argc, char* argv[])
{

    if(argc != 4){
        cout << "too many arguments. Need w1, w2 and mnistClasses" << endl;
        return 0;
    }


    auto w1 = read_mat_from_file(input_dim, hidden_dim, "./"+std::string(argv[1]));
    auto w2 = read_mat_from_file(hidden_dim, output_dim, "./"+std::string(argv[2]));
    std::ifstream test_data{"./"+std::string(argv[3])};//test_mnist_mlp_classes.txt"};_head10_2



    if (!test_data.is_open()) {
        std::cerr << "Не удалось открыть файл!" << std::endl;
        return 1;
    }
    auto clf = MlpClassifier{w1.transpose(), w2.transpose()};

    auto features = MlpClassifier::features_t{};


    
    std::vector<int> vec_ytrue, vec_ypred;

    std::string line;
    std::getline(test_data, line);

    
    for (;;) {
    
        size_t y_true;
        
        if (!read_features2(test_data, features, y_true)) {
            break;
        }
        vec_ytrue.push_back(y_true);
        auto y_pred = clf.predict(features);
        vec_ypred.push_back(y_pred);
        
    }
    
    cout << "acc=" << accuracy(vec_ytrue, vec_ypred) << " %" << endl;
    return 0;
}
