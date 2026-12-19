#include "ofApp.h"

//--------------------------------------------------------------
void ofApp::setup() {

	ofSetFrameRate(25);
	ofSetWindowTitle("openframeworks");

	ofBackground(239);
	ofEnableDepthTest();

	auto ico_sphere = ofIcoSpherePrimitive(300, 4);
	this->sphere_mesh = ico_sphere.getMesh();
}

//--------------------------------------------------------------
void ofApp::update() {

	this->draw_sphere_mesh = this->sphere_mesh;

	for (auto& vertex : this->draw_sphere_mesh.getVertices()) {

		auto noise_value = ofNoise(glm::vec4(vertex * 0.003, ofGetFrameNum() * 0.02));

		double noise_param = 1;
		auto gap = abs(0.5 - noise_value);
		if (gap < 0.075) {

			noise_param = ofMap(gap, 0, 0.075, 1.25, 1);
		}

		auto noise_radius = 300 * noise_param;

		vertex = glm::normalize(vertex) * noise_radius;
	}
}

//--------------------------------------------------------------
void ofApp::draw() {

	this->cam.begin();
	ofRotateX(180);
	ofRotateY(ofGetFrameNum() * 0.5);
	ofRotateX(ofGetFrameNum() * 0.5);

	ofSetColor(0);
	this->draw_sphere_mesh.draw();

	ofSetColor(255);
	this->draw_sphere_mesh.drawWireframe();

	this->cam.end();

	/*
	// ffmpeg -i img_%04d.jpg aaa.mp4
	int start = 500;
	if (ofGetFrameNum() > start) {

		std::ostringstream os;
		os << std::setw(4) << std::setfill('0') << ofGetFrameNum() - start;
		ofImage image;
		image.grabScreen(0, 0, ofGetWidth(), ofGetHeight());
		image.saveImage("image/cap/img_" + os.str() + ".jpg");
		if (ofGetFrameNum() - start >= 25 * 20) {

			std::exit(1);
		}
	}
	*/
}

//--------------------------------------------------------------
int main() {

	ofSetupOpenGL(720, 720, OF_WINDOW);
	ofRunApp(new ofApp());
}