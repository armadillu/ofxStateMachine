#pragma once

#include "ofMain.h"

#include "ofxDrawableStateMachine.h"
constexpr float loadJsonTime = 6.0f;
constexpr float jsonFailedTime = 6.0f;

class DummyContentManager{
public:
	void fetchContent(){fetchStartedAt = ofGetElapsedTimef();}
	float getPercentDone() const{
		return ofClamp((ofGetElapsedTimef() - fetchStartedAt) / loadJsonTime, 0.0f, 1.0f);
	}
	bool isBusy() const{return !isContentReady();}
	bool isContentReady() const{return getPercentDone() >= 1.0f;}
	bool foundError() const{return false;}

private:
	float fetchStartedAt = 0.0f;
};

class ofApp : public ofBaseApp{

public:

	enum AppState{
		LOADING_CONTENT = 0,
		LOADING_CONTENT_FAILED,
		RUNNING
	};

	void setup();
	void update();
	void draw();

	void keyPressed(int key){};
	void keyReleased(int key){};

	// APP CALLBACKS ////////////////////////////////////////

	void stateChanged(ofxStateMachine<AppState>::StateChangedEventArgs& change);
	void stateError(ofxStateMachine<AppState>::ErrorStateEventArgs& error);

	// APP SETUP ////////////////////////////////////////////

	//State Machine
	ofxDrawableStateMachine<AppState> dsm;

	DummyContentManager contentManager;
};
