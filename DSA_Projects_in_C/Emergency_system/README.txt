RESQNET - Smart Emergency Resource Allocation System
=====================================================

PROJECT FILES
-------------
main.c          Main menu and program control
common.h        Emergency, Resource and ProcessedEmergency structures
emergency.c/h   Module 1: Register Emergency
                Module 2: Display Pending Emergencies
resources.c/h   Module 3: Register Resources
                Module 4: View Resources + Linear Search
processing.c/h  Module 5: Process highest-priority emergency
                Module 6: Allocate a compatible available resource
report.c/h      Module 7: Display processed emergency report

DATA STRUCTURES USED
--------------------
1. Structure: stores emergency and resource details.
2. Linked List: stores pending emergencies and resources.
3. Priority Queue: pending emergencies are maintained in ascending priority order.
4. FIFO: when priorities are equal, the earlier registered request stays first.
5. Linear Search: scans resources to find an available compatible resource.

PRIORITY
--------
1 = Critical
2 = High
3 = Medium
4 = Low

RESOURCE MATCHING (CLASSROOM SIMULATION)
----------------------------------------
Accident/Medical/Health -> Ambulance, Doctor or Medical resource
Fire                   -> Fire Engine / resource containing "Fire"
Rescue                 -> Rescue Team / resource containing "Rescue" or "Team"
Food                   -> Food Kit / resource containing "Food"
Other emergency types  -> first available resource

HOW TO COMPILE (GCC)
--------------------
Open PowerShell or Command Prompt in this folder and run:

gcc main.c emergency.c resources.c processing.c report.c -o EmergencySystem.exe

Then run:

.\EmergencySystem.exe

USAGE
-----
1. Register emergency requests.
2. Register suitable resources.
3. Display pending requests/resources if needed.
4. Select option 5 to move the highest-priority request for processing.
5. Select option 6 to allocate a compatible resource and complete it.
6. Select option 7 to see the processed report.

IMPORTANT
---------
This is a classroom programming simulation, not a real emergency dispatch system.
An allocated resource is marked unavailable. This project does not include a
resource-return/release option or persistent file storage; data resets on exit.
