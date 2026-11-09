PROGRAMA := grid_pathfinding
FUENTES := grid_pathfinding.cpp algorithms/brute_force.cpp \
           algorithms/dynamic_programming.cpp algorithms/greedy.cpp
CABECERAS := path_result.h

CXXFLAGS ?= -std=c++17 -O2 -Wall -Wextra

.PHONY: all ejecutar clean

all: $(PROGRAMA)

$(PROGRAMA): $(FUENTES) $(CABECERAS)
	$(CXX) $(CPPFLAGS) $(CXXFLAGS) $(LDFLAGS) $(FUENTES) $(LDLIBS) -o $@

ejecutar: $(PROGRAMA)
	./$(PROGRAMA) $(if $(ARCHIVO),"$(ARCHIVO)")

clean:
	$(RM) $(PROGRAMA)
