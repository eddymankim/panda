#pragma once
#include <math.h>

class ND_vector {
public:
	ND_vector();

	ND_vector(double _x, double _y, double _z):x(_x), y(_y), z(_z) {
	}

	~ND_vector(void);

	//........................Member variables
	double x,y,z;

	//........................Member functions [methods]
	
	void Scale(double _s){
		x*=_s;
		y*=_s;
		z*=_s;
	}

	double Length() {
		return sqrt(x*x+y*y+z*z);
	}

	void Normalize() {
		double l=Length();
		if (l!=0.0) l=1.0/l;
		x*=l;
		y*=l;
		z*=l;
	}

	void Set(double _inputx, double _inputy, double _inputz) {
		x=_inputx;
		y=_inputy;
		z=_inputz;
	}

	double Dot(ND_vector& _v) {
		return _v.x*x + _v.y*y + _v.z*z;
	}

	void Add(ND_vector& _v) {
		x+=_v.x;
		y+=_v.y;
		z+=_v.z;
	}

	void AddScaled(ND_vector& _v, double _s) {
		x+=_v.x*_s;
		y+=_v.y*_s;
		z+=_v.z*_s;
	}

	void Sum(ND_vector& _v1, ND_vector& _v2) {
		x=_v1.x+_v2.x;
		y=_v1.y+_v2.y;
		z=_v1.z+_v2.z;
	}

	void Diff(ND_vector& _v1, ND_vector& _v2) {
		x=_v1.x-_v2.x;
		y=_v1.y-_v2.y;
		z=_v1.z-_v2.z;
	}

	void Draw() {
		glBegin(GL_LINES);
		glVertex3d(0, 0, 0);
		glVertex3d(x, y, z);
		glEnd();
	}


	static double Dot(ND_vector& _v1, ND_vector& _v2) {
		return _v1.x*_v2.x+_v1.y*_v2.y+_v1.z*_v2.z;
	}

	static ND_vector Add(ND_vector& _v1, ND_vector& _v2) {
		ND_vector result;
	
		result.x=_v1.x+_v2.x;
		result.y=_v1.y+_v2.y;
		result.z=_v1.z+_v2.z;

		return result;
	}

	static ND_vector Cross(ND_vector& v1, ND_vector& v2) {
		ND_vector result;
	
		result.x= v1.y*v2.z - v2.y*v1.z;
		result.y= v2.x*v1.z - v1.x*v2.z;
		result.z= v1.x*v2.y - v2.x*v1.y;

		return result;
	}

	static void DrawLine(ND_vector& _v1, ND_vector& _v2) {
		glBegin(GL_LINES);
		glVertex3d(_v1.x, _v1.y, _v1.z);
		glVertex3d(_v2.x, _v2.y, _v2.z);
		glEnd();
	}

};


