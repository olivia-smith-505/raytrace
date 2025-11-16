CUR_DIR = $(shell pwd)
CXX = clang++
CXXFLAGS = -Wall -g
VPATH = src

raytrace: raytrace.o material.o vector_math.o scene.o ray.o sphere.o helper.o view_window.o light.o triangle.o
	$(CXX) $(CXXFLAGS) -o raytrace light.o material.o view_window.o vector_math.o scene.o ray.o sphere.o helper.o raytrace.o triangle.o

raytrace.o: raytrace.cpp
	$(CXX) $(CXXFLAGS) -c src/raytrace.cpp

scene.o: scene.cpp include/Scene.h
	$(CXX) $(CXXFLAGS) -c src/scene.cpp

sphere.o: sphere.cpp include/Sphere.h	
	$(CXX) $(CXXFLAGS) -c src/sphere.cpp

ray.o: ray.cpp include/Ray.h	
	$(CXX) $(CXXFLAGS) -c src/ray.cpp

helper.o: helper.cpp include/Helper.h
	$(CXX) $(CXXFLAGS) -c src/helper.cpp

vector_math.o: vector_math.cpp include/Vector_Math.h
	$(CXX) $(CXXFLAGS) -c src/vector_math.cpp

material.o: material.cpp include/Material.h
	$(CXX) $(CXXFLAGS) -c src/material.cpp

view_window.o: view_window.cpp include/View_Window.h
	$(CXX) $(CXXFLAGS) -c src/view_window.cpp

light.o: Light.cpp include/Light.h
	$(CXX) $(CXXFLAGS) -c src/Light.cpp

triangle.o: triangle.cpp include/Triangle.h
	$(CXX) $(CXXFLAGS) -c src/triangle.cpp

clean: 
	rm raytrace raytrace.o scene.o vector_math.o helper.o ray.o sphere.o material.o view_window.o light.o triangle.o