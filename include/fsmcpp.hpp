#ifndef FSMCPP_H
#define FSMCPP_H

#include <deque>

namespace fsmcpp {
	enum Signals {
		RESUME,
		PUSH,
		POP,
		REPLACE
	};

	struct Transition {
		Signals signal;
		int stateIndex;
	};

	class State {
		private:
			using EnterFunction		= void(*)(void);
			using UpdateFunction	= void(*)(int);
			using PauseFunction		= void(*)(void);
			using ResumeFunction	= void(*)(void);
			using ExitFunction		= void(*)(void);

		public:
			EnterFunction enter;
			UpdateFunction update;
			PauseFunction pause;
			ResumeFunction resume;
			ExitFunction exit;
	};

	class StateMachine {
		private:
			State *states;
			std::deque<State *> stack;

		public:
			StateMachine(State *states);
			void push	(int stateIndex);
			void replace(int stateIndex);
			void pop	(void);
			void update	(int dt);
	};
}

#endif
