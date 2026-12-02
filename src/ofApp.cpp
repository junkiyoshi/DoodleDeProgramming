#include "ofApp.h"

//--------------------------------------------------------------
void ofApp::setup() {

	ofSetFrameRate(25);
	ofSetWindowTitle("openframeworks");

	ofBackground(39);
	ofSetLineWidth(1.5);
	ofEnableDepthTest();
}

//--------------------------------------------------------------
void ofApp::update() {

	ofSeedRandom(39);
}

//--------------------------------------------------------------
void ofApp::draw() {

	this->cam.begin();
	ofRotateX(270);
	ofRotateZ(ofGetFrameNum() * 0.72);
	ofTranslate(0, 0, -360 * 2);

	float v_span = 0.5;
	float u_span = 180;
	
	float z_span = 1;
	ofMesh face, line;
	line.setMode(ofPrimitiveMode::OF_PRIMITIVE_LINES);

	ofColor face_color, line_color;
	for (float v_start = 0; v_start < 360; v_start += 120) {

		float z = 360 * -2;
		float noise_seed = ofRandom(1000);
		line_color.setHsb(ofMap(v_start, 0, 360, 0, 255), 255, 255);
		face_color.setHsb(ofMap(v_start, 0, 360, 0, 255), 255, 255, 64);

		for (float v = v_start; v <= 360 * 4; v += v_span) {

			bool flag = true;
			float u_start = ofMap(ofNoise(noise_seed, z * 0.0025, ofGetFrameNum() * 0.005), 0, 1, -720, 720);
			float next_u = ofMap(ofNoise(noise_seed, (z + z_span) * 0.0025, ofGetFrameNum() * 0.005), 0, 1, -720, 720);
			for (float u = u_start; u < u_start + 360; u += u_span) {

				if (flag) {

					face.addVertex(this->make_point(200, 50, u, v) + glm::vec3(0, 0, z));
					face.addVertex(this->make_point(200, 50, u + u_span, v) + glm::vec3(0, 0, z));
					face.addVertex(this->make_point(200, 50, next_u + u_span, v + v_span) + glm::vec3(0, 0, z + z_span));
					face.addVertex(this->make_point(200, 50, next_u, v + v_span) + glm::vec3(0, 0, z + z_span));

					line.addVertex(this->make_point(200, 50, u, v) + glm::vec3(0, 0, z));
					line.addVertex(this->make_point(200, 50, u + u_span, v) + glm::vec3(0, 0, z));
					line.addVertex(this->make_point(200, 50, next_u + u_span, v + v_span) + glm::vec3(0, 0, z + z_span));
					line.addVertex(this->make_point(200, 50, next_u, v + v_span) + glm::vec3(0, 0, z + z_span));

					

					face.addColor(face_color);
					face.addColor(face_color);
					face.addColor(face_color);
					face.addColor(face_color);

					line.addColor(line_color);
					line.addColor(line_color);
					line.addColor(line_color);
					line.addColor(line_color);

					face.addIndex(face.getNumVertices() - 1); face.addIndex(face.getNumVertices() - 2); face.addIndex(face.getNumVertices() - 3);
					face.addIndex(face.getNumVertices() - 1); face.addIndex(face.getNumVertices() - 3); face.addIndex(face.getNumVertices() - 4);

					line.addIndex(line.getNumVertices() - 1); line.addIndex(line.getNumVertices() - 4);
					line.addIndex(line.getNumVertices() - 2); line.addIndex(line.getNumVertices() - 3);
				}

				next_u += u_span;
				flag = !flag;
			}

			z += z_span;
		}
	}

	face.drawFaces();
	line.drawWireframe();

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