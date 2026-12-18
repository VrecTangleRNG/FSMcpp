#include "fsmcpp.hpp"
#include <iostream>

#define senter(i) states[i]->enter
#define supdate(i) states[i]->update
#define sexit(i) states[i]->exit

using namespace fsmcpp;

int main(void) {
	State *states[] = {
		new State("main"),
		new State("second"),
	};

	senter(0) = []() {
		std::cout << "The enter() was run from state index 0" << "\n";
	};
	senter(1) = []() {
		std::cout << "The enter() was run from state index 1" << "\n";
	};
	supdate(0) = [](int dt) {
		std::cout << "The update() was run from state index 0" << "\n";
		Transition signal = { REPLACE, 1 };
		return signal;
	};
	supdate(1) = [](int dt) {
		std::cout << "The update() was run from state index 1" << "\n";
		Transition signal = { PUSH, 2 };
		return signal;
	};
	sexit(0) = []() {
		std::cout << "The exit() was run from state index 0" << "\n";
	};
	sexit(1) = []() {
		std::cout << "The exit() was run from state index 1" << "\n";
	};

	std::cout << "State container address: " << states << "\n";
	std::cout << "State #0 address: " << states[0] << "\n";
	std::cout << "State #1 address: " << states[1] << "\n";

	 StateMachine *stateMachine = new StateMachine(*states, 2);
	 stateMachine->startFrom(0);
	 while (stateMachine->update(0)) {}
	return 0;
}
