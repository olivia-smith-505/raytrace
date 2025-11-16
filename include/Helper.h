#ifndef HELPER_H
#define HELPER_H

#include <stdio.h>
#include <iostream>
#include <vector>
#include <fstream>
#include <iomanip>
#include <map>
#include <math.h>
#include <string>
#include <string.h>
// <bits/stdc++.h> is GCC-specific and not available on some platforms (e.g. macOS/clang++)
// It was removed to improve portability. If additional headers are required, add them explicitly.

#include "Sphere.h"
#include "Scene.h"
#include "Ray.h"
#include "Material.h"
#include "Light.h"
#include "Triangle.h"

using namespace std;

class Scene;
class Sphere;
class Triangle;
class Ray;
class Light;
class Material;
struct BaryCoords;
struct HitInfo;

//define string types so i can use map strings to a switch case later
enum StringValue { eyeVal, viewVal, upVal, hfovVal, sizeVal, bgVal, mtlcolorVal, 
				   sphereVal, cylVal, lightVal, triVertVal, triIndVal, vertNormVal, 
					vertTextVal, textFileVal};
map<string, StringValue> initializeStringValues();

Scene createSceneFromFile(string inputName);

int calculatePixel(int horizontal, int vertical, vector<float> imsize);
int calculatePixel2(int horizontal, int vertical, int width);

vector<float> illuminate(Ray incident, HitInfo &hi, Scene &scene, vector<int> txtrCol, int depth); // 0bjcode 0 = sphere, 1 = tri
vector<int> shadeCast(vector<Sphere> &spheres, Light &light, vector<float> &intersectPoint, float distance);

int createPpm(int width, int height, int pixels[], string outputName, int pixelLen);

void handleF(string line, Scene &scene, int textureStateIndex , int materialStateIndex);
int textCoordToImgIndex(Texture &t, vector<float> &paramCoord);
int textCoordToImgIndexTri(Texture &t, HitInfo &hi, vector<vector<float>> &txtCoords);

Texture handleTextureFile(string token);
vector<float> handleSphere(HitInfo &hi, Ray &r, Scene &scene, int depth);

vector<float> rayTrace(Ray &r, HitInfo &hitInfo, Scene &scene, int depth);

#endif	