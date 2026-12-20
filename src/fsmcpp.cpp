#include "fsmcpp.hpp"
#include <iostream>
#include <string>
#define warn(l, f) std::cout << "fsmcpp: WARNING: state label " << l << " has no [" << f << "] function\n"

// FSMCPP: State class declaration
fsmcpp::State::State(std::string label) {
	this->label = label;
}

void fsmcpp::State::enter(void)						{ warn(this->label, "enter"); return; };
void fsmcpp::State::pause(void)						{ warn(this->label, "pause"); return; }
void fsmcpp::State::resume(void)					{ warn(this->label, "resume"); return; }
void fsmcpp::State::exit(void)						{ warn(this->label, "exit"); return; }
fsmcpp::Transition fsmcpp::State::update(int dt)	{ warn(this->label, "update");
	return fsmcpp::Transition { fsmcpp::Signals::POP };
}

// FSMCPP: StateMachine class declaration
int fsmcpp::StateMachine::pop(void) {
	this->stateStack.front()->exit();
	this->stateStack.pop_front();
	if (this->stateStack.size() > 0) this->stateStack.front()->resume();
	return 1;
}

// TODO: Add input validation and messaging
int fsmcpp::StateMachine::push(fsmcpp::Transition &signal) {
	this->stateStack.front()->pause();
	if (signal.stateIndex >= 0 && signal.stateIndex < this->states.size()) {
		this->stateStack.push_front(this->states.at(signal.stateIndex));
	}
	else {
		for (fsmcpp::State *&s : this->states) {
			if (signal.label == s->label) this->stateStack.push_front(s);
			else {
				std::cout << "fsmcpp: WARNING: " << signal.label << " state was not found\n";
			}
		}
	}
	this->stateStack.front()->enter();
	return 1;
}

void fsmcpp::StateMachine::addStateDeque(std::deque<fsmcpp::State> &stateStack) {
	for (fsmcpp::State &state : stateStack) {
		this->states.push_back(&state);
	}
	return;
}

void fsmcpp::StateMachine::addState(fsmcpp::State &state) {
	this->states.push_back(&state);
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
	for (fsmcpp::State *state : this->states) {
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
	if (status.signal - POP)	{ /*printf("push\n");*/ this->push(status); }
	if (this->stateStack.size() < 1) return 0;
	return 1;
}
