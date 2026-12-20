#include "ofApp.h"

//--------------------------------------------------------------
void ofApp::setup() {

	ofSetFrameRate(25);
	ofSetWindowTitle("openframeworks");

	ofBackground(39);
	ofEnableDepthTest();

	auto ico_sphere = ofIcoSpherePrimitive(300, 5);
	this->sphere_mesh = ico_sphere.getMesh();
}

//--------------------------------------------------------------
void ofApp::update() {

	this->draw_sphere_mesh = this->sphere_mesh;

	for (auto& vertex : this->draw_sphere_mesh.getVertices()) {

		auto noise_value = ofNoise(glm::vec4(vertex * 0.005, ofGetFrameNum() * 0.0025));

		double noise_param = 1;
		auto gap = abs(0.5 - noise_value);
		if (gap < 0.05) {

			noise_param = ofMap(gap, 0, 0.05, 0, 1);
		}

		auto noise_radius = 300 * noise_param;
		if (noise_radius > 350) { noise_radius = 350; }

		vertex = glm::normalize(vertex) * noise_radius;
	}
}

//--------------------------------------------------------------
void ofApp::draw() {

	this->cam.begin();
	ofRotateX(180);
	ofRotateY(ofGetFrameNum() * 0.5);
	ofRotateX(ofGetFrameNum() * 0.5);

	ofSetColor(255);
	this->draw_sphere_mesh.draw();

	ofSetColor(0);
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