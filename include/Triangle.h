#ifndef TRIANGLE_H
#define TRIANGLE_H

#include <iostream>
#include <vector>

#include "Vector_Math.h"
#include "Scene.h"
#include "Ray.h"
#include "Material.h"
#include "Helper.h"

using namespace std;

class Triangle;
class Sphere;
class Ray;
class Material;
class Scene;
struct HitInfo;

struct BaryCoords {
	float alpha_;
	float beta_;
	float gamma_;
};

class Triangle {
public:
	vector<float> p0_, p1_, p2_;
	vector<float> e1_, e2_;
	vector<float> n_;
	float a_, b_, c_, d_;
	float totalArea_;

	bool isShaded_;
	bool isTextured_;

	int texture_i_; // index of triangle's texture in the texture array. -1 if untextured
	int materialIndex_;

	vector<vector<float>> point_normals_;
	vector<vector<float>> texture_coords_; // 2d txture coords for all 3 points,

	Triangle();
	Triangle(vector<float> p0, vector<float> p1, vector<float> p2);
	Triangle(vector<float> p0, vector<float> p1, vector<float> p2, int texture_i);
	//~Triangle();
	//Triangle(vector<float> origin, float radius, int materialIndex, int material);
	BaryCoords* getBaryCoords(vector<float> p);
	void print();
};

float solveForD(float a, float b, float c, vector<float> p);
vector<float> interpolatedNormal(BaryCoords *bc, vector<float> &pt, Scene &scene, vector<int> normIndices);
vector<float> handleTriangle(HitInfo &hi, Ray &r, Scene &scene, int depth);

bool isInterior(BaryCoords *bc);

#endif	