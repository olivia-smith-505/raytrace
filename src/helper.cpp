#include "../include/Helper.h"

using namespace std;

map<string, StringValue> initializeStringValues() {
	map<string, StringValue> mapValues;
	mapValues["eye"] = eyeVal;
	mapValues["viewdir"] = viewVal;
	mapValues["updir"] = upVal;
	mapValues["hfov"] = hfovVal;
	mapValues["imsize"] = sizeVal;
	mapValues["bkgcolor"] = bgVal;
	mapValues["mtlcolor"] = mtlcolorVal;
	mapValues["sphere"] = sphereVal;
	mapValues["cylinder"] = cylVal;
	mapValues["light"] = lightVal;
	mapValues["v"] = triVertVal;
	mapValues["f"] = triIndVal;
	mapValues["vn"] = vertNormVal;
	mapValues["vt"] = vertTextVal;
	mapValues["texture"] = textFileVal;
	return mapValues;
}

Scene createSceneFromFile(string inputName) {
	//printf("%s \n", inputName);
	//TO DO
	//tokenize args and populate new Scene with them
	//check to make sure every field in Scene has been populated
	//return Scene with extracted data
	map<string, StringValue> mapValues = initializeStringValues();

	ifstream inFile;
	inFile.open(inputName);
	if (!inFile) {
		printf("Cannot open input file. Terminating program. Ensure file is inside the input directory.\n");
		exit(1);
	}
	Scene newScene = Scene();
	//tokenize file args
	string line;
	int materialStateIndex = -1;
	int textureStateIndex = -1;
	while (getline(inFile, line)) { //loop through each line of inputFile

		stringstream lineStream(line);
		string token;
		lineStream >> token;

		switch (mapValues[token]) {
			case eyeVal: {
				vector<float> e;
				for (int i = 0; i < 3; i++) {
					lineStream >> token;
					float val = stof(token);	//implement a way to check if in bounds
					e.push_back(val);
				}
				newScene.setEye(e);
				break;
			}
			case viewVal: {
				vector<float> v;
				for (int i = 0; i < 3; i++) {
					lineStream >> token;
					float val = stof(token);	//implement a way to check if in bounds
					v.push_back(val);
				}
				newScene.setView(v);
				break;
			}
			case upVal: {
				vector<float> u;
				for (int i = 0; i < 3; i++) {
					lineStream >> token;
					float val = stof(token);	//implement a way to check if in bounds
					u.push_back(val);
				}
				newScene.setUp(u);
				break; 
			}
			case hfovVal: {
				lineStream >> token;
				float val = stof(token);
				newScene.setHfov(val);
				break;
			}
			case sizeVal: {
				vector<float> s;
				for (int i = 0; i < 2; i++) {
					lineStream >> token;
					float val = stof(token);	//implement a way to check if in bounds
					s.push_back(val);
				}
				newScene.setSize(s);
				break;
			}
			case bgVal: {
				vector<float> c;
				for (int i = 0; i < 3; i++) {
					lineStream >> token;
					float val = stof(token);	//implement a way to check if in bounds
					c.push_back(val);
				}
				newScene.setBg(c);
				break;
			}
			case mtlcolorVal: {
				newScene.addMaterial(materialFromLine(lineStream));
				materialStateIndex++;
				break;
			}
			case sphereVal: {
				if (materialStateIndex < 0) {
					printf("No Material has been inputted before the first sphere has been specified. Terminating program\n");
					exit(1);
				}
				Sphere tmp = Sphere();
				tmp.origin_ = vector<float>();
				for (int i = 0; i < 3; i++) {
					lineStream >> token;
					tmp.origin_.push_back(stof(token));
				}
				lineStream >> token;
				tmp.radius_ = stof(token);
				tmp.materialIndex_ = materialStateIndex;
				tmp.textureIndex_ = textureStateIndex; // if no texture exists yet, then this will be -1
				newScene.addSphere(tmp);
				//tmp.print();
				break;
			} 
			case cylVal: {
				//do stuff
				break;
			}
			case lightVal: {
				newScene.lights_.push_back(lightFromLine(lineStream));
				break;
			}
			case triVertVal: {
				vector<float> vert;
				for (int i = 0; i < 3; i++) {
					lineStream >> token;
					vert.push_back((stof(token)));
				}
				newScene.addTriVert(vert);
				if (newScene.triNeighbors.count(vert) == 0) { // if we haven't already put in this vertex, map it
					newScene.triNeighbors[vert] = vector<int>();
				}
				break;
			}
			case triIndVal: {
				handleF(line, newScene, textureStateIndex, materialStateIndex);
				break;
			}
			case vertNormVal: {
				vector<float> norm;
				for (int i = 0; i < 3; i++) {
					lineStream >> token;
					norm.push_back(stof(token));
				}
				newScene.addVertNorm(norm);
				break;
			}
			case vertTextVal: {
				vector<float> textCoords;
				for (int i = 0; i < 2; i++) {
					lineStream >> token;
					textCoords.push_back(stoi(token));
				}
				newScene.addTextCoord(textCoords);
				break;
			}
			case textFileVal: {
				textureStateIndex++;
				lineStream >> token;
				Texture t = handleTextureFile(token);
				newScene.addTexture(t);
				break;
			}
			default: {
				printf("Unknown argument in input file. Terminating program.\n");
				exit(1);
			}
		}
	}
	if ((int)newScene.triIndices_.size() != 0 && (int)newScene.triVerts_.size() != 0) {
		cout << "Processing triangles" << endl;
		newScene.processTriangles();
	}
	inFile.close();
	return newScene;
}

int calculatePixel(int horizontal, int vertical, vector<float> imgSize) {
	return (vertical * imgSize.at(0)) + horizontal; //vertical orientation of point times width of image plus horizontal orientation
}
int calculatePixel2(int horizontal, int vertical, int width) {
	return (vertical * width) + horizontal; //vertical orientation of point times width of image plus horizontal orientation
}

vector<float> rayTrace(Ray &shooting, HitInfo &hitInfo, Scene &scene, int depth) {
	vector<float> getColor;
	switch (hitInfo.objCode_) {
		case 0: {
			getColor = handleSphere(hitInfo, shooting, scene, depth);
			break;
		} case 1: {
			getColor = handleTriangle(hitInfo, shooting, scene, depth);
			break;
		} default: {
			getColor = scene.bgColor_;
		}
	}
	return getColor;
}

vector<float> illuminate(Ray incident, HitInfo &hi, Scene &scene, vector<int> txtrCol, int depth) {
	int deepest = 20;
	Sphere s;
	Triangle t;
	vector<float> objDiff;
	Material m = scene.objMaterials_.at(getMaterialIndex(hi, scene));
	//int materialIndex = getMaterialIndex(hi);
	vector<float> normal;
	vector<float> l;
	vector<float> h;
	float distance;
	vector<float> intersectPoint = getIntersectionPoint(hi);
	vector<Light> lights = scene.lights_;
	//start off as floats so we don't get weird roundings
	vector<float> colors = { 0.0 , 0.0, 0.0 };
	
	switch (hi.objCode_) {
		case 0: {
			s = scene.spheres_.at(hi.sphere_i_);
			//intersectPoint = hi.intersectPtS_;
			//materialIndex = s.materialIndex_;
			distance = hi.sphereDistance_;
			normal = s.getNormal(intersectPoint);
			break;
		}
		case 1: {
			t = scene.triangles_.at(hi.triangle_i_);
			//intersectPoint = hi.intersectPtT_;
			//materialIndex = t.materialIndex_;
			distance = hi.triangleDistance_;
			normal = interpolatedNormal(hi.bc_, hi.intersectPtT_, scene, scene.normIndices_.at(hi.triangle_i_ + 1));
			break;
		}
		default : { 
			//cout << "hi objcode" << hi.objCode_ << endl;
			cout << "Something went wrong. No intersection detected in illuminate (Uncaught Error). Terminating Program." << endl;
			exit(1);
		}
	}

	if (txtrCol.empty()) {  // if untextured use material color
		objDiff = m.obj_diff_;
	} else {
		objDiff = toFloat(txtrCol);  // otherwise get color from texture
		objDiff = objDiff / 255;
	}
	for (int i = 0; i < (int)lights.size(); i++) { // for every light
		Light light = lights.at(i);
		if (light.type_ == 0) { // if a directed light
			l = light.L_;		// l is already computed
		}
		else {				// otherwise it's a point light, so compute it
			l = normalizeVector(light.pos_dir_ - intersectPoint);
			light.L_ = l;
			light.shadeDir_ = l;
		}

		h = normalizeVector(l + normalizeVector(negateVector(scene.viewDir_)));

		vector<int> s_Cast = shadeCast(scene.spheres_, light, intersectPoint, distance);
		float shadowValue = 1;
		if (!s_Cast.empty()) { 
			// shadow exists, calculate shadow value based on alpha values of sphere materials
			for (int i = 0; i < (int)s_Cast.size(); i++) {
				Sphere tmp = scene.spheres_.at(s_Cast.at(i));
				Material mTmp = scene.objMaterials_.at(tmp.materialIndex_);
				shadowValue -= mTmp.opacity_;
				if (shadowValue <= 0.0) {
					shadowValue = 0.0;
					break;
				}
			}
		}

		for (int rgb = 0; rgb < 3; rgb++) { //for every color 
			//calculate diffuse element
			float secondTerm = (m.k_dif_ * objDiff.at(rgb) * fmax(dotVector(normal, l), 0)) * shadowValue;
			// add specular
			secondTerm += (m.k_spec_ * m.obj_spec_.at(rgb) * fmax(pow(dotVector(normal, h), m.n_), 0)) * shadowValue; //multiply by n dot h to the power of n
			//finally, multiply by the inherent color of the light
			secondTerm *= light.color_.at(rgb); //multiply IL
			//add it to the color computer from the last light iteration
			colors.at(rgb) += secondTerm;
		}
	}
	
	vector<float> reflectCol = { 0, 0, 0 };
	vector<float> refractCol = { 0, 0, 0 };

	Ray i = getIfromIncident(incident, intersectPoint);
	float cosi = fabs(dotVector(i.dir_, normal));
	if (cosi > 1) { cosi = 1; }
	else if (cosi < 0) { cosi = 0; }

	float aoi = acos(cosi);

	float fr = fresnalReflect(m.f0_, cosi);
	//cout << "f0: " << m.f0_ << " fr: " << fr << endl;
	float ni, nt;
	if (incident.isInObj_) { // if we are leaving and object
		ni = m.ior_;
		nt = 1; // assuming that no objects touch each other
	} else {  // if we are entering an object
		ni = 1;
		nt = m.ior_;
	}
	//explicitly test to see if we even need to refract
	
	bool isTotallyReflecting = false;
	/*
	if (fabs(asin(nt / ni)) < aoi && aoi < 90) { 
		cout << "asin: " << asin(nt / ni) << " nt & ni: " << nt << " " << ni << " ratio: " << nt/ni <<endl;
		cout << "aoi: " << aoi << endl;
		isTotallyReflecting = true; }
	*/
	
	if (fr != 0 && depth != deepest) { // if our fresnal reflectance isn't going to be zero'd out
		Ray reflect = getReflectRay(intersectPoint, normal, cosi, i);
		HitInfo reflect_hi = scene.closestIntersection(reflect, 10000);
		reflectCol = rayTrace(reflect, reflect_hi, scene, depth + 1) * fr;
		//cout << "reflectcol" << endl;
		//printVector(reflectCol);
	}

	//cout << depth << endl;
	if (m.opacity_ != 0 && m.opacity_ != 1 && depth != deepest && !isTotallyReflecting) { // if our material is not completely translucent
		if (!incident.isInObj_) { normal = negateVector(normal); }
		Ray refract = getRefractRay(intersectPoint, normal, cosi, i, nt, nt);
		HitInfo refract_hi = scene.closestIntersection(refract, 10000);
		float attenuation = 1 - m.opacity_;
		
		vector<float> temp = rayTrace(refract, refract_hi, scene, depth + 1);
		//cout << "tmp refracr scalar: " << (attenuation * (1 - fr)) << " vect: " << endl;
		//printVector(temp);
		refractCol = temp * (attenuation * (1 - fr));
		//cout << "refractcol" << endl;
		//printVector(refractCol);

	}/*
	if (m.opacity_ != 1 && depth == deepest) {
		cout << "reflect & refract" << endl;
		printVector(reflectCol);
		printVector(refractCol);
	}
	*/
	//cout << "before: ";
	for (int rgb = 0; rgb < 3; rgb++) { //add in that first term to each color val
		colors.at(rgb) += m.k_amb_ * objDiff.at(rgb);
		//cout << colors.at(rgb) * 255 << " ";
		colors.at(rgb) *= (255); // cast as ints within the standard 255 color range
		//cout <<" before " << colors.at(rgb) << " ";

		colors.at(rgb) += reflectCol.at(rgb) + refractCol.at(rgb);
		//cout << " after " << colors.at(rgb) << " ";
		if (colors.at(rgb) > 255) { //clamp vals to upper limit
			colors.at(rgb) = 255;
		}
		//colors.at(rgb) *= (255); // cast as ints within the standard 255 color range
		//cout << " after : " << colors.at(rgb);
	}
	//cout << endl;
	//cout << "cols" << endl;
	//printVector(colors);
	return colors;
}

vector<int> shadeCast(vector<Sphere> &spheres, Light &light, vector<float> &intersectPoint, float distance) {
	Ray shadow = Ray(intersectPoint, light.shadeDir_, false);		  // create shadow ray starting from the intersected surface point
	vector<int> sphere_indices = vector<int>();
	for (int i = 0; i < (int)spheres.size(); i++) {			  // for each object in the scene
		int cast = shadow.closestIntersection(spheres.at(i)); // see if it intersects with the object
		if (cast > 7) {									  // if the distance is in front of the ray (the int/float value is the bias)
			if (light.type_ == 1) {							  // if positional light
				if (calculateDistance(light.pos_dir_, intersectPoint) > cast) {
					//if the intersecting sphere lies between the light and the current surface point
					sphere_indices.push_back(i); // shadow exists
				}
			} else {			    // directed light; don't need to double check distances
				sphere_indices.push_back(i); // shadow exists
			}
		} 
		//else intersection not found; continue iterating through spheres
	}
	return sphere_indices; // note; returns empty vector if no intersections are found
}

int createPpm(int width, int height, int pixels[], string outputName, int pixelLen) {
	ofstream outFile;
	outFile.open(outputName);
	if (!outFile.is_open()) {
		printf("Cannot open output file. Terminating program.\n");
		return 1;
	}
	outFile << "P3" << endl << width << " " << height << endl << "255" << endl;
	int breakCounter = 0;

	for (int i = 0; i < pixelLen; i++) {
		outFile << pixels[i] << " ";
		breakCounter++;
		if (breakCounter == 12) {
			outFile << endl;
			breakCounter = 0;
		}
	}
	outFile.close();
	printf("image successfully generated. Check the output directory for the ppm file!\n");
	return 0;
}

void handleF(string line, Scene &scene, int textureStateIndex, int materialStateIndex) { // parse each token to correctly identify what triangle we have
	string token;
	stringstream lineStream(line);
	lineStream >> token; // f specifier
	lineStream >> token; // first token
	//cout << token << endl;
	bool hasTexture = false;
	bool hasShading = false;
	int dashCount = 0;
	// parse through first token to figure out what what kind of triangle we ate handling
	for (int i = 0; i < (int)token.size(); i++) {
		if (token.at(i) == '/') {
			dashCount++;
			if (i!= (int)token.size() - 1) { // bounds checking
				if (token.at(i + 1) == '/') {
					hasShading = true;
					break;
				}
			}
		}
	}
	if (dashCount == 1 && !hasShading) {
		hasTexture = true;
	} else if(dashCount == 2 && !hasShading) {
		hasTexture = true;
		hasShading = true;
	} else if (hasShading) {
		//do nothing
	} else {
		printf("Triangle vertices specified improperly; too many tokens. Terminating program\n");
		exit(1);
	}
	vector<int> vertIndices = vector<int>();
	vector<int> textIndices = vector<int>();;
	vector<int> normIndices = vector<int>();;
	
	stringstream ls(line);
	ls >> token; //f
	ls >> token; // 
	string intermediate;
	stringstream word(token);
	
	string v;
	string vt; 
	string vn;

	int count = 0;
	while (getline(word, intermediate, '/')) {
		v = intermediate;
		//cout << "v " << intermediate << " ";
		vertIndices.push_back(stoi(v));
		if (hasTexture && hasShading) { // v / vt / vn
			getline(word, intermediate, '/');
			vt = intermediate;
			getline(word, intermediate, '/');
			vn = intermediate;
			textIndices.push_back(stoi(vt));
			normIndices.push_back(stoi(vn));

		} else if(hasTexture) { // v / vt
			getline(word, intermediate, '/');
			vt = intermediate;
			//cout << vt << endl;
			textIndices.push_back(stoi(vt));
		} else {  // v // vn
			getline(word, intermediate, '/');
			getline(word, intermediate, '/');
			vn = intermediate; 
			//cout << vn << endl;
			normIndices.push_back(stoi(vn));
		}
		ls >> token;
		stringstream ns(token);
	    swap(ns, word);
		count++;
		if (count == 3) { break; }
	}
	// permanently store vals if we retreived them. Otherwise put in empty vectors
	// for easier indexing further down the line. Not space efficient but w/e
	scene.addTriIndices(vertIndices);
	scene.triMatIndices_.push_back(materialStateIndex);

	if (hasTexture) {
		if (textureStateIndex < 0) {
			printf("Attempting to add a textured object before specificy a texture ppm file. Terminating program.\n");
			exit(1);
		}
		scene.addTextIndices(textIndices);
		scene.addTextureI(textureStateIndex);
	} else {
		scene.addTextIndices(vector<int>());
		scene.addTextureI(-1);
	} 
	if (hasShading) {
		scene.triMatIndices_.push_back(materialStateIndex);
		scene.addNormIndices(normIndices);
	} else {
		scene.triMatIndices_.push_back(materialStateIndex);
		scene.addNormIndices(vector<int>());
	}
}

Texture handleTextureFile(string filename) {
	Texture txt; 
	string fn = "input/" + filename;
	string fcode = "r";

	ifstream inFile;
	inFile.open(fn);
	if (!inFile) {
		printf("texture ppm file doesn't exist in input directory. Terminating program.\n");
		exit(1);
	}

	string line;
	getline(inFile, line);
	stringstream lineStream(line);
	string token;
	lineStream >> token;
	//cout << token << endl;
	if (token.size() != 2 || token[0] != 'P' || !(token[1] == '3')) {
		printf("Invalid image format: must be a ppm of P3 format\n");
		exit(1);
	}
	
	// get height & width of txtr file
	lineStream >> token;
	txt.height = stoi(token);
	lineStream >> token;
	txt.width = stoi(token);

	// get rgb values for each pixel
	int r, g, b;
	while (getline(inFile, line)) {
		stringstream lineStream(line);
		while (lineStream >> token) {
			r = stoi(token);
			if (lineStream >> token) {
				g = stoi(token);
			} else {
				cout << fn << " is incomnplete. Terminating program\n";
				exit(1);
			}
			if (lineStream >> token) {
				b = stoi(token);
			} else {
				cout << fn << " is incomnplete. Terminating program\n";
				exit(1);
			}
			//cout << r << " " << g << " " << b << endl;
			vector<int> rgb = { r, g, b };
			txt.textureColors.push_back(rgb);
		}
	}

	inFile.close();
	return txt;
}

int textCoordToImgIndex(Texture &t, vector<float> &paramCoord) {
	int scaledWidth = t.width * paramCoord.at(0);
	int scaledHeight = t.height * paramCoord.at(1);
	return(t.width * scaledHeight + scaledWidth);
}
int textCoordToImgIndexTri(Texture &t, HitInfo &hi, vector<vector<float>> &txtCoords) {
	float u = hi.bc_->alpha_ * txtCoords.at(0).at(0) + hi.bc_->beta_ * txtCoords.at(1).at(0) + hi.bc_->gamma_ * txtCoords.at(2).at(0);
	float v = hi.bc_->alpha_ * txtCoords.at(0).at(1) + hi.bc_->beta_ * txtCoords.at(1).at(1) + hi.bc_->gamma_ * txtCoords.at(2).at(1);

	int i = u * t.width - 1;
	int j = v * t.height - 1;

	return (t.width * j) + i;

}

vector<float> handleSphere(HitInfo &hi, Ray &r, Scene &scene, int depth) {
	Sphere s = scene.spheres_.at(hi.sphere_i_);
	if (s.textureIndex_ == -1) {
		// if sphere is untextured
		return illuminate(r, hi, scene, vector<int>(), depth);
	} else {
		// sphere is textured
		Texture txtr = scene.textures_.at(s.textureIndex_);
		vector<float> txtCoord = sphereTextCoord(hi.intersectPtS_, s);
		vector<int> newColor = txtr.textureColors.at(textCoordToImgIndex(txtr, txtCoord));
		return illuminate(r, hi, scene, newColor, depth);
	}
}