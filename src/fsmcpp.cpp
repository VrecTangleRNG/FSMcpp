#include "fsmcpp.hpp"
#include <cstdio>

fsmcpp::StateMachine::StateMachine(fsmcpp::State *states) {
	if (states) {
		this->states = states;
	}
	else {
		// TODO: Study more about error messagingi in c++
		printf("ERROR: The states cannot be a nullptr");
	}
	return;
}

int fsmcpp::StateMachine::startFrom(int stateIndex) {
	return 1;
}

int fsmcpp::StateMachine::update(int dt) {
	return 1;
}
