#include "fsmcpp.hpp"
#include <deque>
#include <iostream>
#include <memory>

class CustomState : public fsmcpp::State {
	public: 
		CustomState() : fsmcpp::State("primary") {};

		void enter() override {
			std::cout << "Hello, this is the [primary] state entry point\n";
			return;
		}

		fsmcpp::Transition update(int dt) override {
			std::cout << "Here, we are in update of [primary]\n";
			return fsmcpp::Transition { fsmcpp::Signals::PUSH, -1, "secondary" };
		}
};

class CustomSecond : public fsmcpp::State {
	public:
		CustomSecond() : fsmcpp::State("secondary") {};

		void enter() override {
			std::cout << "Hello, this is the [secondary] state entry point\n";
			return;
		}

		fsmcpp::Transition update(int dt) override {
			std::cout << "Here, we are in update of [secondary]\n";
			return fsmcpp::Transition { fsmcpp::Signals::PUSH, -1, "secondary" };
		}

		void exit() override {
			std::cout << "Exiting [secondary] state, back to [primary]\n";
			return;
		}
};

int main(void) {
	std::unique_ptr<fsmcpp::State> first = std::make_unique<CustomState>();

	/*
	std::deque<fsmcpp::State> states = {
		fsmcpp::State("secondary"),
		fsmcpp::State("ternary"),
	};
	*/

	fsmcpp::StateMachine machine = fsmcpp::StateMachine();
	machine.addState(*first);
	machine.startFromLabel("primary");
	while (true) {
		if (!machine.update(0)) break;
	}

	return 0;
}
