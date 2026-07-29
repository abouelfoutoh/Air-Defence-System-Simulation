#pragma once
#include <opencv2/opencv.hpp>
#include "Detector.h"
using namespace cv;
class Missile
{
private:

    Point2f position;
    Point target;
    bool active;
    float speed;

public:

    Missile();

    void launch(const Point& targetPos,const Size& frameSize);

    void update(const Target& target);

    void draw(Mat& frame);

    bool isActive() const;
};