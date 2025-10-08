#pragma once
#include "collision.h"

class Rod {
public:
	particule * p1;
	particule * p2;
	float length;

	Rod(particule * a, particule * b, float len);

	// Vérifie si la distance entre p1 et p2 respecte la contrainte
	void checkConstraint(std::vector<Contact> & contacts);
};

class Cable {
public:
	particule * p1;
	particule * p2;
	float maxLength;
	float restitution;

	Cable(particule * a, particule * b, float maxL, float rest);

	// Vérifie si la distance dépasse la longueur maximale autorisée
	void checkConstraint(std::vector<Contact> & contacts);
};
