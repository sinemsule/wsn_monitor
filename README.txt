Wireless Sensor Network Health Monitor (P13)
Group 13: Sinem Sule Güder

Build:
    make clean
    make

Run:
    ./wsn_monitor input.csv output.txt

Files:
    common.h: shared constants and structs
    input.c, input.h: Module 1, read and check the CSV file
    analysis.c, analysis.h: Module 2, battery % and packet loss %
    control.c, control.h: Module 3, node status and round results
    report.c, report.h: Module 4, output file and SUMMARY
    main.c: calls the modules in order
    tests/: sample_input.csv and our test files

Tested on: Windows, gccWireless Sensor Network Health Monitor (P13)
Group 13: Sinem Sule

Build:
    make clean
    make

Run:
    ./wsn_monitor input.csv output.txt

Files:
    common.h: shared constants and structs
    input.c, input.h: Module 1, read and check the CSV file
    analysis.c, analysis.h: Module 2, battery % and packet loss %
    control.c, control.h: Module 3, node status and round results
    report.c, report.h: Module 4, output file and SUMMARY
    main.c: calls the modules in order
    tests/: sample_input.csv and our test files

Tested on: Windows, gcc
