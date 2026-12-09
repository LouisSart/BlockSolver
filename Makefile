EPICUBE_DIR = extern/EpiCube
333_OBJ = $(EPICUBE_DIR)/obj/333.o
CFLAGS = -Wall
STD = -std=c++20
INC = -I$(EPICUBE_DIR)/333
OPT = -O1
OBJ_DIR = obj

epic: $(OBJ_DIR)/block.o $(OBJ_DIR)/two_gen.o | obj
	$(CXX) $(STD) $(OPT) $(INC) -c src/main.cpp -o $(OBJ_DIR)/main.o
	$(CXX) $(STD) $(OPT) $(INC) $(333_OBJ) obj/block.o $(OBJ_DIR)/two_gen.o obj/main.o -o $(OBJ_DIR)/epic

block_test: $(OBJ_DIR)/block.o | obj
	$(CXX) $(STD) $(OPT) $(INC) -c test/block_test.cpp -o $(OBJ_DIR)/block_test.o
	$(CXX) $(STD) $(OPT) $(INC) $(333_OBJ) obj/block.o obj/block_test.o -o $(OBJ_DIR)/block_test

two_gen_test: $(OBJ_DIR)/block.o $(OBJ_DIR)/two_gen.o | obj
	$(CXX) $(STD) $(OPT) $(INC) -c test/two_gen_test.cpp -o $(OBJ_DIR)/two_gen_test.o
	$(CXX) $(STD) $(OPT) $(INC) $(333_OBJ) $(OBJ_DIR)/block.o obj/two_gen.o obj/two_gen_test.o -o $(OBJ_DIR)/two_gen_test

$(OBJ_DIR)/block.o: $(EPICUBE_DIR)/obj/333.o src/block.cpp src/block.hpp src/epic.hpp | obj
	$(CXX) $(STD) $(OPT) $(INC) -c src/block.cpp -o $(OBJ_DIR)/block.o

$(OBJ_DIR)/two_gen.o: $(EPICUBE_DIR)/obj/333.o src/two_gen.cpp src/two_gen.hpp src/epic.hpp | obj
	$(CXX) $(STD) $(OPT) $(INC) -c src/two_gen.cpp -o $(OBJ_DIR)/two_gen.o

$(EPICUBE_DIR)/obj/333.o: $(EPICUBE_DIR)/333/333.cpp $(EPICUBE_DIR)/lib/* | obj
	$(MAKE) obj/333.o -C $(EPICUBE_DIR)

# Objects directory
obj:
	mkdir -p $(OBJ_DIR)

# Règle de nettoyage des fichiers objets compilés
clean:
	rm -f $(OBJ_DIR)/*

# Règle de nettoyage des datas stockées sur le disque
cleanup: clean
	rm -rf $(XDG_DATA_HOME)/epic/

.PHONY: all clean cleanup epic block_test