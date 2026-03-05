#pragma once
#include "ND_vector.h"
#include <vector>
#include <math.h>
#include <list>


class C_large_grid
{
public:
	C_large_grid(void);
	~C_large_grid(void);
	ND_vector c;
	double avgtemp;
	double numberofvoxels;
	double combinedtemp;

	
};

