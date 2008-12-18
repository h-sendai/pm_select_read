CFLAGS = -g -Wall -O0 -D_FILE_OFFSET_BITS=64
PROG = pm_select_read

OBJS += fileutil.o
OBJS += host_list.o
OBJS += my_signal.o
OBJS += pm_select_read.o
OBJS += process_data.o
OBJS += socket.o
OBJS += sockopt.o
OBJS += status.o
OBJS += usage.o

$(PROG): $(OBJS)
	cc -o $(PROG) $(OBJS)

clean:
	rm -f $(PROG) $(OBJS)
