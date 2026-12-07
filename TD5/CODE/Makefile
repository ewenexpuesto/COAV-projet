EXE= TP5_1\

all: $(EXE)

CXX=g++_910
CC=gcc_910

CXX=g++_1220
CC=gcc_1220

MPICC=mpicc

PLUGIN_FLAGS=-I`$(CC) -print-file-name=plugin`/include -Iinclude -g -Wall -fno-rtti -shared -fPIC


CFLAGS=-g -O3

libplugin_%.so: plugin_%.cpp
	 $(CXX) $(PLUGIN_FLAGS) -o $@ $<

%: libplugin_%.so test3.c
	$(MPICC) test3.c $(CFLAGS) -o $@ -fplugin=./$<

%.pdf: %.dot
	dot -Tpdf $< -o $@

clean:
	rm -rf *.pgr *.pdf

clean_all: clean
	rm -rf libplugin.so *.dot TP5_*
