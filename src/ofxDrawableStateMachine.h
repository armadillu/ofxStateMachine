//
//  ofxDrawableStateMachine.h
//  BaseApp
//
//  Created by Oriol Ferrer Mesià on 23/03/15.
//
//

#ifndef BaseApp_ofxDrawableStateMachine_h
#define BaseApp_ofxDrawableStateMachine_h


#include "ofxStateMachine.h"
#include "LoadingScreen.h"
#include <cstddef>

#define SET_NAME_AND_COLOR_FOR_STATE( STATE, BAR_COLOR, BAR_BG_COLOR ) \
setNameAndBarColorForState(STATE, #STATE, BAR_COLOR, BAR_BG_COLOR)

template <class T>
class ofxDrawableStateMachine: public ofxStateMachine<T>{

public:

	void setup(std::string fontPath, std::string svgLogoPath,
			   ofColor screenBgColor, ofColor textColor){
		screen.setup(fontPath, svgLogoPath, screenBgColor, textColor);
		
	}

	void setNameAndBarColorForState(T state, std::string name, ofColor barColor, ofColor barBGColor){
		ofxStateMachine<T>::setNameForState( state, name);
		stateColors[state] = barColor;
		stateBgColors[state] = barBGColor;
	}

	void updateState(float progress/*[0..1]*/, std::string status){ //if progress is not [0..1], it shows an indeterminate animation
		std::string stateStatus = ofxStateMachine<T>::getStatusMessage();
		screen.update(progress, stateStatus + "\n" + status, ofGetLastFrameTime());
		screen.updateScreenName(ofxStateMachine<T>::getNameAndQuickStatusForState(ofxStateMachine<T>::state));
	}

	void draw(ofRectangle r = ofRectangle(0,0, ofGetWidth(), ofGetHeight())){
		ofPushStyle();
		screen.updateDrawableArea(r);
		ofRectangle area = screen.getDrawableArea();
		ofNotifyEvent(eventDraw, area, this);
		screen.draw(r);
		ofPopStyle();
	}

	void setStateProgress(float progress){
		screen.updateProgress(progress, ofGetLastFrameTime());
	}

	void setProgressBarExtraInfo(std::string newName){
		screen.setExtraBarInfo(newName);
	}

	ofRectangle getUserDrawableArea(){return screen.getDrawableArea();}

	void setState(T newState, bool clearErrors = true){

		const auto transition = ++transitionCount;
		ofxStateMachine<T>::setState(newState, clearErrors);
		// A state-change listener may have already set up the next screen.
		if(transition != transitionCount) return;

		ofColor barFillColor = ofColor::green;
		auto it = stateColors.find(newState);
		if(it != stateColors.end()){
			barFillColor = it->second;
		}

		ofColor barBgColor = ofColor::green * 0.5;
		it = stateBgColors.find(newState);
		if(it != stateBgColors.end()){
			barBgColor = it->second;
		}

		screen.newScreen(ofxStateMachine<T>::getCurrentStateName(), //screen name
						 barBgColor, //prog bar bg color
						 barFillColor //prog bar fill color
						 );
	}

	ofEvent<ofRectangle> eventDraw;

private:

	LoadingScreen screen;
	std::map<T, ofColor> stateColors;
	std::map<T, ofColor> stateBgColors;
	std::size_t transitionCount = 0;

};

#endif
