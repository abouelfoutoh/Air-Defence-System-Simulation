#pragma once
#include <opencv2/opencv.hpp>
#include"Detector.h"
using namespace cv;
class HUD
{
public:
	void draw(Mat& frame, Target& target);
private:
	void DrawCrosshair(Mat& frame);
	void DrawTopBar(Mat& frame);
	void DrawClock(Mat& frame);
	void DrawStatus(Mat& frame, Target& target);
	void DrawLock(Mat& frame, Target& target);
	void DrawSystemLog(Mat& frame);
	void DrawRadar(Mat& frame);
	void drawMissilePanel(Mat& frame);
	void drawAltitudeScale(Mat& frame);
};

