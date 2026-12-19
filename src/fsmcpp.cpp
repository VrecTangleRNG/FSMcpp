#include "fsmcpp.hpp"
#include <iostream>
#include <string>

// FSMCPP: State class declaration
fsmcpp::State::State(std::string label) {
	this->label = label;
}

// FSMCPP: StateMachine class declaration
int fsmcpp::StateMachine::pop(void) {
	this->stateStack.front()->exit();
	this->stateStack.pop_front();

	const fsmcpp::State *newFront = this->stateStack.front();
	if (newFront->resume) {
		newFront->resume();
		return 1;
	}
	else {
		std::cout << "fsmcpp: WARNING: state label " << newFront->label << " has no resume function\n";
		return 2;
	}
}

int fsmcpp::StateMachine::push(int stateIndex = -1, std::string label = "nolabel") {
	int returnValue;
	const fsmcpp::State *newFront = this->stateStack.front();
	if (newFront->pause) {
		newFront->pause();
		returnValue = 1;
	}
	else {
		std::cout << "fsmcpp: WARNING: state label " << newFront->label << " has no pause function\n";
		returnValue = 2;
	}

	this->stateStack.push_front(this->states.at(stateIndex));
	this->stateStack.front()->enter();
	return returnValue;
}

void fsmcpp::StateMachine::addStateDeque(const std::deque<fsmcpp::State> &stateStack) {
	for (const fsmcpp::State &state : stateStack) {
		this->states.push_back(&state);
	}
	return;
}

void fsmcpp::StateMachine::addState(const fsmcpp::State& state) {
	this->states.push_front(&state);
	return;
}

int fsmcpp::StateMachine::startFromIndex(int stateIndex) {
	if (stateIndex < 0) {
		std::cout << "fsmcpp: ERROR: The state index is out of scope(" << stateIndex << ")\n";
		return -1;
	}
	if (stateStack.size() > 0) {
		std::cout << "fsmcpp: ERROR: The stack is not empty\n";
		return -1;
	}
	this->stateStack.push_front(this->states.at(stateIndex));
	this->stateStack.at(0)->enter();
	return 1;
}

int fsmcpp::StateMachine::startFromLabel(std::string label) {
	if (stateStack.size() > 0) {
		std::cout << "fsmcpp: ERROR: The stack is not empty\n";
		return -1;
	}
	for (const fsmcpp::State *state : this->states) {
		if (label == state->label)
		{
			this->stateStack.push_front(state);
			return 1;
		}
	}
	std::cout << "fsmcpp: ERROR: No such label found inside state list(" << label << ")\n";
	return -1;
}

int fsmcpp::StateMachine::update(int dt) {

	// Update all the state inside stateStack
	fsmcpp::Transition status = stateStack.at(0)->update(dt);
	for (int i = 1; i < stateStack.size(); i++) {
		stateStack.at(i)->update(dt);
	}

	// Check for stateStack change
	if (!status.signal)			return 1;
	if (status.signal - PUSH)	{ /*printf("pop\n");*/ this->pop(); }
	if (status.signal - POP)	{ /*printf("push\n");*/ this->push(status.stateIndex); }
	if (this->stateStack.size() < 1) return 0;
	return 1;
}
