#include "Detector.h"
#include <vector>
using namespace std;
Target Detector::detect(Mat& frame) {
	Mat hsv;
	cvtColor(frame, hsv, COLOR_BGR2HSV);
	Scalar lowerBlue(100, 150, 0);
	Scalar upperBlue(140, 255, 255);

	Mat mask;

	inRange(hsv,lowerBlue,upperBlue,mask);

	erode(mask,mask,Mat());

	dilate(mask,mask,Mat());

	vector<vector<Point>> contours;

	findContours(mask,contours,RETR_EXTERNAL,CHAIN_APPROX_SIMPLE);

	Target target;
	target.found = false;
	double MaxArea = 0;
	int largeContoursIndex = -1;
	for (int i = 0; i < contours.size(); i++) {
		double area = contourArea(contours[i]);
		if (area < 500) continue;
		if (area > MaxArea) {
			MaxArea = area;
			largeContoursIndex = i;
		}
	}

	if (largeContoursIndex != -1) {
		target.found = true;
		target.BondingBox = boundingRect(contours[largeContoursIndex]);
		target.Center = Point(
			target.BondingBox.x + target.BondingBox.width / 2,
			target.BondingBox.y + target.BondingBox.height / 2
		);
	}
	return target;
}
