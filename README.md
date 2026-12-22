# FSMcpp
A finite state machine implementation mainly for game development in form of library, written in C++

## Table of Contents
- [Table of Contents](#table-of-contents)
- [Preview Code](#preview-code)
- [Features](#features)
- [Installation](#installation)
    - [Copy the Source Codes](#copy-the-source-codes)
    - [Compiled](#compiled)
        - [Static Library](#static-library)
        - [Shared Library](#shared-library)
- [Usage](#usage)
- [Contributions](#contributions)

## Preview Code
In the main file:
```cpp
#include "fsmcpp.hpp"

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
- Implemented `StateMachine` class ready for use, just derive `State` class and run the machine.
- Each `State` class has `enter`, `update`, `pause`, `resume`, and `exit` virtual method.
- Controll state flow using return value of the `update` method, that is `Transition` struct.
- Machine doesn't throw error when one or more of the mentioned State method above didn't defined yet.
- Single file source code and header file for the sake of simplicity.
- Compile-it-yourself library so that it can be compiled into static or shared library depending on usage.
- Some C++ standard libraries already included in header file: `<deque>`, `<string>`, and `<memory>`.

## Installation
There are two methods to install and get this library to your machine, each with their own caveats. Make sure
in each installation method to always include the single header file `fsmcpp.hpp` in your project's `include`
directory.
### Copy the Source Codes
This is the eaiest installation method, just copy the source code in `src` and its header file in `include`
which each file was named respectively `fsmcpp.cpp` and `fsmcpp.hpp`. Then compile the code along with your
project's codes.
### Compiled
First, clone this repo and get into that directory:
```sh
git clone https://github.com/VrecTangleRNG/FSMcpp.git fsmcpp &&
cd fsmcpp/
```
Optionally read and edit code in `./src/fsmcpp.cpp`.
After that, follow one of these steps to compile the source code into static or shared library.
#### Static Library
Compile the source code:
```sh
g++ -c ./src/fsmcpp.cpp -I include/
```
This generates `fsmcpp.o` file, and that's it for the library has been compiled and ready to be linked.
Optionally, if you want to archive it into a proper static library:
```sh
ar rcs libfsmcpp.a fsmcpp.o
```
The output of the command above is `libfsmcpp.a`.
#### Shared Library
Compile the source code and link into shared library:
```sh
g++ -c -fPIC ./src/fsmcpp.cpp -I ./include/ &&
g++ -shared ./fsmcpp.o -o libfsmcpp.so
```
This will output `fsmcpp.o` and `libfsmcpp.so`.

## Usage
I will write the documentation soon enough, trust.

## Contributions
- This project was made and maintained by myself, [VrecTangleRNG](https://github.com/VrecTangleRNG).
- Everyone are open to push any issues about bugs and request features.
