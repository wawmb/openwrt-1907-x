SHELL = /bin/bash

Sources := $(wildcard *.c)
Objs := $(patsubst %.c,%.o, $(Sources))
Deps := $(patsubst %.c,%.d, $(Sources))

EXEC = ddr_reg
CC ?= aarch64-linux-gnu-gcc
CFLAGS += -D LINUX
CFLAGS += -D MSD_DEBUG_QD
CFLAGS += -D AMETHYST_BUILD_IN
CFLAGS += -MMD -MP

all: $(EXEC)

$(EXEC): $(Objs)
	$(CC) $(LDFLAGS) $(CFLAGS) -o $@ $(Objs)

-include $(Deps)

clean:
	rm -rf $(Objs) $(Deps) $(EXEC)
