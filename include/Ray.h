#ifndef RAY_H
#define RAY_H

#include <iostream>
#include <vector>
#include <math.h>

#include "Sphere.h"
#include "Vector_Math.h"
#include "Helper.h"
#include "Triangle.h"
#include "Scene.h"

class Sphere;
class Triangle;
class Scene;
struct HitInfo;

using namespace std;

class Ray {
public:
	vector<float> origin_, dir_;
	bool isInObj_;
	Ray();
	//~Ray();
	Ray(vector<float>, vector<float>, bool);

	void printValues();

	void setOrigin(vector<float>);
	void setDir(vector<float>);

	vector<float> getOrigin();
	vector<float> getDir();

	float aValue();
	float bValue(Sphere &s);
	float cValue(Sphere &s);
	int numIntersections(Sphere &s);
	float closestIntersection(Sphere &s);
	float closestIntersection(Triangle &t);

	vector<float> intersectPoint(float length);
};

Ray getIfromIncident(Ray &r, vector<float> intersectPt); // compute I from I'
Ray getReflectRay(vector<float> intersectPt, vector<float> norm, float aoi, Ray &i);
Ray getRefractRay(vector<float> intersectPt, vector<float> norm, float cosi, Ray &i, float ni, float nt);


#endif	