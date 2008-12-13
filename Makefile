CFLAGS += -g -Wall -O0
PROG = pm_select_read
SRCS += pm_select_read.h
SRCS += pm_select_read.c
SRCS += fileutil.c
SRCS += host_list.c
SRCS += process_data.c
SRCS += socket.c
SRCS += sockopt.c
SRCS += status.c
SRCS += usage.c
SRCS += my_signal.c
NO_MAN = true
NO_OBJ = true
.include <bsd.prog.mk>
