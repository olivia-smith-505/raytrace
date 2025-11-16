#include "../include/Vector_Math.h"

using namespace std;

vector<float> operator+(vector<float> v1, vector<float> v2) {
	vector<float> final;
	for (int i = 0; i < 3; i++) {
		final.push_back(v1.at(i) + v2.at(i));
	}
	return final;
}
vector<float> operator-(vector<float> v1, vector<float> v2) {
	vector<float> final;
	for (int i = 0; i < 3; i++) {
		final.push_back(v1.at(i) - v2.at(i));
	}
	return final;
}
vector<float> operator*(vector<float> v1, float s) {
	vector<float> final;
	for (int i = 0; i < 3; i++) {
		final.push_back(v1.at(i) * s);
	}
	return final;
}

vector<float> operator/(vector<float> v1, float s) {
	vector<float> final;
	for (int i = 0; i < 3; i++) {
		final.push_back(v1.at(i) / s);
	}
	return final;
}

bool operator==(vector<float> v1, vector<float> v2) {
	for (int i = 0; i < 3; i++) {
		if (v1.at(i) != v2.at(i)) { return false; }
	}
	return true;
}

vector<int> operator+(vector<int> v1, vector<int> v2) {
	vector<int> final;
	for (int i = 0; i < 3; i++) {
		final.push_back(v1.at(i) + v2.at(i));
	}
	return final;
}
vector<int> operator*(vector<int> v1, float s) {
	vector<int> final;
	for (int i = 0; i < 3; i++) {
		final.push_back(v1.at(i) * s);
	}
	return final;
}


float magnitudeVector(vector<float> u) { //returns scalar
	return sqrt(pow(u.at(0), 2) + pow(u.at(1), 2) + pow(u.at(2), 2));
}

float dotVector(vector<float> u, vector<float> v) { //returns scalar
	return (u.at(0)*v.at(0) + u.at(1)*v.at(1) + u.at(2)*v.at(2));
}

void printVector(vector<float> u) {
	for (int i = 0; i < 3; i++) {
		printf("%f ", u.at(i));
	}
	printf("\n");
}

vector<float> crossVectors(vector<float> u, vector<float> v){
	vector<float> tmp; 
	float firstTerm = (u.at(1) * v.at(2)) - (u.at(2) * v.at(1));
	float secondTerm = (u.at(2) * v.at(0)) - (u.at(0) * v.at(2));
	float thirdTerm = (u.at(0) * v.at(1)) - (u.at(1) * v.at(0));
	tmp.push_back(firstTerm);
	tmp.push_back(secondTerm);
	tmp.push_back(thirdTerm);
	return tmp;
}
vector<float> negateVector(vector<float> u) {
	vector<float> tmp;
	for (int i = 0; i < 3; i++) {
		if (u.at(i) != 0.0 ){
			tmp.push_back(-u.at(i));
		} else {
			tmp.push_back(0.0);
		}
	}
	return tmp;
}

float calculateDistance(vector<float> p1, vector<float> p2) {
	return sqrt(pow(p2.at(0) - p1.at(0), 2) + pow(p2.at(1) - p1.at(1), 2) + pow(p2.at(2) - p1.at(2), 2));
}


vector<float> normalizeVector(vector<float> u) {
	return u / magnitudeVector(u);
}

vector<float> calculateCorner(float d, vector<float> origin, vector<float> n, vector<float> u, 
							  vector<float> v, float worldW, float worldH, string pos) {
	n = normalizeVector(n);
	vector<float> firstTerm = origin + (n * d);
	vector<float> secondTerm = u * (worldW / 2);
	vector<float> thirdTerm = v * (worldH / 2);
	if (pos.compare("ul") == 0) {
		return firstTerm - secondTerm + thirdTerm;
	} else if (pos.compare("ur") == 0) {
		return firstTerm + secondTerm + thirdTerm;
	} else if (pos.compare("ll") == 0) {
		return firstTerm - secondTerm - thirdTerm;
	} else if (pos.compare("lr") == 0) {
		return firstTerm + secondTerm - thirdTerm;
	} else {
		printf("Calling calculateCorner with bad specifier. Terminating program.\n");
		exit(1);
	}
}

vector<float> calculateStep(vector<float> c1, vector<float> c2, int p) {
	if (p == 0) {
		vector<float> zero = { 0,0,0 };
		return zero;
	}
	return (c1 - c2) / p;
}

vector<float> calculateDir(vector<float> p1, vector<float> p2) {
	vector<float> tmp;
	for (int i = 0; i < 3; i++) { //get top terms
		tmp.push_back(p2.at(i) - p1.at(i));
	}
	float tmp2 = sqrt(pow(p2.at(0) - p1.at(0), 2) + pow(p2.at(1) - p1.at(1), 2) + pow(p2.at(2) - p1.at(2), 2));
	return tmp / tmp2;
}


vector<float> toFloat(vector<int> v) {
	vector<float> tmp;
	for (int i = 0; i < 3; i++) { //get top terms
		tmp.push_back((float)v.at(i));
	}
	return tmp;
}

vector<int> toInt(vector<float> v) {
	vector<int> tmp;
	for (int i = 0; i < 3; i++) { //get top terms
		tmp.push_back((int)v.at(i));
	}
	return tmp;
}

float fresnalReflect(float f0, float cosi) {
	return f0 + ((1 - f0) * pow((1 - cosi), 5));
}