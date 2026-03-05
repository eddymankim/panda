#pragma once
#define _USE_MATH_DEFINES
#include <math.h>
#include  "ND_vector.h"


class C_sphere
{
public:
	C_sphere(void);
	~C_sphere(void);

	double r;

	ND_vector c;

	ND_vector f,u;

	double GetMass(){
		return 0.1*r*r*r;
	}

	void Collide(C_sphere& _s){
		ND_vector dc;
		double dd;

		dc.Diff(c,_s.c);
		dd=dc.Length();

		double dr=r+_s.r;
		if(dd>dr) return;

		dc.Scale(1.0/dd);

		dr=(dr-dd)*0.05;

		c.AddScaled(dc, dr);
		_s.c.AddScaled(dc, -dr);

		double u0=u.Dot(dc);
		double u1=_s.u.Dot(dc);


		if(u0<0.0)
		u.AddScaled(dc,-2.0*u0);
		
		if(u1>0.0)
		_s.u.AddScaled(dc,-2.0*u1);
	}

	void update(double _x0, double _x1, double _y0, double _y1){
		double m=GetMass();

		f.Scale(1.0/m);

		u.Scale(0.9);

		u.AddScaled(f,0.2);

		c.AddScaled(u,0.2);

		if(c.z<r){
			c.z=r;
			if(u.z<0.0) u.z=-u.z;
		}
		//boundaries
		if((c.x-r)<_x0){
			c.x=_x0+r;
			if(u.x<0.0) u.x=-u.x;
		}

		if((c.x-r)>_x1){
			c.x=_x1+r;
			if(u.x<0.0) u.x=-u.x;
		}

		if((c.y-r)<_y0){
			c.y=_y0+r;
			if(u.y<0.0) u.y=-u.y;
		}

		if((c.y-r)>_y1){
			c.y=_y1+r;
			if(u.y<0.0) u.y=-u.y;
		}
	}

	void Render(){
		int i,j;

		int ru = 10;
		int rv = 10;

		double du = 2.0*M_PI/(double)(ru);
		double dv = M_PI/(double)(rv);

		double u,v;
		//RENDER SPHERE
		
		for(j=0; j<rv; ++j){

			v=M_PI*0.5+j*dv;

			glBegin(GL_QUAD_STRIP);
			for(i=0; i<=ru; ++i){

				u=i*du;
				glVertex3d(c.x+r*cos(u)*cos(v),c.y+r*sin(u)*cos(v), c.z+r*sin(v));
				glVertex3d(c.x+r*cos(u)*cos(v+dv),c.y+r*sin(u)*cos(v+dv), c.z+r*sin(v+dv));
			}
			glEnd();

		}
		
	}

};

