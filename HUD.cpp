#include "HUD.h"
#include <ctime>
#include <sstream>
#include <iomanip>
#include <cmath>
using namespace cv;
using namespace std;
void HUD::draw(Mat& frame, Target& target) {
	DrawCrosshair(frame);
	DrawTopBar(frame);
    DrawClock(frame);
    DrawStatus(frame, target);
    DrawLock(frame, target);
    DrawSystemLog(frame);
    DrawRadar(frame);
    drawMissilePanel(frame);
    drawAltitudeScale(frame);
}

void HUD::DrawCrosshair(Mat& frame) {
	int cx = frame.cols / 2;
	int cy = frame.rows / 2;

	Scalar color(255, 255, 0);

	int size = 20;
	int gap = 8;

    // Left
    line(frame,
        Point(cx - size, cy),
        Point(cx - gap, cy),
        color,
        2);

    // Right
    line(frame,
        Point(cx + gap, cy),
        Point(cx + size, cy),
        color,
        2);

    // Top
    line(frame,
        Point(cx, cy - size),
        Point(cx, cy - gap),
        color,
        2);

    // Bottom
    line(frame,
        Point(cx, cy + gap),
        Point(cx, cy + size),
        color,
        2);
}
void HUD::DrawTopBar(Mat& frame) {
    Scalar color(255, 255, 0);

    putText(frame, "UNIT 777", Point(20, 30), FONT_HERSHEY_SIMPLEX, 0.7, color, 2);
    putText(frame, "AIR DEFENCE SYSTEM", Point(20, 60), FONT_HERSHEY_SIMPLEX, 0.6, color, 2);
}
void HUD::DrawClock(Mat& frame) {
    time_t now = time(nullptr);

    tm localTime;

#ifdef _WIN32
    localtime_s(&localTime, &now);
#else
    localtime_r(&now, &localTime);
#endif

    std::stringstream ss;

    ss << setfill('0')
        << setw(2) << localTime.tm_hour << ":"
        << setw(2) << localTime.tm_min << ":"
        << setw(2) << localTime.tm_sec;

    putText(frame,ss.str(),Point(frame.cols - 140, 30),FONT_HERSHEY_SIMPLEX,0.7,Scalar(255, 255, 0),2);
}
void HUD::DrawStatus(Mat& frame, Target& target) {
    string text;
    if (target.found) text = "TARGET LOCKED";
    else text = "SEARCHING";

    putText(frame,text,
        Point(20, frame.rows - 20),
        FONT_HERSHEY_SIMPLEX,
        0.7,
        target.found ?
        Scalar(0, 0, 255) :
        Scalar(0, 255, 255),
        2);
}
void HUD::DrawLock(Mat& frame, Target& target) {
    if (!target.found)
        return;

    putText(frame,
        "LOCK",
        Point(target.BondingBox.x,
            target.BondingBox.y - 10),
        FONT_HERSHEY_SIMPLEX,
        0.8,
        Scalar(0, 0, 255),
        2);
}
void HUD::DrawSystemLog(Mat& frame) {
    Scalar color(255, 255, 0);

    int x = 15;
    int y = 120;

    int width = 170;
    int height = 220;

    rectangle(
        frame,
        Rect(x, y, width, height),
        color,
        2
    );

    putText(
        frame,
        "SYSTEM LOG",
        Point(x + 10, y + 25),
        FONT_HERSHEY_SIMPLEX,
        0.6,
        color,
        2);

    line(
        frame,
        Point(x, y + 40),
        Point(x + width, y + 40),
        color,
        2
    );

    int startY = y + 65;

    for (int i = 0; i < 8; i++)
    {
        string log =
            "PING: " + to_string(20 + rand() % 80) + " ms";

        putText(
            frame,
            log,
            Point(x + 10, startY),
            FONT_HERSHEY_SIMPLEX,
            0.45,
            color,
            1
        );

        startY += 22;
    }
}
void HUD::DrawRadar(Mat& frame) {
    Scalar color(0, 255, 0);

    Point center(frame.cols - 130, frame.rows - 130);

    int radius = 85;

    circle(frame,
        center,
        radius,
        color,
        2);

    circle(frame, center, 45, color, 1);

    circle(frame, center, 20, color, 1);

    line(frame,
        Point(center.x - radius, center.y),
        Point(center.x + radius, center.y),
        color,
        1);

    line(frame,
        Point(center.x, center.y - radius),
        Point(center.x, center.y + radius),
        color,
        1);

    static float angle = 0;
    angle += 2;

    if (angle >= 360) angle = 0;

    double rad = angle * CV_PI / 180.0;

    Point endPoint(
        center.x + radius * cos(rad),
        center.y - radius * sin(rad)
    );

    line(frame,
        center,
        endPoint,
        Scalar(0, 255, 0),
        2);
}
void HUD::drawMissilePanel(Mat& frame) {
    Scalar color(255, 255, 0);

    int boxWidth = 90;
    int boxHeight = 35;
    int spacing = 10;

    int startX = frame.cols / 2 - ((boxWidth * 4 + spacing * 3) / 2);
    int y = frame.rows - 50;

    for (int i = 0; i < 4; i++)
    {
        Rect box(
            startX + i * (boxWidth + spacing),
            y,
            boxWidth,
            boxHeight
        );
        rectangle(frame, box, color, 2);

        string text = "M-" + to_string(i + 1) + " RDY";

        putText(
            frame,
            text,
            Point(box.x + 10, box.y + 23),
            FONT_HERSHEY_SIMPLEX,
            0.5,
            color,
            1
        );
    }
}
void HUD::drawAltitudeScale(Mat& frame) {

    Scalar color(255, 255, 0);

    int x = frame.cols - 40;
    int top = 100;
    int bottom = frame.rows - 120;
    // ÇáÎØ ÇáÑÆíÓí
    line(
        frame,
        Point(x, top),
        Point(x, bottom),
        color,
        2
    );

    int levels = 10;
    int step = (bottom - top) / levels;

    for (int i = 0; i <= levels; i++)
    {
        int y = bottom - i * step;
        // ÇáÚáÇãÉ
        line(
            frame,
            Point(x - 10, y),
            Point(x + 10, y),
            color,
            2
        );

        // ÇáÑÞã
        putText(
            frame,
            to_string(i * 100),
            Point(x + 18, y + 5),
            FONT_HERSHEY_SIMPLEX,
            0.45,
            color,
            1
        );
    }
}