#include "reader.hpp"
#include <opencv2/barcode.hpp>
#include <opencv2/imgproc.hpp>
#include <opencv2/opencv.hpp>
#include <vector>
#include <string>

using namespace std;

vector<cv::Point2f> Reader::getBarcodeCorners(cv::Mat &img) {
    // get 4 corners of barcode using built-in method
        vector<cv::Point2f> points;
        detector.detect(img, points);
        if (points.size() == 0)
            throw out_of_range("barcode not found");
        
        return points;
}

cv::Rect Reader::getBarcodeRect(cv::Mat &img) {
    // returns largest possible area of barcode in cv::Rect form
    vector<cv::Point2f> points = getBarcodeCorners(img);

    //get leftmost / smallest x value between 2 leftside points && opposite on right
    float leftMost = (points[0].x < points[1].x) ? points[0].x : points[1].x;
    float rightMost = (points[2].x > points[3].x) ? points[2].x : points[3].x;
    float bottomMost = (points[0].y < points[3].y) ? points[3].y : points[0].y;

    cv::Point2f topLeft = points[1];
    // if righ y is higher, set upper left to that y
    topLeft.y = (points[2].y < topLeft.y) ? points[2].y : topLeft.y;
    topLeft.x = leftMost;

    cv::Rect crop(topLeft.x, topLeft.y, rightMost-leftMost, bottomMost- topLeft.y);
    return crop;
}

vector<cv::Point2f> Reader::getDimensions(cv::Mat &img) {
    vector<cv::Point2f> points{4};
    int width = img.cols;
    int height = img.rows;
    points[0] = cv::Point2f(0.0, height);
    points[1] = cv::Point2f(0.0, 0.0);
    points[2] = cv::Point2f(width, 0.0);
    points[3] = cv::Point2f(width, height);

    return points;
}

cv::Mat Reader::getJustBarcodeImg(cv:: Mat &img) {
    cv::Rect crop = getBarcodeRect(img);
    cv::Mat m = cv::Mat(img.clone()(crop));
    return m;
}

void Reader::drawRect(cv::Mat &img, cv::Rect rect) {
    cv::Scalar color{ 255 };
    cv::rectangle(img, rect, color, 5);
}

vector<string> Reader::getISBN(cv::Mat &img) {
    // assume all preprocessing and cropping has been done for img
    vector<cv::Point2f> points = getDimensions(img);
    vector<string> isbns{};
    vector<string> decoded_info{};
    vector<cv::barcode::BarcodeType> decoded_type;
    detector.decode(img, points, isbns, decoded_type);
    if (isbns.size() > 0 && isbns[0].size() > 0)
        return isbns;
    throw out_of_range("Barcode not readable");
}