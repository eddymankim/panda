#pragma once
#include "ND_vector.h"
#include "C_large_grid.h"
#include "C_sphere.h"
#include <vector>
#include <math.h>
#include <list>


class C_wall_node{
public:
	C_wall_node(void){};
	~C_wall_node(void){};

	ND_vector p;
	

};

class C_wall{
public:
	C_wall(C_wall_node *_n0, C_wall_node *_n1, double _height){
		n0=_n0;
		n1=_n1;
		height=_height;
		temperature=0.0;
	};
	~C_wall(void){};

	double height;
	double temperature;
	
	bool IsWithinWall(ND_vector& _p){
		
	}
	
	bool IntersectLine(ND_vector& _p0,ND_vector& _dv, double &tr, ND_vector &pintersect){
		double tw,dnx,dny,dd;
				
		dnx=n1->p.x-n0->p.x;
		dny=n1->p.y-n0->p.y;

		//dny*_dv.y+dnx*_dv.x*n0->p.y-dnx*_dv.y;

		dd = dny*_dv.x-dnx*_dv.y;

		if (fabs(dd)<0.000000000000001){
			return false;
		}

		tr = (dny*n0->p.x-dnx*n0->p.y-dny*_p0.x+dnx*_p0.y)/dd;

		if( tr<0 || tr>1.0){
			return false;
		}

		tw = (_dv.y*n0->p.x-_dv.x*n0->p.y-_dv.y*_p0.x+_dv.x*_p0.y)/dd;


		if( tw<0 || tw>1.0){
			return false;
		}

		pintersect.z=_p0.z+tr*_dv.z;

		if(pintersect.z<0 || pintersect.z>height){
			return false;
		}

		pintersect.x=_p0.x+tr*_dv.x;
		pintersect.y=_p0.y+tr*_dv.y;

		return true;

	}

	double CalcDistance2D_n0(ND_vector& _p) {
	
		std::list<C_wall_node*>::iterator ni;

		ND_vector temp;
		
		temp.Set(_p.x,_p.y,0.0);
		temp.Diff(temp,n0->p);
		
		return fabs(temp.Length());

	}

	double CalcDistance2D_n1(ND_vector& _p) {
	
		std::list<C_wall_node*>::iterator ni;

		ND_vector temp;
		
		temp.Set(_p.x,_p.y,0.0);
		temp.Diff(temp,n1->p);
		
		return fabs(temp.Length());

	}
	
	double CalcDistance(ND_vector& _p) {

		std::list<C_wall_node*>::iterator ni;
		
		ND_vector z;
		z.Set(0,0,1);
		
		ND_vector VectorAlongWall;
		ND_vector tempn0;
		//ND_vector tempn1;

		//ND_vector tempn0_2D;
		//ND_vector tempn1_2D;
		
		ND_vector normal;

		
		
		double temp_val = 0.0;
		double DistanceAlongWall = 0.0;
		double distance = -1.0;
		//double distancetopoint = 0.0;
		//double distancetopoint2Dn0 = 0.0;
		//double distancetopoint2Dn1 = 0.0;

		VectorAlongWall.Diff(n1->p, n0->p);

		tempn0.Diff(_p,n0->p);	
		//tempn1.Diff(_p,n1->p);	

		normal=ND_vector::Cross(VectorAlongWall,z);
		normal.Normalize();
		
		distance=normal.Dot(normal,tempn0);
		DistanceAlongWall = VectorAlongWall.Length();

		temp_val=normal.Dot(VectorAlongWall, tempn0);
		temp_val=temp_val/DistanceAlongWall;

		//distancetopoint = tempn0.Length();
		/*

		//2D distance from n0 to the point
		tempn0_2D.Set(_p.x,_p.y,0.0);
		tempn0_2D.Diff(tempn0_2D,n0->p);
		distancetopoint2Dn0 = tempn0_2D.Length();

		//2D distance from n0 to the point
		tempn1_2D.Set(_p.x,_p.y,0.0);
		tempn1_2D.Diff(tempn1_2D,n1->p);
		distancetopoint2Dn1 = tempn1_2D.Length();
		*/

		if(temp_val<0 || temp_val>DistanceAlongWall){
			
			/*
			if(distancetopoint2Dn0<100.0 || distancetopoint2Dn1<100.0){
			return fabs(distance);
			}
			*/
			
			return -1.0;
		}
		else {
			return fabs(distance);
		}
		

		
		
	}
	
	C_wall_node *n0, *n1;
};

class C_voxel
{
public:
	C_voxel(void);
	~C_voxel(void);

	ND_vector c;
	ND_vector g;
	//"TEMPERATURE"
	double t;
	double tn;
	
};

class C_voxel_region{
public:
	C_voxel_region(){
		m_selnode=0;
		m_mouseoverwall=0;
		m_changingwall=0;
		m_ineedupdate=false;
		m_ambienttemperature=0.0;
		m_optimaltemperature=20.0;
		m_temperatureonclick=0.0;
		mintemp=0.0;
		maxtemp=0.0;

		wallclear = false;
	}
	~C_voxel_region(){
		ClearWallsAndNodes();
	}

	C_wall_node *m_selnode;
	C_wall *m_mouseoverwall;
	C_wall *m_changingwall;

	double m_ambienttemperature;
	double m_optimaltemperature;

	bool m_ineedupdate;

	double m_temperatureonclick;

	double mintemp;
	double maxtemp;

	std::list<C_wall_node*> m_nodes;
	std::list<C_wall*> m_walls;



	C_wall* FindWallUnderMouse(ND_vector& _v0, ND_vector& _v1){

		std::list<C_wall*>::iterator wi;

		double mintr=0.0;

		C_wall* minwall = 0;

		ND_vector dv;
		dv.Diff(_v1, _v0);

		double tr;
		ND_vector intersection;
		
		for(wi = m_walls.begin(); wi!=m_walls.end();++wi){
			if((*wi)->IntersectLine(_v0, dv, tr, intersection)) {
				if (!minwall){
					mintr=tr;
					minwall=*wi;
				}
				else if(tr<mintr){
					mintr=tr;
					minwall=*wi;
				}
			}
		}

		return minwall;

	}



	C_wall_node* FindClosestNode(ND_vector& _p, double _maxdistance){
		std::list<C_wall_node*>::iterator ni;

		double mind=0.0;

		C_wall_node* minnode = 0;
		
		for(ni = m_nodes.begin(); ni!=m_nodes.end();++ni){
					
			ND_vector dv;

			dv.Diff((*ni)->p,_p);
			
			double d=dv.Length();

			if (!minnode) {
				mind=d;
				minnode=*ni;
			}
			else if (mind>d) {
				mind=d;
				minnode=*ni;
			}
			
		}

		if (_maxdistance>mind){
			return minnode;
		}

		else{
			return 0;
		}

	} 

	C_wall_node* AddNode(ND_vector& _p){
		C_wall_node *nd=FindClosestNode(_p, 50.0);
		if (nd) return nd;

		nd=new C_wall_node();

		nd->p=_p;

		m_nodes.push_back(nd);

		return nd;

	}

	C_wall* AddWall(C_wall_node* _n0, C_wall_node* _n1){
		if (_n0==0|| _n1==0 || _n0==_n1) return 0;

		C_wall* w = new C_wall(_n0,_n1,200.0);

		m_walls.push_back(w);

		return w;
	}

	C_wall* AddWall(ND_vector& _n0, ND_vector& _n1){
		return AddWall(AddNode(_n0),AddNode(_n1));
	}

	
	void ClearWallsAndNodes(){
		while(m_nodes.size()){
			delete m_nodes.back();
			m_nodes.pop_back();
		}

		while(m_walls.size()){
			delete m_walls.back();
			m_walls.pop_back();
		}

		m_selnode=0;
		m_mouseoverwall=0;
		m_changingwall=0;
	}

	
	void Create(ND_vector& _p0, ND_vector& _p1, int _rx, int _ry, int _rz){
		m_rx=_rx;
		m_ry=_ry;
		m_rz=_rz;

		m_rxy=m_rx*m_ry;

		m_p0=_p0;
		m_p1=_p1;

		m_v.resize(m_rx*m_ry*m_rz);

		m_dp.Diff(m_p1,m_p0);

		int i,j,k,c;
		c=0;
		//GET THE VOXEL SPACINGS X,Y,Z
		m_dx= m_dp.x/(double)(m_rx-1.0);
		m_dy= m_dp.y/(double)(m_ry-1.0);
		m_dz= m_dp.z/(double)(m_rz-1.0);

		for(k=0; k<m_rz; ++k){
			for(j=0; j<m_ry ;++j){
				for(i=0; i<m_rx; ++i){
					
					m_v[c].c.Set(m_p0.x+m_dx*i,m_p0.y+m_dy*j,m_p0.z+m_dz*k);
					//m_v[c].t=cos(i*0.5)*sin(j*0.5)*cos(k*0.5);
					++c;

				}
			}
		}

		//AddWall(ND_vector(500.0,500.0,0.0),ND_vector(0.0,0.0,0.0));
	
	}

	std::vector<C_large_grid> n_lg;
	int n_rx, n_ry;
	ND_vector n_p0, n_p1;
		
	ND_vector n_dp;
	double n_dx, n_dy;

	void CreateLargeGrid (ND_vector& _p0, ND_vector& _p1, int _rx, int _ry){
		
		n_rx=_rx;
		n_ry=_ry;

		n_p0=_p0;
		n_p1=_p1;

		n_lg.resize(n_rx*n_ry);

		n_dp.Diff(n_p1,n_p0);

		//GET LARGE GRID SPACINGS X,Y
		n_dx= n_dp.x/(double)(n_rx-1.0);
		n_dy= n_dp.y/(double)(n_ry-1.0);

		UpdateGrid();

		
	}

	void UpdateGrid() {
		int i,j,c;
		c=0;

		

		double a,b;
		a=0.0;
		b=0.0;

		for (i=0; i<n_lg.size(); ++i) {
			n_lg[i].numberofvoxels=0.0;
			n_lg[i].combinedtemp=0.0;

			a = (i%n_rx)*n_dx;
			b = (i/n_rx)*n_dy;

			n_lg[i].c.Set(a,b,0.0);
		}

		
		for(i=0; i<m_v.size(); ++i){
			int gi = (m_v[i].c.x-n_p0.x)/n_dx;
			int gj = (m_v[i].c.y-n_p0.y)/n_dy;

			if (gi<0 || gi>(n_rx-1)) continue;
			if (gj<0 || gj>(n_ry-1)) continue;

			int gsel = gj*n_rx+gi;
			
			
			n_lg[gsel].numberofvoxels++;
			n_lg[gsel].combinedtemp += m_v[i].t;
			
		}
		
		
		for (i=0; i<n_lg.size(); ++i) {
			n_lg[i].avgtemp = n_lg[i].combinedtemp/n_lg[i].numberofvoxels;
		}
	}
	
	void FindOptimalLocation(){
		int i;

		for(i=0; i<n_lg.size(); ++i){
			double dd=m_optimaltemperature-n_lg[i].avgtemp;

			RenderVarBox(n_lg[i].c.x,n_lg[i].c.y,n_lg[i].c.x+n_dx,n_lg[i].c.y+n_dy, 2.5*n_dx*exp(-dd*dd));

			/*if(fabs(n_lg[i].avgtemp-m_optimaltemperature)<5.0){
				C_sphere sph;
								
				sph.c=n_lg[i].c;
				sph.r= 50.0;

				glColor4d(0.0,0.0,0.0,1.0);

				
				sph.Render();
			}*/
		}

		
	}
	

	void RenderVarBox (double _x0, double _y0, double _x1, double _y1, double _height){
		
		glBegin(GL_QUADS);
		glEnable( GL_POLYGON_OFFSET_FILL);
		glPolygonOffset(1.0, 1.0);

		glColor4d(0.25,0.25,0.25,1.0);
		glVertex3d(_x0, _y1, 0.0);
		glVertex3d(_x0, _y0, 0.0);
		glColor4d(0.1,0.1,0.1,1.0);
		glVertex3d(_x0, _y0, _height);
		glVertex3d(_x0, _y1, _height);
		

		glColor4d(0.9, 0.9, 0.9, 1.0);
		glVertex3d(_x0, _y0, 0.0);
		glVertex3d(_x1, _y0, 0.0);
		glColor4d(0.25,0.25,0.25,1.0);
		glVertex3d(_x1, _y0, _height);
		glVertex3d(_x0, _y0, _height);
		
		
		glColor4d(0.5, 0.5, 0.5, 1.0);;
		glVertex3d(_x1, _y0, 0.0);
		glVertex3d(_x1, _y1, 0.0);
		glColor4d(0.25,0.25,0.25,1.0);
		glVertex3d(_x1, _y1, _height);
		glVertex3d(_x1, _y0, _height);
		

		glColor4d(0.9, 0.9, 0.9, 1.0);
		glVertex3d(_x1, _y1, 0.0);
		glVertex3d(_x0, _y1, 0.0);
		glColor4d(0.25,0.25,0.25,1.0);
		glVertex3d(_x0, _y1, _height);
		glVertex3d(_x1, _y1, _height);
		

		glColor4d(0.95, 0.95, 0.95, 1.0);
		glVertex3d(_x0, _y0, _height);
		glVertex3d(_x1, _y0, _height);
		glVertex3d(_x1, _y1, _height);
		glVertex3d(_x0, _y1, _height);
		
		glEnd();

		glDisable(GL_POLYGON_OFFSET_FILL);

		//RENDER BOX WIREFRAME
		glLineWidth(0.5);
		glBegin(GL_LINES);
		
		glColor4d(0.0,0.0,0.0,1.0);
		glVertex3d(_x0, _y0, _height);
		glVertex3d(_x1, _y0, _height);

		glVertex3d(_x1, _y1, _height);
		glVertex3d(_x0, _y1, _height);

		glVertex3d(_x0, _y0, _height);
		glVertex3d(_x0, _y1, _height);

		glVertex3d(_x1, _y0, _height);
		glVertex3d(_x1, _y1, _height);


		glEnd();


	}

	void updatevoxeltemp(double _inc){
		
		std::list<C_wall*>::iterator wi;
		int i;

		for(i=0;i<m_v.size();++i){
			m_v[i].t=m_ambienttemperature;
		}
		double dd=0.0;

		C_wall *w;

		for(wi = m_walls.begin(); wi!=m_walls.end();++wi){
			w=*wi;
		
			for(i=0;i<m_v.size();++i){

				double distance = w->CalcDistance(m_v[i].c);
				

				if(distance >= 0.0){
					dd=distance;
				

					//m_v[i].t+=(1.0/(dd*_inc));
					//m_v[i].t+=0.01*exp(-100.0*dd*dd);
					//m_v[i].t+=1/(_inc*exp(-0.9*dd*dd));
					m_v[i].t+=(w->temperature+m_ambienttemperature)*exp(-0.00005*dd*dd);

					//m_v[i].t+=w->temperature*exp(-0.00005*dd*dd);
				
					//m_v[i].t+=dd;
				}
				else{
					double distancen0 = w->CalcDistance2D_n0(m_v[i].c);
				    double distancen1 = w->CalcDistance2D_n1(m_v[i].c);

					if(distancen0 < 80.0){
						dd = distancen0;
						//m_v[i].t+=(w->temperature+m_ambienttemperature)*0.25*exp(-0.00005*dd*dd)+m_ambienttemperature;
					}
					else if(distancen1 < 80.0){
						dd = distancen1;
						//m_v[i].t+=(w->temperature+m_ambienttemperature)*0.25*exp(-0.00005*dd*dd)+m_ambienttemperature;
					}
					else{
						m_v[i].t += 0.0;
					}

					//if(distancen0<100.0 || distancen1<100.0){
						//dd=distance;
						//m_v[i].t+=exp(-0.00005*dd*dd);
					//}
					//else{
					//m_v[i].t += 0.0;
					//}
				}
			}
			
		}

		mintemp = m_v[0].t;
		maxtemp = m_v[0].t;

		for(i=1;i<m_v.size();++i){
			
			
			if(m_v[i].t<mintemp){
				mintemp = m_v[i].t;
			}

			if(m_v[i].t>maxtemp){
				maxtemp = m_v[i].t;
			}
		}

		double absolutemax = max(fabs(mintemp), fabs(maxtemp));
		if (absolutemax!=0.0) absolutemax=1.0/absolutemax;

		for(i=0;i<m_v.size();++i){
			
			m_v[i].tn = m_v[i].t*absolutemax;
			
		}

		UpdateGrid();

	}
	

	void RenderWalls(){

		if (wallclear) {

			ClearWallsAndNodes();
			updatevoxeltemp(0.0);

			wallclear=false;
		}
		
		std::list<C_wall*>::iterator wi;
		std::list<C_wall*>::iterator wj;

		
		//RENDER WALL FILL
		glEnable( GL_POLYGON_OFFSET_FILL);
		glPolygonOffset(1.0, 1.0);
		glBegin(GL_QUADS);
		
		
		
		for(wi = m_walls.begin(); wi!=m_walls.end();++wi){
			if (*wi==m_mouseoverwall && !m_selnode) glColor4d(1.0,0.0,0.75,0.5);
			else glColor4d(0.25,0.25,0.25,0.5);
			
			glVertex3d((*wi)->n0->p.x,(*wi)->n0->p.y,200.0);
			glVertex3d((*wi)->n1->p.x,(*wi)->n1->p.y,200.0);
			glVertex3d((*wi)->n1->p.x,(*wi)->n1->p.y,0.0);
			glVertex3d((*wi)->n0->p.x,(*wi)->n0->p.y,0.0);
			
		}

		glEnd();

		glDisable(GL_POLYGON_OFFSET_FILL);

		//RENDER WALL WIREFRAME
		glLineWidth(1.0);
		glBegin(GL_LINES);
		
		glColor4d(0.0,0.0,0.0,1.0);

		for(wi = m_walls.begin(); wi!=m_walls.end();++wi){
			
			glVertex3d((*wi)->n0->p.x,(*wi)->n0->p.y,200.0);
			glVertex3d((*wi)->n1->p.x,(*wi)->n1->p.y,200.0);

			glVertex3d((*wi)->n1->p.x,(*wi)->n1->p.y,0.0);
			glVertex3d((*wi)->n0->p.x,(*wi)->n0->p.y,0.0);

			glVertex3d((*wi)->n0->p.x,(*wi)->n0->p.y,200.0);
			glVertex3d((*wi)->n0->p.x,(*wi)->n0->p.y,0.0);

			glVertex3d((*wi)->n1->p.x,(*wi)->n1->p.y,200.0);
			glVertex3d((*wi)->n1->p.x,(*wi)->n1->p.y,0.0);
		}

		glEnd();

		//render intersection lines
		glLineWidth(1.0);
		glBegin(GL_LINES);
		
		glColor4d(0.0,0.0,0.0,1.0);

		for(wi = m_walls.begin(); wi!=m_walls.end();++wi){

			wj=wi;
			wj++;
			for(; wj!=m_walls.end();++wj){
				if(wi != wj){
					
					//double a,b,c,d,_x,_y;

					double dx1=(*wi)->n1->p.x-(*wi)->n0->p.x;
					double dy1=(*wi)->n1->p.y-(*wi)->n0->p.y;

					double dx2=(*wj)->n1->p.x-(*wj)->n0->p.x;
					double dy2=(*wj)->n1->p.y-(*wj)->n0->p.y;

					double ox1=(*wi)->n0->p.x;
					double oy1=(*wi)->n0->p.y;

					double ox2=(*wj)->n0->p.x;
					double oy2=(*wj)->n0->p.y;

					double det=dx2*dy1-dx1*dy2;

					if (fabs(det)<=0.000001) continue;
					
					double t = (dy2*ox1-dy2*ox2-dx2*oy1+dx2*oy2)/det;
					if (t<0 || t>1) continue;

					double s = (dy1*ox1-dy1*ox2-dx1*oy1+dx1*oy2)/det;
					if (s<0 || s>1) continue;
					
					double _x=ox1+t*dx1;
					double _y=oy1+t*dy1;
					/*a=dyi/dxi;
					b=((*wi)->n0->p.y-(a*(*wi)->n0->p.x));
					c=dyj/dxj;
					d=((*wj)->n0->p.y-(c*(*wj)->n0->p.x));

					_x=(d-b)/(a-c);
					_y=(a*_x)+b;*/

					glVertex3d(_x,_y,(*wi)->height);
					glVertex3d(_x,_y,0.0);

				}
			}
					
		}
		
		glEnd();

		
		
	}



	void CleanUp(){
	}
	

	void IncreaseTemperature(double _nx, double _ny, double _nz, double _inc){
		int i;
		ND_vector pp(m_p0.x+m_dp.x*_nx, m_p0.y+m_dp.y*_ny, m_p0.z+m_dp.z*_nz);
		ND_vector dv;
		for(i=0;i<m_v.size();++i){
			dv.Diff(pp, m_v[i].c);
			double d=dv.Length();
			//gradient (exponential)
			m_v[i].t+=_inc*exp(-0.0005*d*d);
		}
	}

	void Update(){
		
		int i,j,k,c;
		c=0;
		
		for(i=0;i<m_v.size();++i){
			//DECAY
			m_v[i].t*=0.8;
		}
		
		for(k=1; k<m_rz-1; ++k){
			for(j=1; j<m_ry-1 ;++j){
				for(i=1; i<m_rx-1; ++i){
					
					c=k*m_rxy+j*m_rx+i;

					m_v[c].g.x=(m_v[c+1].tn-m_v[c-1].tn)/m_dx;
					m_v[c].g.y=(m_v[c+m_rx].tn-m_v[c-m_rx].tn)/m_dy;
					m_v[c].g.z=(m_v[c+m_rxy].tn-m_v[c-m_rxy].tn)/m_dz;

				}
			}
		}
		



	}

	void Render(){

		//Update();

		int i;
		double gscale = 1000.0;
		
		//Render the VOXEL bursts
		glLineWidth(1.0);
		glBegin(GL_LINES);
		for(i=0;i<m_v.size();++i){
			//Changing the alpha value of the VOXEL
			glColor4d(1.0,0.0,0.0,m_v[i].t);
			glVertex3d(m_v[i].c.x,m_v[i].c.y,m_v[i].c.z);
			glVertex3d(m_v[i].c.x+m_v[i].g.x*gscale, m_v[i].c.y+m_v[i].g.y*gscale, m_v[i].c.z+m_v[i].g.z*gscale);
		}


		glEnd();
		
		
		
		

		
		//glPointSize(2.0);
		//glBegin(GL_POINTS);
		
		for(i=0;i<m_v.size();++i){

			glPointSize(fabs(m_v[i].tn)*10.0);
			
			
			
			glBegin(GL_POINTS);			
			//RENDER VOXEL IN TWO DIFFERENT COLORS
			//RED
			if(m_v[i].tn>=0) glColor4d(1.0,0.2,0.2,m_v[i].tn*0.11);
			//BLUE
			else glColor4d(0.0,0.0,0.0,fabs(m_v[i].tn)*0.11);
						
			glVertex3d(m_v[i].c.x,m_v[i].c.y,m_v[i].c.z);

			glEnd();
		}

		//glEnd();
	}

	//initial
	ND_vector m_p0, m_p1;
	int m_rx, m_ry, m_rz, m_rxy;
	ND_vector m_dp;
	double m_dx, m_dy, m_dz;

	bool wallclear;
	
	

	std::vector<C_voxel> m_v;
	std::vector<C_sphere> m_spheres;
};