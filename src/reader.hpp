#ifndef READER_HPP
#define READER_HPP

#include <opencv2/opencv.hpp>
#include <opencv2/barcode.hpp>
#include <opencv2/core/types.hpp>
#include <opencv2/imgproc.hpp>
#include <string>
#include <vector>


using namespace std;


struct Barcode{
    cv::Mat img;
    string info; //actual barcode
    vector<cv::Point2f> detection_points;
    cv::barcode::BarcodeType barcode_type;
};




class Reader {
    public:
    
    Reader() : detector(cv::barcode::BarcodeDetector() ){}

    vector<cv::Point2f> getBarcodeCorners(cv::Mat &img);

    cv::Rect getBarcodeRect(cv::Mat &img);

    void drawRect(cv::Mat &img, cv::Rect rectangle);

    cv::Mat getJustBarcodeImg(cv::Mat &img); 

    vector<cv::Point2f> getDimensions(cv::Mat &img);

    cv::Mat* preprocessImage(cv::Mat img);

    vector<string> getISBN(cv::Mat &img);

    private:
    cv::barcode::BarcodeDetector detector;
};



#endif