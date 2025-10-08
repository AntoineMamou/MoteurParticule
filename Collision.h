#pragma once
#include "particule.h"
#include "vector.h"

struct Contact {
	particule * p1;
	particule * p2;
	vect normal; // normale de contact
	float penetration; // profondeur de pénétration
	float restitution; // élasticité (0 = inélastique, 1 = rebond parfait)

	Contact(particule * a, particule * b, vect n, float p, float r): p1(a), p2(b), normal(n), penetration(p), restitution(r) { }
};
