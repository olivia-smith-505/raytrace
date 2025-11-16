#ifndef  VIEWWINDOW_H
#define VIEWWINDOW_H

#include <iostream>
#include <vector>

#include "Scene.h"
#include "Vector_Math.h"

using namespace std;

class ViewWindow {
public:
	vector<float> ul_, ur_, ll_, lr_; // four corners of window
	vector<float> deltaH_, deltaV_, centers_;			  // offset to center of each 'pixel' of window
	float worldW_, worldH_, aspectRatio_; //width and height in world space

	ViewWindow();
	//~ViewWindow();
	ViewWindow(Scene newScene);

};

#endif