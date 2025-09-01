#include <iostream>
#include <vector>
#include <string>
#include <map>
#include <cmath>
#include <iomanip>
#include <algorithm>
#include <sstream>

using namespace std;

// Function to convert a number from any base to decimal using double for large numbers
double baseToDecimal(const string& value, int base) {
    double result = 0;
    double power = 1;
    
    // Process from right to left
    for (int i = value.length() - 1; i >= 0; i--) {
        char digit = value[i];
        int digitValue;
        
        if (digit >= '0' && digit <= '9') {
            digitValue = digit - '0';
        } else if (digit >= 'a' && digit <= 'z') {
            digitValue = digit - 'a' + 10;
        } else if (digit >= 'A' && digit <= 'Z') {
            digitValue = digit - 'A' + 10;
        } else {
            continue; // Skip invalid characters
        }
        
        if (digitValue >= base) {
            continue; // Skip invalid digits for this base
        }
        
        result += digitValue * power;
        power *= base;
    }
    
    return result;
}

// Function to perform Lagrange interpolation and find the constant term
double lagrangeInterpolation(vector<pair<double, double>>& points, int k) {
    // We want to find f(0), which is the constant term
    double result = 0;
    
    for (int i = 0; i < k; i++) {
        double xi = points[i].first;
        double yi = points[i].second;
        
        // Calculate the Lagrange basis polynomial Li(0)
        double numerator = 1;
        double denominator = 1;
        
        for (int j = 0; j < k; j++) {
            if (i != j) {
                double xj = points[j].first;
                numerator *= (0 - xj);  // We're evaluating at x=0
                denominator *= (xi - xj);
            }
        }
        
        // Add yi * Li(0) to the result
        result += yi * numerator / denominator;
    }
    
    return result;
}

// Function to parse JSON manually (simplified for this specific format)
map<string, string> parseSimpleJSON(const string& jsonStr) {
    map<string, string> result;
    
    // This is a very basic JSON parser for the specific format we expect
    // In a real implementation, you'd want to use a proper JSON library
    
    size_t pos = 0;
    while (pos < jsonStr.length()) {
        // Find the next key-value pair
        size_t keyStart = jsonStr.find('"', pos);
        if (keyStart == string::npos) break;
        
        size_t keyEnd = jsonStr.find('"', keyStart + 1);
        if (keyEnd == string::npos) break;
        
        string key = jsonStr.substr(keyStart + 1, keyEnd - keyStart - 1);
        
        size_t valueStart = jsonStr.find('"', keyEnd + 1);
        if (valueStart == string::npos) break;
        
        size_t valueEnd = jsonStr.find('"', valueStart + 1);
        if (valueEnd == string::npos) break;
        
        string value = jsonStr.substr(valueStart + 1, valueEnd - valueStart - 1);
        
        result[key] = value;
        pos = valueEnd + 1;
    }
    
    return result;
}

// Function to solve polynomial interpolation problem
double solveShamirSecret(int n, int k, vector<pair<int, pair<int, string>>>& roots) {
    vector<pair<double, double>> points;
    
    // Convert all roots to decimal points
    for (auto& root : roots) {
        int x = root.first;
        int base = root.second.first;
        string value = root.second.second;
        double y = baseToDecimal(value, base);
        points.push_back({x, y});
    }
    
    // Use first k points for interpolation (we only need k points minimum)
    vector<pair<double, double>> selectedPoints(points.begin(), points.begin() + min(k, (int)points.size()));
    
    // Perform Lagrange interpolation to find f(0) (the constant term)
    return lagrangeInterpolation(selectedPoints, min(k, (int)selectedPoints.size()));
}

int main() {
    // For testing, let's implement both test cases
    
    // Test Case 1
    cout << "=== Test Case 1 ===" << endl;
    
    vector<pair<double, double>> points1;
    
    // Convert each root to decimal
    // Root 1: base 10, value "4" -> (1, 4)
    points1.push_back({1, baseToDecimal("4", 10)});
    
    // Root 2: base 2, value "111" -> (2, 7)
    points1.push_back({2, baseToDecimal("111", 2)});
    
    // Root 3: base 10, value "12" -> (3, 12)
    points1.push_back({3, baseToDecimal("12", 10)});
    
    // Root 6: base 4, value "213" -> (6, 39)
    points1.push_back({6, baseToDecimal("213", 4)});
    
    cout << "Points for Test Case 1:" << endl;
    for (auto& point : points1) {
        cout << "(" << point.first << ", " << point.second << ")" << endl;
    }
    
    // Use k=3 minimum points for interpolation
    int k1 = 3;
    vector<pair<double, double>> selectedPoints1(points1.begin(), points1.begin() + k1);
    
    double result1 = lagrangeInterpolation(selectedPoints1, k1);
    cout << "Constant term (secret): " << fixed << setprecision(0) << result1 << endl << endl;
    
    // Test Case 2
    cout << "=== Test Case 2 ===" << endl;
    
    vector<pair<double, double>> points2;
    
    // Convert each root to decimal
    points2.push_back({1, baseToDecimal("13444211440455345511", 6)});
    points2.push_back({2, baseToDecimal("aed7015a346d635", 15)});
    points2.push_back({3, baseToDecimal("6aeeb69631c227c", 15)});
    points2.push_back({4, baseToDecimal("e1b5e05623d881f", 16)});
    points2.push_back({5, baseToDecimal("316034514573652620673", 8)});
    points2.push_back({6, baseToDecimal("2122212201122002221120200210011020220200", 3)});
    points2.push_back({7, baseToDecimal("20120221122211000100210021102001201112121", 3)});
    points2.push_back({8, baseToDecimal("20220554335330240002224253", 6)});
    points2.push_back({9, baseToDecimal("45153788322a1255483", 12)});
    points2.push_back({10, baseToDecimal("1101613130313526312514143", 7)});
    
    cout << "Points for Test Case 2:" << endl;
    for (int i = 0; i < min(5, (int)points2.size()); i++) {
        cout << "(" << points2[i].first << ", " << scientific << setprecision(3) << points2[i].second << ")" << endl;
    }
    cout << "... (showing first 5 points)" << endl;
    
    // Use k=7 minimum points for interpolation
    int k2 = 7;
    vector<pair<double, double>> selectedPoints2(points2.begin(), points2.begin() + k2);
    
    double result2 = lagrangeInterpolation(selectedPoints2, k2);
    cout << "Constant term (secret): " << fixed << setprecision(0) << result2 << endl;
    
    return 0;
}