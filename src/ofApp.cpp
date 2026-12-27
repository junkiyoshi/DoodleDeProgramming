#include "ofApp.h"

//--------------------------------------------------------------
void ofApp::setup() {

	ofSetFrameRate(25);
	ofSetWindowTitle("openFrameworks");

	ofBackground(239);
	ofEnableDepthTest();
	ofNoFill();

	this->mesh.setMode(ofPrimitiveMode::OF_PRIMITIVE_LINES);
}

//--------------------------------------------------------------
void ofApp::update() {

	ofSeedRandom(39);

	vector<float> min_distance_list;
	this->mesh.clear();

	for (int i = 0; i < 1200; i++) {

		auto vertex = glm::vec3(
			ofMap(ofNoise(ofRandom(1000), ofGetFrameNum() * 0.001), 0, 1, -300, 300),
			ofMap(ofNoise(ofRandom(1000), ofGetFrameNum() * 0.001), 0, 1, -300, 300),
			ofMap(ofNoise(ofRandom(1000), ofGetFrameNum() * 0.001), 0, 1, -300, 300));
		this->mesh.addVertex(vertex);
		min_distance_list.push_back(40);
	}

	int frame_param = ofGetFrameNum() % 100;
	for (auto& vertex : this->mesh.getVertices()) {

		if (frame_param < 50) {

			if (frame_param < 25) {

				auto len = frame_param < 5 ? ofMap(frame_param, 0, 5, 300, 150) : 150;

				vertex.x = vertex.x < -len ? -len : vertex.x > len ? len : vertex.x;
				vertex.y = vertex.y < -len ? -len : vertex.y > len ? len : vertex.y;
				vertex.z = vertex.z < -len ? -len : vertex.z > len ? len : vertex.z;
			}
			else {

				auto len = frame_param < 30 ? ofMap(frame_param, 25, 30, 150, 300) : 300;

				vertex.x = vertex.x < -len ? -len : vertex.x > len ? len : vertex.x;
				vertex.y = vertex.y < -len ? -len : vertex.y > len ? len : vertex.y;
				vertex.z = vertex.z < -len ? -len : vertex.z > len ? len : vertex.z;
			}
		}
		else
		{
			if (frame_param < 75) {

				auto radius = frame_param < 55 ? ofMap(frame_param, 50, 55, 600, 200) : 200;
				vertex = glm::length(vertex) > radius ? glm::normalize(vertex) * radius : vertex;
			}
			else {

				auto radius = frame_param < 80 ? ofMap(frame_param, 75, 80, 200, 600) : 600;
				vertex = glm::length(vertex) > radius ? glm::normalize(vertex) * radius : vertex;
			}
		}
	}

	for (int i = 0; i < this->mesh.getNumVertices(); i++) {

		for (int k = 0; k < this->mesh.getNumVertices(); k++) {

			if (i == k) { continue; }

			auto distance = glm::distance(this->mesh.getVertex(i), this->mesh.getVertex(k));
			if (distance < 30) {

				this->mesh.addIndex(i);
				this->mesh.addIndex(k);

				if (distance < min_distance_list[i]) {

					min_distance_list[i] = distance;
				}
			}
		}

		this->mesh.addColor(ofColor(0, ofMap(min_distance_list[i], 0, 30, 255, 0)));
	}
}

//--------------------------------------------------------------
void ofApp::draw() {

	this->cam.begin();

	ofRotateY(ofGetFrameNum() * 0.72);

	this->mesh.draw();

	for (int i = 0; i < this->mesh.getNumVertices(); i++) {

		ofSetColor(this->mesh.getColor(i));
		ofDrawSphere(this->mesh.getVertex(i), 1.5);
	}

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
glm::vec3 ofApp::make_point(float R, float r, float u, float v) {

	// 数学デッサン教室 描いて楽しむ数学たち　P.31

	u *= DEG_TO_RAD;
	v *= DEG_TO_RAD;

	auto x = (R + r * cos(u)) * cos(v);
	auto y = (R + r * cos(u)) * sin(v);
	auto z = r * sin(u);

	return glm::vec3(x, y, z);
}


//--------------------------------------------------------------
int main() {

	ofSetupOpenGL(720, 720, OF_WINDOW);
	ofRunApp(new ofApp());
}