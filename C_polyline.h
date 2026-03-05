#pragma once
#define _USE_MATH_DEFINES
#include <math.h>
#include  "ND_vector.h"
#include <list>

class C_polyline
{
public:
	C_polyline(void);
	~C_polyline(void);

	void AddPoint(ND_vector& _p){
		p.push_back(_p);
	}

	void Render(){
		std::list<ND_vector>::iterator pi;
		glBegin(GL_LINE_STRIP);
		for(pi=p.begin(); pi!=p.end();++pi){
			glVertex3d(pi->x,pi->y,pi->z);
		}
		glEnd();
	}

	std::list<ND_vector> p;
};

class C_polyline_manager
{
public:
	C_polyline_manager(void){
		bool m_dead=true;
	}
	~C_polyline_manager(void){
	}

	void StartPolyline(){
		C_polyline pl;
		pp.push_back(pl);
	}

	void EndPolyline(){
		m_dead=true;
	}

	void AddPoint(ND_vector& _p){
		if(!pp.size() || m_dead) StartPolyline();
		pp.back().AddPoint(_p);

		m_dead=false;
	}

	bool m_dead;

	void Render(){
		std::list<C_polyline>::iterator pi;
	
		for(pi=pp.begin(); pi!=pp.end();++pi){
			pi->Render();
		}
	}


	std::list<C_polyline> pp;
};