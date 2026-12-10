#include "ofApp.h"

//--------------------------------------------------------------
void ofApp::setup() {

	ofSetFrameRate(25);
	ofSetWindowTitle("openframeworks");

	ofBackground(239);
	ofSetLineWidth(1);
	ofNoFill();
	ofEnableBlendMode(ofBlendMode::OF_BLENDMODE_MULTIPLY);
}

//--------------------------------------------------------------
void ofApp::update() {

	ofSeedRandom(39);
}

//--------------------------------------------------------------
void ofApp::draw() {

	ofTranslate(ofGetWidth() * 0.5, ofGetHeight() * 0.5);

	vector<ofColor> color_list;
	ofColor color;
	for (int i = 0; i < 8; i++) {

		color.setHsb(ofMap(i, 0, 8, 0, 255), 255, 200);
		color_list.push_back(color);
	}

	auto radius = 250;
	auto rotate_deg = ofGetFrameNum() % 360;
	auto rotate_location = glm::vec2(radius * cos(rotate_deg * DEG_TO_RAD), radius * sin(rotate_deg * DEG_TO_RAD));

	for (int k = 0; k < color_list.size(); k++) {

		auto noise_seed = ofRandom(1000);

		ofSetColor(color_list[k]);
		ofBeginShape();
		for (int deg = 0; deg < 360; deg += 1) {

			auto location = glm::vec2(radius * cos(deg * DEG_TO_RAD), radius * sin(deg * DEG_TO_RAD));
			auto distance = glm::distance(location, rotate_location);
			if (distance < radius * 1) {

				auto noise_radius = ofMap(ofNoise(noise_seed, location.x * 0.005, location.y * 0.005, ofGetFrameNum() * 0.005), 0, 1, radius - 125, radius + 125);
				auto noise_location = glm::vec2(noise_radius * cos(deg * DEG_TO_RAD), noise_radius * sin(deg * DEG_TO_RAD));
				auto gap = location - noise_location;
				ofVertex(location + gap * ofMap(distance, 0, radius * 1, 1, 0));
			}
			else {

				ofVertex(location);
			}
		}
		ofEndShape(true);
	}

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