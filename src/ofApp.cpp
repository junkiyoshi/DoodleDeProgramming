#include "ofApp.h"

//--------------------------------------------------------------
void ofApp::setup() {

	ofSetFrameRate(25);
	ofSetWindowTitle("openframeworks");

	ofBackground(39);
	ofSetLineWidth(2);
	ofEnableDepthTest();

	this->font_size = 70;
	this->font.loadFont("fonts/Kazesawa-Bold.ttf", this->font_size, true, true, true);
}

//--------------------------------------------------------------
void ofApp::update() {

	ofSeedRandom(39);
}

//--------------------------------------------------------------
void ofApp::draw() {

	this->cam.begin();
	ofTranslate(0, 512 + 1024);
	ofRotateX(180);
	ofRotateY(ofGetFrameNum() * 2.88);

	string word = "10th Anniversary. ";
	int sample_count = 180;
	auto noise_param = ofRandom(1000);
	ofColor color;

	for (int k = 0; k < 180; k += 30) {

		color.setHsb(ofMap(k, 0, 180, 0, 255), 255, 255);
		ofSetColor(color);

		for (int i = 0; i < word.size() * 3; i++) {

			ofPath chara_path = this->font.getCharacterAsPoints(word[i % word.size()], true, false);
			vector<ofPolyline> outline = chara_path.getOutline();

			ofFill();
			ofSetColor(color, 64);
			ofBeginShape();
			for (int outline_index = 0; outline_index < outline.size(); outline_index++) {

				if (outline_index != 0) { ofNextContour(true); }

				auto vertices = outline[outline_index].getResampledByCount(sample_count).getVertices();
				for (auto& vertex : vertices) {

					auto location = vertex - glm::vec3(this->font_size * 0.5, this->font_size * -0.5, 220);
					auto rotation_y = glm::rotate(glm::mat4(), (i * 12.f + k) * (float)DEG_TO_RAD, glm::vec3(0, 1, 0));
					auto rotation_z = glm::rotate(glm::mat4(), 35 * (float)DEG_TO_RAD, glm::vec3(0, 0, 1));
					location = glm::vec4(location, 0) * rotation_z * rotation_y;

					location = location + glm::vec3(0, i * 50, 0);
					ofVertex(location);
				}
			}
			ofEndShape();

			ofNoFill();
			ofSetColor(color);
			ofBeginShape();
			for (int outline_index = 0; outline_index < outline.size(); outline_index++) {

				if (outline_index != 0) { ofNextContour(true); }

				auto vertices = outline[outline_index].getResampledByCount(sample_count).getVertices();
				for (auto& vertex : vertices) {

					auto location = vertex - glm::vec3(this->font_size * 0.5, this->font_size * -0.5, 220);
					auto rotation_y = glm::rotate(glm::mat4(), (i * 12.f + k) * (float)DEG_TO_RAD, glm::vec3(0, 1, 0));
					auto rotation_z = glm::rotate(glm::mat4(), 35 * (float)DEG_TO_RAD, glm::vec3(0, 0, 1));
					location = glm::vec4(location, 0) * rotation_z * rotation_y;

					location = location + glm::vec3(0, i * 50, 0);
					ofVertex(location);
				}
			}
			ofEndShape();
		}
	}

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
	*/1
}

//--------------------------------------------------------------
int main() {

	ofSetupOpenGL(720, 720, OF_WINDOW);
	ofRunApp(new ofApp());
}