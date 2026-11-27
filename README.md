# ERL-HUB — Emergency Relief Logistics Hub
CIC-211 Object-Oriented Programming Using C++ project

## Run on a C++17 compiler
Compile:
`g++ -std=c++17 main.cpp -o erl_hub`
Run:
`./erl_hub` (Windows: `erl_hub.exe`)

The program creates `dispatch.dat` in its current working directory when the first dispatch is saved.

## Main features
- Relief inventory, depot stock, supply allocation and restocking
- Ground truck, medical helicopter, amphibious boat and hybrid medical vehicle
- Runtime polymorphism through `ReliefVehicle` base-class pointers
- Dispatch validation, priority queue and binary incident logging

## CIC-211 concept map
- Unit I: namespaces, inline functions, overloaded `allocateSupplies`, references, friend class `IncidentCommander`
- Unit II: encapsulation, constructors/destructor, deep-copy `Manifest`, static counters, overloaded `+=`, `-=`, `==`, `<<`, `>>`
- Unit III: abstract `ReliefVehicle`, inheritance, virtual inheritance and hybrid diamond structure, containership (`GPSBeacon`, `EmergencyLifeSupportUnit`), virtual dispatch
- Unit IV: custom exceptions, binary `fstream`, rollback attempt using `seekp`, STL (`vector`, `unordered_map`, `sort`), functor, template `PriorityDispatchQueue<T>`

## Notes
This is an educational simulation. Route score is a simplified demonstration value, not a real navigation or safety calculation.
