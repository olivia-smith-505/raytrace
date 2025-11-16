//Olivia Smith, smit8997@umn.edu
//CSCI 5607
//1b - ray casting with phong shading

#include <iostream>
#include <fstream>
#include <iomanip>
#include <vector>
#include <math.h>

#include "../include/Sphere.h"
#include "../include/Triangle.h"
#include "../include/Helper.h"
#include "../include/Scene.h"
#include "../include/Ray.h"
#include "../include/Vector_Math.h"
#include "../include/Material.h"
#include "../include/View_Window.h"
#include "../include/Light.h"

using namespace std;

int main(int argc, char *argv[]){
	float distance = 10000; //distance of view window away from the eye position
	string inputName = "input/";
	string outputName = "output/";

	if (argc == 3) {
		inputName += argv[1];
		inputName += ".txt";
		outputName += argv[2];
		outputName += ".ppm";
		Scene newScene = createSceneFromFile(inputName);
		newScene.setDistance(distance);
		//newScene.printContents();

		newScene.checkParameters();	   // check if properly populated
		vector<float> eyePos		  = newScene.eye_;
		vector<float> viewDir		  = newScene.viewDir_;
		vector<float> upDir			  = newScene.up_;
		vector<float> imgSize		  = newScene.imgSize_;
		
		//define an array of sufficient size of window
		int dim = (int)(imgSize.at(0) * imgSize.at(1)); // width * height
		//multiply by three since each pixel will occupy three elements (r, g, b)
		int pixels[dim * 3];

		cout << "Constructing View Window" << endl;
		ViewWindow window = ViewWindow(newScene);

		//calculate world positions of the corners of the view windows
		vector<float> ul = window.ul_;     
		vector<float> ur = window.ur_;     
		vector<float> ll = window.ll_;     
		
		//compute the vector that act as vertical & horizontal 'steps' for each ray we shoot
		vector<float> deltaH = window.deltaH_; 
		vector<float> deltaV = window.deltaV_; 
		vector<float> centers = window.centers_;
		vector<float> shootPoint;

		cout << "Shooting Rays" << endl;

		for (int i = 0; i < imgSize.at(1); i++){					 // iterate vertically through window
			for (int j = 0; j < imgSize.at(0); j++) {				 // iterate horizontally through window
				vector<float> hTerm = deltaH * j;
				vector<float> vTerm = deltaV * i;
				shootPoint = ul + hTerm + vTerm + centers;

				vector<float> rayDir = calculateDir(eyePos, shootPoint);
				Ray shooting = Ray(eyePos, rayDir, false);
				HitInfo hitInfo = newScene.closestIntersection(shooting, distance);
				
				int pixelIndex = calculatePixel(j, i, imgSize);
				vector<float> getColor = rayTrace(shooting, hitInfo, newScene, 0);
				vector<int> roundedCols = toInt(getColor);

				for (int rgb = 0; rgb < 3; rgb++) {
					pixels[(pixelIndex * 3) + rgb] = roundedCols.at(rgb);
				}
			}
		}
		cout << "Constructing ppm image" << endl;
		//newScene.~Scene();
		int pixelLen = (int)sizeof(pixels) / (int) sizeof(int);
		if (createPpm((int)imgSize.at(0), (int)imgSize.at(1), pixels, outputName, pixelLen)) { //if ppm created succesfully, send OK
			return 0;
		}
		return 1;		   //otherwise send not OK
	}
	else { //improper usage
		printf("\n");
		printf("Improper usage, please try again. See the following use cases:\n");
		printf("./raytrace <input script name> <name of new ppm file>\n");
		printf("Please ensure that the input files follows the template in the input directory & is of txt format\n");
		printf("If a texture is used, it must also be in the input directory, and of ppm format\n");
		printf("Additionally ensure that the input script txt has also been placed within the input directory\n");
		printf("Example Usage: ./raytrace input1 output1\n");
		return 1;
	}
}
