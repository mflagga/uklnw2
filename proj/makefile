.SUFFIXES:

CXX := g++
CFLAGS := -Wall -Wextra -O3
LIBS := -lm -lgsl -lgslcblas
SRCS := main.cpp defn.cpp eigsolver.cpp rozw.cpp
HDRS := decl.hpp
OBJS := main.o defn.o eigsolver.o rozw.o
EXEC := main.out
DATA := pot.csv d.csv pYa.csv pY2a.csv pX0.csv pX9.csv pX50.csv pX90.csv EN.csv EL.csv EV.csv psi.csv psiV25.csv psiV50.csv psiV100.csv psiV200.csv psiV400.csv

SCRIPT := plot.py
MEDIA := pot.png pY.png pX.png EN.png EL.png EV.png psi0.png psi1.png psi2.png psi3.png psiV25_0.png psiV25_1.png psiV25_2.png psiV25_3.png psiV50_0.png psiV50_1.png psiV50_2.png psiV50_3.png psiV100_0.png psiV100_1.png psiV100_2.png psiV100_3.png psiV200_0.png psiV200_1.png psiV200_2.png psiV200_3.png psiV400_0.png psiV400_1.png psiV400_2.png psiV400_3.png

all: $(MEDIA)

%.o: %.cpp $(HDRS)
	$(CXX) $(CFLAGS) -c -o $@ $<

$(EXEC): $(OBJS)
	$(CXX) $^ $(LIBS) -o $@

$(DATA): $(EXEC)
	./$<

$(MEDIA): $(SCRIPT) $(DATA)
	python3 $<

gotowe: $(EXEC)
	./$<

safe: $(EXEC)
	valgrind ./$<

clean:
	rm -f $(OBJS)
	rm -f $(EXEC)
	rm -f $(DATA)
	rm -f $(MEDIA)

.PHONY: all clean safe gotowe
