#ifndef MATERIAL_H
#define MATERIAL_H

#include <iostream>
#include <fstream>
#include <iomanip>
#include <vector>
#include <sstream>
#include <string>
#include <cmath>

using namespace std;

struct Texture {
	vector<vector<int>> textureColors;
	int width, height;
};

class Material {
public:
	vector<float> obj_diff_, obj_spec_;
	float k_amb_, k_dif_, k_spec_, n_;
	float opacity_, ior_, f0_; // variables that help define translucent surfaces

	Material();
	//~Material();
	Material(vector<float> obj_diff, vector<float> obj_spec, float k_amb, float k_dif, float k_spec, float n, float op, float ior);
};

Material materialFromLine(stringstream &lineStream);

#endif