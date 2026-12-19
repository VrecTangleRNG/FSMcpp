#include "fsmcpp.hpp"
#include <deque>

#define senter(i) states[i]->enter
#define supdate(i) states[i]->update
#define sexit(i) states[i]->exit

using namespace fsmcpp;

int main(void) {
	std::deque<fsmcpp::State> states = {
		fsmcpp::State("main"),
		fsmcpp::State("sec"),
	};
	states[0].enter = []() {
		return;
	};
	states[0].update = [](int dt) {
		return fsmcpp::Transition { RESUME };
	};

	// Add the whole deck into the machine's state list
	fsmcpp::StateMachine stateMachine = fsmcpp::StateMachine();
	stateMachine.addStateDeque(states);

	// Add another state into the machine's state list, adding where the deque left off
	const fsmcpp::State ternary = fsmcpp::State("tern");
	stateMachine.addState(ternary);

	// Start state machine from which state in state list
	stateMachine.startFromLabel("main");

	// Run and update state machine
	while (1) {
		if (!stateMachine.update(0)) break;
	}
	return 0;
}
