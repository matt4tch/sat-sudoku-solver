CXX := g++
CXXFLAGS := -std=c++17 -Wall -Wextra -pedantic -O2
BIN_DIR := bin

TARGETS := \
	$(BIN_DIR)/sudoku-to-sat-minimal \
	$(BIN_DIR)/sudoku-to-sat-extended \
	$(BIN_DIR)/sat-to-sudoku \
	$(BIN_DIR)/benchmark-project-euler \
	$(BIN_DIR)/benchmark-top95 \
	$(BIN_DIR)/generate-minimal-encoding \
	$(BIN_DIR)/generate-extended-encoding

.PHONY: all clean regenerate-templates

all: $(TARGETS)

$(BIN_DIR):
	mkdir -p $(BIN_DIR)

$(BIN_DIR)/sudoku-to-sat-minimal: src/sudoku_to_sat_minimal.cpp | $(BIN_DIR)
	$(CXX) $(CXXFLAGS) $< -o $@

$(BIN_DIR)/sudoku-to-sat-extended: src/sudoku_to_sat_extended.cpp | $(BIN_DIR)
	$(CXX) $(CXXFLAGS) $< -o $@

$(BIN_DIR)/sat-to-sudoku: src/sat_to_sudoku.cpp | $(BIN_DIR)
	$(CXX) $(CXXFLAGS) $< -o $@

$(BIN_DIR)/benchmark-project-euler: src/benchmark_project_euler.cpp | $(BIN_DIR)
	$(CXX) $(CXXFLAGS) $< -o $@

$(BIN_DIR)/benchmark-top95: src/benchmark_top95.cpp | $(BIN_DIR)
	$(CXX) $(CXXFLAGS) $< -o $@

$(BIN_DIR)/generate-minimal-encoding: src/generate_minimal_encoding.cpp | $(BIN_DIR)
	$(CXX) $(CXXFLAGS) $< -o $@

$(BIN_DIR)/generate-extended-encoding: src/generate_extended_encoding.cpp | $(BIN_DIR)
	$(CXX) $(CXXFLAGS) $< -o $@

regenerate-templates: $(BIN_DIR)/generate-minimal-encoding $(BIN_DIR)/generate-extended-encoding
	$(BIN_DIR)/generate-minimal-encoding
	$(BIN_DIR)/generate-extended-encoding

clean:
	rm -rf $(BIN_DIR) *.cnf *.assign *.stats puzzle_*.txt puzzle_*.cnf assign_*.txt stat_*.txt
