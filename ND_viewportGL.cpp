#include "StdAfx.h"
#include "ND_viewportGL.h"


bool ND_viewportGL::s_initialized=false;
WNDCLASSEX ND_viewportGL::s_wclass;
const wchar_t *ND_viewportGL::s_classname=L"NDGLVIEWPORT";

ND_viewportGL::ND_viewportGL(void):
	m_hwnd(0), m_hdc(NULL), m_hglrc(NULL), m_pixelformat(0), m_GLfontListBase(0),
	m_w(0.0), m_h(0.0),
	m_x(0.0), m_y(0.0),
	m_busyrendering(false)
{
	SetBgColour(1.0, 1.0, 1.0);
}


ND_viewportGL::~ND_viewportGL(void)
{
	GLRelease();
}

void ND_viewportGL::SetBgColour(double _r, double _g, double _b) {
	m_bgcolor[0]=_r;
	m_bgcolor[1]=_g;
	m_bgcolor[2]=_b;
}


//..............................................windows

void ND_viewportGL::Create(HWND _parent, int _x, int _y, int _w, int _h, DWORD timermsecs) {
	SIntializeClass();

	if (m_hwnd) return;
	
	m_w=_w;
	m_h=_h;

	m_hwnd = CreateWindowEx(
			WS_EX_NOPARENTNOTIFY, 
			s_classname, 
			L"NDGL", 
			WS_CHILD | WS_VISIBLE |WS_CLIPSIBLINGS|WS_CLIPCHILDREN, 
			_x, 
			_y, 
			_w, 
			_h, 
			_parent, NULL, NULL, NULL);

	SetWindowLongPtr(m_hwnd, GWLP_USERDATA, (LONG) this); //it gives HWND a pointer to ND_viewportGL

	InitializeGL();

	SetTimer(m_hwnd, 0, timermsecs, NULL);

	ShowWindow(m_hwnd, SW_SHOW);
	UpdateWindow(m_hwnd);
	Resize();
}

void ND_viewportGL::SIntializeClass() {
	if (s_initialized) return;

	ZeroMemory(&s_wclass, sizeof(s_wclass));
	s_wclass.cbSize = sizeof(WNDCLASSEX);

	s_wclass.style			= CS_OWNDC;
	s_wclass.lpfnWndProc	= SClassProc;
	s_wclass.cbClsExtra		= 0;
	s_wclass.cbWndExtra		= 16;
	s_wclass.hInstance		= 0;
	s_wclass.hIcon			= 0;
	s_wclass.hCursor		= LoadCursor(NULL, IDC_ARROW);
	s_wclass.hbrBackground	= (HBRUSH)GetStockObject(BLACK_BRUSH);
	s_wclass.lpszMenuName	= 0;
	s_wclass.lpszClassName	= s_classname;
	s_wclass.hIconSm		= 0;

	RegisterClassEx(&s_wclass);


	s_initialized=true;

}
	
LRESULT CALLBACK ND_viewportGL::SClassProc( HWND hwnd, UINT msg, WPARAM wParam, LPARAM lParam ) {
	ND_viewportGL *appw=(ND_viewportGL*) GetWindowLongPtr(hwnd, GWLP_USERDATA);
	if (!appw) return DefWindowProc(hwnd, msg, wParam, lParam);

	switch (msg)
	{
	case WM_MOUSEMOVE:
		return appw->Mousemove(wParam, lParam);		
	break;
	case WM_TIMER:
		return appw->Timer(wParam, lParam);
	break;
	case WM_SIZE:
		return appw->Resize();
	break;	
	case WM_RBUTTONDOWN :
		SetFocus(hwnd);
		return appw->Rmousedown(wParam, lParam);
	break;
	case WM_LBUTTONDOWN :
		SetFocus(hwnd);
		return appw->Lmousedown(wParam, lParam);			
	break;
	case WM_RBUTTONUP :
		return appw->Rmouseup(wParam, lParam);
	break;
	case WM_LBUTTONUP :
		return appw->Lmouseup(wParam, lParam);			
	break;
	case WM_CLOSE:
		appw->Close();
		return DefWindowProc(hwnd, msg, wParam, lParam); //close calls destroywindow by default
		break;	
	case WM_ERASEBKGND:
		return 1; //don't erase bg
		break;
	default:
		return DefWindowProc(hwnd, msg, wParam, lParam);
	}
	return 0;
}

LRESULT ND_viewportGL::Resize() {
	RECT crect;
	GetClientRect(m_hwnd, &crect);

	glViewport(0,0,crect.right,crect.bottom);

	m_w=crect.right;
	m_h=crect.bottom;

	OnResize();
	return DefWindowProc(m_hwnd, WM_SIZE, 0, 0);
}

LRESULT ND_viewportGL::Mousemove(WPARAM wParam, LPARAM lParam) {
	m_x = (double)(short)LOWORD(lParam); 
	m_y = m_h-(double)(short)HIWORD(lParam);

	OnMouseMove(m_x, m_y);

	return 0;
}

LRESULT ND_viewportGL::Lmousedown(WPARAM wParam, LPARAM lParam) {
	double x = (double)(short)LOWORD(lParam); 
	double y = m_h-(double)(short)HIWORD(lParam);

	OnLMouseDown(x,y);
	return 0;
}

LRESULT ND_viewportGL::Rmousedown(WPARAM wParam, LPARAM lParam) {
	double x = (double)(short)LOWORD(lParam); 
	double y = m_h-(double)(short)HIWORD(lParam);

	OnRMouseDown(x,y);
	return 0;
}

LRESULT ND_viewportGL::Lmouseup(WPARAM wParam, LPARAM lParam) {
	double x = (double)(short)LOWORD(lParam); 
	double y = m_h-(double)(short)HIWORD(lParam);

	OnLMouseUp(x,y);
	return 0;
}

LRESULT ND_viewportGL::Rmouseup(WPARAM wParam, LPARAM lParam) {
	double x = (double)(short)LOWORD(lParam); 
	double y = m_h-(double)(short)HIWORD(lParam);

	OnRMouseUp(x,y);
	return 0;
}

void ND_viewportGL::Render() {
	if (!GLBeginRender()) return;

	glDisable(GL_DEPTH_TEST);
	glDisable(GL_LIGHTING);

	glMatrixMode(GL_PROJECTION);
	glLoadIdentity();
	glOrtho(0.0, m_w, 0.0, m_h, -100.0, 100.0);

	glMatrixMode(GL_MODELVIEW);
	glLoadIdentity();
	

	RenderUnderlay2D();

	glMatrixMode(GL_PROJECTION);
	glLoadIdentity();
	gluPerspective(60.0, m_w/m_h, 0.1, 2000.0);

	glMatrixMode(GL_MODELVIEW);
	glLoadIdentity();
	gluLookAt(20.0, 20.0, 10.0, 0.0, 0.0, 0.0, 0.0, 0.0, 1.0);

	Render3D();


	glMatrixMode(GL_PROJECTION);
	glLoadIdentity();
	glMatrixMode(GL_MODELVIEW);
	glLoadIdentity();
	glOrtho(0.0, m_w, 0.0, m_h, -100.0, 100.0);

	RenderOverlay2D();


	GLEndRender();
}

LRESULT ND_viewportGL::Timer(WPARAM wParam, LPARAM lParam) {
	Render();
	return 0;
}

LRESULT ND_viewportGL::Close() {
	GLRelease();
	return 0;
}

//..............................................OpenGL base
void ND_viewportGL::InitializeGL() {
	if (m_hglrc || !m_hwnd) return;

	if (!GLSetupPixelFormat(24, 0, 24, 0)) return;

	m_hglrc = wglCreateContext(m_hdc);

	if (!m_hglrc || !wglMakeCurrent(m_hdc, m_hglrc)) {
		if (m_hglrc) wglDeleteContext(m_hglrc);
		if (m_hdc) ReleaseDC(m_hwnd, m_hdc);

		m_hdc=0;
		m_hglrc=0;		
		return;
	}


	glShadeModel (GL_SMOOTH);
	glPixelStorei(GL_UNPACK_ALIGNMENT, 1);
	glPixelStorei(GL_PACK_ALIGNMENT, 1);

	glEnable(GL_LINE_SMOOTH);
	glEnable(GL_POINT_SMOOTH);
	glHint (GL_LINE_SMOOTH_HINT, GL_NICEST);

	glEnable(GL_BLEND);
	glEnable(GL_NORMALIZE);
	glBlendFunc (GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
	glLineWidth(1.0f);

	//.......................................................SetUp font
	HDC hdct=wglGetCurrentDC();
	if (hdct) {
		//CHANGE FONT
		HFONT glFont= CreateFont(	18,0,0,0,500,
									FALSE, FALSE, FALSE,
									DEFAULT_CHARSET, OUT_DEFAULT_PRECIS, CLIP_DEFAULT_PRECIS,
									PROOF_QUALITY, FIXED_PITCH , _T("Arial Narrow"));

		SelectObject (hdct, glFont); 

		m_GLfontListBase=glGenLists(s_numchars);
		wglUseFontBitmaps(hdct, 0, s_numchars, m_GLfontListBase);
	}	
}

BOOL ND_viewportGL::GLSetupPixelFormat(BYTE depthbits, BYTE alphabits, BYTE colorbits, BYTE stencilbits) {
	GLPfdInit();

	m_pfd.dwFlags=PFD_DRAW_TO_WINDOW | PFD_SUPPORT_OPENGL | PFD_DOUBLEBUFFER;

	m_pfd.iPixelType=PFD_TYPE_RGBA;
	m_pfd.cColorBits=colorbits;
	m_pfd.cAlphaBits=alphabits;
	m_pfd.cDepthBits=depthbits;
	m_pfd.cStencilBits=stencilbits;

	m_hdc=GetDC(m_hwnd);
	
	if ( (m_pixelformat = ChoosePixelFormat(m_hdc, &m_pfd)) == 0 ) {
		MessageBox(NULL, _T("ChoosePixelFormat failed"), _T("failed"), MB_OK);
		ReleaseDC(m_hwnd, m_hdc);
		m_hdc=0;
		return FALSE;
	}
	
	if (SetPixelFormat(m_hdc, m_pixelformat, &m_pfd) == FALSE) {
		MessageBox(NULL,_T("SetPixelFormat failed"), _T("failed"), MB_OK);
		ReleaseDC(m_hwnd, m_hdc);
		m_hdc=0;
		return FALSE;
	}

	return TRUE;
}

void ND_viewportGL::GLRelease() {

	if (m_hglrc) {
		if (wglMakeCurrent(m_hdc, m_hglrc)) { 
			if (m_GLfontListBase)  glDeleteLists(m_GLfontListBase, s_numchars);
		}

		if (!wglMakeCurrent(NULL,NULL))	{				// Are We Able To Release The DC And RC Contexts?
			MessageBox(NULL,_T("Release Of DC And RC Failed."),_T("SHUTDOWN ERROR"),MB_OK | MB_ICONINFORMATION);
		}

		if (!wglDeleteContext(m_hglrc))	{				// Are We Able To Delete The RC?
			MessageBox(NULL,_T("Release Rendering Context Failed."),_T("SHUTDOWN ERROR"),MB_OK | MB_ICONINFORMATION);
		}
	}

	if (m_hwnd && m_hdc) ReleaseDC(m_hwnd, m_hdc);

	m_GLfontListBase=0;
	m_hdc=0;
	m_hglrc=0;
}

void ND_viewportGL::GLPfdInit() {
	m_pfd.nSize=sizeof(PIXELFORMATDESCRIPTOR);
	m_pfd.nVersion=1;
	m_pfd.dwFlags=PFD_DRAW_TO_WINDOW | PFD_SUPPORT_OPENGL | PFD_DOUBLEBUFFER;
	m_pfd.iPixelType=PFD_TYPE_RGBA;
	m_pfd.cColorBits=24;
	m_pfd.cRedBits=0;
	m_pfd.cRedShift=0;
	m_pfd.cGreenBits=0;
	m_pfd.cGreenShift=0;
	m_pfd.cBlueBits=0;
	m_pfd.cBlueShift=0;
	m_pfd.cAlphaBits=0;
	m_pfd.cAlphaShift=0;
	m_pfd.cAccumBits=0;
	m_pfd.cAccumRedBits=0;
	m_pfd.cAccumGreenBits=0;
	m_pfd.cAccumBlueBits=0;
	m_pfd.cAccumAlphaBits=0;
	m_pfd.cDepthBits=32;
	m_pfd.cStencilBits=0;
	m_pfd.cAuxBuffers=0;
	m_pfd.iLayerType=PFD_MAIN_PLANE;
	m_pfd.bReserved=0;
	m_pfd.dwLayerMask=0;
	m_pfd.dwVisibleMask=0;
	m_pfd.dwDamageMask=0;
}

BOOL ND_viewportGL::GLMakeCurrent() {
	if (!m_hglrc) return FALSE;
	if (wglGetCurrentContext()==m_hglrc) return TRUE;
	return wglMakeCurrent(m_hdc, m_hglrc);
}

bool ND_viewportGL::GLBeginRender() {
	if (!GLMakeCurrent() || m_busyrendering) {
		return false;
	}
	m_busyrendering=true;

	glClearColor(m_bgcolor[0], m_bgcolor[1], m_bgcolor[2], 1.0);
	glClear(GL_COLOR_BUFFER_BIT|GL_DEPTH_BUFFER_BIT);

	glShadeModel (GL_SMOOTH);

	glEnable(GL_LINE_SMOOTH);
	glEnable(GL_POINT_SMOOTH);

	glEnable(GL_BLEND);
	glEnable(GL_NORMALIZE);
	glBlendFunc (GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);

	return true;
}

void ND_viewportGL::GLEndRender() {
	glFinish();
	SwapBuffers(wglGetCurrentDC());
	m_busyrendering=false;
}



