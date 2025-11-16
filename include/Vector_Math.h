#ifndef VECTOR_MATH_H
#define VECTOR_MATH_H

#include <iostream>
#include <vector>
#include <math.h>

#include "Sphere.h"


using namespace std;

float magnitudeVector(vector<float> u);
float dotVector(vector<float> u, vector<float> v);
vector<float> crossVectors(vector<float> u, vector<float> v);

vector<float> negateVector(vector<float> u);
//vector<float> absVector(vector<float> u);

vector<float> normalizeVector(vector<float> u);
void printVector(vector<float> u);

vector<float> calculateCorner(float d, vector<float> origin, vector<float> n, vector<float> u, vector<float> v, float worldW, float worldH, string pos);
vector<float> calculateStep(vector<float> c1, vector<float> c2, int p);
vector<float> calculateDir(vector<float> p1, vector<float> p2);
float calculateDistance(vector<float> p1, vector<float> p2);
//vector<float> getNewPoint(float distance)

vector<float> operator+(vector<float> v1, vector<float> v2);
vector<float> operator-(vector<float> v1, vector<float> v2);
vector<float> operator*(vector<float> v1, float s);
vector<float> operator/(vector<float> v1, float s);
// vector<float> operator=(vector<float> v1, vector<float> v2);
bool		  operator==(vector<float> v1, vector<float> v2);

vector<int> operator+(vector<int> v1, vector<int> v2);
vector<int> operator*(vector<int> v1, float s);


vector<float> toFloat(vector<int> v);
vector<int> toInt(vector<float> v);

float fresnalReflect(float f0, float cosi);

#endif	