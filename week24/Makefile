CC = gcc
CFLAGS = -Wall -Wextra -std=c11 -O3 -g
PROFILE_FLAGS = -pg

all: high_performance_app

high_performance_app: high_performance_app.c
	$(CC) $(CFLAGS) -o high_performance_app high_performance_app.c

profile: high_performance_app.c
	$(CC) $(CFLAGS) $(PROFILE_FLAGS) -o high_performance_app high_performance_app.c

clean:
	rm -f high_performance_app gmon.out

run: high_performance_app
	./high_performance_app

perf: high_performance_app
	perf record ./high_performance_app
	perf report
