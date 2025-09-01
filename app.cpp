#include <iostream>
#include <fstream>
#include <vector>
#include <string>
#include "json.hpp"

struct DataPoint {
    int x_coord;
    int y_value;
};

int decode_base(const std::string& num_str, int base) {
    int total = 0;
    for (char digit : num_str) {
        total = base * total + (digit - '0');
    }
    return total;
}

int main() {
    std::ifstream jsonfile("testcase.json");
    if (!jsonfile) {
        std::cerr << "Error: Unable to open testcase.json\n";
        return 1;
    }

    nlohmann::json json_data;
    jsonfile >> json_data;
    jsonfile.close();

    int num_points = json_data["keys"]["n"];
    int root_k = json_data["keys"]["k"];
    std::vector<DataPoint> decoded_points;

    for (const auto& element : json_data.items()) {
        if (element.key() == "keys") continue;
        int base_val = std::stoi(element.value()["base"].get<std::string>());
        std::string val = element.value()["value"].get<std::string>();
        int output = decode_base(val, base_val);
        int x_val = std::stoi(element.key());
        decoded_points.push_back({x_val, output});
    }

    std::cout << "Points decoded from JSON:\n";
    for (const auto& p : decoded_points) {
        std::cout << "[x=" << p.x_coord << ", y=" << p.y_value << "]\n";
    }

    if (decoded_points.size() < 2) {
        std::cerr << "Insufficient points for quadratic fit.\n";
        return 2;
    }

    // Select first two distinct points, third is at root_k (y=0 as per problem format)
    DataPoint ptA, ptB;
    bool found = false;
    for (const auto& dp : decoded_points) {
        if (dp.x_coord == root_k) continue;
        if (!found) { ptA = dp; found = true; }
        else { ptB = dp; break; }
    }
    DataPoint ptRoot = {root_k, 0};

    std::cout << "\nUsing these coordinates:\n";
    std::cout << ptA.x_coord << "," << ptA.y_value << "\n";
    std::cout << ptB.x_coord << "," << ptB.y_value << "\n";
    std::cout << ptRoot.x_coord << "," << ptRoot.y_value << " (root)\n";

    double matrix[3][4] = {
        {static_cast<double>(ptA.x_coord) * ptA.x_coord, static_cast<double>(ptA.x_coord), 1.0, static_cast<double>(ptA.y_value)},
        {static_cast<double>(ptB.x_coord) * ptB.x_coord, static_cast<double>(ptB.x_coord), 1.0, static_cast<double>(ptB.y_value)},
        {static_cast<double>(ptRoot.x_coord) * ptRoot.x_coord, static_cast<double>(ptRoot.x_coord), 1.0, static_cast<double>(ptRoot.y_value)}
    };

    // Perform Gaussian elimination
    for (int i = 0; i < 3; ++i) {
        double pivot = matrix[i][i];
        for (int j = i; j < 4; ++j) matrix[i][j] /= pivot;
        for (int m = i + 1; m < 3; ++m) {
            double multiplier = matrix[m][i];
            for (int n = i; n < 4; ++n)
                matrix[m][n] -= multiplier * matrix[i][n];
        }
    }
    // Backward substitution
    for (int i = 2; i >= 0; --i) {
        for (int m = i + 1; m < 3; ++m) {
            matrix[i][3] -= matrix[i][m] * matrix[m][3];
        }
    }

    double coeff_a = matrix[0][3];
    double coeff_b = matrix[1][3];
    double coeff_c = matrix[2][3];

    std::cout << "\nQuadratic equation coefficients:\n";
    std::cout << "a: " << coeff_a << "\n";
    std::cout << "b: " << coeff_b << "\n";
    std::cout << "c: " << coeff_c << " [This is the constant]\n";

    return 0;
}
