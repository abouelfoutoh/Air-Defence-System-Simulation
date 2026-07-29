#include "Missile.h"

using namespace cv;

Missile::Missile()
{
    active = false;

    speed = 8.0f;
}

void Missile::launch(const Point& targetPos,const Size& frameSize)
{
    if (active)
        return;

    position = Point2f(
        frameSize.width / 2,
        frameSize.height - 30
    );

    target = targetPos;

    active = true;
}

void Missile::update(const Target& targetInfo)
{
    if (!active)
        return;

    // ·Ê «·Âœ› ·”Â „ÊÃÊœ ÕœÀ „ﬂ«‰Â
    if (targetInfo.found)
    {
        target = targetInfo.Center;
    }

    Point2f direction = Point2f(target) - position;

    float distance = norm(direction);

    if (distance < 10)
    {
        active = false;
        return;
    }

    direction /= distance;

    position += direction * speed;
}

void Missile::draw(Mat& frame)
{
    if (!active)
        return;

    Point nose(position.x, position.y - 12);
    Point left(position.x - 6, position.y + 8);
    Point right(position.x + 6, position.y + 8);

    Point missileShape[3] = { nose, left, right };

    fillConvexPoly(frame, missileShape, 3, Scalar(0, 255, 255));

    // ·Â»
    line(frame,
        Point(position.x, position.y + 8),
        Point(position.x, position.y + 16),
        Scalar(0, 140, 255),
        2);
}

bool Missile::isActive() const
{
    return active;
}
