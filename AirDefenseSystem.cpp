#include <iostream>
#include <opencv2/opencv.hpp>
#include "Camera.h"
#include"Detector.h"
#include"HUD.h"
#include"Missile.h"
using namespace std;
using namespace cv;

Detector detector;

int main()
{
    Camera camera;
    Detector detector;
    HUD hud;
    Missile missile;
    if (!camera.open(0))
        return -1;

    Mat frame;

    while (true)
    {
        camera.read(frame);

        if (frame.empty())
            break;

        Target target = detector.detect(frame);

        int key = waitKey(1);
        if (key == 32) 
        {
            if (target.found)
            {
                missile.launch(target.Center, frame.size());
            }
        }

        // تحديث الصاروخ
        missile.update(target);


        if (target.found)
        {
            rectangle(frame, target.BondingBox, Scalar(0, 255, 0), 2);
            circle(frame, target.Center, 5, Scalar(0, 0, 255), -1);
        }
        missile.draw(frame);
        hud.draw(frame, target);
        resize(frame, frame, Size(1200, 620));
        imshow("Air Defense System", frame);

        if (waitKey(30) == 27)
            break;
    }

    camera.realease();
    destroyAllWindows();
    return 0;
}
