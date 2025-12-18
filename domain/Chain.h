#ifndef SRC_DOMAIN_CHAIN_H_
#define SRC_DOMAIN_CHAIN_H_
#include "PdbAtom.h"
#include "Residue.h"
#include <string>
#include <vector>

class Chain {
  private:
    char id;
    std::vector<Residue> residues;

  public:
    Chain(char id, std::vector<Residue> residues)
        : id(id), residues(std::move(residues)) {}

    [[nodiscard]] char getId() const { return id; }
    [[nodiscard]] const std::vector<Residue> &getResidues() const {
        return residues;
    }
    [[nodiscard]] std::vector<Residue> &getResidues() { return residues; };
};
#endif // SRC_DOMAIN_CHAIN_H_
