//
//  ofxStateMachine.cpp
//  BaseApp
//
//  Created by Oriol Ferrer Mesià on 30/07/14.
//
//

#include "ofxStateMachine.h"

using namespace std;

template <class T>
ofxStateMachine<T>::ofxStateMachine(){
	stateTime = waitTime = 0.0f;
	firstState = true;
	clearErrorStatus();
	isSetup = false;
}


template <class T>
ofxStateMachine<T>::~ofxStateMachine(){
	if(isSetup){
		ofRemoveListener(ofEvents().update, this, &ofxStateMachine::update);
	}
}


template <class T>
void ofxStateMachine<T>::setNameForState(T state_, string name){
	stateNames[state_] = name;
}


template <class T>
void ofxStateMachine<T>::setState(T newState, bool clearErrors){

	const auto now = std::chrono::steady_clock::now();
	const float timeInPrevState = firstState ? 0.0f : std::chrono::duration<float>(now - lastStateChangeTime).count();
	if(!isSetup){
		isSetup = true;
		ofAddListener(ofEvents().update, this, &ofxStateMachine::update);
	}

	if(clearErrors){
		stateTime = waitTime = 0.0f;
		clearErrorStatus();
	}

	if(firstState){
		prevState = state = newState;
		firstState = false;
	}
	prevState = state;
	state = newState;
	lastStateChangeTime = now;
	StateChangedEventArgs eventArgs = {prevState, state, timeInPrevState};

	ofNotifyEvent(eventStateChanged, eventArgs, this);
}


template <class T>
T ofxStateMachine<T>::getState(){
	return state;
}


template <class T>
string ofxStateMachine<T>::getNameForState(T state_){
	typename map<T, string>::iterator it = stateNames.find(state_);
	if (it != stateNames.end()){
		return it->second;
	}
	return "state " + ofToString((int)state_) + " (no name given)";
}


template <class T>
string ofxStateMachine<T>::getNameAndQuickStatusForState(T state_){
	string r = getNameForState(state_);
	if(error){
		r += " ERROR! (" + ofToString(numRetries) + "/" + ofToString(maxRetries) + ")";
	}
	return r;
}


template <class T>
string ofxStateMachine<T>::getCurrentStateName(){
	return stateNames[state];
}


template <class T>
bool ofxStateMachine<T>::hasError(){ return error; }


template <class T>
void ofxStateMachine<T>::update(ofEventArgs & args){
	stateTime = firstState ? 0.0f : std::chrono::duration<float>(std::chrono::steady_clock::now() - lastStateChangeTime).count();
	waitTime -= ofGetLastFrameTime();
	if (waitTime < 0.0f) waitTime = 0.0f;
}


template <class T>
bool ofxStateMachine<T>::isReadyToProceed(){
	return waitTime <= 0.0f;
};


template <class T>
void ofxStateMachine<T>::setError(string msg, float retryAgainInSeconds, int maxRetries_){

	error = true;
	errorMsg = msg;
	numRetries++;
	waitTime = retryAgainInSeconds;
	maxRetries = maxRetries_;
	ofLogError("ofxStateMachine") << "Error '" << msg << "' while in state '" << getCurrentStateName() << "' "
	<< "(" << numRetries<< "/" << maxRetries << ")";
	ErrorStateEventArgs errArgs = {state, msg, numRetries};
	ofNotifyEvent(eventStateError, errArgs, this);

};

template <class T>
std::string ofxStateMachine<T>::secondsToHumanReadable(float secs, int decimalPrecision){
	std::string ret;
	if (secs < 60.0f ){ //if in seconds
		ret = ofToString(secs, decimalPrecision) + " seconds";
	}else{
		if (secs < 3600.0f){ //if in min range
			ret = ofToString(secs / 60.0f, decimalPrecision) + " minutes";
		}else{ //hours or days
			if (secs < 86400.0f){ // hours
				ret = ofToString(secs / 3600.0f, decimalPrecision) + " hours";
			}else{ //days
				if (secs < 86400.0f * 7.0f){ // days
					ret = ofToString(secs / (86400.0f), decimalPrecision) + " days";
				}else{ //days
					ret = ofToString(secs / (86400.0f * 7.0f) , decimalPrecision) + " weeks";
				}
			}
		}
	}
	return ret;
}


template <class T>
string ofxStateMachine<T>::getStatusMessage(){
	string msg;// = "State: " + getNameForState(state);
	msg += "Time in State: " + secondsToHumanReadable(stateTime, 1);
	if(error){
		msg += "\nError: " + errorMsg;
		msg += "\nRetrying in: " + ofToString(waitTime, 1) + " seconds";
		msg += "\nRetries left: " + ofToString(maxRetries - numRetries + 1);
	}
	return msg;
}


template <class T>
void ofxStateMachine<T>::clearErrorStatus(){
	numRetries = 0;
	maxRetries = 0;
	error = false;
	errorMsg = "";
}

template <class T>
float ofxStateMachine<T>::getElapsedTimeInCurrentState(){ return stateTime;}


template <class T>
int ofxStateMachine<T>::getNumTimesRetried(){
	return numRetries;
}


template <class T>
int ofxStateMachine<T>::getMaxRetryTimes(){
	return maxRetries;
}


template <class T>
bool ofxStateMachine<T>::ranOutOfErrorRetries(){
	return error && (numRetries >= maxRetries);
}


