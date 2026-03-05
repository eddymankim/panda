#pragma once
#include <string>
#include <list>
#define _USE_MATH_DEFINES
#include <math.h>

struct S_renderdata {
	double vw, vh; 
};

class nd_control
{
public:
	nd_control(const wchar_t *_name);
	virtual ~nd_control(void);

	std::wstring m_name;
	double m_col[4];

	virtual bool IsMouseInside(int _x, int _y) =0;
	virtual void OnLMouseDown(int _x, int _y) =0;
	virtual void OnMouseMove(int _x, int _y)=0;
	virtual void OnLMouseUp(int _x, int _y) =0;
	virtual void Render(S_renderdata& _rs)=0;
};

class nd_squarecontrol : public nd_control{
public: 
	nd_squarecontrol(const wchar_t *_name,double _x,double _y, double _w, double _h):
		nd_control(_name), m_x(_x), m_y(_y),m_w(_w),m_h(_h), m_x0(_x), m_y0(_y)
	{
	}

	virtual ~nd_squarecontrol(){
	}

	double m_x, m_y;
	double m_w, m_h;

	double m_x0, m_y0;

	virtual bool IsMouseInside(int _x, int _y){
		return (_x>=m_x && _x<=m_x+m_w && _y>=m_y && _y<=m_y+m_h);
	};

	virtual void Render(S_renderdata& _rs) {

		if (m_x0<0.0) m_x=_rs.vw+m_x0;
		if (m_y0<0.0) m_y=_rs.vh+m_y0;

		glColor4dv(m_col);

		glBegin(GL_QUADS);
		
		glVertex2d(m_x,m_y);
		glVertex2d(m_x+m_w,m_y);
		glVertex2d(m_x+m_w,m_y+m_h);
		glVertex2d(m_x,m_y+m_h);
		
		glEnd();
	};
};

class nd_roundcontrol : public nd_control{
public: 
	nd_roundcontrol(const wchar_t *_name,double _x,double _y, double _r):
		nd_control(_name), m_x(_x), m_y(_y),m_r(_r)
	{
	}

	virtual ~nd_roundcontrol(){
	}

	double m_x, m_y;
	double m_r;

	virtual bool IsMouseInside(int _x, int _y){

		double dx=m_x-_x;
		double dy=m_y-_y;

		if (fabs(dx)>m_r || fabs(dy)>m_r) return false;

		return (dx*dx+dy*dy)<=m_r*m_r;
	};
	//_rs is for the resolution
	static void RenderDisk(double _x,double _y,double _r,int _rs){
		double anglestep=(2.0*M_PI)/(double)_rs;

		int i;

		//triangle fan using the common cetner point
		glBegin(GL_TRIANGLE_FAN);
		glVertex2d(_x,_y);


		for (i=0;i<=_rs;++i){
			glVertex2d(_x+_r*cos(i*anglestep),_y+_r*sin(i*anglestep));	
		}

		glEnd();
	};

	static void RenderDisk(double _x,double _y,double _z,double _r,int _rs){
		double anglestep=(2.0*M_PI)/(double)_rs;

		int i;

		//triangle fan using the common cetner point
		glBegin(GL_TRIANGLE_FAN);
		glVertex3d(_x,_y,_z);


		for (i=0;i<=_rs;++i){
			glVertex3d(_x+_r*cos(i*anglestep),_y+_r*sin(i*anglestep),_z);	
		}

		glEnd();
	};

	virtual void Render(S_renderdata& _rs) {
		glColor4dv(m_col);

		RenderDisk(m_x,m_y,m_r,20);
		
		glEnd();
	};
};

class nd_squarecheckbutton :public nd_squarecontrol{
public: 
	nd_squarecheckbutton(const wchar_t *_name,double _x,double _y, double _w, double _h, bool *_pointervalue):
		nd_squarecontrol(_name,_x,_y,_w,_h),m_pointercheck(_pointervalue)
	{
		m_check=false;
		if (m_pointercheck) m_check=*m_pointercheck;
	}

	virtual ~nd_squarecheckbutton(){

	}

	bool *m_pointercheck;

	virtual void OnLMouseDown(int _x, int _y){
		
		m_check=!m_check;

		if (m_pointercheck) *m_pointercheck=m_check;
	}
	virtual void OnMouseMove(int _x, int _y){
	}
	virtual void OnLMouseUp(int _x, int _y){
		m_check=!m_check;
	}

	virtual void Render(S_renderdata& _rs) {
	if (m_pointercheck) m_check=*m_pointercheck;
	if (!m_check) nd_squarecontrol::Render(_rs);
	
	else{
		glColor4d(0.0,0.0,0.0,0.5);

		glBegin(GL_QUADS);
		
		glVertex2d(m_x,m_y);
		glVertex2d(m_x+m_w,m_y);
		glVertex2d(m_x+m_w,m_y+m_h);
		glVertex2d(m_x,m_y+m_h);
		
		glEnd();
		}
		
	}
	
	bool m_check;
};

class nd_controlmanager{
public: 
	nd_controlmanager(){
		m_mousecapture=0;
	}
	virtual ~nd_controlmanager(){
	}

	std::list<nd_control*> m_controls;

	void AddControl(nd_control*_ctr){
		m_controls.push_back(_ctr);
	}

	void DestroyControls(){
		while(m_controls.size()){
			delete m_controls.back();
			m_controls.pop_back();
		}
	}

	virtual nd_control *IsMouseInside(int _x, int _y){
		std::list<nd_control*>::iterator ci;
		for (ci=m_controls.begin();ci!=m_controls.end(); ++ci){
			if ((*ci)->IsMouseInside(_x,_y)){
				return *ci;
			}
		}
		return 0;
	}

	virtual void OnLMouseDown(int _x, int _y) {
		nd_control *nd=IsMouseInside(_x,_y);
		
		if(!nd) return;

		nd->OnLMouseDown(_x,_y);
		m_mousecapture=nd;
	}

	virtual void OnMouseMove(int _x, int _y){
		if (m_mousecapture) {
			m_mousecapture->OnMouseMove(_x,_y);
			return;
		}

		nd_control *nd=IsMouseInside(_x,_y);
		
		if(!nd) return;

		nd->OnMouseMove(_x,_y);
	}

	virtual void OnLMouseUp(int _x, int _y){
		if (m_mousecapture) {
			m_mousecapture->OnLMouseUp(_x,_y);
			m_mousecapture=0;
			return;
		}

		nd_control *nd=IsMouseInside(_x,_y);
		
		if(!nd) return;

		nd->OnLMouseUp(_x,_y);

	}

	nd_control *m_mousecapture;
	S_renderdata m_renderdata;

	virtual void Render(double _width, double _height){
		m_renderdata.vw=_width;
		m_renderdata.vh=_height;

		std::list<nd_control*>::iterator ci;
		for (ci=m_controls.begin();ci!=m_controls.end(); ++ci){
			(*ci)->Render(m_renderdata);
		}
	}
};

class nd_scrollbar :public nd_squarecontrol{
public: 
	nd_scrollbar(const wchar_t *_name,double _x,double _y, double _w, double _h,double _minv,double _maxv, double *_pointervalue):
		nd_squarecontrol(_name,_x,_y,_w,_h),m_minv(_minv),m_maxv(_maxv),m_pointervalue(_pointervalue)
	{
		m_value=0.5*(m_minv+m_maxv);
		if (m_pointervalue) m_value=*m_pointervalue;
		m_moving=false;
	}

	virtual ~nd_scrollbar(){

	}

	double m_minv,m_maxv,m_value;
	double *m_pointervalue;
	bool m_moving;

	double GetValueAtX(double _x){
		double normcoord = (_x-m_x)/m_w;

		if (normcoord<0.0) normcoord=0.0;
		else if (normcoord>1.0) normcoord=1.0;

		return m_minv+normcoord*(m_maxv-m_minv);
	}

	double GetXAtValue(double _v){
		double normcoord = (_v-m_minv)/(m_maxv-m_minv);
		return m_x+normcoord*m_w;
	}

	virtual void OnLMouseDown(int _x, int _y){
		m_value=GetValueAtX(_x);
		if(m_pointervalue)*m_pointervalue=m_value;
		m_moving=true;
		
	}
	virtual void OnMouseMove(int _x, int _y){
		if (!m_moving) return;
		m_value=GetValueAtX(_x);
		if(m_pointervalue)*m_pointervalue=m_value;		
	}

	virtual void OnLMouseUp(int _x, int _y){
		m_value=GetValueAtX(_x);
		if(m_pointervalue)*m_pointervalue=m_value;	
		m_moving=false;
	}

	virtual void Render(S_renderdata& _rs) {
	nd_squarecontrol::Render(_rs);

	double xv = GetXAtValue(m_value);

		glColor4d(1.0,0.0,0.0,0.5);

		glBegin(GL_QUADS);
		
		glVertex2d(m_x,m_y+2.0);
		glVertex2d(xv,m_y+2.0);
		glVertex2d(xv,m_y+m_h-2.0);
		glVertex2d(m_x,m_y+m_h-2.0);
		
		glEnd();
	}
	

};

class nd_scrollbarround :public nd_roundcontrol{
public: 
	nd_scrollbarround(const wchar_t *_name,double _x,double _y, double _r,double _minv,double _maxv, double *_pointervalue):
		nd_roundcontrol(_name,_x,_y,_r),m_minv(_minv),m_maxv(_maxv),m_pointervalue(_pointervalue)
	{
		m_value=0.5*(m_minv+m_maxv);
		if (m_pointervalue) m_value=*m_pointervalue;
	}

	virtual ~nd_scrollbarround(){

	}


	double m_minv,m_maxv,m_value;
	double *m_pointervalue;

	double GetValueAtXY(double _x,double _y){
		double angle = atan2(_y-m_y,_x-m_x);
		if (angle<0.0) angle+=2.0*M_PI;

		double normalizedangle=angle/(2.0*M_PI);

		return m_minv+normalizedangle*(m_maxv-m_minv);
	}

	double GetAngleAtValue(double _v){
		double normalizedangle = (_v-m_minv)/(m_maxv-m_minv);
		return normalizedangle*2.0*M_PI;
	}

	virtual void OnLMouseDown(int _x, int _y){
		m_value=GetValueAtXY(_x,_y);
		if(m_pointervalue)*m_pointervalue=m_value;
		
	}
	virtual void OnMouseMove(int _x, int _y){
	}
	virtual void OnLMouseUp(int _x, int _y){
	}

	virtual void Render(S_renderdata& _rs) {
	nd_roundcontrol::Render(_rs);

	double angle = GetAngleAtValue(m_value);

		glColor4d(1.0,1.0,1.0,1.0);

		glBegin(GL_LINES);
		
		glVertex2d(m_x,m_y);
		glVertex2d(m_x+m_r*cos(angle),m_y+m_r*sin(angle));
		
		glEnd();
		}
	

};