#include "reader.hpp"
#include <opencv2/barcode.hpp>
#include <opencv2/opencv.hpp>
#include <vector>
#include <string>

using namespace std;

vector<cv::Point2f> Reader::getBarcodeCorners(cv::Mat &img) {
        vector<cv::Point2f> points;
        detector.detect(img, points);
        if (points.size() == 0)
            throw "Barcode not found";

        return points;
}

string Reader::getISBN(cv::Mat &img, vector<cv::Point2f> points) {
    // assume all preprocessing and cropping has been done for img
    vector<string> isbns{};
    vector<string> decoded_info{};
    vector<cv::barcode::BarcodeType> decoded_type;
    detector.decode(img, points, isbns, decoded_type);
    if (isbns.size() > 0)
        return isbns[0];
    throw "Barcode not readable";
}


