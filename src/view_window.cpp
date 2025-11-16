#include <vector>

#include "../include/View_Window.h"

//vector<float> ul_, ur_, ll_, lr_; // four corners of window
//vector<float> centers_;			  // offset to center of each 'pixel' of window
//float worldW_, worldH_, aspectRatio_; //width and height in world space

ViewWindow::ViewWindow() {
	ul_ = vector<float>{ 0.0, 0.0, 0.0 };
	ur_ = vector<float>{ 0.0, 0.0, 0.0 };
	ll_ = vector<float>{ 0.0, 0.0, 0.0 };
	lr_ = vector<float>{ 0.0, 0.0, 0.0 };

	aspectRatio_ = 0.0;
	worldW_ = 0.0;
	worldH_ = 0.0;

	centers_ = vector<float>{ 0.0, 0.0, 0.0 };
}

//~ViewWindow();

ViewWindow::ViewWindow(Scene newScene) {
	vector<float> eyePos = newScene.eye_;
	vector<float> viewDir = newScene.viewDir_;
	vector<float> upDir = newScene.up_;
	vector<float> imgSize = newScene.imgSize_;
	vector<float> bgColor = newScene.bgColor_;
	float hFov = newScene.hfov_;
	float distance = newScene.distance_;

	//compute vertical and horizontal orthogonal projected vectors of viewing window
	//note this originally was viewDir x upDir but i changed it so it was oriented upwards
	vector<float> u = normalizeVector(crossVectors(upDir, viewDir)); //vertical orthogonal projection, normalized
	if (magnitudeVector(u) == 0) { printf("magnitude of the vertical projected vector = 0, expect bad results."); }

	vector<float> v = normalizeVector(crossVectors(u, viewDir));	//horizontal orthogonal projection
	if (magnitudeVector(v) == 0) { printf("magnitude of the horizontal projected vector = 0, expect bad results."); }

	vector<float> w = normalizeVector(negateVector(viewDir)); //get -view so we follow the right hand rule

	//calculate world width / height of window
	aspectRatio_ = imgSize.at(0) / imgSize.at(1);
	worldW_ = 2 * distance * tan(hFov / 2);
	worldH_ = worldW_ / aspectRatio_;

	//calculate world positions of the corners of the view windows
	ul_ = calculateCorner(distance, eyePos, viewDir, u, v, worldW_, worldH_, "ul");
	ur_ = calculateCorner(distance, eyePos, viewDir, u, v, worldW_, worldH_, "ur");
	ll_ = calculateCorner(distance, eyePos, viewDir, u, v, worldW_, worldH_, "ll");
	lr_ = calculateCorner(distance, eyePos, viewDir, u, v, worldW_, worldH_, "lr");

	//compute the vector that act as vertical & horizontal 'steps' for each ray we shoot
	deltaH_ = calculateStep(ur_, ul_, imgSize.at(0));
	deltaV_ = calculateStep(ll_, ul_, imgSize.at(1));

	centers_ = (deltaH_ / 2) + (deltaV_ / 2);
}