#pragma once
#include <opencv2/opencv.hpp>
#include <vector>

using namespace cv;
struct Target {
	bool found = false;
	Rect BondingBox;
	Point Center;
};
class Detector
{
public:
	Target detect(Mat& frame);
};

