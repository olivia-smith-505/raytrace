#ifndef LIGHT_H
#define LIGHT_H

#include <iostream>
#include <fstream>
#include <iomanip>
#include <vector>

#include "Vector_Math.h"

using namespace std;

class Light {
public:
	//0 = directed, 1 = point lights
	int type_;
	vector<float> pos_dir_, color_, L_, shadeDir_; //note l is only computed if type is directed
	Light();
	//~Light();
	Light(int type, vector<float> pos_dir, vector<float> color);
};

Light lightFromLine(stringstream &lineStream);


#endif	