#ifndef SPHERE_H
#define SPHERE_H

#include <iostream>
#include <vector>
#include <math.h>

#include "Scene.h"
#include "Material.h"
#include "Helper.h"

using namespace std;

struct HitInfo;
struct Texture;

class Sphere {
public:
	vector<float> origin_, dir_;
	float radius_;
	int materialIndex_;
	int material_;

	int textureIndex_;
	Sphere();
	//~Sphere();
	Sphere(vector<float> origin, float radius, int materialIndex, int material);
	vector<float> getNormal(vector<float> intersectPt);

	void print();
};

vector<float> sphereTextCoord(vector<float> p, Sphere &s);

#endif	