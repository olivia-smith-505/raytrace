#include "../include/Triangle.h"

Triangle::Triangle() {
	/*
	p0_;
	p1_;
	p2_;
	e1_;
	e2_;
	n_;
	*/
	a_ = -1;
	b_ = -1;
	c_ = -1;
	d_ = -1;
	totalArea_ = -1;
}

Triangle::Triangle(vector<float> p0, vector<float> p1, vector<float> p2, int texture_i) {
	p0_ = p0;
	p1_ = p1;
	p2_ = p2;
	e1_ = p1 - p0;
	e2_ = p2 - p0;
	n_ = crossVectors(e1_, e2_);
	a_ = n_.at(0);
	b_ = n_.at(1);
	c_ = n_.at(2);
	d_ = solveForD(a_, b_, c_, p0);
	totalArea_ = 0.5 * magnitudeVector((crossVectors(e1_, e2_)));
	texture_i_ = texture_i;
}

Triangle::Triangle(vector<float> p0, vector<float> p1, vector<float> p2) {
	p0_ = p0;
	p1_ = p1;
	p2_ = p2;
	e1_ = p1 - p0;
	e2_ = p2 - p0;
	n_ = crossVectors(e1_, e2_);
	a_ = n_.at(0);
	b_ = n_.at(1);
	c_ = n_.at(2);
	d_ = solveForD(a_, b_, c_, p0);
	totalArea_ = 0.5 * magnitudeVector((crossVectors(e1_, e2_)));
}

BaryCoords* Triangle::getBaryCoords(vector<float> p) {
	float d11 = dotVector(e1_, e1_);
	float d12 = dotVector(e1_, e2_);
	float d22 = dotVector(e2_, e2_);
	vector<float> ep = p - p0_;
	float dp1 = dotVector(ep, e1_);
	float dp2 = dotVector(ep, e2_);

	float d = (d11 * d22) - (d12 * d12);
	float dB = (d22 * dp1) - (d12 * dp2);
	float dG = (d11 * dp2) - (d12 * dp1);

	BaryCoords *bc = new BaryCoords;
	bc->beta_ = dB / d;
	bc->gamma_ = dG / d;
	bc->alpha_ = 1 - (bc->beta_ + bc->gamma_);
	return bc;
}

void Triangle::print() {
	cout << "Triangle :" << endl;
	cout << "Point 0:" << endl;
	printVector(p0_);
	cout << "Point 1:" << endl;
	printVector(p1_);
	cout << "Point 2:" << endl;
	printVector(p2_);
	cout << "Edge 1:" << endl;
	printVector(e1_);
	cout << "Edge 2:" << endl;
	printVector(e2_);
	cout << "N:" << endl;
	printVector(n_);
}

float solveForD(float a, float b, float c, vector<float> p) {
	// D = -(Ax + By + Cz)
	return -(a * p.at(0) + b * p.at(1) + c * p.at(2));
}

vector<float> interpolatedNormal(BaryCoords *bc, vector<float> &pt, Scene &scene, vector<int> normIndices) {
	vector<float> n0 = scene.vertNorms_.at(normIndices.at(0));
	vector<float> n1 = scene.vertNorms_.at(normIndices.at(1));
	vector<float> n2 = scene.vertNorms_.at(normIndices.at(2));

	return normalizeVector((n0 * bc->alpha_) + (n1 * bc->beta_) + (n2 * bc->gamma_));
}

vector<float> handleTriangle(HitInfo &hi, Ray &r, Scene &scene, int depth) { // returns colors

	Triangle tri = scene.triangles_.at(hi.triangle_i_);
	if (!tri.isShaded_ && !tri.isTextured_) {
		printf("Triangle is neither shaded nor textured (Illegal Argument). Terminating program\n");
		exit(1);
	}
	// cases: shaded & textured, just textured, & just shaded
	vector<int> txtCol = vector<int>();
	if (tri.isTextured_) {
		//cout << "txtr i" << endl;
		Texture t = scene.textures_.at(tri.texture_i_);
		//cout << "txtr retrieved" << endl;
		for (int i = 0; i < 3; i++) {
			int txtrIndex = textCoordToImgIndexTri(t, hi, tri.texture_coords_);
			txtCol.push_back(t.textureColors.at(txtrIndex).at(i));
			//cout << "txtr i: " << txtrIndex << " Col: " << t.textureColors.at(txtrIndex).at(i) << endl;
		}
	} else {
		// otherwise just pass in the empty txtCol vector
	}
	if (tri.isShaded_) {
		//cout << "ishaded" << endl;
		return illuminate(r, hi, scene, txtCol, depth);
	} else { // will never return the empty txtCol since we checked cases above
		return toFloat(txtCol);
	}
}

bool isInterior(BaryCoords *bc) {
	if (bc->beta_ <= 0 || bc->beta_ >= 1) {
		return false;
	}
	if (bc->gamma_ <= 0 || bc->gamma_ >= 1) {
		return false;
	}
	if (bc->gamma_ + bc->beta_ <= 0 || bc->gamma_ + bc->beta_ >= 1) {
		return false;
	}
	return true;
}
