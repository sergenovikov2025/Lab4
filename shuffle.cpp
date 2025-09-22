// Serge Novikov 9/20/2025 Lab 4

#define CATCH_CONFIG_MAIN
#include "catch.hpp"
#include <iostream>
#include <fstream>
#include <vector>
#include <random>
#include <algorithm>
#include <iomanip>
#include <regex>
#include <string>
using namespace std;

// Algorithm 1
vector<int> shuffle1(vector<int> array) {
    int n = array.size();
    vector<int> copy;
    random_device rd;
    mt19937 gen(rd());

    while (n > 0) {
        uniform_int_distribution<> dis(0, array.size() - 1);
        int i = dis(gen);
        if (array[i] != -1) {
            copy.push_back(array[i]);
            array[i] = -1;
            n--;
        }
    }
    return copy;
}

// Algorithm 2
vector<int> shuffle2(vector<int> array) {
    int n = array.size();
    vector<int> copy;
    random_device rd;
    mt19937 gen(rd());

    while (n > 0) {
        uniform_int_distribution<> dis(0, n - 1);
        int i = dis(gen);
        copy.push_back(array[i]);
        array.erase(array.begin() + i);
        n--;
    }
    return copy;
}

// Algorithm 3
vector<int> shuffle3(vector<int> array) {
    int m = array.size();
    random_device rd;
    mt19937 gen(rd());

    while (m > 0) {
        uniform_int_distribution<> dis(0, m - 1);
        int i = dis(gen);
        m--;
        int t = array[m];
        array[m] = array[i];
        array[i] = t;
    }
    return array;
}

// Input
const vector<vector<int>> testArrays = {
    vector<int>(1000, 1),
    vector<int>(5000, 1),
    vector<int>(10000, 1),
    vector<int>(25000, 1),
    vector<int>(50000, 1)
};

int main(int argc, char* argv[]) {
    ofstream outFile("catch2_results.txt");
    if (!outFile.is_open()) return 1;

    streambuf* oldCout = cout.rdbuf();
    cout.rdbuf(outFile.rdbuf());  // Print to file

    int result = Catch::Session().run(argc, argv);

    cout.rdbuf(oldCout);  // Print to PowerShell
    outFile.close();

    // Read data
    ifstream inFile("catch2_results.txt");
    if (!inFile.is_open()) return 1;

    vector<int> sizes;
    map<int,double> shuffle1Map, shuffle2Map, shuffle3Map;

    string line;
    regex headerRegex(R"(shuffle(\d+) size=(\d+))");
    regex timeRegex(R"((\d+\.?\d*)\s*(ns|us|ms|s))");
    smatch match;

    while (getline(inFile, line)) {
        if (regex_search(line, match, headerRegex)) {
            int shuffleNum = stoi(match[1].str());
            int size = stoi(match[2].str());

            if (find(sizes.begin(), sizes.end(), size) == sizes.end())
                sizes.push_back(size);

            if (getline(inFile, line) && regex_search(line, match, timeRegex)) {
                double value = stod(match[1].str());
                string unit = match[2].str();

                // In table use ms
                if (unit == "ns") value /= 1e6;
                else if (unit == "us") value /= 1e3;
                else if (unit == "s") value *= 1000;
                if (shuffleNum == 1) shuffle1Map[size] = value;
                else if (shuffleNum == 2) shuffle2Map[size] = value;
                else shuffle3Map[size] = value;
            }
        }
    }
    inFile.close();

    // Table
    cout << fixed << setprecision(6);
    cout << "\n" << setw(44) << "Shuffle Benchmark Mean Times (ms)" << "\n" << endl;
    cout << setw(12) << "Size"
         << setw(12) << "Shuffle1"
         << setw(12) << "Shuffle2"
         << setw(12) << "Shuffle3" << endl;

    for (int size : sizes) {
        cout << setw(12) << size
             << setw(12) << shuffle1Map[size]
             << setw(12) << shuffle2Map[size]
             << setw(12) << shuffle3Map[size] << endl;
    }
    return result;
}

// Catch2 benchmarks
TEST_CASE("shuffle1", "[benchmark]") {
    for (const auto& arr : testArrays) {
        string name = "shuffle1 size=" + to_string(arr.size());
        BENCHMARK(name.c_str()) { return shuffle1(arr); };
    }
}

TEST_CASE("shuffle2", "[benchmark]") {
    for (const auto& arr : testArrays) {
        string name = "shuffle2 size=" + to_string(arr.size());
        BENCHMARK(name.c_str()) { return shuffle2(arr); };
    }
}

TEST_CASE("shuffle3", "[benchmark]") {
    for (const auto& arr : testArrays) {
        string name = "shuffle3 size=" + to_string(arr.size());
        BENCHMARK(name.c_str()) { return shuffle3(arr); };
    }
}