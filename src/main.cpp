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
			return fsmcpp::Transition { fsmcpp::Signals::REPLACE, -1, "secondary" };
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
			return fsmcpp::Transition { fsmcpp::Signals::POP };
		}

		void exit() override {
			std::cout << "Exiting [secondary] state, back to [primary]\n";
			return;
		}
};

int main(void) {
	std::deque<std::unique_ptr<fsmcpp::State>> states;
	states.push_back(std::make_unique<CustomState>());
	states.push_back(std::make_unique<CustomSecond>());

	fsmcpp::StateMachine machine = fsmcpp::StateMachine();
	machine.addState(*states.at(0));
	machine.addState(*states.at(1));
	machine.startFromLabel("primary");
	while (true) {
		if (!machine.update(0)) break;
	}

	return 0;
}
