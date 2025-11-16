#include "../include/Sphere.h"

Sphere::Sphere() {
	origin_ = vector<float>{ 0, 0, 0 };
	radius_ = 0.0;
	materialIndex_ = -1;
	material_ = 0;
}
Sphere::Sphere(vector<float> origin, float radius, int materialIndex, int material) {
	origin_ = origin;
	radius_ = radius;
	materialIndex_ = materialIndex;
	material_ = material;
}

void Sphere::print() {
	cout << "Sphere info:" << endl << "Origin: ";
	for (int i = 0; i < 3; i++) {
		cout << origin_.at(i) << " ";
	}
	cout << endl;
	cout << "radius: " << radius_ << " materialIndex: " << materialIndex_ << " textureIndex: " << materialIndex_ << endl;
}

vector<float> Sphere::getNormal(vector<float> intersectPt) {
	return normalizeVector((intersectPt - origin_) / radius_);
}


vector<float> sphereTextCoord(vector<float> p, Sphere &s) {
	//  phi = acos[(z – zc)/r] 
	float phi = acosf((p.at(2) - s.origin_.at(2)) / s.radius_);
	// theta = atan[(y – yc) / (x – xc)]
	float theta = atanf((p.at(1) - s.origin_.at(1)) / (p.at(0) - s.origin_.at(0)));

	if (theta < 0) {
		theta += (2 * M_PI);
	} 
	vector<float> textCoords;
	textCoords.push_back(theta / (2 * M_PI));  // u = theta / 2pi
	// textCoords.push_back((theta + M_PI) / (2 * M_PI));  // u = theta + pi / 2pi.
	textCoords.push_back(phi / M_PI);		   // v = phi / pi
	
	return textCoords;
}
