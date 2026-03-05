#include "StdAfx.h"
#include "ND_theviewport.h"
#include "ND_vector.h"
#include "nd_particle.h"
#include "nd_mesh.h"


/*const int nump=2500;
nd_particle pp[nump];
double dl=0.1;*/

nd_mesh ms;

bool lmousedown=false;
bool rmousedown=false;
bool avgtempon=true;
bool voxelson=true;
bool ballson=true;

ND_theviewport::ND_theviewport(void):m_client(3333)
{

	m_font2=0;
	m_font3=0;



	m_vangle=0.0;
	m_vangley=0.0;
	m_vdistance=1000.0;
	ms.CreatePlanarMesh(10.0, 900.0, 200.0, 700.0, 20, 20);
/*	int i;
	for (i=0; i<nump; i++) {
		pp[i].p.Set(i*dl, 20, 0.0);
		pp[i].u.Set(0.0, 0.0, 0.0);
		pp[i].f.Set(0.0, 0.0, 0.0);
	}*/

	m_client.addTuioListener(this);
	m_client.connect(false);

	//AddControl(new nd_squarecheckbutton(L"b1",15.0,100.0,125.0,20.0,&m_voxels.m_ambienttemperature));
	AddControl(new nd_squarecheckbutton(L"b1",15.0,140.0,100.0,20.0,&m_voxels.wallclear));
	AddControl(new nd_squarecheckbutton(L"b2",15.0,110.0,100.0,20.0,&avgtempon));
	AddControl(new nd_squarecheckbutton(L"b3",15.0,80.0,100.0,20.0,&voxelson));
	//AddControl(new nd_squarecheckbutton(L"b4",15.0,50.0,100.0,20.0,&ballson));
	//AddControl(new nd_squarecheckbutton(L"b2",10.0,60.0,40.0,20.0));
	//AddControl(new nd_squarecheckbutton(L"b2",10.0,90.0,40.0,20.0));

	//AddControl(new nd_scrollbar(L"sc1",50.0,200.0,100.16,20.0,10.0,20.0,&ms.m_gravity));
	AddControl(new nd_scrollbar(L"ambient",15.0,50.0,125.0,20.0,-40.0,40.0,&m_voxels.m_ambienttemperature));
	AddControl(new nd_scrollbar(L"optimal",15.0,20.0,125.0,20.0,-40.0,40.0,&m_voxels.m_optimaltemperature));
	

	//AddControl(new nd_scrollbarround(L"scr1",100.0,100.0,40.0,20.0,10.0, NULL));

	
	//Create the VOXELS (give dimension and resolution in x,y,z direction)
	m_voxels.Create(ND_vector(0.0,0.0,0.0),ND_vector(945.0,945.0,200.0),50,50,10);
	m_voxels.CreateLargeGrid(ND_vector(0.0,0.0,0.0),ND_vector(900.0,900.0,0.0),20,20);
}


ND_theviewport::~ND_theviewport(void)
{
	m_client.removeAllTuioListeners();
	m_client.disconnect();
}

void incrementby5(int& a) {
	if (!a) return;
	a+=5;
}

ND_vector *makenewvector() {
	ND_vector *v=new ND_vector(GetTickCount(), GetTickCount(), 0.0);
	return v;
}


void ND_theviewport::RenderUnderlay2D() {
	

}

void ND_theviewport::Render3D() {

	if (!m_font2) {
		HDC hdct=wglGetCurrentDC();
		if (hdct) {
			//CHANGE FONT
			HFONT glFont= CreateFont(	15,0,0,0,400,
										FALSE, FALSE, FALSE,
										DEFAULT_CHARSET, OUT_DEFAULT_PRECIS, CLIP_DEFAULT_PRECIS,
										PROOF_QUALITY, FIXED_PITCH , _T("Arial Narrow"));

			SelectObject (hdct, glFont); 

			m_font2=glGenLists(256);
			wglUseFontBitmaps(hdct, 0, 256, m_font2);
		}	
	}

	
	//glEnable(GL_DEPTH_TEST);

	if (!ms.p.size()) return;

	if (m_voxels.m_ineedupdate) {
		m_voxels.updatevoxeltemp(2.0);
		m_voxels.m_ineedupdate=false;
	}

	//m_vangle+=0.05;

	TuioObject *f0=0;
	TuioObject *f1=0;
	TuioObject *f2=0;

	double vrotation = 0.0;

	if (m_client.isConnected()) {

		//TuioObject *f0=m_client.getTuioObject(0);
		//TuioObject *f1=m_client.getTuioObject(1);
		

		std::list<TuioObject*> ls=m_client.getTuioObjects();

		std::list<TuioObject*>::iterator oi;
		for(oi=ls.begin(); oi!=ls.end(); ++oi) {
			if((*oi)->getSymbolID()==0) f0=*oi;
			else if((*oi)->getSymbolID()==1) f1=*oi;
			else if((*oi)->getSymbolID()==2) f2=*oi;

		
		}

		


		if(f0 && f1){
			ND_vector pf0(f0->getX()*Width(),f0->getY()*Height(),0.0);
			ND_vector pf1(f1->getX()*Width(),f1->getY()*Height(),0.0);

			ND_vector dfv;
			dfv.Diff(pf1,pf0);

			double df = dfv.Length();
			dfv.Normalize();

			double ca = cos(m_vangle);
			double sa = sin(m_vangle);

			ca = ca*0.9+dfv.x*0.1;
			sa = sa*0.9+dfv.y*0.1;

			double an = atan2(sa,ca);
			if(an<0.0) an+=2.0*M_PI;

			m_vangle = an;
			vrotation=an;
			m_vdistance = m_vdistance*0.9+50000.0/(df*2);
		}
		/*
		std::list<TuioObject*> ls=m_client.getTuioObjects();

		std::list<TuioObject*>::iterator oi;
		for(oi=ls.begin(); oi!=ls.end(); ++oi) {
		}
		*/
	}

	

	
	


	ND_vector viewer(500+m_vdistance*cos(m_vangle)*cos(m_vangley),
						500+m_vdistance*sin(m_vangle)*cos(m_vangley),
						m_vdistance*sin(m_vangley));

	glMatrixMode(GL_PROJECTION);
	glLoadIdentity();
	gluPerspective(60.0, Width()/Height(), Width()/Height(), 3000.0);

	glMatrixMode(GL_MODELVIEW);
	glLoadIdentity();
	
	
	gluLookAt(	viewer.x, 
				viewer.y, 
				viewer.z, 
				500.0, 500.0, 0.0, 
				0.0, 0.0, 1.0
			);

	

	double modelmatrix[16];
	double projectionmatrix[16];
	int viewport[4];

	glLineWidth(5.0f);
	glColor4d(0.0,0.5,0.4,0.8);
	m_polyman.Render();


	glGetDoublev(GL_MODELVIEW_MATRIX,modelmatrix);
	glGetDoublev(GL_PROJECTION_MATRIX,projectionmatrix);
	glGetIntegerv(GL_VIEWPORT,viewport);



	if(f2){

			ND_vector pdr;
			gluUnProject((1.0-f2->getX())*Width(),(1.0-f2->getY())*Height(),0.9999,modelmatrix,projectionmatrix, viewport,&pdr.x,&pdr.y,&pdr.z);
			C_sphere sph;
			sph.c=pdr;
			sph.r=30.0;


			if(f2->getAngleDegrees()<15.0 || f2->getAngleDegrees()>345.0){
				//ND_vector pdr(f2->getX()*Width(),f2->getY()*Height(),0.0);
				
				m_polyman.AddPoint(pdr);
			}
			else{
				m_polyman.EndPolyline();
			}
			
			glColor4d(1.0,0.0,0.0,1.0);
			if(ballson)sph.Render();
	}

	ND_vector mouse3dnear, mouse3dfar;

	gluUnProject(Mx(),My(),0.0,modelmatrix,projectionmatrix, viewport,&mouse3dnear.x,&mouse3dnear.y,&mouse3dnear.z);
	gluUnProject(Mx(),My(),1.0,modelmatrix,projectionmatrix, viewport,&mouse3dfar.x,&mouse3dfar.y,&mouse3dfar.z);

	m_voxels.m_mouseoverwall=m_voxels.FindWallUnderMouse(mouse3dnear,mouse3dfar);
	ND_vector dp;

	dp.Diff(mouse3dfar,mouse3dnear);
	
	
	
	

	
	

	//BOXES AT OPTIMAL LOCATIONS
	glEnable(GL_DEPTH_TEST);
	m_voxels.FindOptimalLocation();
	
	

	//RENDER WALLS
	glDisable(GL_DEPTH_TEST);
	m_voxels.RenderWalls();


	if(avgtempon){
		glDisable(GL_DEPTH_TEST);
		glColor4d(0.25, 0.25, 0.25, 1.0);
		char tx[256];
		for(int i=0; i<m_voxels.n_lg.size(); ++i){
			_snprintf(tx, 256, "%.lf", m_voxels.n_lg[i].avgtemp);

			glRasterPos3d(m_voxels.n_lg[i].c.x, m_voxels.n_lg[i].c.y, m_voxels.n_lg[i].c.z);
			glListBase(m_font2);
			glCallLists((GLsizei)strlen(tx), GL_UNSIGNED_BYTE, tx);

			//GLWriteText(m_voxels.n_lg[i].c.x, m_voxels.n_lg[i].c.y, m_voxels.n_lg[i].c.z, tx);
		}
	}

	glDisable(GL_DEPTH_TEST);
	/*
	//RENDER GRID
	glLineWidth(0.5);
	glBegin(GL_LINES);
	
	int i;
	for(i = 0; i <= 10; ++i){
		float yVal = (float)i * 100.0;
		glColor4d(0.0,0.0,0.0,1);
		glVertex3d(0.0,yVal,0.0);
		//glColor4d(0.0,0.0,0.0,0.0);
		glVertex3d(1000.0,yVal,0.0);
	}

	for(i = 0; i <= 10; ++i){
		float xVal = (float)i * 100.0;
		glColor4d(0.0,0.0,0.0,1);
		glVertex3d(xVal,0.0,0.0);
		//glColor4d(0.0,1.0,1.0,0.0);
		glVertex3d(xVal,1000.0,0.0);
	}
	
	glEnd();

	*/
	if(voxelson) m_voxels.Render();

	//Draw boxes
	/*
	for(i = 0; i < 10; i++){
		for(int j = 0; j < 10; j++){
			for(int k = 0; k < 3; k++){
			double xVal = (double)i * 100.0;
			double yVal = (double)j * 100.0;
			double zVal = (double)k * 100.0;
			DrawVoxel(xVal, yVal, zVal, 50.0);
			}
		}
	}
	*/
	//ms.p.back().p.Set(Mx(), My(), 0.0);
	//ms.nd0->p.Set(Mx(), My(), 0.0);
	//ms.nd1->p.Set(Mx(), My(), 0.0);

	//ms.Update();
	//ms.Draw();

	if (fabs(dp.z)>0.000001){
		double t =-mouse3dnear.z/dp.z;

		double xi=mouse3dnear.x+t*dp.x;
		double yi=mouse3dnear.y+t*dp.y;
		
		//MOUSE DISK RENDER
		glDisable(GL_DEPTH_TEST);
		glColor4d(0.0,0.0,0.0,0.5);
		nd_roundcontrol::RenderDisk(xi,yi,0.2,25.0,20);

		m_mouse3d.Set(xi, yi, 0.0);

		ms.nd0->p.Set(xi, yi, 0.0);
		ms.nd1->p.Set(xi, yi, 0.0);

		//draw a test plane
		/*glBegin(GL_QUADS);
			glColor4d(1.0,0.0,0.0,0.8);
			glVertex3f(100,100,200);
			glVertex3f(xi,yi,200);
			glVertex3f(xi,yi,0);
			glVertex3f(100,100,0);
		
		glEnd();
		*/

		int i,j;

		for(i=0; i<m_spheres.size();++i){
			m_spheres[i].f.Set(0.0,0.0,-100.0*m_spheres[i].GetMass());
		}

		
		ND_vector dc;
		double dd;

		for (j=0; j<m_spheres.size(); ++j){
			for (i=j+1; i<m_spheres.size(); ++i){
				m_spheres[i].Collide(m_spheres[j]);
			}
		}

		for(i=0; i<m_spheres.size();++i){
			m_spheres[i].update(0.0,1000.0,0.0,1000.0);
			glColor4d(0.0,0.5,0.0,0.25);
			m_spheres[i].Render();
		}
		
	}

	if (m_voxels.m_selnode) {

		//RENDER SELECTION DISK
		glColor4d(1.0,0.0,0.75,1.0);
		nd_roundcontrol::RenderDisk(m_voxels.m_selnode->p.x,m_voxels.m_selnode->p.y,0.3,15.0,20);
	}

}

/*
void ND_theviewport::DrawVoxel(double _x, double _y, double _z, double edgeWidth)
{
	
	
	double x1 = _x;
	double x2 = _x;
	double x3 = _x + edgeWidth;
	double x4 = _x + edgeWidth;
	double x5 = _x;
	double x6 = _x;
	double x7 = _x + edgeWidth;
	double x8 = _x + edgeWidth;
	double y1 = _y;
	double y2 = _y + edgeWidth;
	double y3 = _y + edgeWidth;
	double y4 = _y;
	double y5 = _y;
	double y6 = _y + edgeWidth;
	double y7 = _y + edgeWidth;
	double y8 = _y;
	double z1 = _z;
	double z2 = _z;
	double z3 = _z;
	double z4 = _z;
	double z5 = _z + edgeWidth;
	double z6 = _z + edgeWidth;
	double z7 = _z + edgeWidth;
	double z8 = _z + edgeWidth;

	glBegin(GL_LINES);
	glColor4d(0.0, 0.0, 0.0, 0.5);
	
	glVertex3d(x1, y1, z1);
	glVertex3d(x2, y2, z2);

	glVertex3d(x2, y2, z2);
	glVertex3d(x3, y3, z3);

	glVertex3d(x3, y3, z3);
	glVertex3d(x4, y4, z4);

	glVertex3d(x4, y4, z4);
	glVertex3d(x1, y1, z1);

	glVertex3d(x5, y5, z5);
	glVertex3d(x6, y6, z6);

	glVertex3d(x6, y6, z6);
	glVertex3d(x7, y7, z7);

	glVertex3d(x7, y7, z7);
	glVertex3d(x8, y8, z8);

	glVertex3d(x8, y8, z8);
	glVertex3d(x5, y5, z5);

	glVertex3d(x1, y1, z1);
	glVertex3d(x5, y5, z5);

	glVertex3d(x2, y2, z2);
	glVertex3d(x6, y6, z6);

	glVertex3d(x3, y3, z3);
	glVertex3d(x7, y7, z7);

	glVertex3d(x4, y4, z4);
	glVertex3d(x8, y8, z8);
	glEnd();
	
}
*/


void ND_theviewport::RenderOverlay2D() {


	
	


	
	nd_controlmanager::Render(Width(), Height());
	/*
	if (!m_font3) {
		HDC hdct=wglGetCurrentDC();
		if (hdct) {
			//CHANGE FONT
			HFONT glFont= CreateFont(	20,0,0,0,800,
										FALSE, FALSE, FALSE,
										DEFAULT_CHARSET, OUT_DEFAULT_PRECIS, CLIP_DEFAULT_PRECIS,
										PROOF_QUALITY, FIXED_PITCH , _T("Arial Narrow"));

			SelectObject (hdct, glFont); 

			m_font3=glGenLists(256);
			wglUseFontBitmaps(hdct, 0, 256, m_font2);
		}	
	}

	glColor4d(0.0, 0.0, 0.0, 1.0);
	char tx2[256];
	_snprintf(tx2, 256, "THERMAL WALL DESIGNER");

	glRasterPos3d(15.0, Height()-25.0, 0.0);
	glListBase(m_font3);
	glCallLists((GLsizei)strlen(tx2), GL_UNSIGNED_BYTE, tx2);
	*/

	
	glColor4d(0.0, 0.0, 0.0, 1.0);
	char txt1[64];
	_snprintf(txt1, 64, "PANDA 1.0b");
	//_snprintf(txt, 64, "hello=%.2lf : %.3lf", m_voxels.mintemp, m_voxels.maxtemp);
	GLWriteText(15.0, Height()-25.0, 0.0, txt1);

	glColor4d(0.0, 0.0, 0.0, 1.0);
	char txt10[64];
	_snprintf(txt10, 64, "(outdoor-thermal-wall-designer-er)");
	//_snprintf(txt, 64, "hello=%.2lf : %.3lf", m_voxels.mintemp, m_voxels.maxtemp);
	GLWriteText(15.0, Height()-42.0, 0.0, txt10);
	
	

	glDisable(GL_DEPTH_TEST);

	char txt[64];
	_snprintf(txt, 64, "minimum temp. = %.2lf", m_voxels.mintemp);
	GLWriteText(19.0, 220.0, 0.0, txt);

	char txt5[64];
	_snprintf(txt5, 64, "maximum temp. = %.2lf", m_voxels.maxtemp);
	GLWriteText(19.0, 200.0, 0.0, txt5);
	
	glColor4d(1.0, 1.0, 1.0, 1.0);
	char txt3[64];
	_snprintf(txt3, 64, "ambient temp. = %.2lf", m_voxels.m_ambienttemperature);
	GLWriteText(19.0, 55.0, 0.0, txt3);

	char txt6[64];
	_snprintf(txt6, 64, "optimal temp. = %.2lf", m_voxels.m_optimaltemperature);
	GLWriteText(19.0, 25.0, 0.0, txt6);

	char txt7[64];
	_snprintf(txt7, 64, "clear walls");
	GLWriteText(19.0, 145.0, 0.0, txt7);

	char txt8[64];
	_snprintf(txt8, 64, "hide avg. values");
	GLWriteText(19.0, 115.0, 0.0, txt8);

	char txt9[64];
	_snprintf(txt9, 64, "hide voxels");
	GLWriteText(19.0, 85.0, 0.0, txt9);
	
	glColor4d(0.0, 0.0, 0.0, 1.0);
	char txt4[64];
	_snprintf(txt4, 64, "selected wall temp. = %.2lf", m_voxels.m_temperatureonclick);
	GLWriteText(19.0, 180.0, 0.0, txt4);

	
	
	


	if (!m_client.isConnected()) return;
	//m_client listener
	std::list<TuioObject*> ls=m_client.getTuioObjects();

	
	glBegin(GL_LINES);
	glColor4d(1.0, 0.0, 0.0, 1.0);
	std::list<TuioObject*>::iterator oi;
	for(oi=ls.begin(); oi!=ls.end(); ++oi) {
		m_voxels.IncreaseTemperature((*oi)->getX(), (*oi)->getY(),0.0,2.0);

		//glVertex2d(0.0, 0.0);
		//glVertex2d((*oi)->getX()*Width(), (*oi)->getY()*Height());
	}
	glEnd();
	
}

void ND_theviewport::OnLMouseDown(double _x, double _y) {
	nd_controlmanager::OnLMouseDown(_x,_y);
	
	
	
	m_voxels.m_changingwall=0;

	m_voxels.m_selnode=m_voxels.FindClosestNode(m_mouse3d,50.0);

	if (!m_voxels.m_selnode) {
		if (m_voxels.m_mouseoverwall) {
			m_voxels.m_changingwall=m_voxels.m_mouseoverwall;
			m_voxels.m_temperatureonclick=m_voxels.m_changingwall->temperature;
		}
		else {
			if(lmousedown=true){
				m_voxels.m_ineedupdate=true;
			}
			lmousedown=true;
		}
	}

	


	m_x0=_x;
	m_vangle0=m_vangle;

	m_y0=_y;
	m_vangley0=m_vangley;

	

}

void ND_theviewport::OnLMouseUp(double _x, double _y) {
	nd_controlmanager::OnLMouseUp(_x,_y);
	lmousedown=false;

	m_voxels.m_changingwall=0;
	m_voxels.m_selnode=0;
	m_voxels.updatevoxeltemp(2.0);
}

void ND_theviewport::OnRMouseDown(double _x, double _y) {
	rmousedown=true;

	//CREATE SPHERES ON RIGHT MOUSE DOWN
	
	C_sphere sp;
	sp.c=m_mouse3d;
	sp.u.Set(100.0,100.0,0.0);
	sp.c.z=500.0;
	
	//RANDOM SPHERE SIZES
	sp.r=5.0+20.0*(rand()%1000)*0.001;

	m_spheres.push_back(sp);

	

	m_voxels.m_selnode=m_voxels.AddNode(m_mouse3d);
}

void ND_theviewport::OnRMouseUp(double _x, double _y) {
	rmousedown=false;

	if (m_voxels.m_selnode) {
		m_voxels.AddWall(m_voxels.m_selnode,m_voxels.AddNode(m_mouse3d));
		m_voxels.m_selnode=0;
	}
	m_voxels.updatevoxeltemp(2.0);
}

void ND_theviewport::OnMouseMove(double _x, double _y) {
	nd_controlmanager::OnMouseMove(_x,_y);
	if (m_mousecapture) return;

	if (lmousedown) {
		m_vangle=m_vangle0+(_x-m_x0)*0.02;
		m_vangley=m_vangley0+(_y-m_y0)*0.01;

		if (m_vangley>3.14*0.5) m_vangley=3.14*0.5;
		else if (m_vangley<-3.14*0.5) m_vangley=-3.14*0.5;
	}

	if(m_voxels.m_selnode && !rmousedown){
		m_voxels.m_selnode->p=m_mouse3d;
		m_voxels.m_ineedupdate=true;
	}

	if (m_voxels.m_changingwall) {
		m_voxels.m_changingwall->temperature=m_voxels.m_temperatureonclick+(_y-m_y0)*0.2;
		m_voxels.m_ineedupdate=true;
	}
}

void ND_theviewport::OnResize() {
}


//........................REACTIVISION
void ND_theviewport::addTuioObject(TuioObject *tobj) {
	//std::cout << "add obj " << tobj->getSymbolID() << " (" << tobj->getSessionID() << ") "<< tobj->getX() << " " << tobj->getY() << " " << tobj->getAngle() << std::endl;
}

void ND_theviewport::updateTuioObject(TuioObject *tobj) {
	if (!tobj) return;
	//std::cout << "set obj " << tobj->getSymbolID() << " (" << tobj->getSessionID() << ") "<< tobj->getX() << " " << tobj->getY() << " " << tobj->getAngle() 
	//			<< " " << tobj->getMotionSpeed() << " " << tobj->getRotationSpeed() << " " << tobj->getMotionAccel() << " " << tobj->getRotationAccel() << std::endl;
}

void ND_theviewport::removeTuioObject(TuioObject *tobj) {
	//std::cout << "del obj " << tobj->getSymbolID() << " (" << tobj->getSessionID() << ")" << std::endl;
}

void ND_theviewport::addTuioCursor(TuioCursor *tcur) {
	//std::cout << "add cur " << tcur->getCursorID() << " (" <<  tcur->getSessionID() << ") " << tcur->getX() << " " << tcur->getY() << std::endl;
}

void ND_theviewport::updateTuioCursor(TuioCursor *tcur) {
	//std::cout << "set cur " << tcur->getCursorID() << " (" <<  tcur->getSessionID() << ") " << tcur->getX() << " " << tcur->getY() 
	//			<< " " << tcur->getMotionSpeed() << " " << tcur->getMotionAccel() << " " << std::endl;
}

void ND_theviewport::removeTuioCursor(TuioCursor *tcur) {
	//std::cout << "del cur " << tcur->getCursorID() << " (" <<  tcur->getSessionID() << ")" << std::endl;
}

void  ND_theviewport::refresh(TuioTime frameTime) {
	//std::cout << "refresh " << frameTime.getTotalMilliseconds() << std::endl;
}
