// Template definitions included by ofxStateMachine.h.

template <class T>
void ofxStateMachine<T>::setNameForState(T state_, std::string name){
	stateNames[state_] = name;
}


template <class T>
void ofxStateMachine<T>::setState(T newState, bool clearErrors){

	const auto now = std::chrono::steady_clock::now();
	const float timeInPrevState = firstState ? 0.0f : std::chrono::duration<float>(now - lastStateChangeTime).count();
	if(firstState){
		updateListener = ofEvents().update.newListener(this, &ofxStateMachine::update);
		state = newState;
		firstState = false;
	}

	if(clearErrors){
		waitTime = 0.0f;
		clearErrorStatus();
	}

	prevState = state;
	state = newState;
	stateTime = 0.0f;
	lastStateChangeTime = now;
	StateChangedEventArgs eventArgs = {prevState, state, timeInPrevState};

	ofNotifyEvent(eventStateChanged, eventArgs, this);
}


template <class T>
T ofxStateMachine<T>::getState(){
	return state;
}


template <class T>
std::string ofxStateMachine<T>::getNameForState(T state_){
	const auto it = stateNames.find(state_);
	if (it != stateNames.end()){
		return it->second;
	}
	return "state " + ofToString(static_cast<int>(state_)) + " (no name given)";
}


template <class T>
std::string ofxStateMachine<T>::getNameAndQuickStatusForState(T state_){
	std::string r = getNameForState(state_);
	if(error){
		r += " ERROR! (" + ofToString(numRetries) + "/" + ofToString(maxRetries) + ")";
	}
	return r;
}


template <class T>
std::string ofxStateMachine<T>::getCurrentStateName(){
	return getNameForState(state);
}


template <class T>
bool ofxStateMachine<T>::hasError(){ return error; }


template <class T>
void ofxStateMachine<T>::update(ofEventArgs &){
	stateTime = firstState ? 0.0f : std::chrono::duration<float>(std::chrono::steady_clock::now() - lastStateChangeTime).count();
	waitTime -= ofGetLastFrameTime();
	if (waitTime < 0.0f) waitTime = 0.0f;
}


template <class T>
bool ofxStateMachine<T>::isReadyToProceed(){
	return waitTime <= 0.0f;
};


template <class T>
void ofxStateMachine<T>::setError(std::string msg, float retryAgainInSeconds, int maxRetries_){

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
std::string ofxStateMachine<T>::getStatusMessage(){
	std::string msg;
	msg += "Time in State: " + secondsToHumanReadable(stateTime, 1);
	if(error){
		msg += "\nError: " + errorMsg;
		msg += "\nRetrying in: " + ofToString(waitTime, 1) + " seconds";
		msg += "\nRetries left: " + ofToString(ranOutOfErrorRetries() ? 0 : maxRetries - numRetries);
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
