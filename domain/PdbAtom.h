#ifndef SRC_DOMAIN_PDBATOM_H_
#define SRC_DOMAIN_PDBATOM_H_

#include "Atom.h"
#include <string>
#include <vector>

class PdbAtom {
  private:
    Atom atom;
    string pdbAtomName;
    double occupancy;
    double Bfactor;
    char altLoc = ' ';

  public:
    [[nodiscard]] auto getCoordinates() const -> const std::vector<double>& {
        return atom.x;
    }
    [[nodiscard]] auto getElement() const -> const std::string& {
        return atom.symbol;
    }
    [[nodiscard]] auto getPdbAtomName() const -> const std::string& {
        return pdbAtomName;
    }
    [[nodiscard]] auto getOccupancy() const -> const double& {
        return occupancy;
    }
    [[nodiscard]] auto getAltLoc() const -> const char& {
        return altLoc;
    }
    [[nodiscard]] auto getBfactor() const -> const double& {
        return Bfactor;
    }
    PdbAtom(const vector<double>& coords, const string& atomName, const string& element, double occupancy,
            double Bfactor, char altLoc);
};

#endif // SRC_DOMAIN_PDBATOM_H_
