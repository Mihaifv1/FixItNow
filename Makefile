CXX = g++
CXXFLAGS = -std=c++17 -Wall -Iinclude
SRC_DIR = src
INC_DIR = include
OBJ_DIR = obj

# Lista tuturor fișierelor sursă
SOURCES = $(SRC_DIR)/Employee.cpp \
          $(SRC_DIR)/Receptionist.cpp \
          $(SRC_DIR)/Technician.cpp \
          $(SRC_DIR)/Supervisor.cpp \
          $(SRC_DIR)/Electrocasnic.cpp \
          $(SRC_DIR)/Frigider.cpp \
          $(SRC_DIR)/Televizor.cpp \
          $(SRC_DIR)/MasinaSpalat.cpp \
          $(SRC_DIR)/Cerere.cpp \
          $(SRC_DIR)/Service.cpp \
          $(SRC_DIR)/main.cpp

# Generăm lista de fișiere obiect
OBJECTS = $(SOURCES:$(SRC_DIR)/%.cpp=$(OBJ_DIR)/%.o)

# Numele executabilului
TARGET = fixitnow

# Regulă implicită
all: $(TARGET)

# Creăm directorul pentru fișiere obiect
$(OBJ_DIR):
	mkdir -p $(OBJ_DIR)

# Compilăm fișierele obiect
$(OBJ_DIR)/%.o: $(SRC_DIR)/%.cpp | $(OBJ_DIR)
	$(CXX) $(CXXFLAGS) -c $< -o $@

# Linkăm executabilul
$(TARGET): $(OBJECTS)
	$(CXX) $(CXXFLAGS) $(OBJECTS) -o $(TARGET)

# Curățare
clean:
	rm -rf $(OBJ_DIR) $(TARGET)

# Rulare
run: $(TARGET)
	./$(TARGET)

.PHONY: all clean run