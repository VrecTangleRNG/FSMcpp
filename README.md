# FSMcpp
A finite state machine implementation mainly for game development in form of library, written in C++

## Table of Contents
- [Table of Contents](#table-of-contents)
- [Preview Code](#preview-code)
- [Features](#features)
- [Installation](#installation)
    - [Compiled](#compiled)
    - [Power User](#power-user)
        - [Static Library](#static-library)
        - [Dynamic Library](#dynamic-library)
- [Usage](#usage)

## Preview Code
In the main file:
```cpp
#include "fsmcpp.hpp"
#include <memory>

// Place the definition file somewhere
class CustomState : public fsmcpp::State {};
class CustomSecond : public fsmcpp::State {};

int main(void) {
    auto stateone = std::make_unique<CustomState>();
    auto statetwo = std::make_unique<CustomSecond>();

    fsmcpp::StateMachine machine = fsmcpp::StateMachine();
    machine.addState(*stateone);
    machine.addState(*statetwo);
    machine.startFromLabel("primary");
    while (true) {
        if (!machine.update(0)) break;
    }

    return 0;
}
```
File somewhere defining derived State class:
```cpp
// There are other procedure to everride as well like pause and resume.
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
            std::cout << "Exiting [secondary] state...\n";
            return;
        }
};
```

## Features
- Implements StateMachine class ready for use, just derive State class and run the machine.
- Each State class has `enter`, `update`, `pause`, `resume`, and `exit` virtual method.
- Controll state flow using return value of the `update` method, that is using `Transition` struct.
- Machine doesn't throw error when one or more of the mentioned State method above didn't defined yet.
- Compile-it-yourself library so that it can be compiled into static or dynamic library depending on usage.

## Installation
### Compiled
### Power User
#### Static Library
#### Dynamic Library

## Usage
