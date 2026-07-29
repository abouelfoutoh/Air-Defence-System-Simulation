#pragma once
#include <opencv2/opencv.hpp>
using namespace cv;
class Camera
{
private:
	VideoCapture cap;
public:
	bool open(int index);
	bool read(Mat& frame);
	void realease();
};

