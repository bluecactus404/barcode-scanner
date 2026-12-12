#include "reader.hpp"
#include <opencv2/barcode.hpp>
#include <opencv2/imgproc.hpp>
//#include <opencv2/imgproc/imgproc.hpp>
#include <opencv2/opencv.hpp>
#include <vector>
#include <string>
#include <iostream>

using namespace std;


cv::Mat Reader::preprocessImage(cv::Mat &img) {
    cv::Mat processed; // = img.clone();
    cv::cvtColor(img, processed, cv::COLOR_BGR2GRAY);
    // cv::GaussianBlur(img, processed, cv::Size(0, 0), 10.0);
    // cv::addWeighted(img, 5.0, processed, -4.0, 0, processed);
    return processed;
}



vector<cv::Point2f> Reader::getBarcodeCorners(cv::Mat &img) {
    // get 4 corners of barcode using built-in method
        vector<cv::Point2f> points;
        detector.detect(img, points);
        // if (points.size() == 4)
        //     cout << "BARCODE DETECTED" << endl;
        for (cv::Point2f &p : points) {
            if (p.x < 0 || p.y < 0)
                return vector<cv::Point2f>();
        }
        return points;
}

cv::Rect Reader::getBarcodeRect(vector<cv::Point2f> points) { 
    // returns largest possible area of barcode in cv::Rect form
    if (points.size() != 4) cout << "points does not have 4" << endl;
    //get leftmost / smallest x value between 2 leftside points && opposite on right
    float leftMost = (points[0].x < points[1].x) ? points[0].x : points[1].x;
    float rightMost = (points[2].x > points[3].x) ? points[2].x : points[3].x;
    float bottomMost = (points[0].y < points[3].y) ? points[3].y : points[0].y;

    cv::Point2f topLeft = points[1];
    // if righ y is higher, set upper left to that y
    topLeft.y = (points[2].y < topLeft.y) ? points[2].y : topLeft.y;
    topLeft.x = leftMost;

    float width = rightMost - leftMost;
    float height = bottomMost - topLeft.y;

    if (width < 0 || height < 0 || topLeft.x < 0 || topLeft.y < 0){
        cout << "err on bounding rectangle" << endl;
    }

    cv::Rect crop(topLeft.x, topLeft.y, width, height);
    return crop;
}

vector<cv::Point2f> Reader::getDimensions(cv::Mat &img) {
    vector<cv::Point2f> points{4};
    int width = img.cols;
    int height = img.rows;
    if (width < 5 || height < 5) {
        cout << "img is not large enough";
        cout << "width, height" << width << " " << height << endl;
    }
    points[0] = cv::Point2f(0.0, height);
    points[1] = cv::Point2f(0.0, 0.0);
    points[2] = cv::Point2f(width, 0.0);
    points[3] = cv::Point2f(width, height);

    return points;
}

cv::Mat Reader::getJustBarcodeImg(cv:: Mat &img, cv::Rect &crop) {
    cv::Mat m;
    try {
        m = img.clone()(crop);
    } catch (cv::Exception e) {
        //cout << "FAILED TO CROP IMG TO JUST BARCODE: " << e.what() << endl;
        return img.clone();
    }
    
    return m;
}

vector<BarcodeObj> Reader::getVidBarcodes(cv::VideoCapture &cap) {
    vector<BarcodeObj> barcodes;
    int count = 0;
    cv::Mat frame;
    cap >> frame;
    int max_entries = 10;
    while (cap.read(frame) && !frame.empty() && max_entries > 0) {
        bool ok = false;
        BarcodeObj b{};

        if(getBarcodeObj(frame, b)) {
            barcodes.push_back(b);
            --max_entries;
        }
        
    }
    return barcodes;
}

bool Reader::getBarcodeObj(cv::Mat &img, BarcodeObj &b) {
        cv::Mat processed = preprocessImage(img);

        // gets barcode general area
        vector<cv::Point2f> points = getBarcodeCorners(processed);
        if (points.size() != 4) return false;



        cv::Rect rect = getBarcodeRect(points);
        

        vector<cv::barcode::BarcodeType> bar_type{};
        cv::Mat just_barcode = getJustBarcodeImg(processed, rect);

        if (points.size() != 4) return false;

        vector<string> isbns = getISBN(just_barcode, bar_type);

        if(isbns.size() == 0 || isbns[0].size() == 0) return false;

        b.img = img.clone();
        b.isbn = isbns[0];
        b.rect = rect;
        b.points = points;
        b.barcode_type = bar_type[0];
        return true;
}




void Reader::drawRect(cv::Mat &img, cv::Rect rect) {
    cv::Scalar color{ 255 };
    cv::rectangle(img, rect, color, 5);
}

vector<string> Reader::getISBN(cv::Mat &img, vector<cv::barcode::BarcodeType> &bar_type) {
    // img passed is cropped barcode already
    vector<cv::Point2f> points = getDimensions(img);
    vector<cv::String> info{};
    detector.decode(img, points, info, bar_type);
    // if (info.size() != 0 && info[0].size() != 0)
    //     cout << "ISBN FOUND" << endl;
    vector<string> isbns{};
    for (auto s : info) {
        // cout << string(s) << endl;
        
        isbns.push_back(string(s));
    }
    return isbns;
    
}