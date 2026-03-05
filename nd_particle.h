#pragma once
#include "ND_vector.h"

class nd_particle
{
public:
	nd_particle(void);
	~nd_particle(void);

	ND_vector p;
	ND_vector u;
	ND_vector f;
	
	unsigned char fix;
};

