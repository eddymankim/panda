#pragma once
class ND_viewportGL
{
public:
	ND_viewportGL(void);
	virtual ~ND_viewportGL(void);


	//............................................interaction
	virtual void RenderUnderlay2D() {}
	virtual void Render3D() {}
	virtual void RenderOverlay2D() {}

	virtual void OnLMouseDown(double _x, double _y) {}
	virtual void OnLMouseUp(double _x, double _y) {}
	virtual void OnRMouseDown(double _x, double _y) {}
	virtual void OnRMouseUp(double _x, double _y) {}
	virtual void OnMouseMove(double _x, double _y) {}
	virtual void OnResize() {}

	void SetBgColour(double _r, double _g, double _b);

	double Mx() {return m_x;}
	double My() {return m_y;}
	double Width() {return m_w;}
	double Height() {return m_h;}
	
	void SetSize(int _w, int _h) {
		if (!m_hwnd) return;
		SetWindowPos(m_hwnd, HWND_NOTOPMOST, 0, 0, _w, _h, SWP_NOZORDER|SWP_NOMOVE);
	}
private:
	double m_bgcolor[3];

	void Render();
	//..............................................windows
public:
	virtual void Create(HWND _parent, int _x, int _y, int _w, int _h, DWORD timermsecs=30);

private:
	HWND m_hwnd;

	double m_x, m_y;
	double m_w, m_h;
	
	virtual LRESULT Resize();
	virtual LRESULT Mousemove(WPARAM wParam, LPARAM lParam);
	virtual LRESULT Lmousedown(WPARAM wParam, LPARAM lParam);
	virtual LRESULT Rmousedown(WPARAM wParam, LPARAM lParam);
	virtual LRESULT Lmouseup(WPARAM wParam, LPARAM lParam);
	virtual LRESULT Rmouseup(WPARAM wParam, LPARAM lParam);
	virtual LRESULT Timer(WPARAM wParam, LPARAM lParam);
	virtual LRESULT Close();

	static bool s_initialized;
	static WNDCLASSEX s_wclass;	
	static void SIntializeClass();
	static const wchar_t *s_classname;
	static LRESULT CALLBACK SClassProc( HWND hwnd, UINT msg, WPARAM wParam, LPARAM lParam );
	//..............................................OpenGL base
public:
	void GLWriteText(double _x, double _y, double _z, const char *_txt) {
		if (!_txt) return;
	
		glRasterPos3d(_x, _y, _z);
		GLWriteText(_txt);
	}

	void GLWriteText(const char *_txt) {
		if (!_txt) return;
		glListBase(m_GLfontListBase);
		glCallLists((GLsizei)strlen(_txt), GL_UNSIGNED_BYTE, _txt);
	}

private:
	void InitializeGL();
	BOOL GLSetupPixelFormat(BYTE depthbits, BYTE alphabits, BYTE colorbits, BYTE stencilbits);
	void GLRelease();
	void GLPfdInit();
	BOOL GLMakeCurrent();

	bool GLBeginRender();
	void GLEndRender();
	

	bool m_busyrendering;
	HDC m_hdc;
	HGLRC m_hglrc;
	PIXELFORMATDESCRIPTOR m_pfd;
	int m_pixelformat;

	GLuint m_GLfontListBase;
	static const int s_numchars=256;

};

