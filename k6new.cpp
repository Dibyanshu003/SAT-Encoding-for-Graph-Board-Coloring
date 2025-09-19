#include <iostream>
#include <fstream>
#include <vector>
#include <string>

// Function to generate variable encoding
int variable(int i, int j, int k) {
    return 112 * (i - 1) + 16 * (j - 1) + k;  // Adjusted encoding for 8 colors
}

int main() {
    int d = 8;  // Number of colors
    int num_vars = 904;  // Updated variable count


    // Vector to store CNF clauses
    std::vector<std::vector<int>> cnf_clauses;
    // At least one color per cell
    for (int i = 1; i <= 8; ++i) {
        for (int j = 1; j <= 8; ++j) {
            std::vector<int> clause;
            for (int k = 1; k <= d; ++k) {
                clause.push_back(variable(i, j, k));
            }
            cnf_clauses.push_back(clause);
        }
    }

    // At most one color per cell
    for (int i = 1; i <= 8; ++i) {
        for (int j = 1; j <= 8; ++j) {
            for (int k = 1; k <= d; ++k) {
                for (int l = k + 1; l <= d; ++l) {
                    cnf_clauses.push_back({-variable(i, j, k), -variable(i, j, l)});
                }
            }
        }
    }

    // No two queens in the same row can share a color
    for (int i = 1; i <= 8; ++i) {
        for (int k = 1; k <= d; ++k) {
            for (int j = 1; j <= 8; ++j) {
                for (int j_prime = j + 1; j_prime <= 8; ++j_prime) {
                    cnf_clauses.push_back({-variable(i, j, k), -variable(i, j_prime, k)});
                }
            }
        }
    }

    // No two queens in the same column can share a color
    for (int j = 1; j <= 8; ++j) {
        for (int k = 1; k <= d; ++k) {
            for (int i = 1; i <= 8; ++i) {
                for (int i_prime = i + 1; i_prime <= 8; ++i_prime) {
                    cnf_clauses.push_back({-variable(i, j, k), -variable(i_prime, j, k)});
                }
            }
        }
    }

    // Diagonal constraints (main diagonal)
    for (int i = 1; i <= 8; ++i) {
        for (int j = 1; j <= 8; ++j) {
            for (int k = 1; k <= d; ++k) {
                for (int i_prime = i + 1; i_prime <= 8; ++i_prime) {
                    int j_prime = j + (i_prime - i);
                    if (j_prime >= 1 && j_prime <= 8) {
                        cnf_clauses.push_back({-variable(i, j, k), -variable(i_prime, j_prime, k)});
                    }
                }
            }
        }
    }

    // Diagonal constraints (anti-diagonal)
    for (int i = 1; i <= 8; ++i) {
        for (int j = 1; j <= 8; ++j) {
            for (int k = 1; k <= d; ++k) {
                for (int i_prime = i + 1; i_prime <= 8; ++i_prime) {
                    int j_prime = j - (i_prime - i);
                    if (j_prime >= 1 && j_prime <= 8) {
                        cnf_clauses.push_back({-variable(i, j, k), -variable(i_prime, j_prime, k)});
                    }
                }
            }
        }
    }

    // Add hint clauses for k-cliques (assuming k = 2 for this example)
int k = 2;  // Size of the clique
//int d = 8;  // Number of colors
for (int i = 1; i <= 8; ++i) {
    for (int j = 1; j <= 8; ++j) {
        // Generate hint clauses for all pairs of queens in the same row
        for (int j_prime = j + 1; j_prime <= 8; ++j_prime) {
            std::vector<int> hint_clause_1; // At least one color ≤ d-k
            for (int kk = 1; kk <= d - k; ++kk) {
                hint_clause_1.push_back(variable(i, j, kk)); // Cell (i, j) colored with color ≤ d-k
            }
            std::vector<int> hint_clause_2; // At least one color ≥ k-1
            for (int kk = k - 1; kk <= d; ++kk) {
                hint_clause_2.push_back(variable(i, j_prime, kk)); // Cell (i', j') colored with color ≥ k-1
            }
            cnf_clauses.push_back(hint_clause_1);
            cnf_clauses.push_back(hint_clause_2);
        }
    }
}


    // Write to a CNF file
    int num_clauses = cnf_clauses.size();
    std::ofstream cnf_file("final3.cnf");

    if (cnf_file.is_open()) {
        cnf_file << "p cnf " << num_vars << " " << num_clauses << "\n";
        for (const auto &clause : cnf_clauses) {
            for (int lit : clause) {
                cnf_file << lit << " ";
            }
            cnf_file << "0\n";
        }
        cnf_file.close();
        std::cout << "CNF file with double clique hints generated successfully!" << std::endl;
    } else {
        std::cerr << "Unable to open file for writing." << std::endl;
    }

    return 0;
}
