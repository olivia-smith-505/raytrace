#ifndef SCENE_H
#define SCENE_H

#include <iostream>
#include <vector>
#include <map>

#include "Sphere.h"
#include "Helper.h"
#include "Ray.h"
#include "Material.h"
#include "Light.h"
#include "Triangle.h"

class Triangle;
class Sphere;
class Ray;
class Material;
class Scene;
class Light;
struct BaryCoords;

using namespace std;

struct HitInfo { // store data regarding multiple objects
	int objCode_; // 0 = sphere, 1 = triangle, -1 = nothing

	bool hasSphere_;
	float sphereDistance_;
	int sphere_i_;
	vector<float> intersectPtS_;

	bool hasTriangle_;
	float triangleDistance_;
	int triangle_i_;  // index of this triangle in the triangle array
	BaryCoords *bc_;
	vector<float> intersectPtT_;
};

class Scene {
public: 
	Scene();
	//~Scene();
	/*
	Scene(vector<float> eye, vector<float> viewDir, vector<float> up,
		vector<float> bgColor, vector<float> imgSize, float hfov,
		vector<Sphere> spheres, vector<Material> objMaterials,
		vector<Light> lights, vector<vector<float>> triVerts, vector<vector<int>> triIndices);
	*/
	
	// attributes
	vector<float> eye_, viewDir_, up_, bgColor_, imgSize_;
	float hfov_, distance_;
	vector<Sphere> spheres_;
	vector<Material> objMaterials_;
	vector<Light> lights_;
	vector<Texture> textures_;

	// triangle-specific attributes
	vector<Triangle> triangles_; 
	vector<vector<float>> triVerts_;   // triangle vertices
	vector<vector<float>> textCoords_; // texture coordinates associates with a vertice
	vector<vector<float>> vertNorms_;  // normals for associated with a triangle vertice

	vector<vector<int>> triIndices_;  // indices that specify a triangle's vertices
	vector<vector<int>> textIndices_; // indices that specify a triangle's texture coordinates
	vector<vector<int>> normIndices_; // indices that specify a triangle's vertice normals
	vector<int> triMatIndices_;
	vector<int> texture_i_;			  // triangle specific attr, indicates texture of triangle (-1 if no txtr associated)

	// an efficient way to keep tabs on neighboring triangles for each vertice
	map<vector<float>, vector<int>> triNeighbors;  // note that the int = triangles' index in the triangle array

	// setters
	void setEye(vector<float> eye) { eye_ = eye; };
	void setView(vector<float> viewDir) { viewDir_ = viewDir; };
	void setUp(vector<float> up) { up_ = up; };
	void setBg(vector<float> bgColor) { bgColor_ = bgColor; };
	void setSize(vector<float> imgSize) { imgSize_ = imgSize; };
	void setHfov(float hfov) { hfov_ = hfov; };
	void setDistance(float distance) { distance_ = distance; };

	void setSpheres(vector<Sphere> spheres) { spheres_ = spheres; };
	void setMaterials(vector<Material> objMaterials) { objMaterials_ = objMaterials; }
	void setLights(vector<Light> lights) { lights_ = lights; }
	void setTriVerts(vector<vector<float>> verts) { triVerts_ = verts; }
	void setTriIndices(vector<vector<int>> indices) { triIndices_ = indices; }
	void setTextIndices(vector<vector<int>> indices) { textIndices_ = indices; }
	void setNormIndices(vector<vector<int>> indices) { normIndices_ = indices; }

	// adders
	void addSphere(Sphere &sphere) { spheres_.push_back(sphere); };
	void addMaterial(Material objMaterial) { objMaterials_.push_back(objMaterial); };
	//void addLight(Light light) { lights_.push_back(light); };
	void addTexture(Texture texture) { textures_.push_back(texture); };
	void addTextureI(int index) { texture_i_.push_back(index); };

	void addTriVert(vector<float> point) { triVerts_.push_back(point); };
	void addVertNorm(vector<float> norm) { vertNorms_.push_back(norm); };
	void addTextCoord(vector<float> coord) { textCoords_.push_back(coord); };

	void addTriIndices(vector<int> indices) { triIndices_.push_back(indices); };
	void addTextIndices(vector<int> indices) { textIndices_.push_back(indices); };
	void addNormIndices(vector<int> indices) { normIndices_.push_back(indices); };

	// misc
	void printContents();
	void checkParameters();
	void processTriangles();
	HitInfo closestIntersection(Ray &ray, float maxDistance);
	vector<float> avgTriNorms(vector<float> p);
};
/*
int getObjCode(HitInfo &hi) {
	if (hi.hasSphere_ && hi.hasTriangle_) {
		if (hi.sphereDistance_ < hi.triangleDistance_) { return 0; }
		else { return 1; }
	}
	else if(hi.hasSphere_) { return 0; }
	else if(hi.hasTriangle_{ return 1; }
	else { return -1; } // no intersection
};
*/
vector<float> getIntersectionPoint(HitInfo &hi);
vector<float> getNormFromHI(HitInfo &hi, Scene &scene);
int getMaterialIndex(HitInfo &hi, Scene &scene);
float getDistance(HitInfo &hi);

#endif