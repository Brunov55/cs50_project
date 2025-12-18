#ifndef SRC_DOMAIN_PROTEIN_H_
#define SRC_DOMAIN_PROTEIN_H_
#include "Chain.h"
#include "PdbAtom.h"
#include <string>
#include <vector>

class Protein {
  private:
    std::string name;
    std::vector<Chain> chains;

  public:
    Protein(std::string name, std::vector<Chain> chains)
        : name(std::move(name)), chains(std::move(chains)) {}

    [[nodiscard]] const std::string &getName() const { return name; }
    [[nodiscard]] const std::vector<Chain> &getChains() const { return chains; }
    [[nodiscard]] std::vector<Chain> &getChains() { return chains; };
};
#endif // SRC_DOMAIN_PROTEIN_H_
