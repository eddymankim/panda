#pragma once
#include "nd_viewportgl.h"
#include "C_voxel.h"
#include "C_sphere.h"
#include "C_polyline.h"

#include "TUIO/TuioListener.h"
#include "TUIO/TuioClient.h"
#include <math.h>

using namespace TUIO;

#include "nd_control.h"

class ND_theviewport :
	public ND_viewportGL, public TuioListener, public nd_controlmanager
{
public:
	ND_theviewport(void);
	virtual ~ND_theviewport(void);

	double m_vangle;
	double m_vangle0;
	double m_vdistance;
	double m_x0;

	double m_vangley;
	double m_vangley0;
	double m_y0;

	C_polyline_manager m_polyman;

	std::vector<C_sphere> m_spheres;

	ND_vector m_mouse3d;

	C_voxel_region m_voxels;

    GLuint m_font2;
	GLuint m_font3;


	//............................................interaction
	void RenderUnderlay2D();
	void Render3D();
	void RenderOverlay2D();
	//void DrawVoxel(double _x, double _y, double _z, double edgeWidth);

	void OnLMouseDown(double _x, double _y);
	void OnLMouseUp(double _x, double _y);
	void OnRMouseDown(double _x, double _y);
	void OnRMouseUp(double _x, double _y);
	void OnMouseMove(double _x, double _y);
	void OnResize();


	public: //REACTIVISION
		void addTuioObject(TuioObject *tobj);
		void updateTuioObject(TuioObject *tobj);
		void removeTuioObject(TuioObject *tobj);

		void addTuioCursor(TuioCursor *tcur);
		void updateTuioCursor(TuioCursor *tcur);
		void removeTuioCursor(TuioCursor *tcur);

		void refresh(TuioTime frameTime);


		TuioClient m_client;



	
};

