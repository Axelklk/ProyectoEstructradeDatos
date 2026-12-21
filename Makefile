CXX = g++
CXXFLAGS = -std=c++17 -Wall -Wextra
LIB = Hora.cpp Instante.cpp Validador.cpp Docente.cpp Aula.cpp Franja.cpp Registro.cpp Archivo.cpp \
      Tutoria.cpp TablaHash.cpp Calendario.cpp GrafoAulas.cpp SistemaRegistro.cpp

all: registro tests
registro: main.cpp $(LIB)
	$(CXX) $(CXXFLAGS) -o $@ $^
tests: tests.cpp $(LIB)
	$(CXX) $(CXXFLAGS) -o $@ $^
test: tests
	./tests
clean:
	rm -f registro tests
