#pragma once
#include <list>
#include <vector>
#include "nd_particle.h"

class nd_edge {
public:
	nd_edge() {
	}
	~nd_edge() {
	}

	int v0;
	int v1;

	void Set(int _v0, int _v1) {
		v0=_v0;
		v1=_v1;
	}
};


class nd_mesh
{
public:
	nd_mesh(void);
	~nd_mesh(void);

	std::vector<nd_particle*> p;
	std::list<nd_edge*> e;


	nd_particle *nd0, *nd1, *nd2, *nd3;

	double m_gravity;

	void Clear() {
		int i;
		for (i=0; p.size(); i++) {
			delete p[i];
		}
		p.clear();

		while(e.size()) {
			delete e.back();
			e.pop_back();
		}

	}

	void CreatePlanarMesh(double _x0, double _x1, double _y0, double _y1, int _rx, int _ry) {
		p.clear();
		e.clear();

		double dx=(_x1-_x0)/(double)(_rx-1);
		double dy=(_y1-_y0)/(double)(_ry-1);

		int i,j;

		int k;

		for (j=0; j<_ry; j++) {
			for (i=0; i<_rx; i++) {

				nd_particle * pp=new nd_particle();

				pp->fix=0;
				pp->u.Set(0,0,0);
				pp->f.Set(0,0,0);

				pp->p.Set(_x0+i*dx, _y0+j*dy, 0.0);

				p.push_back(pp);

				k=j*_rx+i;

				if (i) { 
					nd_edge *ed=new nd_edge();
					ed->Set(k, k-1);
					e.push_back(ed);
				}

				if (j) {
					nd_edge *ed=new nd_edge();
					ed->Set(k, k-_rx);
					e.push_back(ed);
				}

			}
		}

		p[0]->fix=3;
		p[_rx-1]->fix=3;
		p[_rx*_ry-1]->fix=3;
		p[_rx*(_ry-1)]->fix=3;

		nd0=p[0];
		nd1=p[_rx-1];
		nd2=p[_rx*_ry-1];
		nd3=p[_rx*(_ry-1)];

	}

	void Draw() {
		int i;
		glPointSize(3.0f);
		glColor4d(0.0, 0.0, 0.0, 0.5);

		glBegin(GL_POINTS);
		for (i=0; i<p.size(); i++) {
			glVertex3d(p[i]->p.x, p[i]->p.y, p[i]->p.z);
		}
		glEnd();

		std::list<nd_edge*>::iterator ei;

		int v0, v1;

		glBegin(GL_LINES);
		for(ei=e.begin(); ei!=e.end(); ei++) {
			v0=(*ei)->v0;
			v1=(*ei)->v1;

			glVertex3d(p[v0]->p.x, p[v0]->p.y, p[v0]->p.z);
			glVertex3d(p[v1]->p.x, p[v1]->p.y, p[v1]->p.z);
		}
		glEnd();

	}

	void Update() {
		double el=5.0;

		int i;
		for (i=0; i<p.size(); i++) {
			p[i]->f.Set(0.0, 0.0, m_gravity);
		}


		std::list<nd_edge*>::iterator ei;

		int v0, v1;
		ND_vector dp;
		double d;

		for(ei=e.begin(); ei!=e.end(); ei++) {
			v0=(*ei)->v0;
			v1=(*ei)->v1;

			dp.Diff(p[v0]->p, p[v1]->p);
			d=dp.Length();

			dp.Normalize();
			dp.Scale(d-el);

			p[v1]->f.Add(dp);
			
			p[v0]->f.AddScaled(dp, -1.0);

		}

		for (i=0; i<p.size(); i++) {
			
			if (p[i]->fix) continue;

			p[i]->u.Scale(0.8);
			p[i]->u.AddScaled(p[i]->f, 0.4);
			p[i]->p.AddScaled(p[i]->u, 0.4);
		}
		
	}

};



