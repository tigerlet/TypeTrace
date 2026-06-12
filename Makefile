CFLAGS=$(shell freetype-config --cflags) -g -Wall
LIBS=$(shell freetype-config --libs)

prefix ?= /usr/local

PROGS=TypeTrace-dxf TypeTrace

SRCS=main.c ft_error.c outliner.c renderer.c
OBJS=$(SRCS:.c=.o)
DXF_OBJS=$(SRCS:.c=_dxf.o)

all: $(PROGS)

%.o: %.c
	gcc $(CFLAGS) -o $@ -c $<

%_dxf.o: %.c
	gcc $(CFLAGS) -DDXF -o $@ -c $<

truetype-tracer: $(OBJS)
	gcc -o $@ $^ $(LIBS)

truetype-tracer-dxf: $(DXF_OBJS)
	gcc -o $@ $^ $(LIBS)

install: all
	cp $(PROGS) $(prefix)/bin

clean:
	rm -f $(PROGS) *.o *~ *~*~