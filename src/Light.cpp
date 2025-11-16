#include "../include/Light.h"

Light::Light() {
	type_ = -1;
	pos_dir_ = vector<float>{ 0.0, 0.0, 0.0 };
	pos_dir_ = vector<float>{ 0.0, 0.0, 0.0 };
}

Light::Light(int type, vector<float> pos_dir, vector<float> color) {
	type_ = type;
	pos_dir_ = pos_dir;
	color_ = color;
}

Light lightFromLine(stringstream &lineStream) {
	//  light x y z w r g b
	string token;
	vector<float> pos_dir;
	for (int i = 0; i < 3; i++) {
		lineStream >> token;
		float val = stof(token);	//implement a way to check if in bounds
		pos_dir.push_back(val);
	}

	lineStream >> token;
	float val = stof(token);
	if (val < 0 || val > 1) {
		printf("Invalid light specifier. 0 = directed light & 1 = positional. Check input and try again\n");
		exit(1);
	}
	float type = val;

	vector<float> color;
	for (int i = 0; i < 3; i++) {
		lineStream >> token;
		val = stof(token);
		color.push_back(val);
	}
	Light l = Light(type, pos_dir, color);

	if (type == 0) { //if directed light
		l.shadeDir_ = negateVector(normalizeVector(pos_dir));
		l.L_ = (l.shadeDir_); //compute the L so we don't have to do it again later

	}
	return l;
}
