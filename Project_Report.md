# PROJECT REPORT
## Post-Earthquake Multi-Agency Emergency Relief Logistics Hub (ERL-HUB)

**Subject:** Object-Oriented Programming Using C++ (CIC-211)  
**Institute:** Maharaja Agrasen Institute of Technology  
**Language:** Standard C++17

### 1. Introduction
After an earthquake, relief agencies need to coordinate supplies, depots, transport vehicles and urgent missions. ERL-HUB is a console-based educational simulation that helps a coordinator view inventory, restock supplies, allocate relief material, dispatch vehicles and review saved dispatch records.

### 2. Objectives
1. Maintain relief material stock at a distribution depot.
2. Represent different transport vehicles using object-oriented design.
3. Validate cargo capacity and vehicle fuel before dispatch.
4. Prioritize urgent missions.
5. Save dispatch records in a binary file.
6. Demonstrate the four units of the CIC-211 OOPS syllabus.

### 3. System Modules
- Inventory and depot management
- Supply allocation and restocking
- Vehicle fleet management
- Emergency dispatch and route evaluation
- Priority mission queue
- Binary dispatch history and system statistics

### 4. OOPS Concepts Demonstrated
**Unit I — Core foundations and call semantics:** `ReliefOps::Inventory` and `ReliefOps::Logistics` namespaces, inline utility functions, overloaded `allocateSupplies`, reference-based operator returns, and friend class `IncidentCommander`.

**Unit II — Encapsulation and operator overloading:** private data in `ReliefCargo` and `DistributionDepot`, constructors, deep-copy constructor and destructor in `Manifest`, static depot/vehicle counters, and overloaded `+=`, `-=`, `==`, `<<`, `>>`.

**Unit III — Inheritance and polymorphism:** abstract `ReliefVehicle`, derived ground/aerial/amphibious vehicle types, hybrid multiple inheritance with virtual base classes, containership of GPS and life-support objects, and runtime dispatch through `ReliefVehicle` pointers.

**Unit IV — Files, exceptions and STL:** custom exceptions, binary `fstream` dispatch records, rollback attempt with `seekp`, `vector`, `unordered_map`, `sort`, custom functor and generic `PriorityDispatchQueue<T>`.

### 5. How to Use
1. Run the program.
2. Select **1** to view initial inventory.
3. Select **2** to restock an item.
4. Select **3** to allocate an item to a mission.
5. Select **4** to view the vehicle fleet.
6. Select **5** to dispatch a vehicle by entering its index, route distance and cargo weight.
7. Select **6** to view saved dispatch records.
8. Select **7** to view system statistics and priority missions.
9. Select **0** to exit.

### 6. Sample Test Cases
| Test | Input/action | Expected result |
|---|---|---|
| View stock | Select 1 | Current stock is displayed |
| Allocate available item | Medicine, quantity 5 | Allocation succeeds |
| Allocate excessive quantity | Water, quantity 9999 | Insufficient stock message |
| Valid dispatch | Vehicle 0, 20 km, 500 kg | Dispatch saved |
| Over-capacity dispatch | Helicopter, 20 km, 900 kg | Cargo capacity error |
| View history | Select 6 after dispatch | Saved record is displayed |

### 7. Conclusion
ERL-HUB demonstrates how C++ object-oriented programming can organize a simplified emergency relief workflow. It combines inventory management, vehicle polymorphism, exception handling, STL-based prioritization and persistent dispatch records in one console application.

### 8. Future Scope
The simulation can be extended with multiple depots, real GPS integration, user authentication, a graphical interface and network-based coordination.
