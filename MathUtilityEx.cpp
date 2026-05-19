#include "KamataEngine.h"

using namespace KamataEngine;
using namespace MathUtility;
Matrix4x4 MathUtility::MakeAffineMatrix(const Vector3& scale, const Vector3& rotate, const Vector3& translate) {
	Matrix4x4 rotateXMatrix = MakeRotateXMatrix(rotate.x);
	Matrix4x4 rotateYMatrix = MakeRotateYMatrix(rotate.y);
	Matrix4x4 rotateZMatrix = MakeRotateZMatrix(rotate.z);
	Matrix4x4 rotateXYZMatrix = rotateXMatrix * rotateYMatrix * rotateZMatrix;
	Matrix4x4 scaleMatrix = MakeScaleMatrix(scale);
	Matrix4x4 translateMatrix = MakeTranslateMatrix(translate);

	Matrix4x4 ret = scaleMatrix * rotateXYZMatrix * translateMatrix;

	return ret;
}

float MathUtility::LengthSq2D(const Vector3& v1, const Vector3& v2) {
	float x = v2.x - v1.x;
	float y = v2.y - v1.y;
	return x * x + y * y; // zは計算に入れない
}
