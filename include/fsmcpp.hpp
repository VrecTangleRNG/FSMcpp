#ifndef FSMCPP_H
#define FSMCPP_H

#include <deque>
#include <string>
#include <memory>

namespace fsmcpp {
	class StateMachine;

	enum Signals {
		RESUME	= 0,
		PUSH	= 1,
		POP		= 2,
		REPLACE	= PUSH + POP
	};

	struct Transition {
		Signals signal;
		int stateIndex;
		std::string label;
	};

	class State {
		public:
			State(std::string label);
			StateMachine *machine;
			std::string label;
			virtual ~State() = default;
			virtual void enter(void);
			virtual Transition update(int);
			virtual void pause(void);
			virtual void resume(void);
			virtual void exit(void);
	};

	class StateMachine {
		private:
			std::deque<State*> states;
			std::deque<State*> stateStack;
			int push(Transition &signal);
			int pop(void);

		public:
			bool stopWhenEmpty = true;
			void addState(State &state);
			int startFromIndex(int stateIndex);
			int startFromLabel(std::string label);
			int update(int dt);
			void printLabels(void);
	};
}

#endif
