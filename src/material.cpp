#include <vector>

#include "../include/Material.h"

Material::Material() {
	obj_diff_ = vector<float> {0.0, 0.0, 0.0};
	obj_spec_ = vector<float> {0.0, 0.0, 0.0};
	k_amb_ = 0.0;
	k_dif_ = 0.0;
	k_spec_ = 0.0;
	n_ = 0.0;
}

Material::Material(vector<float> obj_diff, vector<float> obj_spec, float k_amb, float k_dif, float k_spec, float n, float opacity, float ior) {
	obj_diff_ = obj_diff;
	obj_spec_ = obj_spec;
	k_amb_ = k_amb;
	k_dif_ = k_dif;
	k_spec_ = k_spec;
	n_ = n;
	opacity_ = opacity;
	ior_ = ior;

	f0_ = pow((ior_ - 1) /(ior_ + 1), 2);
}

Material materialFromLine(stringstream &lineStream) {
	string token;
	vector<float> diffuse;
	for (int i = 0; i < 3; i++) {
		lineStream >> token;
		float val = stof(token);	//implement a way to check if in bounds
		diffuse.push_back(val);
	}
	vector<float> specular;
	for (int i = 0; i < 3; i++) {
		lineStream >> token;
		float val = stof(token);
		specular.push_back(val);
	}
	lineStream >> token;
	float val = stof(token);
	float ka = val;

	lineStream >> token;
	val = stof(token);
	float kd = val;

	lineStream >> token;
	val = stof(token);
	float ks = val;

	lineStream >> token;
	val = stof(token);
	float n = val;

	lineStream >> token;
	val = stof(token);
	float opacity = val;

	lineStream >> token;
	val = stof(token);
	float ior = val;

	return Material(diffuse, specular, ka, kd, ks, n, opacity, ior);
}
