#pragma once

struct RectEdge
{
	Vector3 LT;
	Vector3 RB;
};

struct TransformData
{
	RectEdge edge;
	Vector3 position;
	Vector3 size;
	float rotation;
};

enum ItemDatas
{
	NONE = 0,
	KEY,
	BOMB,
	HALFHP,
	HP,
	HALFHP_BLUE,
	HP_BLUE,
};

class Values
{
public:
	const static Vector3 ZeroVector;
	const static Vector3 OneVector3;
	const static Vector3 RightVector;
	const static Vector3 UpVector;
	const static Vector3 FwdVector;
	const static Vector3 ScreenSize;

	const static Color Red;
	const static Color Blue;
	const static Color Green;
	const static Color Magenta;	//록맨 때 했던 색깔. 자홍색의 하나.
	const static Color Black;
	const static Color White;
	const static Color GoodEye;

	const static Matrix Identity;
};

class Math
{
public:
	static bool Approximation(float origin, float target, float approxValue);
	static bool Approximation(Vector3 origin, Vector3 target, float approxValue);

};