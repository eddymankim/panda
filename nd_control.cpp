#include "StdAfx.h"
#include "nd_control.h"


nd_control::nd_control(const wchar_t *_name):
	m_name(_name)
{
	m_col[0]=0.5;
	m_col[1]=0.5;
	m_col[2]=0.5;
	m_col[3]=0.5;
}


nd_control::~nd_control(void)
{
}
