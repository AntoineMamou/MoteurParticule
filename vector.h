#pragma once
#include "ofMain.h"

class vect {
public:
	float x, y, z;
	vect();
	vect(float x, float y, float z);

	vect operator+(const vect & others) const;
	vect operator*(float constante);
	vect operator-(const vect & others) const;
	void operator+=(vect & others);

	float ProduitScalaire(vect & others);
	vect ProduitVectoriel(vect & others);

	float getNorm();
	float getNormSquared();

	vect normalize();
	vect composantProduct(vect & other);
};
