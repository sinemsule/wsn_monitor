wsn_monitor.exe: main.c input.c analysis.c control.c report.c common.h input.h analysis.h control.h report.h
	gcc main.c input.c analysis.c control.c report.c -o wsn_monitor.exe

clean:
	rm -f wsn_monitor.exe