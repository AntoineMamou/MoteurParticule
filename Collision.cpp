#include "collision.h"


// --------------------------
// Détection de collisions entre particules
// --------------------------
void detectCollisions(std::vector<particule> & particles, std::vector<Contact> & contacts, float rayon = 5.0f) {
	for (int i = 0; i < particles.size(); ++i) {
		for (int j = i + 1; j < particles.size(); ++j) {

			vect delta = particles[j].getPosition() - particles[i].getPosition();
			float dist = delta.getNorm();

			if (dist < 2 * rayon && dist > 0.0001f) {
				vect normal = delta.normalize();
				float penetration = 2 * rayon - dist;
				contacts.emplace_back(&particles[i], &particles[j], normal, penetration, 0.3f);
			}
		}

	}
}

// --------------------------
// Détection des collisions avec le sol (y = groundY)
// --------------------------
void detectGroundContacts(std::vector<particule> & particles, std::vector<Contact> & contacts, float groundY = 600.0f, float rayon = 5.0f) {
	for (auto & p : particles) {
		float y = p.getPosition().y;
		if (y >= groundY - rayon) {
			float penetration = y + rayon - groundY;
			//normale vers le HAUT (0, +1, 0) car on repousse vers le haut
			contacts.emplace_back(&p, nullptr, vect(0, 1, 0), penetration, 0.5f);
		}
	}
}


// --------------------------
// Résolution d’un contact
// --------------------------
void resolveContact(Contact & c) {
	particule * p1 = c.p1;
	particule * p2 = c.p2;

	//Correction des positions (éviter l’interpénétration)
	if (c.penetration > 0) {
		float totalInvMass = 0;
		if (p1->getMasse() > 0) totalInvMass += 1.0f / p1->getMasse();
		if (p2 && p2->getMasse() > 0) totalInvMass += 1.0f / p2->getMasse();

		if (totalInvMass > 0) {
			vect correction = c.normal * (c.penetration / totalInvMass);
			if (p1->getMasse() > 0)
				p1->setPosition(p1->getPosition() - correction * (1.0f / p1->getMasse()));
			if (p2 && p2->getMasse() > 0)
				p2->setPosition(p2->getPosition() + correction * (1.0f / p2->getMasse()));
		}
	}

	//Calcul des vitesses relatives
	vect v1 = p1->getVitesse();
	vect v2 = (p2) ? p2->getVitesse() : vect(0, 0, 0);
	vect relVel = v1 - v2;
	float velAlongNormal = relVel.ProduitScalaire(c.normal);

	// S'éloignent déjà → rien à faire
	if (velAlongNormal > 0) return;

	//Calcul de l’impulsion correcte
	float invMass1 = (p1->getMasse() > 0) ? 1.0f / p1->getMasse() : 0;
	float invMass2 = (p2 && p2->getMasse() > 0) ? 1.0f / p2->getMasse() : 0;

	float j = -(1 + c.restitution) * velAlongNormal;
	j /= (invMass1 + invMass2 + 1e-6f); // petite sécurité pour éviter les divisions par 0

	vect impulse = c.normal * j;

	//Appliquer l’impulsion proportionnelle à la masse
	if (p1->getMasse() > 0)
		p1->setVitesse(p1->getVitesse() + impulse * invMass1);

	if (p2 && p2->getMasse() > 0)
		p2->setVitesse(p2->getVitesse() - impulse * invMass2);
}
