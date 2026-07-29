#include "Camera.h"

bool Camera::open(int index) {
	return cap.open(index);
}

bool  Camera::read(Mat& frame) {
	return cap.read(frame);
}

void Camera::realease() {
	cap.release();
}
