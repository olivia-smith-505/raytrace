#include "../include/Scene.h"

Scene::Scene() {
	setEye(vector<float> {10, 0, 0} );
	setView(vector<float> {-1, 0, 0});
	setUp(vector<float> {0, 1, 0});
	setBg(vector<float> {255, 255, 255});
	setSize(vector<float> {1600, 1200});
	setHfov(60.0);
	setDistance(10000);

	// add an index so that our index count can start at 1 like the standard.obj format
	addTriIndices(vector<int> {-1, -1, -1});
	addNormIndices(vector<int> {-1, -1, -1});
	addTextIndices(vector<int> {-1, -1, -1});

	addTriVert(vector<float> {-1, -1, -1});
	addVertNorm(vector<float> {-1, -1, -1});
	addTextCoord(vector<float> {-1, -1});
	//setSpheres(spheres);
	//setMaterials(objMaterials);
}
/*
Scene::~Scene() {
	for (int i = 0; i < (int)spheres_.size(); i++) {
		free(spheres_.at(i));
	}
	for (int i = 0; i < (int)triangles_.size(); i++) {
		free(triangles_.at(i));
	}
}
*/

/*
Scene::Scene(vector<float> eye, vector<float> viewDir, vector<float> up,
	vector<float> bgColor, vector<float> imgSize, float hfov,
	vector<Sphere*> spheres, vector<Material> objMaterials,
	vector<Light> lights, vector<vector<float>> triVerts, vector<vector<int>> triIndices) {
	setEye(eye);
	setView(viewDir);
	setUp(up);
	setBg(bgColor);
	setSize(imgSize);
	setHfov(hfov);
	setSpheres(spheres);
	setMaterials(objMaterials);
	setLights(lights);
	setTriVerts(triVerts);
	setTriIndices(triIndices);
}
*/

void Scene::printContents() {
	printf("eye: %f, %f, %f\n",		 eye_.at(0), eye_.at(1), eye_.at(2));
	printf("viewDir: %f, %f, %f\n",  viewDir_.at(0), viewDir_.at(1), viewDir_.at(2));
	printf("up: %f, %f, %f\n",		 up_.at(0), up_.at(1), up_.at(2));
	printf("bg color: %f, %f, %f\n", bgColor_.at(0), bgColor_.at(1), bgColor_.at(2));
	printf("img size: %f, %f\n",	 imgSize_.at(0), imgSize_.at(1));
	printf("hfov: %f\n",			 hfov_);
	int len = spheres_.size();
	/*for (int i = 0; i < len; i++) {
		Sphere tmp = spheres_[i];
		printf("sphere %d: %f, %f, %f, r: %f \n", i + 1, tmp.at(0), tmp.at(1), tmp.at(2), tmp.at(3));
	}*/
	len = objMaterials_.size();
	for (int i = 0; i < len; i++) {
		Material tmp = objMaterials_.at(i);
		printf("Material %d: ", i+1);
		for (int i = 0; i < 3; i++) {
			printf("%f ", tmp.obj_diff_.at(i));
		}
		for (int i = 0; i < 3; i++) {
			printf("%f ", tmp.obj_spec_.at(i));
		}
		printf("%f %f %f %f\n", tmp.k_amb_, tmp.k_dif_, tmp.k_spec_, tmp.n_);
	}
	len = lights_.size();
	for (int i = 0; i < len; i++) {
		Light tmp = lights_.at(i);
		printf("Light %d: ", i + 1);
		if (tmp.type_ == 0) {
			printf("directed ");
		}
		else {
			printf("positional ");
		}
		for (int i = 0; i < 3; i++) {
			printf("%f ", tmp.pos_dir_.at(i));
		}
		for (int i = 0; i < 3; i++) {
			printf("%f ", tmp.color_.at(i));
		}
		if (tmp.type_ == 0) {
			for (int i = 0; i < 3; i++) {
				printf("%f ", tmp.L_.at(i));
			}
		}
		printf("\n");
	}
}
void Scene::checkParameters() {
	if (hfov_ >= 180 || hfov_ <= 0) {
		printf("Invalid hfov. Value must be between 0 & 180, exclusive. Terminating program\n");
		exit(1);
	}
	if (imgSize_.at(0)<=0) {
		printf("Invalid image width. Value must be greater than 0. Terminating program\n");
		exit(1);
	}
	if (imgSize_.at(1) <= 0) {
		printf("Invalid image height Value must be greater than 0. Terminating program\n");
		exit(1);
	}
	if (objMaterials_.size() <= 0 && spheres_.size()>1) {
		printf("You can't draw sphere's without specifiying their color. Terminating program\n");
		exit(1);
	}
}

void Scene::processTriangles() {
	// populate the scene's list of triangles and make sure each triangle contains
	// pertinent information such as: the locations of its points,
	// the normals associated with each point (if applicable),
	// and the corresponding 2d texturing coord for each point (if applicable).
	// note that the vertex, normal & texture coord indice vectors are organized such that
	// every index i in each vector corresponds to the same triangle.
	// ie. Vertex Indice vector at i correlates to the Normal Indices vector at i.
	// if the normal indice vector or the texture coord indice vector is empty at
	// i, then that means we do not shade, or texture the triangle, respectively.
	// this function was a little mind bending for me tbh

	//cout << "triIndices size: " << (int)triIndices_.size() << endl;
	//cout << "triVerts size: " << (int)triIndices_.size() << endl;
	//printVector(triVerts_.at(0));
	for (int i = 1; i < (int)triIndices_.size(); i++) {
		//cout << i << endl;
		vector<int> point_i = triIndices_.at(i);
		vector<float> p0 = triVerts_.at(point_i.at(0));
		vector<float> p1 = triVerts_.at(point_i.at(1));
		vector<float> p2 = triVerts_.at(point_i.at(2));
		Triangle tri = Triangle(p0, p1, p2);
		vector<int> normsI = normIndices_.at(i);
		vector<int> textsI = textIndices_.at(i);

		if (!normsI.empty() && !textsI.empty()) {
			// if we are texturing & shading
			tri.isShaded_ = true;
			tri.isTextured_ = true;
			for (int j = 0; j < 3; j++) {
				tri.point_normals_.push_back(vertNorms_.at(normsI.at(j)));
				tri.texture_coords_.push_back(textCoords_.at(textsI.at(j)));
			}
		} else if (!textsI.empty()) {
			// if we are just texturing
			tri.isShaded_ = false;
			tri.isTextured_ = true;
			for (int j = 0; j < 3; j++) {
				tri.texture_coords_.push_back(textCoords_.at(textsI.at(j)));
			}
			tri.texture_i_ = texture_i_.at(i-1);
		} else {
			// we are are just shading
			tri.isShaded_ = true;
			tri.isTextured_ = false;
			for (int j = 0; j < 3; j++) {
				tri.point_normals_.push_back(vertNorms_.at(normsI.at(j)));
			}
		}
		tri.materialIndex_ = triMatIndices_.at(i - 1);
		triangles_.push_back(tri);

		int triIndex = ((int)triangles_.size()) - 1;
		triNeighbors[p0].push_back(triIndex);
		triNeighbors[p1].push_back(triIndex);
		triNeighbors[p2].push_back(triIndex);
	}
}
	// adjust triangle / vertice neighbors
	/*
	vector<int> lst0 = triNeighbors[p0];
	vector<int> lst1 = triNeighbors[p1];
	vector<int> lst2 = triNeighbors[p2];

	triNeighbors.erase(p0);
	triNeighbors.erase(p1);
	triNeighbors.erase.(p2);

	lst0.push_back(triIndex);
	lst1.push_back(triIndex);
	lst2.push_back(triIndex);

	triNeighbors[p0] = lst0;
	triNeighbors[p1] = lst1;
	triNeighbors[p2] = lst2;
	*/

	/*
	for (int i = 0; i < (int)triIndices_.size(); i += 3) {
		vector<float> p0 = triVerts_.at(triIndices_.at(i));
		vector<float> p1 = triVerts_.at(triIndices_.at(i + 1));
		vector<float> p2 = triVerts_.at(triIndices_.at(i + 2));
		triangles_.push_back(Triangle(p0, p1, p2));
	}
	*/

HitInfo Scene::closestIntersection(Ray &ray, float maxDistance) {
	HitInfo info;
	info.hasSphere_ = false;
	info.hasTriangle_ = false;
	info.sphereDistance_ = -1;
	info.triangleDistance_ = -1;

	float curDistanceS;
	float curDistanceT;

	//iterate through all spheres
	for (int s = 0; s < (int)spheres_.size(); s++) {
		Sphere sphere = spheres_.at(s);
		//sphere.print();

		curDistanceS = ray.closestIntersection(sphere);

		if (curDistanceS > 5 && curDistanceS <= maxDistance) {     // check if intersecting distance is valid

			if (!info.hasSphere_) {  // first sphere we found that intersects
				info.hasSphere_ = true;
				info.sphereDistance_ = curDistanceS;
				info.sphere_i_ = s;
				info.intersectPtS_ = ray.intersectPoint(curDistanceS);
				
			} else if(curDistanceS < info.sphereDistance_ && curDistanceS <= maxDistance) {  // not first intersecting sphere; 
				info.sphereDistance_ = curDistanceS;
				info.sphere_i_ = s;
				info.intersectPtS_ = ray.intersectPoint(curDistanceS);
			}  else { // otherwise do nothing; intersection behind another sphere
				//delete(sphere);
			}
		}
	}

	//iterate through all triangle planes
	for (int t = 0; t < (int)triangles_.size(); t++) {
		Triangle triangle = triangles_.at(t);
		curDistanceT = ray.closestIntersection(triangle);
		vector<float> intersectPt = ray.intersectPoint(curDistanceT);
		BaryCoords *bc = new BaryCoords;
		bc = triangle.getBaryCoords(intersectPt);

		if (!isInterior(bc)) { continue; } // if we didn't make contact with the triangle

		if (curDistanceT > 5) {	   // check if intersecting distance is valid
			if (!info.hasTriangle_) {  // first found intersecting tri
				info.hasTriangle_ = true;
				info.triangleDistance_ = curDistanceT;
				info.triangle_i_ = t;
				info.bc_ = bc;
				info.intersectPtT_ = intersectPt;
			} else if (curDistanceT < info.triangleDistance_ && curDistanceT <= maxDistance) {  // not first intersecting tri
				info.triangleDistance_ = curDistanceT;
				info.triangle_i_ = t;
				info.bc_ = bc;
				info.intersectPtT_ = intersectPt;
			} else {  // intersection is behind another triangle. do nothing
				//free(bc);
			}

		}
	}
	if (info.hasSphere_ && info.hasTriangle_) {
		if (info.sphereDistance_ < info.triangleDistance_) {
			info.objCode_ = 0;
		} else {
			info.objCode_ = 1;
		}
	} else if (info.hasSphere_) {
		info.objCode_ = 0;
	} else if (info.hasTriangle_) {
		info.objCode_ = 1;
	} else {
		info.objCode_ = -1;
	}
	return info;
}

vector<float> Scene::avgTriNorms(vector<float> p) {
	float countx = 0;
	float county = 0;
	float countz = 0;
	vector<int> triIndices = triNeighbors[p];
	int size = (int)triIndices.size();
	for (int i = 0; i < size; i++) {
		Triangle t = triangles_.at(triIndices.at(i));
		countx += t.n_.at(0);
		county += t.n_.at(1);
		countz += t.n_.at(0);
	}
	countx /= size;
	county /= size;
	countz /= size;
	return vector<float> {countx, county, countz};
}

vector<float> getIntersectionPoint(HitInfo &hi) {
	switch (hi.objCode_) {
		case 0: { return hi.intersectPtS_; }
		case 1: { return hi.intersectPtT_; }
		default: {
			cout << "trying to retrieve intersect point from ray with no intersection" << endl;
			exit(1);
		}
	}
}
vector<float> getNormFromHI(HitInfo &hi, Scene &scene) {
	switch (hi.objCode_) {
		case 0: { return scene.spheres_.at(hi.sphere_i_).getNormal(hi.intersectPtS_); }
		case 1: { return interpolatedNormal(hi.bc_, hi.intersectPtT_, scene, scene.normIndices_.at(hi.triangle_i_ + 1)); }
		default: {
			cout << "trying to retrieve normal from ray with no intersection" << endl;
			exit(1);
		}
	}
}

int getMaterialIndex(HitInfo &hi, Scene &scene) {
	switch (hi.objCode_) {
	case 0: { return scene.spheres_.at(hi.sphere_i_).materialIndex_; }
	case 1: { return scene.triangles_.at(hi.triangle_i_).materialIndex_; }
		default: {
			cout << "trying to retrieve material index from ray with no intersection" << endl;
			exit(1);
		}
	}
}

float getDistance(HitInfo &hi) {
	switch (hi.objCode_) {
		case 0: { return hi.sphereDistance_; }
		case 1: { return hi.triangleDistance_; }
		default: {
			cout << "trying to retrieve distance from ray with no intersection" << endl;
			exit(1);
		}
	}
}
