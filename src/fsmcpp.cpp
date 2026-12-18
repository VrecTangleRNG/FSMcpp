#include "fsmcpp.hpp"
#include <cstdio>

// TODO: Study more about error messaging in c++
fsmcpp::StateMachine::StateMachine(fsmcpp::State *states, const int size) {
	if (states) {
		this->states = states;
		for (int i = 0; i < size; i++) {
			(this->states + i)->machine = this;
		}
	}
	else {
		printf("ERROR: The states cannot be a nullptr\n");
	}
	return;
}

// TODO: Study more about error messaging in c++
int fsmcpp::StateMachine::startFrom(int stateIndex) {
	if (stateIndex < 0) {
		printf("ERROR: The state access are out of scope (index less than 0)\n");
		return -1;
	}
	if (stateStack.size() > 0) {
		printf("ERROR: The state stack is not empty\n");
		return -1;
	}
	stateStack.push_front(states + stateIndex);
	stateStack.at(0)->enter();
	return 1;
}

// TODO: Add error checking and return -1
int fsmcpp::StateMachine::pop(void) {
	this->stateStack.front()->exit();
	this->stateStack.pop_front();
	this->stateStack.front()->resume();
	return 1;
}

// TODO: Add error checking and return -1
int fsmcpp::StateMachine::push(int stateIndex) {
	this->stateStack.front()->pause();
	this->stateStack.push_front(this->states + stateIndex);
	this->stateStack.front()->enter();
	return 1;
}

int fsmcpp::StateMachine::update(int dt) {

	// Update all the state inside stateStack
	fsmcpp::Transition status = stateStack.at(0)->update(dt);
	for (int i = 1; i < stateStack.size(); i++) {
		stateStack.at(i)->update(dt);
	}

	// Check for stateStack change
	if (!status.signal)			return 1;
	if (status.signal - PUSH)	this->pop();
	if (status.signal - POP)	this->push(status.stateIndex);
	return 1;
}
