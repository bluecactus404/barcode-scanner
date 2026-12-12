#ifndef READER_HPP
#define READER_HPP

#include <opencv2/opencv.hpp>
#include <opencv2/barcode.hpp>
#include <opencv2/core/types.hpp>
#include <opencv2/imgproc.hpp>
#include <string>
#include <vector>


using namespace std;


struct BarcodeObj{
    cv::Mat img;
    std::string isbn = ""; //actual barcode
    cv::Rect rect{};
    vector<cv::Point2f> points;
    cv::barcode::BarcodeType barcode_type;
};




class Reader {
    public:
    
    Reader() : detector(cv::barcode::BarcodeDetector() ){}

    cv::Mat preprocessImage(cv::Mat &img);

    vector<cv::Point2f> getBarcodeCorners(cv::Mat &img);
    cv::Rect getBarcodeRect(vector<cv::Point2f> points);

    //gets dimensions of current image to make getting ISBN easier
    vector<cv::Point2f> getDimensions(cv::Mat &img);

    void drawRect(cv::Mat &img, cv::Rect rectangle);

    cv::Mat getJustBarcodeImg(cv::Mat &img, cv::Rect &crop); 

    vector<BarcodeObj> getVidBarcodes(cv::VideoCapture &cap);

    vector<string> getISBN(cv::Mat &img, vector<cv::barcode::BarcodeType> &bar_type);

    bool getBarcodeObj(cv::Mat &img, BarcodeObj &b);

    private:
    cv::barcode::BarcodeDetector detector;
};



#endif