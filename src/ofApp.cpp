#include "ofApp.h"

//--------------------------------------------------------------
void ofApp::setup() {

	ofSetFrameRate(25);
	ofSetWindowTitle("openFrameworks");

	ofBackground(39);
	ofEnableDepthTest();

	this->frame.setMode(ofPrimitiveMode::OF_PRIMITIVE_LINES);
}

//--------------------------------------------------------------
void ofApp::update() {

	ofSeedRandom(39);

	this->face.clear();
	this->frame.clear();

	float span = 0.5;
	float threshold_1 = 0.45;
	float threshold_2 = 0.55;
	float frame_param = ofGetFrameNum() * 0.03;
	float coordinate_param = 0.005;
	float len = 210;
	float angle;

	float z = 0;
	ofColor face_color(0), frame_color(255);

	for (float x = -len; x <= len; x += span) {

		for (float y = -len; y <= len; y += span) {

			auto noise_location = glm::length(glm::vec3(x, y, 0));
			auto noise_radius = glm::length(noise_location);
			auto noise_value = ofNoise(noise_radius * coordinate_param, frame_param);
			noise_value = abs(x) > 200 || abs(y) > 200 ? 0.5 : noise_value;
			if (noise_value < threshold_1 || noise_value > threshold_2) { continue; }

			auto loc_1 = glm::vec3(x - span, y, 0);
			auto radius_1 = glm::length(loc_1);
			auto noise_1 = ofNoise(radius_1 * coordinate_param, frame_param);
			noise_1 = abs(x - span) > 200 || abs(y) > 200 ? 0.5 : noise_1;
			auto loc_2 = glm::vec3(x, y + span, 0);
			auto radius_2 = glm::length(loc_2);
			auto noise_2 = ofNoise(radius_2 * coordinate_param, frame_param);
			noise_2 = abs(x) > 200 || abs(y + span) > 200 ? 0.5 : noise_2;
			auto loc_3 = glm::vec3(x + span, y, 0);
			auto radius_3 = glm::length(loc_3);
			auto noise_3 = ofNoise(radius_3 * coordinate_param, frame_param);
			noise_3 = abs(x + span) > 200 || abs(y) > 200 ? 0.5 : noise_3;
			auto loc_4 = glm::vec3(x, y - span, 0);
			auto radius_4 = glm::length(loc_4);
			auto noise_4 = ofNoise(radius_4 * coordinate_param, frame_param);
			noise_4 = abs(x) > 200 || abs(y - span) > 200 ? 0.5 : noise_4;

			auto index = this->face.getNumVertices();
			vector<glm::vec3> vertices;

			vertices.push_back(glm::vec4(x - span * 0.5, y - span * 0.5, z, 0));
			vertices.push_back(glm::vec4(x + span * 0.5, y - span * 0.5, z, 0));
			vertices.push_back(glm::vec4(x + span * 0.5, y + span * 0.5, z, 0));
			vertices.push_back(glm::vec4(x - span * 0.5, y + span * 0.5, z, 0));

			this->face.addVertices(vertices);

			this->face.addIndex(index + 0); this->face.addIndex(index + 1); this->face.addIndex(index + 2);
			this->face.addIndex(index + 0); this->face.addIndex(index + 2); this->face.addIndex(index + 3);

			this->face.addColor(face_color); this->face.addColor(face_color);
			this->face.addColor(face_color); this->face.addColor(face_color);

			if (noise_1 < threshold_1 || noise_1 > threshold_2 || x == -len) {

				this->frame.addVertex(vertices[0]);
				this->frame.addVertex(vertices[3]);

				this->frame.addIndex(this->frame.getNumVertices() - 1);
				this->frame.addIndex(this->frame.getNumVertices() - 2);

				this->frame.addColor(frame_color);
				this->frame.addColor(frame_color);
			}

			if (noise_2 < threshold_1 || noise_2 > threshold_2 || y == len) {

				this->frame.addVertex(vertices[2]);
				this->frame.addVertex(vertices[3]);

				this->frame.addIndex(this->frame.getNumVertices() - 1);
				this->frame.addIndex(this->frame.getNumVertices() - 2);

				this->frame.addColor(frame_color);
				this->frame.addColor(frame_color);
			}

			if (noise_3 < threshold_1 || noise_3 > threshold_2 || x == len) {

				this->frame.addVertex(vertices[1]);
				this->frame.addVertex(vertices[2]);

				this->frame.addIndex(this->frame.getNumVertices() - 1);
				this->frame.addIndex(this->frame.getNumVertices() - 2);

				this->frame.addColor(frame_color);
				this->frame.addColor(frame_color);
			}

			if (noise_4 < threshold_1 || noise_4 > threshold_2 || y == -len) {

				this->frame.addVertex(vertices[0]);
				this->frame.addVertex(vertices[1]);

				this->frame.addIndex(this->frame.getNumVertices() - 1);
				this->frame.addIndex(this->frame.getNumVertices() - 2);

				this->frame.addColor(frame_color);
				this->frame.addColor(frame_color);
			}
		}
	}
}

//--------------------------------------------------------------
void ofApp::draw() {

	this->cam.begin();

	this->frame.draw();
	this->face.draw();

	this->cam.end();

	/*
	// ffmpeg -i img_%04d.jpg aaa.mp4
	int start = 250;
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