#include "constraint.h"
#include <cmath>

// --------------------------
// Classe Rod (tige rigide)
// --------------------------
Rod::Rod(particule * a, particule * b, float len): p1(a), p2(b), length(len) { }

void Rod::checkConstraint(std::vector<Contact> & contacts) {
	vect delta = p2->getPosition() - p1->getPosition();
	float currentLength = delta.getNorm();

	if (fabs(currentLength - length) > 0.001f) {
		vect normal = delta.normalize();
		float penetration = currentLength - length;

		// Si la tige est trop courte → on inverse la normale
		if (penetration < 0)
			normal = normal * -1;

		contacts.emplace_back(p1, p2, normal, fabs(penetration), 0.0f);
	}
}

// --------------------------
// Classe Cable (corde souple)
// --------------------------
Cable::Cable(particule * a, particule * b, float maxL, float rest): p1(a), p2(b), maxLength(maxL), restitution(rest) { }

void Cable::checkConstraint(std::vector<Contact> & contacts) {
	vect delta = p2->getPosition() - p1->getPosition();
	float currentLength = delta.getNorm();

	// Si la corde est plus longue que sa longueur max → collision virtuelle
	if (currentLength > maxLength) {
		vect normal = delta.normalize();
		float penetration = currentLength - maxLength;
		contacts.emplace_back(p1, p2, normal, penetration, restitution);
	}
}
