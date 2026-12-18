#ifndef FSMCPP_H
#define FSMCPP_H

#include <deque>
#include <string>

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
	};

	class State {
		private:
			using EnterFunction		= void(*)(void);
			using UpdateFunction	= Transition(*)(int);
			using PauseFunction		= void(*)(void);
			using ResumeFunction	= void(*)(void);
			using ExitFunction		= void(*)(void);

		public:
			StateMachine *machine;
			std::string label;
			EnterFunction enter;
			UpdateFunction update;
			PauseFunction pause;
			ResumeFunction resume;
			ExitFunction exit;
	};

	class StateMachine {
		private:
			State *states;
			std::deque<State *> stateStack;

		public:
			StateMachine(State *states, const int size);
			int startFrom(int stateIndex);
			int push(int stateIndex);
			int pop(void);
			int update(int dt);
	};
}

#endif
