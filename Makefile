CFLAGS += -g -Wall -O0
PROG = select_test
SRCS += main.c
SRCS += host_list.c
SRCS += select_test.h
SRCS += process_data.c
SRCS += socket.c
SRCS += status.c
NO_MAN = true
NO_OBJ = true
.include <bsd.prog.mk>
