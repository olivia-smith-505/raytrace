#include "../include/Ray.h"

using namespace std;

Ray::Ray() {
	setOrigin(vector<float> {0,0,0});
	setDir(vector<float> {0, 0, 0});
}

Ray::Ray(vector<float> origin, vector<float> dir, bool isInObj) {
	origin_ = origin;
	dir_ = normalizeVector(dir);
	isInObj_ = isInObj;
}

void Ray::setOrigin(vector<float> origin) { 
	origin_ = origin; 
}
void Ray::setDir(vector<float> dir) { 
	dir_ = dir; 
}
vector<float> Ray::getOrigin() {
	return origin_;
}
vector<float> Ray::getDir() { 
	return dir_; 
}

vector<float> Ray::intersectPoint(float length) {
	return origin_ + (dir_ * length);
}
void Ray::printValues() {
	printf("Ray values: ");
	printVector(dir_);
	printVector(origin_);
}
float Ray::aValue() {
	//dir_x^2 + dir_y^2 + dir_z^2
	return 1; //always 1 since we normalized ray direction to unit length
}
/**/
float Ray::bValue(Sphere &sphere) {
	float firstTerm = dir_.at(0) * (origin_.at(0) - sphere.origin_.at(0));
	float secondTerm = dir_.at(1) * (origin_.at(1) - sphere.origin_.at(1));
	float thirdTerm = dir_.at(2) * (origin_.at(2) - sphere.origin_.at(2));
	return 2 * (firstTerm + secondTerm + thirdTerm);
}
float Ray::cValue(Sphere &sphere) {
	float firstTerm = pow(origin_.at(0) - sphere.origin_.at(0), 2);
	float secondTerm = pow(origin_.at(1) - sphere.origin_.at(1), 2);
	float thirdTerm = pow(origin_.at(2) - sphere.origin_.at(2), 2);
	return (firstTerm + secondTerm + thirdTerm - pow(sphere.radius_,2));
}
int Ray::numIntersections(Sphere &sphere) {
	float tmp = pow(bValue(sphere),2) - (4 * cValue(sphere)); //note that we multiply by A but A = 1 so I ommitted this step
	if (tmp > 0) {	       //exactly 2 intersections
		return 2;
	} else if (tmp == 0) { // exactly one intersection
		return 1;
	} else {	           //no intersections
		return 0;
	}
}

float Ray::closestIntersection(Sphere &sphere) { // only call this function if we have verified that an intersection exists
	//float aVal = aValue();
	float bVal = bValue(sphere);
	float cVal = cValue(sphere);

	float dis = pow(bVal, 2) - (4 * cVal);
	if (dis < 0) { //if the discriminant is negative, then no intersection exists
		return -1;
	}
	float tmp = sqrt(dis); 
	float valPlus = (-bVal + tmp) / 2;
	float valMinus = (-bVal - tmp) / 2;
	
	if (valPlus > 0 && valMinus > 0) {	// if both intersections are in front of the view
		return fmin(valPlus, valMinus);	// return the smaller of the two
	} else {
		return fmax(valPlus, valMinus); // otherwise return the only positive one
	}
}

float Ray::closestIntersection(Triangle &tri) { 
	// returns the distance from viewer at which intersection occurs
	// otherwise returns -1 if no valid intersection exists
	float denominator = tri.a_ * dir_.at(0) + tri.b_ * dir_.at(1) + tri.c_ * dir_.at(2);
	if (denominator == 0) { // ray is parallel to plane
		return -1;
	}
	float numerator = -(tri.a_ * origin_.at(0) + tri.b_ * origin_.at(1) + tri.c_ * origin_.at(2) + tri.d_);
	float t = numerator / denominator;
	if (t < 0) { // if the intersection is behind the viewer
		return -1; // invalid
	}
	return t; // otherwise return the intersecting distance
}

Ray getIfromIncident(Ray &r , vector<float> intersectionPt) {
	/*
	cout << "origin" << endl;
	printVector(r.origin_);
	cout << "intersect" << endl;
	printVector(intersectionPt);
	cout << "sub" << endl;
	printVector(r.origin_ - intersectionPt);
	*/
	return Ray(intersectionPt, r.origin_ - intersectionPt, r.isInObj_); // note that the ray constructer normalizes the dir for us
}

Ray getReflectRay(vector<float> intersectPt, vector<float> norm, float aoi, Ray &i) {
	vector<float> reflectDir = (norm * (2 * (dotVector(norm, i.dir_)))) - i.dir_; //(norm * (2 * aoi)) - i.dir_;
	return Ray(intersectPt, reflectDir, i.isInObj_);
}
Ray getRefractRay(vector<float> intersectPt, vector<float> norm, float cosi, Ray &i, float ni, float nt) {
	// assume constant indices of refraction
	float ratio = ni / nt;

	vector<float> firstTerm = negateVector(norm) * sqrt( 1 - ( pow(ratio, 2) * ( 1 - (cosi * cosi))));
	//cout << "first term" << endl;
	//printVector(firstTerm);
	vector<float> secondTerm = ((norm * cosi) - i.dir_) * ratio;
	//cout << "second term" << endl;
	//printVector(secondTerm);
	vector<float> finalTerm = firstTerm + secondTerm;
	//cout << "final term" << endl;
	//printVector(finalTerm);
	return Ray(intersectPt, finalTerm, !i.isInObj_);
}
